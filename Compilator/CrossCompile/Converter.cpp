#include <stdio.h>
#include "save_tree.h"
#include "Tree.h"
#include "MyAssert.h"

#define RUN_SAFE(...) do {ERROR_STATUSES ErrorStatusMacros = (__VA_ARGS__);\
                    ASSERT(ErrorStatusMacros == OK, GetErrorString(ErrorStatusMacros), ErrorStatusMacros);}while (0);

#define CHECK_PTR(ptr) ASSERT(ptr, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

const char* InFilename  = "fib.txt";
const char* OutFilename = "data.trq"; 

const char* HisMainName = "main";
const char* MyMainName  = "главный";

ERROR_STATUSES ConvNode(Node** myNode, HNode* hNode);

ERROR_STATUSES ConvValue(Node** myNode, HNode* hNode);
ERROR_STATUSES ConvVar  (Node** myNode, HNode* hNode);
ERROR_STATUSES ConvOp   (Node** myNode, HNode* hNode);


ERROR_STATUSES ConvCommon(Node** myNode, HNode* hNode, NODE_TYPES nodeType, OP_TYPES opType);
ERROR_STATUSES ConvDecl  (Node** myNode, HNode* hNode);

ERROR_STATUSES ConvFunc  (Node** myNode, HNode* hNode);
ERROR_STATUSES ConvFCall (Node** myNode, HNode* hNode);

ERROR_STATUSES LogHNode(HNode* HNode);

ERROR_STATUSES ConvIn    (Node** myNode, HNode* hNode);

int main() {
    struct bin_tree tree = {};
    InitTree(&tree);

    VarTable vt = {};
    VarTableInit(&vt);
    
    FuncTable ft = {};
    FuncTableInit(&ft);
    
    LoadTreeFromFile(&tree, &vt, &ft, InFilename);

    Tree myTree = {};
    TreeInit(&myTree);

    ConvNode(&(myTree.root), tree.root);

    TreeVizDump(&myTree);
    // TreeDump(&tree, "message", NO_VIEW);
    
    SaveTree(&myTree);

    TreeDestroy(&myTree);

    DestroyTree(&tree);
    // exit(0);
    // TreeDump(&tree, "", NO_VIEW);

    return 0;
}

ERROR_STATUSES ConvNode(Node** myNode, HNode* hNode) {
    CHECK_PTR(myNode);
    CHECK_PTR(hNode);

    fprintf(stderr, "ConvNode started: %p\n", hNode);
    LogHNode(hNode);

    switch (hNode->type) {
        case TYPE_VAL:    ConvValue(myNode, hNode); break;
        case TYPE_VAR:    ConvVar(myNode, hNode); break;
        case TYPE_OP:     ConvOp(myNode, hNode); break;
        case TYPE_ASSIGN: ConvCommon(myNode, hNode, OP, OP_ASS     ); break;
        case TYPE_IF:     ConvCommon(myNode, hNode, OP,    OP_IF   ); break;
        case TYPE_WHILE:  ConvCommon(myNode, hNode, OP, OP_WHILE ); break;
        case TYPE_DECL:   ConvDecl(myNode, hNode);                  break;
        case TYPE_BLOCK:  ConvCommon(myNode, hNode, OP, OP_OP);     break;
        case TYPE_PRINT:  ConvCommon(myNode, hNode, OP, OP_OUT);     break;
        case TYPE_INPUT:  ConvIn(myNode, hNode);                   break;
        case TYPE_FUNC:   ConvFunc(myNode, hNode);                 break;
        case TYPE_CALL:   ConvFCall(myNode, hNode);                break;
        case TYPE_RETURN: ConvCommon(myNode, hNode, OP, OP_RET);   break;
    }

    fprintf(stderr, "ConvNode ended: %p\n", hNode);

    return OK;
}

ERROR_STATUSES ConvValue(Node** myNode, HNode* hNode) {
    CHECK_PTR(myNode);
    CHECK_PTR(hNode);

    fprintf(stderr, "ConvValue started: %p\n", hNode);
    LogHNode(hNode);

    int val = hNode->atom.value.num;

    Node* curNode = NULL;

    RUN_SAFE(NodeCreate(&curNode, CONST, EMPTY_OP, val, NULL, NULL, NULL, NULL));

    fprintf(stderr, "ConvValue ended: %p\n", hNode);

    *myNode = curNode;
    return OK;
}

ERROR_STATUSES ConvVar(Node** myNode, HNode* hNode) {
    CHECK_PTR(myNode);
    CHECK_PTR(hNode);

    fprintf(stderr, "ConvVar started: %p\n", hNode);
    LogHNode(hNode);

    char* varName = hNode->atom.value.var_name;

    CHECK_PTR(varName);

    Node* curNode = NULL;

    RUN_SAFE(NodeCreate(&curNode, VAR, EMPTY_OP, 0, varName, NULL, NULL, NULL));

    fprintf(stderr, "ConvVar ended: %p\n", hNode);

    *myNode = curNode;

    return OK;
}

ERROR_STATUSES ConvOp(Node** myNode, HNode* hNode) {
    CHECK_PTR(myNode);
    CHECK_PTR(hNode);
    
    fprintf(stderr, "ConvOp started: %p\n", hNode);
    LogHNode(hNode);

    Node* curNode = NULL;

    OP_TYPES opType = EMPTY_OP;

    switch (hNode->atom.value.HOP_code) {
        case HOP_UNKNOWN: opType = EMPTY_OP; break;
        case HOP_ADD:     opType = OP_ADD; break;
        case HOP_SUB:     opType = OP_SUB; break;
        case HOP_MUL:     opType = OP_MUL; break;
        case HOP_DIV:     opType = OP_DIV; break;
        case HOP_ASSIGN:  opType = OP_ASS; break;
        case HOP_SQRT:    opType = OP_SQRT; break;
    }

    fprintf(stderr, "Converted to %c op\n", opType);

    RUN_SAFE(NodeCreate(&curNode, OP, opType, 0, NULL, NULL, NULL, NULL));
    
    if (hNode->left) {
        RUN_SAFE(ConvNode(&(curNode->left), hNode->left));
    }
    
    if (hNode->right) {
        RUN_SAFE(ConvNode(&(curNode->right), hNode->right));
    }

    if (hNode->type == TYPE_BLOCK) {
        fprintf(stderr, "Found BLOCK node!\n");
    }

    if (hNode->next) {
        fprintf(stderr, "Found next node!\n");
        Node* leftSon = curNode;

        curNode = curNode->parent;
        

        RUN_SAFE(NodeCreate(&curNode, OP, OP_OP, 0, NULL, leftSon, NULL, NULL));

        curNode->left->parent = curNode;

        RUN_SAFE(ConvNode(&(curNode->right), hNode->next));
    }

    *myNode = curNode;

    fprintf(stderr, "ConvOp ended: %p\n", hNode);

    return OK;
}


ERROR_STATUSES ConvCommon(Node** myNode, HNode* hNode, NODE_TYPES nodeType, OP_TYPES opType) {
    CHECK_PTR(myNode);
    CHECK_PTR(hNode);
    
    fprintf(stderr, "ConvCommon started: %p\n", hNode);
    LogHNode(hNode);

    Node* curNode = NULL;

    RUN_SAFE(NodeCreate(&curNode, nodeType, opType, 0, NULL, NULL, NULL, NULL));
    
    if (hNode->left) {
        RUN_SAFE(ConvNode(&(curNode->left), hNode->left));
    }
    
    if (hNode->right) {
        RUN_SAFE(ConvNode(&(curNode->right), hNode->right));
    }

    if (hNode->type == TYPE_BLOCK) {
        fprintf(stderr, "Found BLOCK node!\n");
    }

    if (hNode->next) {
        fprintf(stderr, "Found next node!\n");
        Node* leftSon = curNode;

        curNode = curNode->parent;
        

        RUN_SAFE(NodeCreate(&curNode, OP, OP_OP, 0, NULL, leftSon, NULL, NULL));

        curNode->left->parent = curNode;

        RUN_SAFE(ConvNode(&(curNode->right), hNode->next));
    }

    *myNode = curNode;

    fprintf(stderr, "ConvCommon ended: %p\n", hNode);

    return OK;
}

ERROR_STATUSES ConvDecl(Node** myNode, HNode* hNode) {
    CHECK_PTR(myNode);
    CHECK_PTR(hNode);

    fprintf(stderr, "ConvDecl started: %p\n", hNode);
    LogHNode(hNode);

    char* varName = hNode->atom.value.var_name;

    CHECK_PTR(varName);

    Node* curNode = NULL;

    RUN_SAFE(NodeCreate(&curNode, OP, OP_ASS, 0, NULL, NULL, NULL, NULL));

    RUN_SAFE(NodeCreate(&(curNode->left), VAR, EMPTY_OP, 0, varName, NULL, NULL, curNode));

    if (hNode->left) {
        RUN_SAFE(ConvNode(&(curNode->right), hNode->left));
    } else {
        RUN_SAFE(NodeCreate(&(curNode->right), CONST, EMPTY_OP, 0, NULL, NULL, NULL, curNode));

        curNode->right->parent = curNode;
    }

    if (hNode->next) {
        fprintf(stderr, "Found next node!\n");
        Node* leftSon = curNode;

        curNode = curNode->parent;
        

        RUN_SAFE(NodeCreate(&curNode, OP, OP_OP, 0, NULL, leftSon, NULL, NULL));

        curNode->left->parent = curNode;

        RUN_SAFE(ConvNode(&(curNode->right), hNode->next));
    }

    fprintf(stderr, "ConvDecl ended: %p\n", hNode);

    *myNode = curNode;

    return OK;
}

ERROR_STATUSES ConvFunc(Node** myNode, HNode* hNode) {
    CHECK_PTR(myNode);
    CHECK_PTR(hNode);

    fprintf(stderr, "ConvFunc started: %p\n", hNode);
    LogHNode(hNode);

    char* funcName = hNode->atom.value.var_name;
    CHECK_PTR(funcName);

    if (strcmp(funcName, HisMainName) == 0) {
        funcName = strdup(MyMainName);
    }

    fprintf(stderr, "funcName: <%s>\n", funcName);

    Node* curNode = NULL;

    RUN_SAFE(NodeCreate(&curNode, OP, OP_FUNC, 0, NULL, NULL, NULL, NULL));

    RUN_SAFE(NodeCreate(&(curNode->left), OP, OP_F_DEF, 0, NULL, NULL, NULL, curNode));

    curNode = curNode->left;

    RUN_SAFE(NodeCreate(&(curNode->left), VAR, EMPTY_OP, 0, funcName, NULL, NULL, curNode));


    if (hNode->left) {
        RUN_SAFE(NodeCreate(&(curNode->right), OP, OP_PARAM, 0, NULL, NULL, NULL, curNode));

        curNode = curNode->right;

        RUN_SAFE(ConvVar(&(curNode->left), hNode->left));

        curNode = curNode->parent;
    }

    curNode = curNode->parent;

    if (hNode->right) {
        RUN_SAFE(ConvNode(&(curNode->right), hNode->right));
    }

    Node* leftSon = curNode;

    curNode = curNode->parent;

    RUN_SAFE(NodeCreate(&curNode, OP, OP_OP, 0, NULL, leftSon, NULL, NULL));

    curNode->left->parent = curNode;

    leftSon = curNode;

    curNode = curNode->parent;

    RUN_SAFE(NodeCreate(&curNode, OP, OP_BLK, 0, NULL, leftSon, NULL, NULL));

    curNode->left->parent = curNode;
    
    if (hNode->next) {
        fprintf(stderr, "Found next node!\n");

        RUN_SAFE(ConvNode(&(curNode->right), hNode->next));

    }

    fprintf(stderr, "ConvFunc ended: %p\n", hNode);

    *myNode = curNode;

    return OK;
}

ERROR_STATUSES ConvFCall(Node** myNode, HNode* hNode) {
    CHECK_PTR(myNode);
    CHECK_PTR(hNode);

    fprintf(stderr, "ConvFCall started: %p\n", hNode);

    char* funcName = hNode->atom.value.var_name;

    CHECK_PTR(funcName);

    Node* curNode = NULL;

    RUN_SAFE(NodeCreate(&curNode, OP, OP_F_CALL, 0, NULL, NULL, NULL, NULL));

    RUN_SAFE(NodeCreate(&(curNode->left), VAR, EMPTY_OP, 0, funcName, NULL, NULL, curNode));

    RUN_SAFE(ConvNode(&(curNode->right), hNode->left));
    
    fprintf(stderr, "ConvFCall ended: %p\n", hNode);

    *myNode = curNode;

    return OK;
}

ERROR_STATUSES LogHNode(HNode* HNode) {
    if (!HNode) {
        fprintf(stderr, "LogHNode: out of range!\n");
        return OK;
    }
    fprintf(stderr, "LogHNode: (%p), type: %i, left: %p, right: %p, next: %p \n", 
            HNode, HNode->type, HNode->left, HNode->right, HNode->next);

    return OK;
}

ERROR_STATUSES ConvIn(Node** myNode, HNode* hNode) {
    CHECK_PTR(myNode);
    CHECK_PTR(hNode);

    fprintf(stderr, "ConvIn started: %p\n", hNode);
    LogHNode(hNode);

    char* varName = hNode->atom.value.var_name;

    CHECK_PTR(varName);

    Node* curNode = NULL;

    RUN_SAFE(NodeCreate(&curNode, OP, OP_IN, 0, NULL, NULL, NULL, NULL));

    RUN_SAFE(NodeCreate(&(curNode->left), VAR, EMPTY_OP, 0, varName, NULL, NULL, curNode));

    curNode->left->parent = curNode;

    if (hNode->next) {
        Node* leftSon = curNode;

        curNode = curNode->parent;

        RUN_SAFE(NodeCreate(&curNode, OP, OP_OP, 0, NULL, leftSon, NULL, NULL));

        RUN_SAFE(ConvNode(&(curNode->right), hNode->next));
    }

    fprintf(stderr, "ConvIn ended: %p\n", hNode);

    *myNode = curNode;

    return OK;
}
