#ifdef DEBUG

#define ON_DEBUG(...)  __VA_ARGS__

#else

#define ON_DEBUG(...)

#endif

#define MAINFILE

#define STRINGIFY( x ) (# x)
#define GET_SOURCE_LOCATION(sourceLocation, varName)\
    sourceLocation.file = strdup(__FILE__);\
    sourceLocation.function = strdup(__FUNCTION__);\
    sourceLocation.line = __LINE__;\
    sourceLocation.name = strdup(STRINGIFY(varName));


#define NODE_COPY(dest, src) RUN_SAFE(NodeCopy(dest, src));

#define CONST(node, value, parent) RUN_SAFE(NodeCreate(&node, CONST, EMPTY_OP, value, NULL, NULL, NULL, parent));

#define VAR(node, varName, parent) RUN_SAFE(NodeCreate(&node, VAR, EMPTY_OP, NAN, varName, NULL, NULL, parent));

#define ADD(node, parent) RUN_SAFE(NodeCreate(&node, OP, OP_ADD, NAN, NULL, NULL, NULL, parent));

#define SUB(node, parent) RUN_SAFE(NodeCreate(&node, OP, OP_SUB, NAN, NULL, NULL, NULL, parent));

#define MUL(node, parent) RUN_SAFE(NodeCreate(&node, OP, OP_MUL, NAN, NULL, NULL, NULL, parent));

#define DIV(node, parent) RUN_SAFE(NodeCreate(&node, OP, OP_DIV, NAN, NULL, NULL, NULL, parent));

#define POW(node, parent) RUN_SAFE(NodeCreate(&node, OP, OP_POW, NAN, NULL, NULL, NULL, parent));

#define OPLOG(node, parent) RUN_SAFE(NodeCreate(&node, OP, OP_LOG, NAN, NULL, NULL, NULL, parent));

#define SIN(node, parent) RUN_SAFE(NodeCreate(&node, OP, OP_SIN, NAN, NULL, NULL, NULL, parent));

#define COS(node, parent) RUN_SAFE(NodeCreate(&node, OP, OP_COS, NAN, NULL, NULL, NULL, parent));
    
#define TG( node, parent) RUN_SAFE(NodeCreate(&node, OP, OP_TG,  NAN, NULL, NULL, NULL, parent));
            
#define CTG(node, parent) RUN_SAFE(NodeCreate(&node, OP, OP_CTG, NAN, NULL, NULL, NULL, parent));
        
#define SH(node, parent) RUN_SAFE(NodeCreate(&node, OP, OP_SH, NAN, NULL, NULL, NULL, parent));

#define CH(node, parent) RUN_SAFE(NodeCreate(&node, OP, OP_CH, NAN, NULL, NULL, NULL, parent));

                   
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <math.h>
#include <sys/stat.h>

#include "MyError.h"
#include "MyAssert.h"
#include "Tree.h"
#include "Lib.h"

const double e   = exp(1);

const double eps = 1e-5;

const int MaxInputLineSize = 30;

ERROR_STATUSES Diff(        Node* node, Node** ptrRes);

ERROR_STATUSES DiffConst(   Node* node, Node** ptrRes);
ERROR_STATUSES DiffVar  (   Node* node, Node** ptrRes);
ERROR_STATUSES DiffOp   (   Node* node, Node** ptrRes);

ERROR_STATUSES DiffAdd(     Node* node, Node** ptrRes);
ERROR_STATUSES DiffSub(     Node* node, Node** ptrRes);
ERROR_STATUSES DiffMul(     Node* node, Node** ptrRes);
ERROR_STATUSES DiffDiv(     Node* node, Node** ptrRes);

ERROR_STATUSES DiffPow(     Node* node, Node** ptrRes);
ERROR_STATUSES DiffLog(     Node* node, Node** ptrRes);

ERROR_STATUSES DiffSin(     Node* node, Node** ptrRes);
ERROR_STATUSES DiffCos(     Node* node, Node** ptrRes);
ERROR_STATUSES DiffTg (     Node* node, Node** ptrRes);
ERROR_STATUSES DiffCtg(     Node* node, Node** ptrRes);

ERROR_STATUSES DiffArcsin(  Node* node, Node** ptrRes);
ERROR_STATUSES DiffArccos(  Node* node, Node** ptrRes);
ERROR_STATUSES DiffArctg(   Node* node, Node** ptrRes);
ERROR_STATUSES DiffArcctg(  Node* node, Node** ptrRes);

ERROR_STATUSES DiffSh(      Node* node, Node** ptrRes);
ERROR_STATUSES DiffCh(      Node* node, Node** ptrRes);
ERROR_STATUSES DiffTh(      Node* node, Node** ptrRes);

ERROR_STATUSES FoldConst(   Node** ptrNode);

ERROR_STATUSES StartUserCycle(void);

ERROR_STATUSES GetNDerivative(Tree* ptrTree, Tree* ptrRes);
ERROR_STATUSES GetTaylor(Tree* ptrTree, Tree* ptrRes, double x0);

bool IsEqual(double val1, double val2);

int main() {
    StartUserCycle();
    
    // Tree tree = {};

    // LoadTree(&tree);

    // // Tree diffTree = {};
    // // RUN_SAFE(TreeInit(&diffTree));

    // // RUN_SAFE(GetTaylor(&tree, &diffTree, 0));

    // // TreeVizDump(&tree);

    // TreeTexDump(&tree);

    return 0;
}

ERROR_STATUSES Diff(Node* node, Node** ptrRes) {
    ASSERT(node   != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrRes != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    ON_DEBUG(fprintf(stderr, "(Diff): node: %p, ptrRes: %p\n", node, ptrRes);)

    ERROR_STATUSES NodeCreateErrorStatus = OK, DiffErrorStatus = OK;
    ERROR_STATUSES NodeCopyErrorStatus = OK;

    Node* curNode = NULL;

    switch (node->nodeType) {
        case CONST: {
            ERROR_STATUSES DiffConstErrorStatus = DiffConst(node, ptrRes);

            ASSERT(DiffConstErrorStatus == OK, GetErrorString(DiffConstErrorStatus), DiffConstErrorStatus);

            break;
        }  
        case VAR: {
            ERROR_STATUSES DiffVarErrorStatus = DiffVar(node, ptrRes);

            ASSERT(DiffVarErrorStatus == OK, GetErrorString(DiffVarErrorStatus), DiffVarErrorStatus);

            break;
        }
        case OP: {
            ERROR_STATUSES DiffOpErrorStatus = DiffOp(node, ptrRes);

            ASSERT(DiffOpErrorStatus == OK, GetErrorString(DiffOpErrorStatus), DiffOpErrorStatus);

            break;
        }

        default: {
            return UNKNOWN_NODE_TYPE;
        }
    }

    return OK;
}

ERROR_STATUSES DiffConst(Node* node, Node** ptrRes) {
    ON_DEBUG(fprintf(stderr, "(Diff): constant found!\n"));
    
    Node* curNode = NULL;

    RUN_SAFE(NodeCreate(&curNode, CONST, EMPTY_OP, 0, NULL, NULL, NULL, NULL));

    *ptrRes = curNode;

    ON_DEBUG(fprintf(stderr, "(Diff): res: %p\n", curNode));
    return OK;
}

ERROR_STATUSES DiffVar(Node* node, Node** ptrRes) {
    ON_DEBUG(fprintf(stderr, "(Diff): variable found!\n");)

    ERROR_STATUSES NodeCreateErrorStatus = OK;

    Node* curNode = NULL;

    RUN_SAFE(NodeCreate(&curNode, CONST, EMPTY_OP, 1, NULL, NULL, NULL, NULL));
    
    *ptrRes = curNode;

    ON_DEBUG(fprintf(stderr, "(Diff): res: %p\n", curNode);)

    return OK;
}

ERROR_STATUSES DiffOp(Node* node, Node** ptrRes) {
    ON_DEBUG(fprintf(stderr, "(Diff): operator found!\n");)

    switch (node->opType) {
        case OP_ADD: {
            RUN_SAFE(DiffAdd(node, ptrRes));

            break;
        }
        case OP_SUB: {
            RUN_SAFE(DiffSub(node, ptrRes));

            break;
        }
        case OP_MUL: {
            RUN_SAFE(DiffMul(node, ptrRes));

            break;
        }
        case OP_DIV: {
            RUN_SAFE(DiffDiv(node, ptrRes));
            
            break;
        }
        case OP_POW: {
            RUN_SAFE(DiffPow(node, ptrRes));

            break;
        }
        case OP_LOG: {
            RUN_SAFE(DiffLog(node, ptrRes));

            break;
        }
        case OP_SIN: {
            RUN_SAFE(DiffSin(node, ptrRes));

            break;
        }
        case OP_COS: {
            RUN_SAFE(DiffCos(node, ptrRes));
                
            break;
        }
        case OP_TG: {
            RUN_SAFE(DiffTg(node, ptrRes));

            break;
        }
        case OP_CTG: {
            RUN_SAFE(DiffCtg(node, ptrRes));
                
            break;
        }
        case OP_ARCSIN: {
            RUN_SAFE(DiffArcsin(node, ptrRes));
                
            break;
        }
        case OP_ARCCOS: {
            RUN_SAFE(DiffArccos(node, ptrRes));
                
            break;
        }
        case OP_ARCTG: {
            RUN_SAFE(DiffArctg(node, ptrRes));
                
            break;
        }
        case OP_ARCCTG: {
            RUN_SAFE(DiffArcctg(node, ptrRes));

            break;
        }
        case OP_SH: {
            RUN_SAFE(DiffSh(node, ptrRes));

            break;
        }
        case OP_CH: {
            RUN_SAFE(DiffCh(node, ptrRes));

            break;
        }
        case OP_TH: {
            RUN_SAFE(DiffTh(node, ptrRes));

            break;
        }
        default: {
            return UNKNOWN_OP_TYPE;
        }

    }

    return OK;

}

ERROR_STATUSES DiffAdd(Node* node, Node** ptrRes) {
    ON_DEBUG(fprintf(stderr, "(Diff): + found!\n");)

    ERROR_STATUSES NodeCreateErrorStatus = OK, NodeCopyErrorStatus = OK, DiffErrorStatus = OK;

    Node* curNode = NULL;

    ADD(curNode, NULL);

    RUN_SAFE(Diff(node->left, &curNode->left));

    RUN_SAFE(Diff(node->right, &curNode->right));

    fprintf(stderr, "(Diff): leftSon: %p, rightSon: %p\n", curNode->left, curNode->right);
    
    *ptrRes = curNode;

    fprintf(stderr, "(Diff): res: %p\n", curNode);

    return OK;
}

ERROR_STATUSES DiffSub(Node* node, Node** ptrRes) {
    ON_DEBUG(fprintf(stderr, "(Diff): - found!\n");)

    ERROR_STATUSES NodeCreateErrorStatus = OK, NodeCopyErrorStatus = OK, DiffErrorStatus = OK;

    Node* curNode = NULL;

    SUB(curNode, NULL);

    RUN_SAFE(Diff(node->left, &curNode->left));

    RUN_SAFE(Diff(node->right, &curNode->right));

    fprintf(stderr, "(Diff): leftSon: %p, rightSon: %p\n", curNode->left, curNode->right);
    
    *ptrRes = curNode;

    ON_DEBUG(fprintf(stderr, "(Diff): res: %p\n", curNode);)

    return OK;
}

ERROR_STATUSES DiffMul(Node* node, Node** ptrRes) {
    ON_DEBUG(fprintf(stderr, "(Diff): * found!\n");)
    
    Node* curNode = NULL;
    Node* CL = NULL, *CR = NULL, *DL = NULL, *DR = NULL;
    
    RUN_SAFE(NodeCopy(&CL, node->left));
    
    RUN_SAFE(NodeCopy(&CR, node->right));
    
    RUN_SAFE(Diff(node->left, &DL));
    
    RUN_SAFE(Diff(node->right, &DR));
    

    ADD(curNode, NULL);

    RUN_SAFE(NodeCreate(&curNode->left, OP, OP_MUL, NAN, NULL, DL, CR, curNode));

    RUN_SAFE(NodeCreate(&curNode->right, OP, OP_MUL, NAN, NULL, CL, DR, curNode));

    *ptrRes = curNode;

    ON_DEBUG(fprintf(stderr, "(Diff): res: %p\n", curNode));

    return OK;
}

ERROR_STATUSES DiffDiv(Node* node, Node** ptrRes) {
    ON_DEBUG(fprintf(stderr, "(Diff): / found!\n"));

    Node* curNode = NULL;


    Node* CL = NULL, *CR = NULL, *CCR = NULL, *DL = NULL, *DR = NULL;
    
    RUN_SAFE(NodeCopy(&CL, node->left));

    RUN_SAFE(NodeCopy(&CR, node->right));

    RUN_SAFE(NodeCopy(&CCR, node->right));

    RUN_SAFE(Diff(node->left, &DL));

    RUN_SAFE(Diff(node->right, &DR));

    DIV(curNode, NULL);

    SUB(curNode->left, curNode);

    MUL(curNode->left->left, curNode->left);
    
    RUN_SAFE(NodeCreate(&curNode->left->right, OP, OP_MUL, NAN, NULL, CL, DR, curNode->left));

    RUN_SAFE(NodeCreate(&curNode->right, OP, OP_POW, NAN, NULL, CCR, NULL, curNode));

    RUN_SAFE(NodeCreate(&curNode->right->right, CONST, EMPTY_OP, 2, NULL, NULL, NULL, curNode->right));

    *ptrRes = curNode;

    ON_DEBUG(fprintf(stderr, "(Diff): res: %p\n", curNode);)

    return OK;
}

ERROR_STATUSES DiffPow(Node* node, Node** ptrRes) {
    ON_DEBUG(fprintf(stderr, "(Diff): ^ found!\n");)

    Node* curNode = NULL;

    if (node->left->nodeType == CONST) {
        if (node->right->nodeType == CONST) {
            RUN_SAFE(DiffConst(node, ptrRes));

            return OK;
        } 
        else {
            MUL(curNode, NULL);
            
            Node* CP = NULL;
            
            RUN_SAFE(NodeCopy(&CP, node));

            curNode->left = CP;
            CP->parent    = curNode;

            MUL(curNode->right, curNode);

            RUN_SAFE(NodeCreate(&curNode->right->right, OP, OP_LOG, NAN, NULL, NULL, NULL, NULL));

            RUN_SAFE(NodeCreate(&curNode->right->right->left, CONST, EMPTY_OP, node->left->value, 
                                                NULL, NULL, NULL, curNode->right->right));
            
            RUN_SAFE(NodeCreate(&curNode->right->right->right, CONST, EMPTY_OP, e, 
                                                NULL, NULL, NULL, curNode->right->right)); 
                           
            Node* DI = NULL;

            RUN_SAFE(Diff(node->right, &DI));

            curNode->right->left = DI;
        }
    } 
    else {
        if (node->right->nodeType == CONST) {
            MUL(curNode, NULL);
            
            Node* CR = NULL;

            RUN_SAFE(NodeCopy(&CR, node->right));

            curNode->left = CR;
            CR->parent    = curNode;

            MUL(curNode->right, curNode)

            Node* CP = NULL;

            RUN_SAFE(NodeCopy(&CP, node));

            CP->right->value -= 1;

            curNode->right->left = CP;
            CP->parent           = curNode->right;

            Node* DI = NULL;

            RUN_SAFE(Diff(node->left, &DI));

            curNode->right->right = DI;
            DI->parent            = curNode->right;
        } 
        else {
            MUL(curNode, NULL);

            Node* CP = NULL;

            RUN_SAFE(NodeCopy(&CP, node));

            curNode->left = CP;
            CP->parent    = curNode;

            RUN_SAFE(NodeCreate(&curNode->right, OP, OP_ADD, NAN, NULL, NULL, NULL, curNode));
        
            RUN_SAFE(NodeCreate(&curNode->right->left, OP, OP_LOG, NAN, NULL, NULL, NULL, curNode->right));
        
            RUN_SAFE(NodeCreate(&curNode->right->left->left, VAR, EMPTY_OP, NAN, node->left->varName,
                                                NULL, NULL, curNode->right->left));
        
            RUN_SAFE(NodeCreate(&curNode->right->left->right, CONST, EMPTY_OP, e, NULL, NULL, NULL, 
                                                curNode->right->left));
        
            RUN_SAFE(NodeCreate(&curNode->right->right, CONST, EMPTY_OP, 1, NULL, NULL, NULL, 
                                                curNode->right));

        }
    }

    *ptrRes = curNode;

    ON_DEBUG(fprintf(stderr, "(Diff): res: %p\n", curNode);)
    
    return OK;
}

ERROR_STATUSES DiffLog(Node* node, Node** ptrRes) {
    ON_DEBUG(fprintf(stderr, "(Diff): log found!\n");)

    Node* curNode = NULL;

    if (node->left->nodeType == CONST && node->right->nodeType == CONST) {
        RUN_SAFE(DiffConst(node, ptrRes));

        return OK;
    }
    if (node->left->nodeType == VAR && node->right->nodeType == VAR) {
        CONST(curNode, 1, NULL);

        *ptrRes = curNode;

        ON_DEBUG(fprintf(stderr, "(Diff): res: %p\n", curNode);)

        return OK;
    }

    DIV(curNode, NULL);

    CONST(curNode->left, 1, curNode);
        
    MUL(curNode->right, curNode);
            
    if (node->left->nodeType == CONST) {
        CONST(curNode->right->left, node->left->value, 
              curNode->right);

        OPLOG(curNode->right->right, curNode->right);

        VAR(curNode->right->right->left, node->right->varName, 
            curNode->right->right);

        CONST(curNode->right->right->right, e, 
              curNode->right->right);

    }
    else {
        VAR(curNode->right->left, node->left->varName, 
            curNode->right);

        OPLOG(curNode->right->right, curNode->right);

        CONST(curNode->right->right->left, node->right->value, 
              curNode->right->right);

        CONST(curNode->right->right->right, e, 
              curNode->right->right);

    }

    *ptrRes = curNode;

    ON_DEBUG(fprintf(stderr, "(Diff): res: %p\n", curNode);)
    
    return OK;
}

ERROR_STATUSES DiffSin(Node* node, Node** ptrRes) {
    ON_DEBUG(fprintf(stderr, "(Diff): found sin!\n");)

    Node* curNode = NULL;

    switch (node->left->nodeType) {
        case CONST: {
            RUN_SAFE(DiffConst(node, ptrRes));
            
            return OK;
        }
        case VAR: {
            RUN_SAFE(NodeCopy(&curNode, node));

            curNode->opType = OP_COS;

            break;
        }
        case OP: {
            MUL(curNode, NULL);
            
            RUN_SAFE(NodeCopy(&curNode->left, node));

            curNode->left->opType = OP_COS;
            curNode->left->parent = curNode;

            Node* CL = NULL;

            RUN_SAFE(NodeCopy(&CL, node->left));
        
            RUN_SAFE(Diff(CL, &curNode->right));

            curNode->right->parent = curNode;

            break;
        }
        default: {
            return UNKNOWN_OP_TYPE;
        }
    }

    *ptrRes = curNode;
    
    ON_DEBUG(fprintf(stderr, "(Diff): res: %p\n", curNode);)
    
    return OK;
}

ERROR_STATUSES DiffCos(Node* node, Node** ptrRes) {
    ON_DEBUG(fprintf(stderr, "(Diff): found cos!\n");)

    Node* curNode = NULL;

    switch (node->left->nodeType) {
        case CONST: {
            RUN_SAFE(DiffConst(node, ptrRes));
            
            return OK;
        }
        case VAR: {
            MUL(curNode, NULL);
            
            CONST(curNode->left, -1, curNode);
                   
            RUN_SAFE(NodeCopy(&curNode->right, node));

            curNode->right->opType = OP_SIN;
            curNode->right->parent = curNode;

            break;
        }
        case OP: {
            MUL(curNode, NULL);
            
            MUL(curNode->left, curNode);

            CONST(curNode->left->left, -1, curNode->left);

            RUN_SAFE(NodeCopy(&curNode->left->right, node));

            curNode->left->right->opType = OP_SIN;
            curNode->left->right->parent = curNode->left;

            Node* CL = NULL;

            RUN_SAFE(NodeCopy(&CL, node->left));
        
            RUN_SAFE(Diff(CL, &curNode->right));

            curNode->right->parent = curNode;

            break;
        }
        default: {
            return UNKNOWN_OP_TYPE;
        }
    }

    *ptrRes = curNode;
    
    ON_DEBUG(fprintf(stderr, "(Diff): res: %p\n", curNode);)
    
    return OK;
}

ERROR_STATUSES DiffTg(Node* node, Node** ptrRes) {
    ON_DEBUG(fprintf(stderr, "(Diff): tg found!\n");)

    ERROR_STATUSES NodeCreateErrorStatus = OK, NodeCopyErrorStatus = OK, DiffErrorStatus = OK;

    Node* curNode = NULL;

    switch (node->left->nodeType) {
        case CONST: {
            RUN_SAFE(DiffConst(node, ptrRes));
            
            return OK;
        }
        case VAR: {
            DIV(curNode, NULL);

            CONST(curNode->left, 1, curNode);

            POW(curNode->right, curNode);

            COS(curNode->right->left, curNode->right);

            VAR(curNode->right->left->left, node->left->varName, 
                curNode->right->left);

            CONST(curNode->right->right, 2, curNode->right);

            break;
        }
        case OP: {
            MUL(curNode, NULL);

            DIV(curNode->left, curNode);

            CONST(curNode->left->left, 1, curNode->left);

            POW(curNode->left->right, curNode->left);

            COS(curNode->left->right->left, curNode->left->right);

            Node* CP = NULL;

            RUN_SAFE(NodeCopy(&CP, node->left));

            curNode->left->right->left->left = CP;
            CP->parent                       = curNode->left->right->left;
            

            CONST(curNode->left->right->right, 2, 
                  curNode->left->right);

            RUN_SAFE(Diff(CP, &curNode->right));
            
            curNode->right->parent = curNode;

            break;
        }
        default: {
            return UNKNOWN_OP_TYPE;
        }
    }

    *ptrRes = curNode;

    ON_DEBUG(fprintf(stderr, "(Diff): res: %p\n", curNode);)

    return OK;
}

ERROR_STATUSES DiffCtg(Node* node, Node** ptrRes) {
    ON_DEBUG(fprintf(stderr, "(Diff): found ctg!\n");)

    Node* curNode = NULL;

    switch (node->left->nodeType) {
        case CONST: {
            RUN_SAFE(DiffConst(node, ptrRes));
            
            return OK;
        }
        case VAR: {
            DIV(curNode, NULL);

            CONST(curNode->left, -1, curNode);

            POW(curNode->right, curNode);

            SIN(curNode->right->left, curNode->right);

            VAR(curNode->right->left->left, node->left->varName, curNode->right->left);

            CONST(curNode->right->right, 2, curNode->right);

            break;
        }
        case OP: {
            MUL(curNode, NULL);

            DIV(curNode->left, curNode);

            CONST(curNode->left->left, -1, curNode->left);

            POW(curNode->left->right, curNode->left);

            SIN(curNode->left->right->left, curNode->left->right);

            RUN_SAFE(NodeCopy(&curNode->left->right->left->left, node->left));
            curNode->left->right->left->left->parent = curNode->left->right->left;

            CONST(curNode->left->right->right, 2, curNode->left->right);

            Node* CP = NULL;

            RUN_SAFE(NodeCopy(&CP, node->left));

            RUN_SAFE(Diff(CP, &curNode->right));

            curNode->right->parent = curNode;
            
            break;
        }
        default: {
            return UNKNOWN_OP_TYPE;
        }
    }

    *ptrRes = curNode;

    ON_DEBUG(fprintf(stderr, "(Diff): res: %p\n", curNode);)

    return OK;
}

ERROR_STATUSES DiffArcsin(Node* node, Node** ptrRes) {
    ON_DEBUG(fprintf(stderr, "(Diff): found arcsin!\n");)

    Node* curNode = NULL;

    switch (node->left->nodeType) {
        case CONST: {
            RUN_SAFE(DiffConst(node, ptrRes));
            
            return OK;
        }
        case VAR: {
            DIV(curNode, NULL);

            CONST(curNode->left, 1, curNode);

            POW(curNode->right, curNode);

            SUB(curNode->right->left, curNode->right);

            CONST(curNode->right->left->left, 1, curNode->right->left);

            POW(curNode->right->left->right, curNode->right->left);

            VAR(curNode->right->left->right->left, node->left->varName, curNode->right->left->right);

            CONST(curNode->right->left->right->right, 2, curNode->right->left->right);

            CONST(curNode->right->right, (double)1 / 2, curNode->right);

            break;
        }
        case OP: {
            MUL(curNode, NULL);

            DIV(curNode->left, curNode);

            CONST(curNode->left->left, 1, curNode->left);

            POW(curNode->left->right, curNode->left);

            SUB(curNode->left->right->left, curNode->left->right);

            CONST(curNode->left->right->left->left, 1, curNode->left->right->left);

            POW(curNode->left->right->left->right, curNode->left->right->left);

            Node* CP = NULL;

            RUN_SAFE(NodeCopy(&CP, node->left));

            curNode->left->right->left->right->left         = CP;
            curNode->left->right->left->right->left->parent = curNode->left->right->left->right;

            CONST(curNode->left->right->left->right->right, 2, curNode->left->right->left->right);

            CONST(curNode->left->right->right, (double)1 / 2, curNode->left->right);

            RUN_SAFE(Diff(CP, &curNode->right));
            
            break;
        }
        default: {
            return UNKNOWN_OP_TYPE;
        }
    }

    *ptrRes = curNode;

    ON_DEBUG(fprintf(stderr, "(Diff): res: %p\n", curNode);)

    return OK;
}

ERROR_STATUSES DiffArccos(Node* node, Node** ptrRes) {
    ON_DEBUG(fprintf(stderr, "(Diff): found arccos!\n");)

    Node* curNode = NULL;

    switch (node->left->nodeType) {
        case CONST: {
            RUN_SAFE(DiffConst(node, ptrRes));
            
            return OK;
        }
        case VAR: {
            MUL(curNode, NULL);

            CONST(curNode->left, -1, curNode);

            RUN_SAFE(DiffArcsin(node, &curNode->right));

            break;
        }
        case OP: {
            MUL(curNode, NULL);

            CONST(curNode->left, -1, curNode);

            RUN_SAFE(DiffArcsin(node, &curNode->right));

            curNode->right->parent = curNode;
            
            break;
        }
        default: {
            return UNKNOWN_OP_TYPE;
        }
    }

    *ptrRes = curNode;

    ON_DEBUG(fprintf(stderr, "(Diff): res: %p\n", curNode);)

    return OK;
}

ERROR_STATUSES DiffArctg(Node* node, Node** ptrRes) {
    ON_DEBUG(fprintf(stderr, "(Diff): found arctg!\n");)

    Node* curNode = NULL;

    switch (node->left->nodeType) {
        case CONST: {
            RUN_SAFE(DiffConst(node, ptrRes));
            
            return OK;
        }
        case VAR:

        case OP: {
            MUL(curNode, NULL);

            DIV(curNode->left, curNode);

            CONST(curNode->left->left, 1, curNode->left);

            ADD(curNode->left->right, curNode->left);

            CONST(curNode->left->right->left, 1, curNode->left->right);

            POW(curNode->left->right->right, curNode->left->right);

            Node* CP = NULL;

            RUN_SAFE(NodeCopy(&CP, node->left));
            
            curNode->left->right->right->left = CP;
            curNode->left->right->right->left->parent = curNode->left->right->right;

            CONST(curNode->left->right->right->right, 2, curNode->left->right->right);

            RUN_SAFE(Diff(CP, &curNode->right));

            break;
        }
        default: {
            return UNKNOWN_OP_TYPE;
        }
    }

    *ptrRes = curNode;

    ON_DEBUG(fprintf(stderr, "(Diff): res: %p\n", curNode);)

    return OK;
}

ERROR_STATUSES DiffArcctg(Node* node, Node** ptrRes) {
    ON_DEBUG(fprintf(stderr, "(Diff): found arcctg!\n");)

    Node* curNode = NULL;

    switch (node->left->nodeType) {
        case CONST: {
            RUN_SAFE(DiffConst(node, ptrRes));
            
            return OK;
        }
        case VAR:

        case OP: {
            MUL(curNode, NULL);

            CONST(curNode->left, -1, curNode);

            RUN_SAFE(DiffArctg(node, &curNode->right));

            curNode->right->parent = curNode;

            break;
        }
        default: {
            return UNKNOWN_OP_TYPE;
        }
    }

    *ptrRes = curNode;

    ON_DEBUG(fprintf(stderr, "(Diff): res: %p\n", curNode);)

    return OK;
}

ERROR_STATUSES DiffSh(Node* node, Node** ptrRes) {
    ON_DEBUG(fprintf(stderr, "(Diff): found sh!\n");)

    Node* curNode = NULL;

    switch (node->left->nodeType) {
        case CONST: {
            RUN_SAFE(DiffConst(node, ptrRes));

            return OK;
        }
        case VAR:

        case OP: {
            MUL(curNode, NULL);

            CH(curNode->left, curNode);

            Node* CP = NULL;

            RUN_SAFE(NodeCopy(&CP, node->left));

            curNode->left->left         = CP;
            curNode->left->left->parent = curNode->left;

            RUN_SAFE(Diff(node->left, &curNode->right));
            
            curNode->right->parent = curNode;

            break;
        }
        default: {
            return UNKNOWN_OP_TYPE;
        }
    }

    *ptrRes = curNode;

    ON_DEBUG(fprintf(stderr, "(Diff): res: %p\n", curNode);)

    return OK;
}

ERROR_STATUSES DiffCh(Node* node, Node** ptrRes) {
    ON_DEBUG(fprintf(stderr, "(Diff): found ch!\n");)

    Node* curNode = NULL;

    switch (node->left->nodeType) {
        case CONST: {
            RUN_SAFE(DiffConst(node, ptrRes));
            
            return OK;
        }
        case VAR:

        case OP: {
            MUL(curNode, NULL);

            SH(curNode->left, curNode);

            Node* CP = NULL;

            RUN_SAFE(NodeCopy(&CP, node->left));

            curNode->left->left         = CP;
            curNode->left->left->parent = curNode->left;

            RUN_SAFE(Diff(node->left, &curNode->right));
            
            curNode->right->parent = curNode;

            break;
        }
        default: {
            return UNKNOWN_OP_TYPE;
        }
    }

    *ptrRes = curNode;

    ON_DEBUG(fprintf(stderr, "(Diff): res: %p\n", curNode);)

    return OK;
}

ERROR_STATUSES DiffTh(Node* node, Node** ptrRes) {
    ON_DEBUG(fprintf(stderr, "(Diff): found th!\n");)

    Node* curNode = NULL;

    switch (node->left->nodeType) {
        case CONST: {
            RUN_SAFE(DiffConst(node, ptrRes));
            
            return OK;
        }
        case VAR:

        case OP: {
            MUL(curNode, NULL);

            DIV(curNode->left, curNode);

            CONST(curNode->left->left, -1, curNode->left);

            POW(curNode->left->right, curNode->left);

            SH(curNode->left->right->left, curNode->left->right);

            Node* CP = NULL;

            RUN_SAFE(NodeCopy(&CP, node->left));

            curNode->left->right->left->left         = CP;
            curNode->left->right->left->left->parent = curNode->left->right->left;

            CONST(curNode->left->right->right, 2, curNode->left->right);

            RUN_SAFE(Diff(CP, &curNode->right));

            break;
        }
        default: {
            return UNKNOWN_OP_TYPE;
        }
    }

    *ptrRes = curNode;

    ON_DEBUG(fprintf(stderr, "(Diff): res: %p\n", curNode);)

    return OK;
}

ERROR_STATUSES FoldConst(Node** ptrNode) {
    ASSERT(ptrNode != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    Node* node = *ptrNode;
    
    if (node == NULL) {
        return OK;
    }

    ON_DEBUG(fprintf(stderr, "(FoldConst): started in ptrNode: %p, node has type: %c, op type: %c, value: %lf, varName: <%s>, left: %p, right: %p\n",
                     ptrNode, node->nodeType, node->opType, node->value, node->varName, node->left, node->right);)

    RUN_SAFE(FoldConst(&node->left));
        
    RUN_SAFE(FoldConst(&node->right));

    Node* curNode = NULL;
    
    bool wasSwapped = false;

    if (node->nodeType == OP) {
        if (node->left  &&  node->left->nodeType == CONST &&
            node->right && node->right->nodeType == CONST) {
            switch (node->opType) {
                case OP_ADD: CONST(curNode, node->left->value + node->right->value, node->parent); break;
                case OP_SUB: CONST(curNode, node->left->value - node->right->value, node->parent); break;

                case OP_MUL: CONST(curNode, node->left->value * node->right->value, node->parent); break;
                case OP_DIV: CONST(curNode, node->left->value / node->right->value, node->parent); break;

                case OP_POW: CONST(curNode, pow(node->left->value, node->right->value), node->parent); break;
                case OP_LOG: CONST(curNode, log(node->right->value) / log(node->left->value), node->parent); break;

                default:
                    return UNKNOWN_BINARY_OP;
            }
        } else if (node->left && node->right && 
                  (node->left->nodeType == CONST || 
                   node->right->nodeType == CONST)) {
            

            if (node->left->nodeType == CONST) {
                SwapChildren(ptrNode);
                wasSwapped   = true;
            }

            if (IsEqual(node->right->value, 0)) {
                switch (node->opType) {
                    case OP_ADD: NODE_COPY(&curNode, node->left); break;
                    case OP_SUB: NODE_COPY(&curNode, node->left); break;

                    case OP_MUL: CONST(curNode, 0, node->parent); break;
                    case OP_DIV: return ZERO_DIVISION_ERROR;
                    
                    case OP_POW: CONST(curNode, 1, node->parent); break;
                    case OP_LOG: return MATH_DOMAIN_ERROR;

                }
            }
            else if (IsEqual(node->right->value, 1)) {
                switch (node->opType) {
                    case OP_MUL: NODE_COPY(&curNode, node->left); break;
                    case OP_DIV: NODE_COPY(&curNode, node->left); break;

                    case OP_POW: NODE_COPY(&curNode, node->left); break;
                }                
            }
            else {
                if (wasSwapped) {
                    SwapChildren(ptrNode);
                }
                return OK; 
            }
        }
    }

    if (wasSwapped) {
        SwapChildren(ptrNode);
    }
    
    if (curNode) {
        ERROR_STATUSES NodeReplaceErrorStatus = NodeReplace(ptrNode, curNode);

        ASSERT(NodeReplaceErrorStatus == OK, GetErrorString(NodeReplaceErrorStatus), 
               NodeReplaceErrorStatus);
    }
    
    ON_DEBUG(fprintf(stderr, "(FoldConst): ended in ptrNode: %p\n", ptrNode);)

    return OK;
}  

ERROR_STATUSES StartUserCycle() {
    Tree tree = {};

    LoadTree(&tree);

    Tree diffTree = {};
    RUN_SAFE(TreeInit(&diffTree));

    printf("Будь как дома путник, я ни в чём не откажу!\n");
    printf("Как взять производную, коль желаешь расскажу!\n");
    printf("Сколько раз спрашивать меня будешь?\n");

    int nQueries = 0;

    if (!scanf("%d", &nQueries) || nQueries <= 0) {
        printf("Ты не так ввёл число, пока\n");
        return OK;
    }

    ON_DEBUG(fprintf(stderr, "nQueries: %i\n", nQueries));

    char* inputLine = (char*)calloc(MaxInputLineSize, sizeof(*inputLine));

    ASSERT(inputLine != NULL, GetErrorString(NOT_ENOUGH_MEMORY), NOT_ENOUGH_MEMORY);

    size_t inputLineSize = MaxInputLineSize;
    size_t inputLineInd  = getline(&inputLine, &inputLineSize, stdin); // сброс \n при вводе числа запросов

    for (int i = 0; i < nQueries; i++) {
        printf("Что желаешь?\n");
        printf("[В]зять производную, [Н]ачертить график\n");

        ClearLine(inputLine);
        inputLineInd = 0;

        if ((inputLineInd = getline(&inputLine, &inputLineSize, stdin)) == -1) {
            printf("Ты не так ввёл символ, пока\n");
            return DIFF_MENU_INPUT_ERROR;
        } 

        CropLastChar(inputLine, &inputLineInd);

        ON_DEBUG(fprintf(stderr, "string after cropping: <%s>\n", inputLine);)

        if (strcmp(inputLine, "В") == 0) {
            GetNDerivative(&tree, &diffTree);

            RUN_SAFE(TreeTexDump(&diffTree));
        }
        else if (strcmp(inputLine, "Н") == 0) {
            printf("Что чертим?\n");
            printf("[И]сходная функция, [П]роизводная, [Т]ейлор, [В]сё вышеперечисленное\n");
            
            ClearLine(inputLine);
            inputLineInd = 0;
            
            if ((inputLineInd = getline(&inputLine, &inputLineSize, stdin)) == -1) {
                printf("Ты не так ввёл символ, пока\n");
                return DIFF_MENU_INPUT_ERROR;
            }

            CropLastChar(inputLine, &inputLineInd);

            if (strcmp(inputLine, "И") == 0) {
                RUN_SAFE(Sketch(&tree, 0, 2, 0.001, "Current function"));
            } 
            else if (strcmp(inputLine, "П") == 0) {
                RUN_SAFE(GetNDerivative(&tree, &diffTree));

                RUN_SAFE(Sketch(&diffTree, 0, 2, 0.001, "Derivative"));
            } 
            else if (strcmp(inputLine, "Т") == 0) {
                RUN_SAFE(GetTaylor(&tree, &diffTree, 1));

                RUN_SAFE(Sketch(&diffTree, 0, 2, 0.001, "Taylor"));
            } 
            else if (strcmp(inputLine, "В") == 0) {
                RUN_SAFE(Sketch(&tree, 0, 2, 0.01,    "Current function"));
                
                RUN_SAFE(GetNDerivative(&tree, &diffTree));
                RUN_SAFE(Sketch(&diffTree, 0, 2, 0.001, "Derivative"));

                RUN_SAFE(GetTaylor(&tree, &diffTree, 1));
                RUN_SAFE(Sketch(&diffTree, 0, 2, 0.001, "Taylor"));
            }
            else {
                return DIFF_MENU_INPUT_ERROR;
            }
        }
        else {
            printf("Введена неизвестная опция... Не зли меня...\n");
        }
    }

    RUN_SAFE(TreeDestroy(&tree));
    RUN_SAFE(TreeDestroy(&diffTree));

    return OK;
}

bool IsEqual(double val1, double val2) {
    return fabs(val1 - val2) < eps;
}

ERROR_STATUSES GetNDerivative(Tree* ptrTree, Tree* ptrRes) {    
    int nDiff = 0;
    
    ON_DEBUG(fprintf(stderr, "(GetNDerivative): started \n");)

    printf("Введите порядок производной: ");

    if (!scanf("%i", &nDiff)) {
        printf("Ты не так ввёл число, пока\n");
        return DIFF_INPUT_ERROR;
    }

    if (nDiff == 0) {
        *ptrRes = *ptrTree;
        return OK; 
    }

    Tree diffTree = {};
    RUN_SAFE(TreeInit(&diffTree));


    RUN_SAFE(Diff(ptrTree->root, &(diffTree.root)));            

    for (int i = 1; i < nDiff; i++) {
        RUN_SAFE(Diff(diffTree.root, &(diffTree.root)));            
    }

    RUN_SAFE(FoldConst(&diffTree.root));

    *ptrRes = diffTree; 

    return OK;
}

ERROR_STATUSES GetTaylor(Tree* ptrTree, Tree* ptrRes, double x0) {
    ERROR_STATUSES NodeCreateErrorStatus = OK;

    int nTaylor = 0;
    
    printf("Введите степень разложения: ");

    if (!scanf("%i", &nTaylor)) {
        printf("Ты не так ввёл число, пока\n");
        return DIFF_INPUT_ERROR;
    }

    Tree diffTree = {};
    RUN_SAFE(TreeInit(&diffTree));

    Tree resTree = {};
    RUN_SAFE(TreeInit(&resTree));

    Node* curNode = NULL;

    ADD(curNode, NULL);

    resTree.root = curNode;

    double y = 0, fact = 1;

    Calculate(ptrTree->root, x0, &y);
    CONST(curNode->left, y, curNode);
    
    Diff(ptrTree->root, &diffTree.root);
    
    ON_DEBUG(fprintf(stderr, "(GetTaylor): nTaylor %i, curNode: %p, left: %p, right: %p\n",
                    nTaylor, curNode, curNode->left, curNode->right));

    for (int i = 1; i < nTaylor; i++) {
        ADD(curNode->right, curNode);

        ON_DEBUG(fprintf(stderr, "(GetTaylor) curNode: %p, left: %p, right: %p\n",
                                  curNode, curNode->left, curNode->right));
        
        curNode = curNode->right;
        
        // exit(0);
        MUL(curNode->left, curNode);

        Calculate(diffTree.root, x0, &y);

        CONST(curNode->left->left, y, curNode->left);

        DIV(curNode->left->right, curNode->left);

        POW(curNode->left->right->left, curNode->left->right);

        SUB(curNode->left->right->left->left, curNode->left->right->left);

        VAR(curNode->left->right->left->left->left, "x", curNode->left->right->left->left);

        CONST(curNode->left->right->left->left->right, x0, curNode->left->right->left->left);

        CONST(curNode->left->right->left->right, i, curNode->left->right->left);

        fact *= i;

        CONST(curNode->left->right->right, fact, curNode->left->right);

        Diff(diffTree.root, &diffTree.root);
    }

    CONST(curNode->right, 0, curNode);

    *ptrRes = resTree;

    fprintf(stderr, "(GetTaylor): resTree.root: %p, left: %p, right: %p\n",
         resTree.root, resTree.root->left, resTree.root->right);

    return OK;
}
