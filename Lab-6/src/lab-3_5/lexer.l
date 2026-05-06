%option noyywrap
%option yylineno

%{
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "parser.hpp"
%}
extern int yylineno;
%%

"var"           { return VAR; }
"if"            { return IF; }
"else"          { return ELSE; }
"while"         { return WHILE; }

"new_pair"      { return NEW_PAIR; }
"new_function"  { return NEW_FUNCTION; }
"new_closure"   { return NEW_CLOSURE; }
"gc"            { return GC; }

[0-9]+ {
yylval.ival = atoi(yytext);
return INTEGER;
}

\"[^\"]*\" {
char* s = strdup(yytext + 1);
s[strlen(s) - 1] = '\0';
yylval.sval = s;
return STRING;
}

[a-zA-Z_][a-zA-Z0-9_]* {
yylval.sval = strdup(yytext);
return IDENTIFIER;
}

"=="            { return EQ; }
"!="            { return NEQ; }
"<="            { return LE; }
">="            { return GE; }
"<"             { return LT; }
">"             { return GT; }

"&&"            { return AND; }
"||"            { return OR; }

"++"            { return INC; }
"--"            { return DEC; }

"!"             { return NOT; }

"+"             { return PLUS; }
"-"             { return MINUS; }
"*"             { return MUL; }
"/"             { return DIV; }

"="             { return ASSIGN; }
";"             { return SEMI; }
","             { return ','; }

"("             { return LPAREN; }
")"             { return RPAREN; }
"{"             { return LBRACES; }
"}"             { return RBRACES; }

[ \t\r\n]+      { /* ignore whitespace */ }
"//".*          { /* single-line comment */ }

. {
fprintf(stderr, "Unknown character '%s' at line %d\n", yytext, yylineno);
return 1;
}

%%
