// Código intermédio

#include <stdio.h>
#include <stdlib.h>
#include "code.h"
#include "parser.h"   

Instr code[MAX_INSTRS];   
int ip = 0;              


int temp_count = 0, label_count = 0;

int newTemp() {
  return temp_count++;
}

int newLabel() {
  return label_count++;
}

void popTemp(int k) {
  temp_count -= k;
}


void emit5(Opcode opc, Addr arg1, Addr arg2, Addr arg3, Addr arg4, Addr arg5) {
  if (ip == MAX_INSTRS) {
    fprintf(stderr, "Erro: demasiadas instrucoes\n");
    exit(1);
  }
  code[ip].opcode = opc;
  code[ip].arg1 = arg1;
  code[ip].arg2 = arg2;
  code[ip].arg3 = arg3;
  code[ip].arg4 = arg4;
  code[ip].arg5 = arg5;
  ip++;
}

void emit1(Opcode opc, Addr arg1) { emit5(opc, arg1, 0, 0, 0, 0); }
void emit2(Opcode opc, Addr arg1, Addr arg2) { emit5(opc, arg1, arg2, 0, 0, 0); }
void emit3(Opcode opc, Addr arg1, Addr arg2, Addr arg3) { emit5(opc, arg1, arg2, arg3, 0, 0); }


static const char* relopName(int relop) {
  switch (relop) {
    case EQ:  return "=";
    case NEQ: return "<>";
    case LT:  return "<";
    case LE:  return "<=";
    case GT:  return ">";
    case GE:  return ">=";
    default:  return "?";
  }
}

void printInstr(Instr instr) {
  switch (instr.opcode) {
    case I_MOVE:
      printf("t%d := t%d\n", (int) instr.arg1, (int) instr.arg2);
      break;
    case I_MOVEI:
      printf("t%d := %d\n", (int) instr.arg1, (int) instr.arg2);
      break;
    case I_ADD:
      printf("t%d := t%d + t%d\n", (int) instr.arg1, (int) instr.arg2, (int) instr.arg3);
      break;
    case I_SUB:
      printf("t%d := t%d - t%d\n", (int) instr.arg1, (int) instr.arg2, (int) instr.arg3);
      break;
    case I_MUL:
      printf("t%d := t%d * t%d\n", (int) instr.arg1, (int) instr.arg2, (int) instr.arg3);
      break;
    case I_DIV:
      printf("t%d := t%d div t%d\n", (int) instr.arg1, (int) instr.arg2, (int) instr.arg3);
      break;
    case I_MOD:
      printf("t%d := t%d mod t%d\n", (int) instr.arg1, (int) instr.arg2, (int) instr.arg3);
      break;
    case I_LABEL:
      printf("LABEL L%d\n", (int) instr.arg1);
      break;
    case I_JUMP:
      printf("JUMP L%d\n", (int) instr.arg1);
      break;
    case I_COND:
      printf("COND t%d %s t%d L%d L%d\n", (int) instr.arg1, relopName((int) instr.arg2),
             (int) instr.arg3, (int) instr.arg4, (int) instr.arg5);
      break;
    case I_READ:
      printf("READ t%d\n", (int) instr.arg1);
      break;
    case I_WRITE:
      printf("WRITE t%d\n", (int) instr.arg1);
      break;
    case I_WRITESTR:
      printf("WRITESTR %s\n", (char*) instr.arg1);
      break;
    case I_WRITELN:
      printf("WRITELN\n");
      break;
  }
}

void printInstrs() {
  int i;
  for (i = 0; i < ip; i++)
    printInstr(code[i]);
}
