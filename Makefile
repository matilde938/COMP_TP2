
OBJS=scanner.o parser.o ast.o printAbsTree.o symtab.o code.o compile.o mips.o main.o
INTERM=scanner.c parser.c parser.h
PROGRAM=./pascal
CFLAGS=-g -Wall -Wextra

all: $(PROGRAM)

scanner.c: scanner.flex parser.h
	flex -o scanner.c scanner.flex

parser.c parser.h: parser.bison
	bison --defines=parser.h -o parser.c parser.bison


scanner.o parser.o ast.o printAbsTree.o main.o: ast.h parser.h
symtab.o code.o compile.o mips.o main.o: symtab.h code.h ast.h parser.h

$(PROGRAM): $(OBJS)
	$(CC) -o $(PROGRAM) $(OBJS)
clean:
	rm -f $(PROGRAM) $(OBJS) $(INTERM) tests/*.asm out.asm

test: $(PROGRAM)
	for f in tests/*.pas; do echo "== $$f"; $(PROGRAM) $$f; echo "(codigo de saida: $$?)"; done
