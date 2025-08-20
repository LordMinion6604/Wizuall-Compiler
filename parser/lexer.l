%{
#include <math.h>
#include <stdlib.h>
#include <stdio.h>

#include "helper.h"
#include "parser.tab.h"

void yyerror(char*);

%}

%%
"if"                        {return IF;}
"else"                      {return ELSE;}
"return"                    {return RETURN;}
"while"                     {return WHILE;}
"LOAD"				        {return LOAD;}	
"PLOT"					    { return PLOT; }
"BAR"					    { return BAR; }
"AVGALL"					{ return AVGALL; }
"MINALL"					{ return MINALL; }
"MAXALL"					{ return MAXALL; }
"MEDIANALL"				{ return MEDIANALL; }
"FREQUENCY"				{ return FREQUENCY; }
"HEATMAP"				{ return HEATMAP; }
"SCATTERPLOT"			{ return SCATTERPLOT; }
"CLUSTER"				{ return CLUSTER; }
"SLICEROW"			{ return SLICEROW; }
"SLICECOL"			{ return SLICECOL; }
[a-zA-Z_0-9]+\.txt			{ yylval = NewNode(); yylval->name = strdup(yytext); return FILENAME; }
[a-zA-Z_][a-zA-Z0-9_]* { yylval = NewNode(); yylval->name = strdup(yytext); return VAR; }
[0-9][0-9]*		  { yylval = NewNode(); yylval->value = atof(yytext); return NUM; }
[0-9][0-9]*\.[0-9]+	  { yylval = NewNode(); yylval->value = atof(yytext); return NUM; }
\n                        { return *yytext; }
[ \t]*			  { /* Do nothing, drop them. */ }
.                         { return *yytext; }
%%

#ifdef STANDALONE_LEXER
int main(void)
	{
	while(yylex()!='q');
	}
#endif

