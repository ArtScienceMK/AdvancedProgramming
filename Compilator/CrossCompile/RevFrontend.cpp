#include <stdio.h>
#include <ctype.h>
#include <string.h>

#include "MyError.h"
#include "MyAssert.h"
#include "Reader.h"
#include "Tree.h"
#include "Lib.h"

const char* LogFilename = "RevFrontend.log";
FILE* ptrLog = NULL;

const char* OutFilename = "revcode.ru";
FILE* ptrOut = NULL;

const char* MainName = "главный";

ERROR_STATUSES RunProgram(Tree* ptrTree);
ERROR_STATUSES ExecNode    (Node* node);

ERROR_STATUSES ExecVar   (Node* node);
ERROR_STATUSES ExecOp    (Node* node   );

ERROR_STATUSES ExecAriphm(Node* node, const char* s);
ERROR_STATUSES ExecAssign(Node* node);
ERROR_STATUSES ExecSep    (Node* node);

ERROR_STATUSES ExecIf     (Node* node);
ERROR_STATUSES ExecWhile  (Node* node);

ERROR_STATUSES ExecFDef   (Node* node);
ERROR_STATUSES ExecParam  (Node* node);

ERROR_STATUSES ExecFunc   (Node* node);

ERROR_STATUSES ExecDefault(Node* node);
ERROR_STATUSES ExecFCall  (Node* node);

ERROR_STATUSES ExecIn     (Node* node);
ERROR_STATUSES ExecOut    (Node* node);

ERROR_STATUSES ExecRet    (Node* node);

int main() {
    ptrLog = fopen(LogFilename, "w+");
    ptrOut = fopen(OutFilename, "w+");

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

    RUN_SAFE(ExecNode(ptrTree->root));

    OUT("$\n");
    
    return OK;
}

ERROR_STATUSES ExecNode(Node* node) {
    CHECK_PTR(node);

    LOG("ExecNode: started in %p\n", node);
    LogNode(node);

    LOG("ExecNode: curNode execution started: %p\n", node);

    switch (node->nodeType) {
        case EMPTY_NODE: break;
        case CONST: {
            OUT("%i", node->value);
            break;
        }
        case VAR: {
            ExecVar(node);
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

ERROR_STATUSES ExecVar(Node* node) {
    CHECK_PTR(node);

    ERRLOG("ExecVar: started %p\n", node);
    LogNode(node);

    char* varName = node->varName;

    ERRLOG("ExecVar: varName: <%s>\n", varName);

    OUT("%s", varName);

    return OK;
}

ERROR_STATUSES ExecOp(Node* node) {
    CHECK_PTR(node);

    switch (node->opType) {
        case EMPTY_OP:                           break;
        case OP_ADD:    ExecAriphm(node, "дружба"); break;
        case OP_SUB:    ExecAriphm(node, "рознь"); break;

        case OP_MUL:    ExecAriphm(node, "мороз"); break;
        case OP_DIV:    ExecAriphm(node, "копьё"); break;
        case OP_POW:    ExecAriphm(node, "пика") ; break;
        
        case OP_ASS:    ExecAssign(node) ;       break;
        case OP_SEP:    ExecSep(node)    ;       break;
        
        case OP_IF:     ExecIf(node);            break;
        case OP_OP:     ExecDefault(node);       break;
        
        case OP_BLK:    ExecDefault(node);       break;
        case OP_WHILE:  ExecWhile(node);         break;
        
        case OP_F_DEF:  ExecFDef(node);          break;
        case OP_PARAM:  ExecParam(node);         break; 

        case OP_FUNC:   ExecFunc(node);       break;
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


ERROR_STATUSES ExecAriphm(Node* node, const char* s) {
    CHECK_PTR(node);

    LOG("ExecAriphm started in %p\n", node);
    LogNode(node);

    if (node->left) {
        LOG("ExecAriphm started in left %p\n", node->left);
        RUN_SAFE(ExecNode(node->left));
    }
    
    OUT(" %s ", s);
    
    if (node->right) {
        LOG("ExecAriphm started in right%p\n", node->right);
        RUN_SAFE(ExecNode(node->right));
    }

    return OK;
}

ERROR_STATUSES ExecAssign(Node* node) {
    CHECK_PTR(node);

    LOG("ExecAssign started in %p\n", node);

    LogNode(node);

    
    ERRLOG("ExecAssign: calling left son\n");
    if (node->left) {
        RUN_SAFE(ExecNode(node->left));
    }
    OUT(" ров ");
    if (node->right) {
        RUN_SAFE(ExecNode(node->right));
    }

    OUT(" однако\n");
    
    return OK;
}

ERROR_STATUSES ExecSep(Node* node) {
    CHECK_PTR(node);

    LOG("ExecSep started in %p\n", node);

    LogNode(node);
    
    ERRLOG("ExecAssign: calling left son\n");
    if (node->left) {
        RUN_SAFE(ExecNode(node->left));
    }
    OUT("однако\n");
    if (node->right) {
        RUN_SAFE(ExecNode(node->right));
    }

    return OK;
}

ERROR_STATUSES ExecIf(Node* node) {
    CHECK_PTR(node);

    LOG("ExecIf started in %p\n", node);
    LogNode(node);

    OUT("ежели(");

    if (node->left) {
        RUN_SAFE(ExecNode(node->left));
    }

    OUT(") {\n");

    if (node->right) {
        RUN_SAFE(ExecNode(node->right));
    }

    OUT("}\n");

    return OK;
}

ERROR_STATUSES ExecWhile(Node* node) {
    CHECK_PTR(node);

    LOG("ExecWhile started in %p\n", node);
    LogNode(node);

    OUT("пока (");

    if (node->left) {
        RUN_SAFE(ExecNode(node->left));
    }

    OUT(") {\n");

    if (node->right) {
        RUN_SAFE(ExecNode(node->right));
    }

    OUT("}\n");
    
    return OK;
}

ERROR_STATUSES ExecFDef(Node* node) {
    CHECK_PTR(node);

    LOG("ExecFDef started in %p\n", node);
    LogNode(node);

    CHECK_PTR(node->left);
    char* funcName = node->left->varName;
    
    OUT("труд ");
    OUT("%s ", funcName);
    OUT("(");

    if (node->right) {
        RUN_SAFE(ExecNode(node->right));
    }

    OUT(") {\n");

    return OK;
}

ERROR_STATUSES ExecParam(Node* node) {
    CHECK_PTR(node);

    LOG("ExecParam started in %p\n", node);
    LogNode(node);

    if (node->left) {
        ExecNode(node->left);
    }

    if (node->right) {
        RUN_SAFE(ExecNode(node->right));
    }

    LOG("ExecParam ended in %p\n", node);

    return OK;
}

ERROR_STATUSES ExecFunc(Node* node) {
    CHECK_PTR(node);

    LOG("ExecFunc started in%p\n", node);

    if (node->left) {
        ExecNode(node->left);
    }
    if (node->right) {
        ExecNode(node->right);
    }

    OUT("}\n");

    LOG("ExecFunc ended in %p\n", node);

    return OK;
}

ERROR_STATUSES ExecDefault(Node* node) {
    CHECK_PTR(node);

    LOG("ExecDefault started in %p\n", node);
    LogNode(node);

    if (node->left) {
        RUN_SAFE(ExecNode(node->left));
    }
    if (node->right) {
        RUN_SAFE(ExecNode(node->right));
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

    CHECK_PTR(funcName);

    OUT("зов ");
    OUT("%s(", funcName);

    if (node->right) {
        RUN_SAFE(ExecNode(node->right));
    }

    OUT(")");

    return OK;
}

ERROR_STATUSES ExecIn(Node* node) {
    CHECK_PTR(node);

    LOG("ExecIn started in %p\n", node);
    LogNode(node);

    OUT("внимать(");
    if (node->left) {
        RUN_SAFE(ExecNode(node->left));
    }
    OUT(")однако\n");

    return OK;
}

ERROR_STATUSES ExecOut(Node* node) {
    CHECK_PTR(node);

    LOG("ExecOut started in %p\n", node);
    LogNode(node);

    OUT("молвить(");

    if (node->left) {
        RUN_SAFE(ExecNode(node->left));
    }

    OUT(")однако\n");

    return OK;
}

ERROR_STATUSES ExecRet(Node* node) {
    CHECK_PTR(node);

    LOG("ExecRet started in %p\n", node);
    LogNode(node);

    OUT("возврат(");

    if (node->left) {
        RUN_SAFE(ExecNode(node->left));
    }

    OUT(")однако\n");
    
    return OK;
}




// RAX - return value reg
// RBX - reserved for base value
// RCX...RHX - reserved for variables