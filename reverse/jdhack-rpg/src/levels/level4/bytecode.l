%{
#include <string>
#include <iostream>

#include "bytecode.tab.h"

%}

%%
"Dah"         { return PUSH; }
"Nol"         { return POP; }
"Uth"         { return LOAD; }
"Dein"        { return STORE; }
"Bodiis"      { return EXCH; }
"Feim"        { return DUP; }
"Gahrot"      { return ADD; }
"Thur"        { return SUB; }
"Hadrim"      { return MUL; }
"Staadnau"    { return DIV; }
"Evgir"       { return XOR; }
"Rotmulaag"   { return AND; }
"Kogaan"      { return OR; }
"Ahrk"        { return EQU; }
"Folaas"      { return NOT; }
"Qahnaar"     { return LSS; }
"Kest"        { return GTR; }
"Lahvraan"    { return LEQ; }
"Onikaan"     { return GEQ; }
"Kriid"       { return NEG; }
"Ahst"        { return JMP; }
"Nahlot"      { return JFALSE; }
"Mindok"      { return JTRUE; }
"Thu'um"      { return SYSCALL; }
"Daal"        { return RET; }
"Dinok"       { return HALT; }
"Suleyk"      { return RAW; }

"Osos"        { return START_NUM; }
"Oblaan"      { return END_NUM; }

"Onik"        { yylval = 0; return DIGIT; }
"Bormah"      { yylval = 1; return DIGIT; }
"Qethsegol"   { yylval = 2; return DIGIT; }
"Ruvaak"      { yylval = 3; return DIGIT; }
"Sahqon"      { yylval = 4; return DIGIT; }
"Tah"         { yylval = 5; return DIGIT; }
"Ul"          { yylval = 6; return DIGIT; }
"Vahrukt"     { yylval = 7; return DIGIT; }
"Werid"       { yylval = 8; return DIGIT; }
"Zu'u"        { yylval = 9; return DIGIT; }


[ \t\n]		    { /* ignore whitespace */ }
.			        { /* Add code to complain about unmatched characters */ }

%%

int yywrap(void) {
	return 1;
}
