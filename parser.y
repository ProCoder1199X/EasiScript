%{
#include "parser.h"
#include "lexer.h"
#include <cstdio>
#include <cstdlib>

ASTNode* root;
%}

%union {
    ASTNode* node;
    char* string;
}

%token <string> IDENTIFIER NUMBER STRING

%%
program: statement_list;

statement_list: statement_list statement
              | statement
              ;

statement: expression_statement
         | compound_statement
         ;

expression_statement: expression ';'
                    | expression
                    ;

compound_statement: '{' statement_list '}'
                  | statement_list  // Optional braces
                  ;

expression: term
          | expression '+' term
          | expression '-' term
          ;

term: factor
     | term '*' factor
     | term '/' factor
     ;

factor: NUMBER
      | IDENTIFIER
      | '(' expression ')'
      ;

%%

ASTNode* parse() {
    return root;
}

int main() {
    return yyparse();
}
