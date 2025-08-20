LEXDIR = parser/
PARSERDIR = parser/

all: wizuall

wizuall: $(LEXDIR)lex.yy.c $(PARSERDIR)parser.tab.c $(PARSERDIR)parser.tab.h
	gcc -o wizuall $(LEXDIR)lex.yy.c $(PARSERDIR)parser.tab.c -lfl

$(PARSERDIR)parser.tab.c $(PARSERDIR)parser.tab.h: $(PARSERDIR)parser.y
	cd $(PARSERDIR) && bison -d parser.y

$(LEXDIR)lex.yy.c: $(LEXDIR)lexer.l
	cd $(LEXDIR) && flex lexer.l

clean:
	rm -f $(PARSERDIR)parser.tab.c $(PARSERDIR)parser.tab.h $(LEXDIR)lex.yy.c wizuall
