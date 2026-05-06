
%{
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "ast/ast.hpp"
#include "lower/lower.hpp"
#include "assembler/assembler.hpp"
#include "vm/vm.hpp"

Node* root;
void yyerror(const char* s);
int yylex(void);
extern int yylineno;
%}

%locations

%code requires {
    #include "ast/ast.hpp"
    #include "lower/lower.hpp"
    #include "assembler/assembler.hpp"
    #include "vm/vm.hpp"
}

/* ---------------- TOKENS ---------------- */

%token VAR IF WHILE ELSE
%token NEW_PAIR NEW_FUNCTION NEW_CLOSURE GC

%token<sval> IDENTIFIER STRING
%token<ival> INTEGER

%token EQ NEQ LT GT LE GE
%token ASSIGN SEMI
%token LPAREN RPAREN LBRACES RBRACES
%token PLUS MINUS MUL DIV
%token INC DEC
%token OR AND NOT
%token TRUE FALSE

%union{
    int ival;
    char* sval;
    Node* node;
}

/* ---------------- NONTERMINAL TYPES ---------------- */

%type<node> program statement_list statement block
%type<node> variable_declaration assign_statement
%type<node> if_statement while_statement
%type<node> expression Logical_OR Logical_and equality comparision
%type<node> term factor Uniary smaller
%type<node> increment

%%

/* ---------------- PROGRAM ---------------- */

program:
    statement_list
    {
        root = $1;
    }
;

/* ---------------- STATEMENT LIST ---------------- */

statement_list:
    statement_list statement
    {
        $$ = make_IntermediateNode("STM_List", $1, $2, @1.first_line);
    }
  | statement
    {
        $$ = $1;
    }
;

/* ---------------- STATEMENTS ---------------- */

statement:
      variable_declaration
    | assign_statement
    {
        $$ = make_IntermediateNode("ASSIGN_STMT", $1, nullptr, @1.first_line);
    }
    | if_statement
    | while_statement
    | block
    | increment
    | expression SEMI
    {
        $$ = make_IntermediateNode("EXPR_STMT", $1, nullptr, @1.first_line);
    }
    | GC SEMI
    {
        $$ = make_IntermediateNode("GC", nullptr, nullptr, @1.first_line);
    }
;

/* ---------------- VARIABLE DECLARATION ---------------- */

variable_declaration:
    VAR IDENTIFIER ASSIGN expression SEMI
    {
        Node* id = Cha_Node($2, @2.first_line);
        Node* assi = make_IntermediateNode("=", id, $4, @2.first_line);
        $$ = make_IntermediateNode("variable_declaration", assi, nullptr, @1.first_line);
    }
  | VAR IDENTIFIER SEMI
    {
        Node* id = Cha_Node($2, @2.first_line);
        $$ = make_IntermediateNode("variable_declaration", id, nullptr, @1.first_line);
    }
;

/* ---------------- ASSIGNMENT ---------------- */

assign_statement:
    IDENTIFIER ASSIGN expression SEMI
    {
        $$ = make_IntermediateNode(
                "=",
                Cha_Node($1, @1.first_line),
                $3,
                @2.first_line
        );
    }
;

/* ---------------- IF ---------------- */

if_statement:
    IF LPAREN expression RPAREN statement
    {
        $$ = make_IntermediateNode("IF", $3, $5, @1.first_line);
    }
  | IF LPAREN expression RPAREN statement ELSE statement
    {
        Node* branch =
            make_IntermediateNode("BRANCH", $5, $7, @1.first_line);

        $$ = make_IntermediateNode("IF", $3, branch, @1.first_line);
    }
;

/* ---------------- WHILE ---------------- */

while_statement:
    WHILE LPAREN expression RPAREN statement
    {
        $$ = make_IntermediateNode("WHILE", $3, $5, @1.first_line);
    }
;

/* ---------------- BLOCK ---------------- */

block:
    LBRACES statement_list RBRACES
    {
        $$ = make_IntermediateNode("BLOCK", $2, nullptr, @1.first_line);
    }
;

/* ---------------- INCREMENT ---------------- */

increment:
      INC IDENTIFIER SEMI
    {
        $$ = make_IntermediateNode(
                "PRE_INC",
                Cha_Node($2, @2.first_line),
                nullptr,
                @1.first_line
        );
    }
    | DEC IDENTIFIER SEMI
    {
        $$ = make_IntermediateNode(
                "PRE_DEC",
                Cha_Node($2, @2.first_line),
                nullptr,
                @1.first_line
        );
    }
    | IDENTIFIER INC SEMI
    {
        $$ = make_IntermediateNode(
                "POST_INC",
                Cha_Node($1, @1.first_line),
                nullptr,
                @2.first_line
        );
    }
    | IDENTIFIER DEC SEMI
    {
        $$ = make_IntermediateNode(
                "POST_DEC",
                Cha_Node($1, @1.first_line),
                nullptr,
                @2.first_line
        );
    }
;

/* ---------------- EXPRESSIONS ---------------- */

expression:
    Logical_OR
    {
        $$ = $1;
    }
;

Logical_OR:
    Logical_and
    {
        $$ = $1;
    }
  | Logical_OR OR Logical_and
    {
        $$ = make_IntermediateNode("OR", $1, $3, @2.first_line);
    }
;

Logical_and:
    equality
    {
        $$ = $1;
    }
  | Logical_and AND equality
    {
        $$ = make_IntermediateNode("AND", $1, $3, @2.first_line);
    }
;

equality:
    comparision
    {
        $$ = $1;
    }
  | equality EQ comparision
    {
        $$ = make_IntermediateNode("EQ", $1, $3, @2.first_line);
    }
  | equality NEQ comparision
    {
        $$ = make_IntermediateNode("NEQ", $1, $3, @2.first_line);
    }
;

comparision:
    term
    {
        $$ = $1;
    }
  | comparision LT term
    {
        $$ = make_IntermediateNode("LT", $1, $3, @2.first_line);
    }
  | comparision GT term
    {
        $$ = make_IntermediateNode("GT", $1, $3, @2.first_line);
    }
  | comparision LE term
    {
        $$ = make_IntermediateNode("LE", $1, $3, @2.first_line);
    }
  | comparision GE term
    {
        $$ = make_IntermediateNode("GE", $1, $3, @2.first_line);
    }
;

term:
    factor
    {
        $$ = $1;
    }
  | term PLUS factor
    {
        $$ = make_IntermediateNode("PLUS", $1, $3, @2.first_line);
    }
  | term MINUS factor
    {
        $$ = make_IntermediateNode("MINUS", $1, $3, @2.first_line);
    }
;

factor:
    Uniary
    {
        $$ = $1;
    }
  | factor MUL Uniary
    {
        $$ = make_IntermediateNode("*", $1, $3, @2.first_line);
    }
  | factor DIV Uniary
    {
        $$ = make_IntermediateNode("/", $1, $3, @2.first_line);
    }
;

/* ---------------- UNARY ---------------- */

Uniary:
      INC IDENTIFIER
    {
        $$ = make_IntermediateNode(
                "PRE_INC",
                Cha_Node($2, @2.first_line),
                nullptr,
                @1.first_line
        );
    }
    | DEC IDENTIFIER
    {
        $$ = make_IntermediateNode(
                "PRE_DEC",
                Cha_Node($2, @2.first_line),
                nullptr,
                @1.first_line
        );
    }
    | IDENTIFIER INC
    {
        $$ = make_IntermediateNode(
                "POST_INC",
                Cha_Node($1, @1.first_line),
                nullptr,
                @2.first_line
        );
    }
    | IDENTIFIER DEC
    {
        $$ = make_IntermediateNode(
                "POST_DEC",
                Cha_Node($1, @1.first_line),
                nullptr,
                @2.first_line
        );
    }
    | MINUS smaller
    {
        $$ = make_IntermediateNode("NEG", $2, nullptr, @1.first_line);
    }
    | NOT Uniary
    {
        $$ = make_IntermediateNode("NOT", $2, nullptr, @1.first_line);
    }
    | smaller
    {
        $$ = $1;
    }
;

/* ---------------- PRIMARY ---------------- */

smaller:
      INTEGER
    {
        $$ = INT_Node($1, @1.first_line);
    }
    | STRING
    {
        $$ = String_Node($1, @1.first_line);
    }
    | IDENTIFIER
    {
        $$ = Cha_Node($1, @1.first_line);
    }
    | NEW_PAIR LPAREN expression ',' expression RPAREN
    {
        $$ = make_IntermediateNode("NEW_PAIR", $3, $5, @1.first_line);
    }
    | NEW_FUNCTION
    {
        $$ = make_IntermediateNode("NEW_FUNCTION", nullptr, nullptr, @1.first_line);
    }
    | NEW_CLOSURE LPAREN expression ',' expression RPAREN
    {
        $$ = make_IntermediateNode("NEW_CLOSURE", $3, $5, @1.first_line);
    }
    | LPAREN expression RPAREN
    {
        $$ = $2;
    }
;

%%

void yyerror(const char *s){
    printf("Parse error at line %d: %s\n", yylineno, s);
}