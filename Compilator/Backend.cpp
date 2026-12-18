#include <stdio.h>
#include <ctype.h>
#include <string.h>

#include "MyError.h"
#include "MyAssert.h"
#include "Reader.h"
#include "Tree.h"
#include "Lib.h"

enum PUSH_POP {
    PUSH = 0,
    POP  = 1
};

struct VarInfo {
    char* varName;
    size_t ind, ptr, label;
};

struct VarTable {
    VarInfo* arr;
    size_t size, capacity;    
};

int NEXT_LABEL = 2;

const int MaxVarCnt  = 3;
const int MaxFuncCnt = 6;


VarTable VarTab = {};
VarTable FuncTab = {};

const char* LogFilename = "Backend.log";
FILE* ptrLog = NULL;

const char* OutFilename = "code.asm";
FILE* ptrOut = NULL;

const char* MainName = "главный";

const char* VarRegNames[] = {"RCX", "RDX", "REX", "RFX", "RGX", "RHX", "RIX", "RJX", "RKX", "RLX", "RMX", "RNX"};

ERROR_STATUSES RunProgram(Tree* ptrTree);
ERROR_STATUSES ExecNode    (Node* node, PUSH_POP push   );

ERROR_STATUSES ExecVar   (Node* node,   PUSH_POP push);
ERROR_STATUSES ExecOp    (Node* node   );

ERROR_STATUSES VarTabInsert(VarTable* varTab, char* varName);
ERROR_STATUSES VarTabRealloc(VarTable* varTab);
ERROR_STATUSES VarTabFind(VarTable* varTab, char* varName, size_t* ptrPos);

ERROR_STATUSES ExecAriphm(Node* node, const char* s);
ERROR_STATUSES ExecSqrt  (Node* node);

ERROR_STATUSES ExecAssign(Node* node);
 
ERROR_STATUSES ExecIf     (Node* node);
ERROR_STATUSES ExecWhile  (Node* node);

ERROR_STATUSES ExecFDef   (Node* node);
ERROR_STATUSES ExecParam  (Node* node);

ERROR_STATUSES ExecDefault(Node* node);
ERROR_STATUSES ExecFCall  (Node* node);

ERROR_STATUSES ExecIn     (Node* node);
ERROR_STATUSES ExecOut    (Node* node);

ERROR_STATUSES ExecRet    (Node* node);

ERROR_STATUSES PushLocals(void);
ERROR_STATUSES PopLocals(void);

int main() {
    ptrLog = fopen(LogFilename, "w+");
    ptrOut = fopen(OutFilename, "w+");

    VarTab.arr = (VarInfo*) calloc(MaxVarCnt, sizeof(VarTab.arr[0]));

    CHECK_MEM(VarTab.arr);

    FuncTab.arr = (VarInfo*) calloc(MaxFuncCnt, sizeof(FuncTab.arr[0]));

    CHECK_MEM(FuncTab.arr);

    VarTab.capacity  = MaxVarCnt;
    FuncTab.capacity = MaxFuncCnt;

    Tree synTree = {};

    RUN_SAFE(LoadTree(&synTree));

    RUN_SAFE(TreeVizDump(&synTree));
    RUN_SAFE(RunProgram(&synTree));
    // exit(0);
    RUN_SAFE(TreeDestroy(&synTree));

    return 0;
}

ERROR_STATUSES RunProgram(Tree* ptrTree) {
    CHECK_MEM(ptrTree);

    RUN_SAFE(TreeVerify(ptrTree));

    RUN_SAFE(ExecNode(ptrTree->root, PUSH));

    OUT("HALT\n");

    return OK;
}

ERROR_STATUSES ExecNode(Node* node, PUSH_POP push) {
    CHECK_PTR(node);

    LOG("ExecNode: started in %p\n", node);
    LogNode(node);

    LOG("ExecNode: curNode execution started: %p\n", node);

    switch (node->nodeType) {
        case EMPTY_NODE: break;
        case CONST: {
            OUT("PUSH %i\n", node->value);
            break;
        }
        case VAR: {
            ExecVar(node, push);
            break;   
        }
        case OP: {
            ExecOp(node);
            break;
        }
        default: {
            return UNKNOWN_NODE_TYPE;
        }
    }

    LOG("ExecNode: executed curNode: %p\n", node);

    return OK;
}

ERROR_STATUSES ExecVar(Node* node, PUSH_POP push) {
    CHECK_PTR(node);

    ERRLOG("ExecVar: started %p\n", node);
    LogNode(node);

    char* varName = node->varName;

    ERRLOG("ExecVar: varName: <%s>\n", varName);

    size_t pos = -1;

    RUN_SAFE(VarTabFind(&VarTab, varName, &pos));

    ERRLOG("ExecVar: found pos complete\n");

    if (pos == -1) {
        pos = VarTab.size;

        VarTabInsert(&VarTab, varName);
    }

    ERRLOG("ExecVar: finishing pos: %i\n", pos);

    switch (push) {
        case PUSH: OUT("PUSH %s\n", VarRegNames[pos]); break;
        case POP:  OUT("POP %s\n",  VarRegNames[pos]); break; 
    }

    return OK;
}

ERROR_STATUSES ExecOp(Node* node) {
    CHECK_PTR(node);

    switch (node->opType) {
        case EMPTY_OP:                           break;
        case OP_ADD:    ExecAriphm(node, "ADD"); break;
        case OP_SUB:    ExecAriphm(node, "SUB"); break;

        case OP_MUL:    ExecAriphm(node, "MUL"); break;
        case OP_DIV:    ExecAriphm(node, "DIV"); break;

        case OP_POW:    ExecAriphm(node, "POW"); break;
        case OP_SQRT:   ExecSqrt(node);          break;

        case OP_ASS:    ExecAssign(node) ;       break;
        case OP_SEP:                             break;
        
        case OP_IF:     ExecIf(node);            break;
        case OP_OP:     ExecDefault(node);       break;
        
        case OP_BLK:    ExecDefault(node);       break;
        case OP_WHILE:  ExecWhile(node);         break;
        
        case OP_F_DEF:  ExecFDef(node);          break;
        case OP_PARAM:  ExecParam(node);         break; 

        case OP_FUNC:   ExecDefault(node);       break;
        case OP_F_CALL: ExecFCall(node);         break;
        
        case OP_IN:     ExecIn(node);            break;
        case OP_OUT:    ExecOut(node);           break;

        case OP_RET:    ExecRet(node);           break;

        default: {
            return UNKNOWN_OP_TYPE;
        }
    }

    return OK;
}

ERROR_STATUSES VarTabInsert(VarTable* varTab, char* varName) {
    CHECK_PTR(varName);

    if (varTab->size + 1 == varTab->capacity) {
        RUN_SAFE(VarTabRealloc(varTab));
    }
    
    varTab->arr[varTab->size].varName = strdup(varName);
    varTab->arr[varTab->size].ind     = varTab->size;
    
    if (strcmp(varName, MainName) == 0) {
        varTab->arr[varTab->size].label   = 1;
    } else {
        varTab->arr[varTab->size].label   = NEXT_LABEL++;
    }

    ERRLOG("VarTabInsert: have inserted varName: <%s>", varTab->arr[varTab->size].varName);
;

    varTab->size++;

    return OK;
}

ERROR_STATUSES VarTabRealloc(VarTable* varTab) {
    varTab->arr = (VarInfo*) realloc(varTab->arr, varTab->capacity * 2 * sizeof(varTab->arr[0]));

    CHECK_MEM(varTab->arr);

    return OK;
}

ERROR_STATUSES VarTabFind(VarTable* varTab, char* varName, size_t* ptrPos) {
    CHECK_PTR(varTab);
    CHECK_PTR(varTab->arr);

    CHECK_PTR(varName);

    CHECK_PTR(ptrPos);

    size_t pos = -1;

    ERRLOG("VarTabFind: full table\n");

    for (size_t i = 0; i < varTab->size; i++) {
        ERRLOG("VarTabFind: varTab->arr[%i]: <%s>!\n", i, varTab->arr[i].varName);
    }

    for (size_t i = 0; i < varTab->size; i++) {
        ERRLOG("VarTabFind, varTab->arr[%i]: <%s>!\n", i, varTab->arr[i].varName);
        if (strcmp(varName, varTab->arr[i].varName) == 0) {
            pos = i;
            break;
        }
    }

    *ptrPos = pos;
    return OK;
}

ERROR_STATUSES ExecAriphm(Node* node, const char* s) {
    CHECK_PTR(node);

    LOG("ExecAriphm started in %p\n", node);
    LogNode(node);

    if (node->left) {
        LOG("ExecAriphm started in left %p\n", node->left);
        RUN_SAFE(ExecNode(node->left, PUSH));
    }
    if (node->right) {
        LOG("ExecAriphm started in right%p\n", node->right);
        RUN_SAFE(ExecNode(node->right, PUSH));
    }

    OUT("%s\n", s);

    return OK;
}

ERROR_STATUSES ExecSqrt(Node* node) {
    CHECK_PTR(node);

    LOG("ExecSqrt started in %p\n", node);
    LogNode(node);

    if (node->left) {
        RUN_SAFE(ExecNode(node->left, PUSH));
    }
    
    OUT("SQRT\n");
    
    if (node->left) {
        RUN_SAFE(ExecNode(node->left, POP));
    }

    return OK;
}

ERROR_STATUSES ExecAssign(Node* node) {
    CHECK_PTR(node);

    LOG("ExecAssign started in %p\n", node);

    LogNode(node);

    if (node->right) {
        RUN_SAFE(ExecNode(node->right, PUSH));
    }
    ERRLOG("ExecAssign: calling left son\n");
    if (node->left) {
        RUN_SAFE(ExecNode(node->left, POP));
    }
    
    return OK;
}

ERROR_STATUSES ExecIf(Node* node) {
    CHECK_PTR(node);

    LOG("ExecIf started in %p\n", node);
    LogNode(node);

    OUT(";\n; start IF COND\n");

    if (node->left) {
        RUN_SAFE(ExecNode(node->left, PUSH));
    }

    OUT("PUSH 0\n");

    int curLabel = NEXT_LABEL++;
    OUT("JE :%i  ; start IF BODY\n", curLabel);

    if (node->right) {
        RUN_SAFE(ExecNode(node->right, PUSH));
    }

    OUT(":%i  ; end IF BODY\n;\n", curLabel);

    return OK;
}

ERROR_STATUSES ExecWhile(Node* node) {
    CHECK_PTR(node);

    LOG("ExecWhile started in %p\n", node);
    LogNode(node);

    int condLabel = NEXT_LABEL++;

    OUT(";\n:%i  ; start WHILE COND\n", condLabel);

    if (node->left) {
        RUN_SAFE(ExecNode(node->left, PUSH));
    }

    OUT("PUSH 0\n");

    int bodyLabel = NEXT_LABEL++;
    OUT("JE :%i  ; start WHILE BODY\n", bodyLabel);

    if (node->right) {
        RUN_SAFE(ExecNode(node->right, PUSH));
    }

    OUT("JMP :%i  ; WHILE back to cond\n", condLabel);
    OUT(":%i  ; end WHILE BODY\n;\n", bodyLabel);
    
    return OK;
}

ERROR_STATUSES ExecFDef(Node* node) {
    CHECK_PTR(node);

    LOG("ExecFDef started in %p\n", node);
    LogNode(node);

    CHECK_PTR(node->left);
    char* funcName = node->left->varName;

    VarTabInsert(&FuncTab, funcName);

    int funcLabel = FuncTab.arr[FuncTab.size - 1].label;
    
    OUT(";\n:%i  ; start FUNC DEF\n", funcLabel);
    OUT("  ;  <%s>\n", funcName);

    if (node->right) {
        RUN_SAFE(ExecNode(node->right, POP));
    }

    return OK;
}

ERROR_STATUSES ExecParam(Node* node) {
    CHECK_PTR(node);

    LOG("ExecParam started in %p\n", node);
    LogNode(node);

    if (node->left) {
        ExecNode(node->left, POP);
    }

    if (node->right) {
        RUN_SAFE(ExecNode(node->right, POP));
    }

    LOG("ExecParam ended in %p\n", node);

    return OK;
}

ERROR_STATUSES ExecDefault(Node* node) {
    CHECK_PTR(node);

    LOG("ExecDefault started in %p\n", node);
    LogNode(node);

    if (node->left) {
        RUN_SAFE(ExecNode(node->left, PUSH));
    }
    if (node->right) {
        RUN_SAFE(ExecNode(node->right, PUSH));
    }

    return OK;
}

//Valgrind, Callgrind

ERROR_STATUSES ExecFCall(Node* node) {
    CHECK_PTR(node);

    ERRLOG("ExecFCall started in %p\n", node);
    LogNode(node);

    CHECK_PTR(node->left);
    
    char* funcName = node->left->varName;

    size_t pos = -1;

    RUN_SAFE(VarTabFind(&FuncTab, funcName, &pos));
    
    ASSERT(pos != -1, GetErrorString(UNKNOWN_FUNC_NAME), UNKNOWN_FUNC_NAME);

    size_t funcLabel = FuncTab.arr[pos].label;

    ERRLOG("label: %zu\n", funcLabel);
     
    PushLocals();

    if (node->right) {
        RUN_SAFE(ExecNode(node->right, PUSH));
    }

    OUT("CALL :%zu\n", funcLabel);
    
    OUT("PUSH RAX\n");
    ERRLOG("PUSH RAX\n;\n");

    return OK;
}

ERROR_STATUSES ExecIn(Node* node) {
    CHECK_PTR(node);

    LOG("ExecIn started in %p\n", node);
    LogNode(node);

    OUT("IN\n");
    if (node->left) {
        RUN_SAFE(ExecNode(node->left, POP));
    }

    return OK;
}

ERROR_STATUSES ExecOut(Node* node) {
    CHECK_PTR(node);

    LOG("ExecOut started in %p\n", node);
    LogNode(node);

    if (node->left) {
        RUN_SAFE(ExecNode(node->left, PUSH));
    }

    OUT("OUT\n");

    return OK;
}

ERROR_STATUSES ExecRet(Node* node) {
    CHECK_PTR(node);

    LOG("ExecRet started in %p\n", node);
    LogNode(node);

    if (node->left) {
        RUN_SAFE(ExecNode(node->left, PUSH));
    }

    OUT("POP RAX\n");
    PopLocals();
    OUT("RET\n;\n");
    
    return OK;
}

ERROR_STATUSES PushLocals(void) {
    OUT(";\nPUSH RCX\n");
    OUT("PUSH RDX\n");
    OUT("PUSH REX\n;\n");

    return OK;
}

ERROR_STATUSES PopLocals(void) {
    OUT(";\nPOP REX\n");
    OUT("POP RDX\n");
    OUT("POP RCX\n;\n");
    return OK;
}




// RAX - return value reg
// RBX - reserved for base value
// RCX...RHX - reserved for variables