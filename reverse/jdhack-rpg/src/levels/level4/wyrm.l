%{
#include <string>
#include <iostream>
#include <vector>

#include "wyrm.tab.h"

extern void yyerror(const char *s);

void count(void);

extern int column;
extern int line;

%}

%%
";"[^\n]*               { count(); /* consume comment */ }

"push"                  { count(); return PUSH; }
"pop"                   { count(); return POP; }
"load"                  { count(); return LOAD; }
"store"                 { count(); return STORE; }
"exch"                  { count(); return EXCH; }
"dup"                   { count(); return DUP; }
"add"                   { count(); return ADD; }
"sub"                   { count(); return SUB; }
"mul"                   { count(); return MUL; }
"div"                   { count(); return DIV; }
"xor"                   { count(); return XOR; }
"and"                   { count(); return AND; }
"or"                    { count(); return OR; }
"equ"                   { count(); return EQU; }
"not"                   { count(); return NOT; }
"lss"                   { count(); return LSS; }
"gtr"                   { count(); return GTR; }
"leq"                   { count(); return LEQ; }
"geq"                   { count(); return GEQ; }
"neg"                   { count(); return NEG; }
"jmp"                   { count(); return JMP; }
"jfalse"                { count(); return JFALSE; }
"jtrue"                 { count(); return JTRUE; }
"ret"                   { count(); return RET; }
"syscall"               { count(); return SYSCALL; }
"halt"                  { count(); return HALT; }

".data"                 { count(); return DATA; }
","                     { count(); return COMMA; }
":"                     { count(); return COLON; }

\"(\\.|[^\\"\n])*\"	    { count(); yylval.literal = new std::string(yytext + 1, yyleng - 2); return STRING_LITERAL; }

[0-9]+                  { count(); yylval.number = atoi(yytext); return NUMBER; }
0[xX][0-9a-fA-F]+	      { count(); yylval.number = strtol(yytext, 0, 16); return NUMBER; }

[a-zA-Z_][a-zA-Z0-9_]*  { count(); yylval.label = new std::string(yytext, yyleng); return LABEL; }

[ \t\v\n\f]		          { count(); }
.			                  { yyerror("Unknown character"); }

%%

int yywrap(void) {
	return 1;
}

int column = 0;
int line = 1;

void count(void) {
	for (int i = 0; yytext[i] != '\0'; i++) {
		if (yytext[i] == '\n') {
			column = 0;
      line++;
		} else if (yytext[i] == '\t') {
			column += 8 - (column % 8);
		} else {
			column++;
    }
  }
}

