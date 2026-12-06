#ifndef __symtab_h__
#define __symtab_h__

struct _Symbol {
  char* name;             
  int type;            
  int temp;               
  struct _Symbol* next;   
};

typedef struct _Symbol Symbol;

typedef Symbol* Table;

Table insert(Table table, char* name, int type, int temp);
Symbol* lookup(Table table, char* name);
void printTable(Table table);

#endif
