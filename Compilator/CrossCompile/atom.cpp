#include "atom.h"

Atom AtomMakeNum(long long val) {
    Atom at = {};
    at.kind = ATOM_NUM;  
    at.value.num = val;
    return at;
}

Atom AtomMakeOp(int op) {
    Atom at = {};
    at.kind = ATOM_OP;
    at.value.HOP_code = op;
    return at;
}

Atom AtomMakeKw(int kw) {
    Atom at = {};
    at.kind = ATOM_KW;
    at.value.kw = kw;
    return at;
}

Atom AtomMakePunct(char c) {
    Atom at = {};
    at.kind = ATOM_PUNCT;
    at.value.punct = c;
    return at;
}

Atom AtomMakeEof(void) {
    Atom at = {};
    at.kind = ATOM_EOF;
    return at;
}

Atom AtomMakeVar(const char* name) {
    HARD_ASSERT(name != NULL, NULL_ERROR);
    Atom at = {};
    at.kind = ATOM_VAR;
    at.value.var_name = strdup(name);
    HARD_VERIFY(at.value.var_name != NULL, NULL_MEMORY_ERR);
    return at;
}

Atom AtomClone(const Atom* at) {
    HARD_ASSERT(at != NULL, NULL_ERROR);
    Atom cl = *at;
    if (cl.kind == ATOM_VAR && cl.value.var_name != NULL) {
        cl.value.var_name = strdup(at->value.var_name);
        HARD_VERIFY(cl.value.var_name != NULL, NULL_MEMORY_ERR);
    }
    return cl;
}

void AtomFree(Atom* at) {
    if (at == NULL) return;
    if (at->kind == ATOM_VAR) {
        free(at->value.var_name);
        at->value.var_name = NULL;
    }
}

const char* OpCodeName(int op) {
    switch (op) {
        case HOP_ADD:    return "+";
        case HOP_SUB:    return "-";
        case HOP_MUL:    return "*";
        case HOP_DIV:    return "/";
        case HOP_ASSIGN: return "=";
        case HOP_LT:     return "<";
        case HOP_GT:     return ">";
        case HOP_LE:     return "<=";
        case HOP_GE:     return ">=";
        case HOP_EQ:     return "==";
        case HOP_NE:     return "!=";
        case HOP_AND:    return "&&";
        case HOP_OR:     return "||";
        case HOP_SQRT:   return "sqrt";
        default:        return "?";
    }
}