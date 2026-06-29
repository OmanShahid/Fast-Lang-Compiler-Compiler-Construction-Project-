%{
#include <string>
#include <iostream>
#include "fast_lang.tab.h"
#include "ast.h"

extern int yyerror(const char* msg);
extern int lineNum;
int lineNum = 1;

// For string literal handling
std::string string_buffer;
%}

%option noyywrap

/* States for handling string literals and comments */
%x STRING_STATE
%x CHAR_STATE
%x SINGLE_COMMENT
%x MULTI_COMMENT

%%

    /* Keywords */
"int"       { std::cout << "Matched: int\n"; return INT; }
"bool"      { std::cout << "Matched: bool\n"; return BOOL; }
"string"    { std::cout << "Matched: string\n"; return STRING; }
"char"      { std::cout << "Matched: char\n"; return CHAR; }
"if"        { std::cout << "Matched: if\n"; return IF; }
"else"      { std::cout << "Matched: else\n"; return ELSE; }
"while"     { std::cout << "Matched: while\n"; return WHILE; }
"return"    { std::cout << "Matched: return\n"; return RETURN; }
"true"      { yylval.bool_val = true; std::cout << "Matched: true\n"; return BOOL_LITERAL; }
"false"     { yylval.bool_val = false; std::cout << "Matched: false\n"; return BOOL_LITERAL; }
"and"       { std::cout << "Matched: and\n"; return AND; }
"or"        { std::cout << "Matched: or\n"; return OR; }
"not"       { std::cout << "Matched: not\n"; return NOT; }
"void"      { std::cout << "Matched: void\n"; return VOID; }
"print"     { std::cout << "Matched: print\n"; return PRINT; }
"scan"      { std::cout << "Matched: scan\n"; return SCAN; }
"main"      { std::cout << "Matched: main\n"; return MAIN; }

    /* Identifiers */
[A-Za-z][A-Za-z0-9_]*  { 
    yylval.id = _strdup(yytext); 
    std::cout << "Matched ID: " << yytext << "\n";
    return ID; 
}

    /* Integer literals */
[0-9]+  { 
    yylval.int_val = atoi(yytext); 
    std::cout << "Matched INT_LITERAL: " << yytext << "\n";
    return INT_LITERAL; 
}

    /* String literals */
\"      { 
    string_buffer.clear(); 
    BEGIN(STRING_STATE); 
}

<STRING_STATE>\"    { 
    BEGIN(INITIAL); 
    yylval.str_val = _strdup(string_buffer.c_str()); 
    std::cout << "Matched STRING_LITERAL: " << string_buffer << "\n";
    return STRING_LITERAL; 
}

<STRING_STATE>\n    { 
    lineNum++; 
    string_buffer += '\n'; 
}

<STRING_STATE>\\\"  { string_buffer += '\"'; }
<STRING_STATE>\\n   { string_buffer += '\n'; }
<STRING_STATE>\\t   { string_buffer += '\t'; }
<STRING_STATE>\\\\  { string_buffer += '\\'; }
<STRING_STATE>.     { string_buffer += yytext[0]; }

    /* Character literals */
\'      { 
    BEGIN(CHAR_STATE); 
}

<CHAR_STATE>\'    { 
    BEGIN(INITIAL); 
    std::cout << "Matched CHAR_LITERAL: " << yylval.char_val << "\n";
    return CHAR_LITERAL; 
}

<CHAR_STATE>\\\'  { yylval.char_val = '\''; }
<CHAR_STATE>\\n   { yylval.char_val = '\n'; }
<CHAR_STATE>\\t   { yylval.char_val = '\t'; }
<CHAR_STATE>\\\\  { yylval.char_val = '\\'; }
<CHAR_STATE>.     { yylval.char_val = yytext[0]; }

    /* Operators */
"+"     { std::cout << "Matched: +\n"; return '+'; }
"-"     { std::cout << "Matched: -\n"; return '-'; }
"*"     { std::cout << "Matched: *\n"; return '*'; }
"/"     { std::cout << "Matched: /\n"; return '/'; }
"%"     { std::cout << "Matched: %\n"; return '%'; }
":="    { std::cout << "Matched: :=\n"; return ASSIGN; }
"<"     { std::cout << "Matched: <\n"; return '<'; }
">"     { std::cout << "Matched: >\n"; return '>'; }
"<="    { std::cout << "Matched: <=\n"; return LE; }
">="    { std::cout << "Matched: >=\n"; return GE; }
"=="    { std::cout << "Matched: ==\n"; return EQ; }
"!="    { std::cout << "Matched: !=\n"; return NE; }

    /* Delimiters */
";"     { std::cout << "Matched: ;\n"; return ';'; }
","     { std::cout << "Matched: ,\n"; return ','; }
"{"     { std::cout << "Matched: {\n"; return '{'; }
"}"     { std::cout << "Matched: }\n"; return '}'; }
"("     { std::cout << "Matched: (\n"; return '('; }
")"     { std::cout << "Matched: )\n"; return ')'; }

    /* Comments */
"//"    { BEGIN(SINGLE_COMMENT); }
<SINGLE_COMMENT>\n    { 
    lineNum++; 
    BEGIN(INITIAL); 
}
<SINGLE_COMMENT>.     { /* Ignore comment content */ }

"/*"    { BEGIN(MULTI_COMMENT); }
<MULTI_COMMENT>"*/"   { BEGIN(INITIAL); }
<MULTI_COMMENT>\n     { lineNum++; }
<MULTI_COMMENT>.      { /* Ignore comment content */ }

    /* Whitespace */
[ \t]+  { /* Ignore whitespace */ }
\n      { lineNum++; }

    /* Error handling */
.       { 
    std::cerr << "Error: Unexpected character '" << yytext << "' at line " << lineNum << std::endl; 
    return ERROR; 
}

%%

