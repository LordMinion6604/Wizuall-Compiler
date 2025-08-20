#ifndef CALCILIST_H
#define CALCILIST_H

#define YYSTYPE list*
typedef struct _list {
    struct _list *first, *rest;
    double value;
    char *name;
} list;

typedef struct Symbol {
    char *name;
    list* value;
    struct Symbol *next;
} Symbol;

extern char *yytext;
extern int yylex(void);

list *NewNode(void);
#endif
