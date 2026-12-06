#include <stdio.h>
#include <stdlib.h>
#include "code.h"
#include "parser.h"   

static int varTemp(Table table, char* name) {
  Symbol* s = lookup(table, name);
  if (!s) {
    fprintf(stderr, "Erro semantico: variavel '%s' nao declarada\n", name);
    exit(1);
  }
  return s->temp;
}

static Opcode opcode(int operator) {
  switch (operator) {
    case PLUS:  return I_ADD;
    case MINUS: return I_SUB;
    case MULT:  return I_MUL;
    case MOD:   return I_MOD;
    default:    return I_DIV;   
  }
}

static int isCond(Expr* expr) {
  if (expr->kind == E_UNARY)
    return expr->attr.unary.operator == NOT;
  if (expr->kind == E_OPERATION)
    switch (expr->attr.op.operator) {
      case EQ: case NEQ: case LT: case LE: case GT: case GE:
      case AND: case OR:
        return 1;
    }
  return 0;
}



void transExpr(Expr* expr, Table table, int dest) {
  int t1, t2, label1, label2, label3;

  if (isCond(expr)) {
    label1 = newLabel();
    label2 = newLabel();
    label3 = newLabel();
    transCond(expr, table, label1, label2);
    emit1(I_LABEL, label1);
    emit2(I_MOVEI, dest, 1);
    emit1(I_JUMP, label3);
    emit1(I_LABEL, label2);
    emit2(I_MOVEI, dest, 0);
    emit1(I_LABEL, label3);
    return;
  }

  switch (expr->kind) {
    case E_INTEGER:
    case E_BOOLEAN:   // true = 1, false = 0
      emit2(I_MOVEI, dest, expr->attr.value);
      break;
    case E_VARIABLE:
      emit2(I_MOVE, dest, varTemp(table, expr->attr.name));
      break;
    case E_OPERATION:  
      t1 = newTemp();
      t2 = newTemp();
      transExpr(expr->attr.op.left, table, t1);
      transExpr(expr->attr.op.right, table, t2);
      emit3(opcode(expr->attr.op.operator), dest, t1, t2);
      popTemp(2);
      break;
    case E_UNARY:       // -e = 0 - e
      t1 = newTemp();
      t2 = newTemp();
      emit2(I_MOVEI, t1, 0);
      transExpr(expr->attr.unary.child, table, t2);
      emit3(I_SUB, dest, t1, t2);
      popTemp(2);
      break;
    case E_STRING:      
      break;
  }
}



void transCond(Expr* expr, Table table, int labelt, int labelf) {
  int t1, t2, label2;

  if (expr->kind == E_OPERATION) {
    switch (expr->attr.op.operator) {
      case EQ: case NEQ: case LT: case LE: case GT: case GE:   // e1 relop e2
        t1 = newTemp();
        t2 = newTemp();
        transExpr(expr->attr.op.left, table, t1);
        transExpr(expr->attr.op.right, table, t2);
        emit5(I_COND, t1, expr->attr.op.operator, t2, labelt, labelf);
        popTemp(2);
        return;
      case AND:   
        label2 = newLabel();
        transCond(expr->attr.op.left, table, label2, labelf);
        emit1(I_LABEL, label2);
        transCond(expr->attr.op.right, table, labelt, labelf);
        return;
      case OR:    
        label2 = newLabel();
        transCond(expr->attr.op.left, table, labelt, label2);
        emit1(I_LABEL, label2);
        transCond(expr->attr.op.right, table, labelt, labelf);
        return;
    }
  }
  if (expr->kind == E_UNARY && expr->attr.unary.operator == NOT) {
    transCond(expr->attr.unary.child, table, labelf, labelt);  
    return;
  }
  if (expr->kind == E_BOOLEAN) {   
    emit1(I_JUMP, expr->attr.value ? labelt : labelf);
    return;
  }

  t1 = newTemp();
  t2 = newTemp();
  transExpr(expr, table, t1);
  emit2(I_MOVEI, t2, 0);
  emit5(I_COND, t1, NEQ, t2, labelt, labelf);
  popTemp(2);
}



void transCmd(Cmd* cmd, Table table) {
  int t1, label1, label2, label3;
  ExprList* args;
  IdList* vars;

  if (!cmd) return;   
  switch (cmd->kind) {
    case C_ASSIGN:   
      transExpr(cmd->attr.assign.expr, table, varTemp(table, cmd->attr.assign.var));
      break;
    case C_SEQ:
      transCmd(cmd->attr.seq.first, table);
      transCmd(cmd->attr.seq.second, table);
      break;
    case C_IF:
      label1 = newLabel();
      label2 = newLabel();
      transCond(cmd->attr.ifthen.cond, table, label1, label2);
      emit1(I_LABEL, label1);
      transCmd(cmd->attr.ifthen.then_cmd, table);
      if (!cmd->attr.ifthen.else_cmd) {   // if sem else
        emit1(I_LABEL, label2);
      } else {                            // if com else
        label3 = newLabel();
        emit1(I_JUMP, label3);
        emit1(I_LABEL, label2);
        transCmd(cmd->attr.ifthen.else_cmd, table);
        emit1(I_LABEL, label3);
      }
      break;
    case C_WHILE:
      label1 = newLabel();
      label2 = newLabel();
      label3 = newLabel();
      emit1(I_LABEL, label1);
      transCond(cmd->attr.loop.cond, table, label2, label3);
      emit1(I_LABEL, label2);
      transCmd(cmd->attr.loop.body, table);
      emit1(I_JUMP, label1);
      emit1(I_LABEL, label3);
      break;
    case C_WRITE:     
      for (args = cmd->attr.write.args; args; args = args->tail) {
        if (args->head->kind == E_STRING) {
          emit1(I_WRITESTR, (Addr) args->head->attr.text);
        } else {
          t1 = newTemp();
          transExpr(args->head, table, t1);
          emit1(I_WRITE, t1);
          popTemp(1);
        }
      }
      if (cmd->attr.write.newline)
        emit1(I_WRITELN, 0);
      break;
    case C_READ:      
      for (vars = cmd->attr.read.vars; vars; vars = vars->tail)
        emit1(I_READ, varTemp(table, vars->head));
      break;
  }
}



Table compileProgram(Program* prog) {
  Table table = NULL;   
  Decl* d;
  IdList* ids;
  for (d = prog->decls; d; d = d->next)
    for (ids = d->vars; ids; ids = ids->tail)
      table = insert(table, ids->head, d->type, newTemp());
  transCmd(prog->body, table);
  return table;
}
