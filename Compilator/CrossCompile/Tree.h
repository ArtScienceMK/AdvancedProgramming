#ifndef _TREE_H
#define _TREE_H

#include "MyError.h"

typedef int TreeElement_t;

enum NODE_TYPES {
    EMPTY_NODE = 0,
    OP         = 1,
    CONST      = 2,
    VAR        = 3,
};

enum OP_TYPES {
    EMPTY_OP      = '0',
    OP_ADD        = '+',
    OP_SUB        = '-',
    OP_MUL        = '*',
    OP_DIV        = '/',
    OP_POW        = '^',
    OP_SQRT       = 'k',
    OP_LOG        = 'L',
    OP_SIN        = 'S',
    OP_COS        = 'C',
    OP_TG         = 'T',
    OP_CTG        = 'G',
    OP_ARCSIN     = 's',
    OP_ARCCOS     = 'c',
    OP_ARCTG      = 't',
    OP_ARCCTG     = 'g',
    OP_SH         = 'H',
    OP_CH         = 'J',
    OP_TH         = 'K',
    OP_OP_C_BRACE = '(',
    OP_CL_C_BRACE = ')',
    OP_OP_S_BRACE = '[',
    OP_CL_S_BRACE = ']',
    OP_OP_F_BRACE = '{',
    OP_CL_F_BRACE = '}',
    OP_ASS        = '=',
    OP_SEP        = ';',
    OP_IF         = 'I',
    OP_OP         = 'P',
    OP_BLK        = 'B',
    OP_WHILE      = 'w',
    OP_F_DEF      = 'd',
    OP_PARAM      = 'p',
    OP_FUNC       = 'f',
    OP_F_CALL     = 'z',
    OP_IN         = 'h',
    OP_OUT        = 'O',
    OP_RET        = 'R',
};

enum EXTENSIONS {
    NONE = 0,
    PNG  = 1,
    TEX  = 2,
}; 

struct Node { 
    NODE_TYPES    nodeType;
    OP_TYPES      opType;
    TreeElement_t value;
    char*         varName;

    Node* left;
    Node* right;
    Node* parent;
};

struct Tree {
    int size;
    Node* root;
};

ERROR_STATUSES TreeInit(      Tree* ptrTree);
ERROR_STATUSES TreeDestroy(   Tree* ptrTree);
ERROR_STATUSES RecNodeDestroy(Node* ptrNode);

ERROR_STATUSES TreeInsert    (Tree* ptrTree, TreeElement_t value);
ERROR_STATUSES NodeInsert    (Node* ptrNode, TreeElement_t value);

ERROR_STATUSES NodeAdd      (Node* ptrParent, bool isLeftSon  );
ERROR_STATUSES NodeCreate   (Node** ptrRes, NODE_TYPES _nodeType, OP_TYPES _opType, TreeElement_t _value, char* _varName, 
                             Node* _left, Node* _right, Node* _parent);

ERROR_STATUSES TreeVerify(   Tree* ptrTree);
ERROR_STATUSES RecNodeVerify(Node* ptrNode);
ERROR_STATUSES NodeVerify(   Node* ptrNode);

ERROR_STATUSES TreeDump(     Tree* ptrTree);
ERROR_STATUSES RecNodeDump(  Node* ptrNode);

ERROR_STATUSES TreePrint(           Tree* ptrTree);
ERROR_STATUSES RecNodePrint(        Node* ptrNode);
ERROR_STATUSES RecNodePrintToLine(Node* ptrNode, char* curLine, size_t* ptrCurLineInd);

ERROR_STATUSES TreeVizDump(     Tree* ptrTree);
ERROR_STATUSES RecNodeVizDump(  Node* ptrNode, char* buffer, size_t* ptrBufferInd,
                                char* curLine, size_t* ptrCurLineInd);

ERROR_STATUSES GenerateDotFile(Tree* ptrTree, char** ptrBuffer, size_t* ptrBufferSize);
ERROR_STATUSES TreeDumpBuf(Tree* ptrTree, char** ptrBuffer, size_t* ptrBufferSize, char* curLine);
ERROR_STATUSES GenerateDumpFilename(char** ptrFilename, EXTENSIONS extension);

ERROR_STATUSES GenerateTreeFile(Tree* ptrTree, char** ptrBuffer, size_t* ptrBufferSize);
ERROR_STATUSES SaveTree(        Tree* ptrTree);
ERROR_STATUSES LoadTree(        Tree* ptrTree);

ERROR_STATUSES ReadFile(const char* filename, char** ptrBuffer, size_t* ptrBufferSize);
ERROR_STATUSES ReadFileReady(const char* filename, char*  buffer,    size_t* ptrBufferSize);

ERROR_STATUSES GetFileSize(int fileDesc, size_t* ptrFileSize);

ERROR_STATUSES CropLastChar(char* curLine, size_t* ptrCurLineInd);

ERROR_STATUSES PrintOpType(OP_TYPES opType,     char* buffer, size_t* ptrBufferSize);
ERROR_STATUSES PrintDouble(double value, char* buffer, size_t* ptrBufferSize);

ERROR_STATUSES PrintInt(int value, char* buffer, size_t* ptrBufferSize);

ERROR_STATUSES NodeCopy(   Node** ptrRes, Node* node);

ERROR_STATUSES NodeReplace(Node** dest, Node* src);

ERROR_STATUSES SwapChildren(Node** node);

ERROR_STATUSES TreeTexDump(     Tree* ptrTree);
ERROR_STATUSES RecNodeTexDump(Node* ptrNode, char* buffer, size_t* ptrBufferInd,
                              char* curLine, size_t* ptrCurLineInd);

ERROR_STATUSES Sketch(Tree* ptrTree, double xL, double xR, double step, const char* filename);
ERROR_STATUSES GenerateGraphicFile(Tree* ptrTree, char** ptrBuffer, size_t* ptrBufferSize,
                                   double xL, double xR, double step);

ERROR_STATUSES GetGraphicPoints(Node* node, char* buffer, size_t* ptrBufferSize, 
                                char* curLine, double xL, double xR, double step);
ERROR_STATUSES Calculate(Node* node, double x, double* ptrY);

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

bool IsEqual(double val1, double val2);

ERROR_STATUSES GenerateIntroduction(char* buffer, size_t* ptrBufferInd);
ERROR_STATUSES GenerateDerivative  (char* buffer, size_t* ptrBufferInd, char* curLine, Tree* from, Tree* to);
ERROR_STATUSES GenerateGraphicReport     (char* buffer, size_t* ptrBufferInd, Tree* ptrTree);
ERROR_STATUSES GetTaylor(Tree* ptrTree, Tree* ptrRes, double x0, int nTaylor);
ERROR_STATUSES GetImage(void);

#endif /*  TREE_H  */