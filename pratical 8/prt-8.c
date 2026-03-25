#include <stdio.h>



"int"|"float"|"char"|"if"|"else"|"while"   { printf("Keyword: %s\n", yytext); }

[0-9]+                                      { printf("Number: %s\n", yytext); }

[a-zA-Z_][a-zA-Z0-9_]*                      { printf("Identifier: %s\n", yytext); }

[+\-*/=]                                     { printf("Operator: %s\n", yytext); }

[ \t\n]                                      ;   // Ignore spaces

.                                            { printf("Invalid: %s\n", yytext); }
%%

int main()
{
    printf("Enter input:\n");
    yylex();
    return 0;
}

int yywrap()
{
    return 1;
}