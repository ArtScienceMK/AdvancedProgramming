#pragma once

#include "base.h"

typedef enum {
    ATOM_UNKNOWN = 0,
    ATOM_NUM,      // целый литерал
    ATOM_VAR,      // имя переменной (leaf)
    ATOM_OP,       // оператор: + - * / = < > <= >= == != && ||
    ATOM_KW,       // ключевое слово: if, while, int, else
    ATOM_PUNCT,    // пунктуация: ( ) { } ; ,
    ATOM_EOF,
} AtomKind;

enum OpCode {
    HOP_UNKNOWN = 0,
    HOP_ADD,   // +
    HOP_SUB,   // -
    HOP_MUL,   // *
    HOP_DIV,   // /
    HOP_ASSIGN,// =
    HOP_LT,    // <
    HOP_GT,    // >
    HOP_LE,    // <=
    HOP_GE,    // >=
    HOP_EQ,    // ==
    HOP_NE,    // !=
    HOP_AND,   // &&
    HOP_OR,    // ||
    HOP_SQRT,  // sqrt
};

enum KeywordCode {
    KW_UNKNOWN = 0,
    KW_IF,
    KW_WHILE,
    KW_INT,
    KW_ELSE,
    KW_PRINT,
    KW_INPUT,
    KW_RETURN,
    KW_FUNC,
    KW_CALL,
    KW_SQRT,
};

typedef struct {
    AtomKind kind;
    union {
        int num;      // ATOM_NUM
        char*     var_name; // ATOM_VAR
        int       HOP_code;  // ATOM_OP
        int       kw;       // ATOM_KW
        char      punct;    // ATOM_PUNCT
    } value;
} Atom;

Atom  AtomMakeNum(long long v);
Atom  AtomMakeVar(const char* name);
Atom  AtomMakeOp(int HOP_code);
Atom  AtomMakeKw(int kw);
Atom  AtomMakePunct(char c);
Atom  AtomMakeEof(void);

Atom  AtomClone(const Atom* a);
void  AtomFree(Atom* a);

const char* OpCodeName(int op);