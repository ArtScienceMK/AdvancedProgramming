#ifndef _TREE_H
#define _TREE_H

typedef double TreeElement_t;

enum NODE_TYPES {
    EMPTY_NODE = 0,
    OP         = 1,
    CONST      = 2,
    VAR        = 3,
};

enum OP_TYPES {
    EMPTY_OP = '0',
    OP_ADD      = '+',
    OP_SUB      = '-',
    OP_MUL      = '*',
    OP_DIV      = '/',
    OP_POW      = '^',
    OP_LOG      = 'L',
    OP_SIN      = 'S',
    OP_COS      = 'C',
    OP_TG       = 'T',
    OP_CTG      = 'G',
    OP_ARCSIN   = 's',
    OP_ARCCOS   = 'c',
    OP_ARCTG    = 't',
    OP_ARCCTG   = 'g',
    OP_SH       = 'H',
    OP_CH       = 'J',
    OP_TH       = 'K',
};

enum EXTENSIONS {
    NONE = 0,
    PNG  = 1,
    TEX  = 2,
}; 

struct Node {
    NODE_TYPES nodeType;
    OP_TYPES   opType;
    double value;
    char* varName;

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
ERROR_STATUSES RecNodeVizDump(  Node* ptrNode, char* buffer, size_t* ptrBufferInd, char* curLine);

ERROR_STATUSES GenerateDotFile(Tree* ptrTree, char** ptrBuffer, size_t* ptrBufferSize);
ERROR_STATUSES GenerateTexFile(Tree* ptrTree, char** ptrBuffer, size_t* ptrBufferSize);
ERROR_STATUSES GenerateDumpFilename(char** ptrFilename, EXTENSIONS extension);

ERROR_STATUSES GenerateTreeFile(Tree* ptrTree, char** ptrBuffer, size_t* ptrBufferSize);
ERROR_STATUSES SaveTree(        Tree* ptrTree);
ERROR_STATUSES LoadTree(        Tree* ptrTree);

ERROR_STATUSES ReadFile(const char* filename, char** ptrBuffer, size_t* ptrBufferSize);
ERROR_STATUSES ReadFileReady(const char* filename, char*  buffer,    size_t* ptrBufferSize);

ERROR_STATUSES GetFileSize(int fileDesc, size_t* ptrFileSize);

ERROR_STATUSES CropLastChar(char* curLine, size_t* ptrCurLineInd);

ERROR_STATUSES PrintOpType(OP_TYPES opType,     char** ptrBuffer, size_t* ptrBufferSize);
ERROR_STATUSES PrintDouble(double value, char** ptrBuffer, size_t* ptrBufferSize);

ERROR_STATUSES NodeCopy(   Node** ptrRes, Node* node);

ERROR_STATUSES NodeReplace(Node** dest, Node* src);

ERROR_STATUSES SwapChildren(Node** node);

ERROR_STATUSES TreeTexDump(     Tree* ptrTree);
ERROR_STATUSES RecNodeTexDump(Node* ptrNode, char* buffer, size_t* ptrBufferInd, char* curLine);

ERROR_STATUSES Sketch(Tree* ptrTree, double xL, double xR, double step, const char* title);
ERROR_STATUSES GenerateGraphicFile(Tree* ptrTree, char** ptrBuffer, size_t* ptrBufferSize,
                                   double xL, double xR, double step);

ERROR_STATUSES GetGraphicPoints(Node* node, char* buffer, size_t* ptrBufferSize, 
                                char* curLine, double xL, double xR, double step);
ERROR_STATUSES Calculate(Node* node, double x, double* ptrY);

#endif /*  TREE_H  */