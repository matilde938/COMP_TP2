// Tradução do código intermédio para MIPS 

#include <stdio.h>
#include <stdlib.h>
#include "code.h"
#include "parser.h"   

static const char* regs[] = {
  "$t0", "$t1", "$t2", "$t3", "$t4", "$t5", "$t6", "$t7", "$t8", "$t9",
  "$s0", "$s1", "$s2", "$s3", "$s4", "$s5", "$s6", "$s7"
};
#define NREGS 18

static const char* reg(Addr temp) {
  if (temp >= NREGS) {
    fprintf(stderr, "Erro: demasiados temporarios para os registos do MIPS\n");
    exit(1);
  }
  return regs[temp];
}

static const char* branch(int relop) {
  switch (relop) {
    case EQ:  return "beq";
    case NEQ: return "bne";
    case LT:  return "blt";
    case LE:  return "ble";
    case GT:  return "bgt";
    default:  return "bge";   
  }
}

// plicas
static void printString(FILE* out, char* text) {
  char* p;
  fprintf(out, "\"");
  for (p = text + 1; p[1]; p++) {         
    if (*p == '\'') p++;                  
    if (*p == '"' || *p == '\\') fprintf(out, "\\");
    fprintf(out, "%c", *p);
  }
  fprintf(out, "\"");
}

void printMIPS(FILE* out) {
  int i;
  Instr in;

  
  fprintf(out, "\t.data\n");
  for (i = 0; i < ip; i++)
    if (code[i].opcode == I_WRITESTR) {
      fprintf(out, "str%d:\t.asciiz ", i);
      printString(out, (char*) code[i].arg1);
      fprintf(out, "\n");
    }

  fprintf(out, "\t.text\n");
  fprintf(out, "main:\n");
  for (i = 0; i < ip; i++) {
    in = code[i];
    switch (in.opcode) {
      case I_MOVE:
        fprintf(out, "\tmove %s, %s\n", reg(in.arg1), reg(in.arg2));
        break;
      case I_MOVEI:
        fprintf(out, "\tli %s, %d\n", reg(in.arg1), (int) in.arg2);
        break;
      case I_ADD:
        fprintf(out, "\tadd %s, %s, %s\n", reg(in.arg1), reg(in.arg2), reg(in.arg3));
        break;
      case I_SUB:
        fprintf(out, "\tsub %s, %s, %s\n", reg(in.arg1), reg(in.arg2), reg(in.arg3));
        break;
      case I_MUL:
        fprintf(out, "\tmul %s, %s, %s\n", reg(in.arg1), reg(in.arg2), reg(in.arg3));
        break;
      case I_DIV:
        fprintf(out, "\tdiv %s, %s, %s\n", reg(in.arg1), reg(in.arg2), reg(in.arg3));
        break;
      case I_MOD:
        fprintf(out, "\trem %s, %s, %s\n", reg(in.arg1), reg(in.arg2), reg(in.arg3));
        break;
      case I_LABEL:
        fprintf(out, "L%d:\n", (int) in.arg1);
        break;
      case I_JUMP:
        fprintf(out, "\tj L%d\n", (int) in.arg1);
        break;
      case I_COND:      
        fprintf(out, "\t%s %s, %s, L%d\n", branch((int) in.arg2),
                reg(in.arg1), reg(in.arg3), (int) in.arg4);
        fprintf(out, "\tj L%d\n", (int) in.arg5);
        break;
      case I_READ:      // syscall 5: lê um inteiro para $v0
        fprintf(out, "\tli $v0, 5\n\tsyscall\n");
        fprintf(out, "\tmove %s, $v0\n", reg(in.arg1));
        break;
      case I_WRITE:     // syscall 1: escreve o inteiro em $a0
        fprintf(out, "\tmove $a0, %s\n", reg(in.arg1));
        fprintf(out, "\tli $v0, 1\n\tsyscall\n");
        break;
      case I_WRITESTR:  // syscall 4: escreve a string cujo endereço está em $a0
        fprintf(out, "\tla $a0, str%d\n", i);
        fprintf(out, "\tli $v0, 4\n\tsyscall\n");
        break;
      case I_WRITELN:   // syscall 11: escreve o caracter '\n' (código 10)
        fprintf(out, "\tli $a0, 10\n");
        fprintf(out, "\tli $v0, 11\n\tsyscall\n");
        break;
    }
  }
  // fim do programa: syscall 10 (exit)
  fprintf(out, "\tli $v0, 10\n\tsyscall\n");
}
