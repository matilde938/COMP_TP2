// Código intermédio de três endereços 
#ifndef __code_h__
#define __code_h__

#include <stdio.h>
#include <stdint.h>
#include "ast.h"
#include "symtab.h"

typedef intptr_t Addr;

typedef enum {
  I_MOVE,       // t1 := t2
  I_MOVEI,      // t1 := num
  I_ADD,        // t1 := t2 + t3
  I_SUB,        // t1 := t2 - t3
  I_MUL,        // t1 := t2 * t3
  I_DIV,        // t1 := t2 div t3
  I_MOD,        // t1 := t2 mod t3
  I_LABEL,      // LABEL L1
  I_JUMP,       // JUMP L1
  I_COND,       // COND t1 relop t2 L1 L2
  I_READ,       // READ t1        
  I_WRITE,      // WRITE t1       
  I_WRITESTR,   // WRITESTR 'txt'
  I_WRITELN     // WRITELN      
} Opcode;

// COND t1 relop t2 L1 L2 usa os 5: arg1=t1, arg2=relop, arg3=t2, arg4=L1, arg5=L2
typedef struct {
  Opcode opcode;
  Addr arg1, arg2, arg3, arg4, arg5;
} Instr;

#define MAX_INSTRS 10000
extern Instr code[MAX_INSTRS];
extern int ip;

int newTemp();
int newLabel();
void popTemp(int k);

void emit1(Opcode opc, Addr arg1);
void emit2(Opcode opc, Addr arg1, Addr arg2);
void emit3(Opcode opc, Addr arg1, Addr arg2, Addr arg3);
void emit5(Opcode opc, Addr arg1, Addr arg2, Addr arg3, Addr arg4, Addr arg5);

void printInstr(Instr instr);
void printInstrs();

// tradução da AST para código intermédio 
void transExpr(Expr* expr, Table table, int dest);
void transCond(Expr* expr, Table table, int labelt, int labelf);
void transCmd(Cmd* cmd, Table table);
Table compileProgram(Program* prog);

void printMIPS(FILE* out);

#endif
