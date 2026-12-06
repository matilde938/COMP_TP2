#ifndef __ast_h__
#define __ast_h__

struct _Expr {
  enum {
    E_INTEGER,      
    E_BOOLEAN,      
    E_VARIABLE,     
    E_STRING,       
    E_OPERATION,    
    E_UNARY         
  } kind;
  union {
    int value;      
    char* name;     
    char* text;     
    struct {
      int operator; 
      struct _Expr* left;
      struct _Expr* right;
    } op;           
    struct {
      int operator; 
      struct _Expr* child;
    } unary;       
  } attr;
};

typedef struct _Expr Expr; 

struct _ExprList {
  Expr* head;
  struct _ExprList* tail;
};

typedef struct _ExprList ExprList;

struct _IdList {
  char* head;
  struct _IdList* tail;
};

typedef struct _IdList IdList;

struct _Cmd {
  enum {
    C_ASSIGN,       // x := e
    C_IF,           // if e then c1 [else c2]
    C_WHILE,        // while e do c
    C_SEQ,          // c1 ; c2
    C_WRITE,        // write(...) / writeln(...)
    C_READ          // read(...) / readln(...)
  } kind;
  union {
    struct {
      char* var;
      Expr* expr;
    } assign;
    struct {
      Expr* cond;
      struct _Cmd* then_cmd;
      struct _Cmd* else_cmd;   
    } ifthen;
    struct {
      Expr* cond;
      struct _Cmd* body;
    } loop;
    struct {
      struct _Cmd* first;
      struct _Cmd* second;
    } seq;
    struct {
      ExprList* args;
      int newline;            
    } write;
    struct {
      IdList* vars;
      int newline;             
    } read;
  } attr;
};

typedef struct _Cmd Cmd;


struct _Decl {
  IdList* vars;
  int type;         
  struct _Decl* next;
};

typedef struct _Decl Decl;

struct _Program {
  char* name;
  Decl* decls;
  Cmd* body;
};

typedef struct _Program Program;

Expr* ast_integer(int v);
Expr* ast_boolean(int v);
Expr* ast_variable(char* name);
Expr* ast_string(char* text);
Expr* ast_operation(int operator, Expr* left, Expr* right);
Expr* ast_unary(int operator, Expr* child);

Cmd* ast_assign(char* var, Expr* expr);
Cmd* ast_if(Expr* cond, Cmd* then_cmd, Cmd* else_cmd);
Cmd* ast_while(Expr* cond, Cmd* body);
Cmd* ast_seq(Cmd* first, Cmd* second);
Cmd* ast_write(ExprList* args, int newline);
Cmd* ast_read(IdList* vars, int newline);

ExprList* ast_exprlist(Expr* head, ExprList* tail);
IdList* ast_idlist(char* head, IdList* tail);
Decl* ast_decl(IdList* vars, int type, Decl* next);
Program* ast_program(char* name, Decl* decls, Cmd* body);


void printExpr(Expr* exp, int level);
void printCmd(Cmd* command, int level);
void printProgram(Program* prog);

#endif
