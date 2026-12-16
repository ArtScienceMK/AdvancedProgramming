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
    size_t ind, ptr;
};

struct VarTable {
    VarInfo* arr;
    size_t size, capacity;    
};

const int MaxVarCnt = 6;
VarTable VarTab = {};

const char* LogFilename = "Backend.log";
FILE* ptrLog = NULL;

const char* OutFilename = "code.asm";
FILE* ptrOut = NULL;

const char* VarRegNames[] = {"RCX", "RDX", "REX", "RFX", "RGX", "RHX"};

ERROR_STATUSES RunProgram(Tree* ptrTree);
ERROR_STATUSES ExecNode    (Node* node, PUSH_POP push   );

ERROR_STATUSES ExecVar   (Node* node,   PUSH_POP push);
ERROR_STATUSES ExecOp    (Node* node   );

ERROR_STATUSES VarTabInsert(char* varName);
ERROR_STATUSES VarTabRealloc(void);

ERROR_STATUSES ExecAriphm(Node* node, const char* s);
ERROR_STATUSES ExecAssign(Node* node); 

ERROR_STATUSES ExecDefault(Node* node);

int main() {
    ptrLog = fopen(LogFilename, "w+");
    ptrOut = fopen(OutFilename, "w+");

    VarTab.arr = (VarInfo*) calloc(MaxVarCnt, sizeof(VarTab.arr[0]));

    CHECK_MEM(VarTab.arr);

    VarTab.capacity = MaxVarCnt;

    Tree synTree = {};

    RUN_SAFE(LoadTree(&synTree));

    RUN_SAFE(RunProgram(&synTree));
    // exit(0);
    RUN_SAFE(TreeVizDump(&synTree));
    RUN_SAFE(TreeDestroy(&synTree));

    return 0;
}

ERROR_STATUSES RunProgram(Tree* ptrTree) {
    CHECK_MEM(ptrTree);

    RUN_SAFE(TreeVerify(ptrTree));

    return ExecNode(ptrTree->root, PUSH);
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

    char* varName = node->varName;

    int ind = VarTab.size;

    for (size_t i = 0; i < VarTab.size; i++) {
        if (strcmp(varName, VarTab.arr[i].varName) == 0) {
            ind = i;
            break;
        }
    }

    if (ind == VarTab.size) {
        VarTabInsert(varName);
    }

    switch (push) {
        case PUSH: OUT("PUSH %s\n", VarRegNames[ind]); break;
        case POP:  OUT("POP %s\n",  VarRegNames[ind]); break; 
    }

    return OK;
}

ERROR_STATUSES ExecOp(Node* node) {
    CHECK_PTR(node);

    switch (node->opType) {
        case EMPTY_OP: break;
        case OP_ADD:  ExecAriphm(node, "ADD"); break;
        case OP_SUB:  ExecAriphm(node, "SUB"); break;
        case OP_MUL:  ExecAriphm(node, "MUL"); break;
        case OP_DIV:  ExecAriphm(node, "DIV"); break;
        case OP_ASS:  ExecAssign(node) ;       break;
        case OP_SEP: break;
        // case OP_IF:   ExecIf(node);            break;
        case OP_OP:   ExecDefault(node);       break;
        case OP_BLK:  ExecDefault(node);       break;
        // case OP_WHILE: ExecWhile(node);        break;

        default: {
            return UNKNOWN_OP_TYPE;
        }
    }

    return OK;
}

ERROR_STATUSES VarTabInsert(char* varName) {
    CHECK_PTR(varName);

    if (VarTab.size + 1 == VarTab.capacity) {
        RUN_SAFE(VarTabRealloc());
    }
    
    VarTab.arr[VarTab.size].varName = varName;
    VarTab.arr[VarTab.size].ind     = VarTab.size;

    VarTab.size++;

    return OK;
}

ERROR_STATUSES VarTabRealloc() {
    VarTab.arr = (VarInfo*) calloc(VarTab.capacity * 2, sizeof(VarTab.arr[0]));

    CHECK_MEM(VarTab.arr);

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

ERROR_STATUSES ExecAssign(Node* node) {
    CHECK_PTR(node);

    LOG("ExecAssign started in %p\n", node);

    LogNode(node);

    if (node->right) {
        RUN_SAFE(ExecNode(node->right, PUSH));
    }
    if (node->left) {
        RUN_SAFE(ExecNode(node->left, POP));
    }
    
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


// RAX - return value reg
// RBX - reserved for base value
// RCX...RHX - reserved for variables