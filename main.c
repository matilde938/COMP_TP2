#include <stdio.h>
#include <string.h>
#include "ast.h"
#include "parser.h"
#include "code.h"

Program* root = NULL;

int main(int argc, char** argv) {
  char asmName[1024] = "out.asm";   
  FILE* out;
  Table table;
  --argc; ++argv;
  if (argc != 0) {
    yyin = fopen(*argv, "r");
    if (!yyin) {
      printf("'%s': could not open file\n", *argv);
      return 1;
    }
    // exemplo.pas -> exemplo.asm
    snprintf(asmName, sizeof(asmName) - 4, "%s", *argv);
    if (strlen(asmName) > 4 && strcmp(asmName + strlen(asmName) - 4, ".pas") == 0)
      asmName[strlen(asmName) - 4] = '\0';
    strcat(asmName, ".asm");
  } 
  if (yyparse() == 0) {
    printf("\nÁrvore AST:\n");
    printProgram(root);

    
    table = compileProgram(root);
    printf("\nTabela de simbolos:\n");
    printTable(table);
    printf("\nCodigo de tres enderecos:\n");
    printInstrs();
    out = fopen(asmName, "w");
    if (!out) {
      printf("'%s': could not open file\n", asmName);
      return 1;
    }
    printMIPS(out);
    printf("\nCodigo MIPS em %s\n:", asmName);
    printMIPS(stdout);
    fclose(out);
    return 0;
  }
  return 1; 
}
