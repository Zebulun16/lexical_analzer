
#ifndef HEADER_H
#define HEADER_H

static const char *reserved_keywords[] =
{
    "auto", "break", "case", "char", "const",
    "continue", "default", "do", "double", "else",
    "enum", "extern", "float", "for", "goto",
    "if", "inline", "int", "long", "register",
    "restrict", "return", "short", "signed",
    "sizeof", "static", "struct", "switch",
    "typedef", "union", "unsigned", "void",
    "volatile", "while",
    "_Alignas", "_Alignof", "_Atomic", "_Bool",
    "_Complex", "_Generic", "_Imaginary",
    "_Noreturn", "_Static_assert", "_Thread_local"
};

static const char *assignment_operators[] =
{
    "=", "+=", "-=", "*=", "/=", "%=",
    "&=", "|=", "^=", "<<=", ">>="
};

static const char *relational_operators[] =
{
    "<", ">", "<=", ">=", "==", "!="
};

static const char *arithmetic_operators[] =
{
    "+", "-", "*", "/", "%"
};

static const char *logical_operators[] =
{
    "&&", "||", "!"
};

static const char *bitwise_operators[] =
{
    "&", "|", "^", "~", "<<", ">>"
};

static const char *special_operators[] =
{
    "++", "--", "->"
};

#endif
