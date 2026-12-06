#include <stdio.h>
#include <stdlib.h>
#include <strings.h>  
#include "symtab.h"
#include "parser.h"   


Table insert(Table table, char* name, int type, int temp) {
  Symbol* node = (Symbol*) malloc(sizeof(Symbol));
  node->name = name;
  node->type = type;
  node->temp = temp;
  node->next = table;
  return node;
}


Symbol* lookup(Table table, char* name) {
  for (; table; table = table->next)
    if (strcasecmp(table->name, name) == 0)
      return table;
  return NULL;
}

void printTable(Table table) {
  if (!table) return;
  printTable(table->next);
  printf("  %s : %s -> t%d\n", table->name,
         table->type == INTEGER ? "integer" : "boolean", table->temp);
}
