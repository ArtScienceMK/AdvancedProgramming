#ifdef DEBUG

#define ON_DEBUG(...)  __VA_ARGS__

#else

#define ON_DEBUG(...)

#endif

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
#include <ctype.h>
#include <sys/stat.h>
    
#include "MyError.h"
#include "MyAssert.h"
#include "Tree.h"
#include "Lib.h"

#define ADD_LINE(buffer, ptrBufferInd, curLine) RUN_SAFE(AddLine(buffer, ptrBufferInd, curLine));

#define ADD_LINE_CLEAN(buffer, ptrBufferInd, curLine, ptrCurLineInd) RUN_SAFE(AddLineClean(buffer, ptrBufferInd, curLine, ptrCurLineInd));

int DUMP_CNT = 1;

const double e   = exp(1);

const double eps = 1e-5;

const int MaxFilenameLen     = 30;
const int MaxNumberLineSize  = 3;
const int MaxUnicodeLineSize = 100;

const char* VizDumpFilename  =  "Dump";
const char* VizDumpExtension = ".png";

const char* DotFilename      = "dot.txt";
const int   DotFileSize      = 20000;
const int MaxDotLineSize     = 300;

const char* TreeFilename     = "data.trq";
const char* TreeSaveFilename = "dataSave.trq";

const int TreeFileSize       = 20000;
const int MaxTreeLineSize    = 200;

const char* TexSrcFilename   = "TreeTexSrc.tex";

const char* TexDumpFilename  = "TreeTexDump";
const char* TexDumpExtension = ".tex";

const int   TexFileSize      = 40000;
const int MaxTexLineSize     = 300;

const char* DatFilename      = "GraphicData.dat";
const int   DatFileSize      = 50000;
const int MaxDatLineSize     = 300;

const int MaxObjectLineSize  = 30;
const int MaxDefLineSize     = 600;
const int MaxTraitsCnt       = 50;

const int MaxOpLineSize      = 10;

const int MaxConstLineSize   = 10;

const char* DotFileTemplate = "digraph G{\n\trankdir=TB;\n\tnode[color=\"#000000\", style=filled, fillcolor=\"#00ff88\", fontsize=14, shape=\"Mrecord\"];\n";
const char* TexFileTemplate = "TexHeader.tex";

const char* DotSystemCallTemplate = "dot dot.txt -Tpng -o ";
const char* TexSystemCallTemplate = "pdflatex -jobname=";
const char* PlotSystemCallLine   = "gnuplot -e \"set autoscale; set term pngcairo; set output 'graphic.png';\
                                    plot 'GraphicDataF.dat' using 1:2 title 'function'          with lines,\
                                         'GraphicDataD.dat' using 1:2 title 'derivative'        with lines,\
                                         'GraphicDataT.dat' using 1:2 title 'Taylor polynomial' with lines,\"\n";

const char* CommentsArr[] = {"Несложно заметить, что производная\n", "Очевидно, производная\n", 
                             "Проделаем эти несложные вычисления для получения производной\n", "Заметим, что производная\n"}; 
// int main() {    
//     StartUserCycle();

//     return 0;
// }


ERROR_STATUSES TreeInit(Tree* ptrTree) {
    ASSERT(ptrTree->size == 0   , GetErrorString(BAD_CLEAR_INIT), BAD_CLEAR_INIT);
    ASSERT(ptrTree->root == NULL, GetErrorString(BAD_CLEAR_INIT), BAD_CLEAR_INIT);

    ptrTree->size = 1;
    ptrTree->root = (Node*)calloc(1, sizeof(*(ptrTree->root)));

    ASSERT(ptrTree->root != NULL, GetErrorString(NOT_ENOUGH_MEMORY), NOT_ENOUGH_MEMORY);

    ASSERT(ptrTree->root != NULL, GetErrorString(NOT_ENOUGH_MEMORY), NOT_ENOUGH_MEMORY);


    ptrTree->root->parent = ptrTree->root;  // Корень - сам себе родитель (BUG)
    
    return OK;
}   

ERROR_STATUSES TreeDestroy(Tree* ptrTree) {
    ASSERT(ptrTree != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    RUN_SAFE(RecNodeDestroy(ptrTree->root));

    //  Как освобождать указатель на дерево, не трогая  root??? Только кастомная обертка на free??
    
    return OK;
}

ERROR_STATUSES RecNodeDestroy(Node* ptrNode) {
    ASSERT(ptrNode != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    if (ptrNode->left != NULL) {
        RecNodeDestroy(ptrNode->left);
    }
    if (ptrNode->right != NULL) {
        RecNodeDestroy(ptrNode->right);
    }

    free(ptrNode);

    return OK;
}

ERROR_STATUSES TreeInsert(Tree* ptrTree, TreeElement_t value) {
    ASSERT(ptrTree != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    RUN_SAFE(NodeInsert(ptrTree->root, value));

    ptrTree->size = ptrTree->size + 1;

    return OK;
}

ERROR_STATUSES NodeInsert(Node* ptrNode, TreeElement_t value) {
    
    RUN_SAFE(NodeVerify(ptrNode));

    bool isLeftSon = false;
    
    while (!(ptrNode->left == NULL && ptrNode->right == NULL)) {        
        if (value < ptrNode->value) {
            isLeftSon = true;
            ptrNode = ptrNode->left;
        } else {
            isLeftSon = false;
            ptrNode = ptrNode->right;
        }
    }

    fprintf(stderr, "(NodeInsert): ptrNode: %p\n", ptrNode);

    RUN_SAFE(NodeAdd(ptrNode, isLeftSon));

    if (isLeftSon) {
        ptrNode->left->value = value;
    } else {
        ptrNode->right->value = value;
    }

    return OK;
}

ERROR_STATUSES NodeAdd(Node* ptrParent, bool isLeftSon) {

    RUN_SAFE(NodeVerify(ptrParent));

    Node* ptrNode = NULL;

    RUN_SAFE(NodeCreate(&ptrNode, EMPTY_NODE, EMPTY_OP, NAN, NULL, NULL, NULL, ptrParent));

    if (isLeftSon) {
        ptrParent->left = ptrNode;
    } else {
        ptrParent->right = ptrNode;
    }

    fprintf(stderr, "(NodeAdd): added ptrNode: %p, has parent: %p\n", ptrNode, ptrParent);
    fprintf(stderr, "(NodeAdd): isLeftSon: %i\n", isLeftSon);

    return OK;
}

ERROR_STATUSES NodeCreate(Node** ptrRes, NODE_TYPES _nodeType, OP_TYPES _opType, TreeElement_t _value, char* _varName, 
                          Node* _left, Node* _right, Node* _parent) {
    ASSERT(ptrRes != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    
    Node* curNode = (Node*) calloc(1, sizeof(*curNode));

    ASSERT(curNode != NULL, GetErrorString(NOT_ENOUGH_MEMORY), NOT_ENOUGH_MEMORY);

    curNode->nodeType = _nodeType;
    curNode->opType   = _opType;
    curNode->value    = _value;
    curNode->varName  = _varName;
    curNode->left     = _left;
    curNode->right    = _right;
    curNode->parent   = _parent;

    if (_varName) {
        curNode->varName = strdup(_varName);
    }

    *ptrRes = curNode;

    return OK;
}

ERROR_STATUSES RecNodeVerify(Node* ptrNode) {
    RUN_SAFE(NodeVerify(ptrNode));

    if (ptrNode->left != NULL) {
        RUN_SAFE(RecNodeVerify(ptrNode->left));
    }
    if (ptrNode->right != NULL) {
        RUN_SAFE(RecNodeVerify(ptrNode->right));
    }

    return OK;
}

ERROR_STATUSES NodeVerify(Node* ptrNode) {
    ASSERT(ptrNode         != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    // ASSERT(ptrNode->left   != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    // ASSERT(ptrNode->right  != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    // ASSERT(ptrNode->parent != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    return OK;
}

ERROR_STATUSES TreeVerify(Tree* ptrTree) {
    ASSERT(ptrTree         != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    ASSERT(ptrTree->size   > 0, GetErrorString(TREE_BAD_SIZE), TREE_BAD_SIZE);

    ASSERT(ptrTree->root   != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    return RecNodeVerify(ptrTree->root);
}

ERROR_STATUSES TreeDump(Tree* ptrTree) {
    RUN_SAFE(TreeVerify(ptrTree));
    
    return RecNodeDump(ptrTree->root);
}

ERROR_STATUSES RecNodeDump(Node* ptrNode) {
    fprintf(stderr, "Node at %p has type <%i>, has op type <%c>\n",
            ptrNode, ptrNode->nodeType, ptrNode->opType);
    fprintf(stderr, "Stores value: %lf, varName: <%s>\n", ptrNode->value, ptrNode->varName);
    fprintf(stderr, "Left son: %p, right son: %p, parent: %p\n", ptrNode->left, ptrNode->right, ptrNode->parent);

    if (ptrNode->left != NULL) {
        RecNodeDump(ptrNode->left);
    }
    if (ptrNode->right != NULL) {
        RecNodeDump(ptrNode->right);
    }
    return OK;
}

ERROR_STATUSES TreePrint(Tree* ptrTree) {
    RUN_SAFE(TreeVerify(ptrTree));
    
    return RecNodePrint(ptrTree->root);
}

ERROR_STATUSES RecNodePrint(Node* ptrNode) {
    fprintf(stderr, "(%lf", ptrNode->value);

    if (ptrNode->left != NULL) {
        RecNodePrint(ptrNode->left);
    }
    if (ptrNode->right != NULL) {
        RecNodePrint(ptrNode->right);
    }

    fprintf(stderr, ")");

    return OK;
}

ERROR_STATUSES RecNodePrintToLine(Node* ptrNode, char* curLine, size_t* ptrCurLineInd) {
    ASSERT(curLine       != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrCurLineInd != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    fprintf(stderr, "(RecNodePrintToLine): START ptrNode: %p, curLine: <%s>, curLineInd: %zu\n", 
                      ptrNode, curLine, *ptrCurLineInd);

    size_t curLineInd = *ptrCurLineInd;

    ADD_LINE(curLine, &curLineInd, "(");
    
    if (!ptrNode) {

        ADD_LINE(curLine, &curLineInd, "nil)");

        *ptrCurLineInd = curLineInd;
        
        fprintf(stderr, "(RecNodePrintToLine): IS LEAF ptrNode: %p, curLine: <%s>, curLineInd: %zu\n", 
                          ptrNode, curLine, *ptrCurLineInd);

        return OK;
    }
    
    switch (ptrNode->nodeType) {
        case OP: {
            RUN_SAFE(PrintOpType(ptrNode->opType, curLine, &curLineInd));

            break;
        }
        case CONST: {

            RUN_SAFE(PrintDouble(ptrNode->value, curLine, &curLineInd));

            break;
        }
        case VAR: {
            sprintf(curLine + curLineInd, "\"%s\" ", ptrNode->varName);
            curLineInd += strlen(ptrNode->varName) + 3;

            break;
        }

        default: {
            return UNKNOWN_NODE_TYPE;
        }
    }

    *ptrCurLineInd = curLineInd;

    fprintf(stderr, "(RecNodePrintToLine): BEFORE CALL ptrNode: %p, curLine: <%s>, curLineInd: %zu\n", 
                      ptrNode, curLine, *ptrCurLineInd);

    if (ptrNode->left != NULL) {
        RecNodePrintToLine(ptrNode->left, curLine, ptrCurLineInd);
    }
    if (ptrNode->right != NULL) {
        RecNodePrintToLine(ptrNode->right, curLine, ptrCurLineInd);
    }

    curLineInd = *ptrCurLineInd;

    ADD_LINE(curLine, &curLineInd, ")");

    *ptrCurLineInd = curLineInd;

    fprintf(stderr, "(RecNodePrintToLine): END ptrNode: %p, curLine: <%s>, curLineInd: %zu\n", 
                      ptrNode, curLine, *ptrCurLineInd);


    return OK;
}

ERROR_STATUSES TreeVizDump(Tree* ptrTree) {
    ERROR_STATUSES TreeVerifyErrorStatus = TreeVerify(ptrTree);

    ASSERT(TreeVerifyErrorStatus == OK, GetErrorString(TreeVerifyErrorStatus),
           TreeVerifyErrorStatus);
    
    char* buffer = NULL;

    size_t bufferSize = 0;

    ERROR_STATUSES GenerateDotFileErrorStatus = GenerateDotFile(ptrTree, &buffer, &bufferSize);

    ASSERT(GenerateDotFileErrorStatus == OK, GetErrorString(GenerateDotFileErrorStatus),
           GenerateDotFileErrorStatus);

    ERROR_STATUSES UnlinkDotFileErrorStatus = UnlinkFile(DotFilename);

    ASSERT(UnlinkDotFileErrorStatus == OK, GetErrorString(UnlinkDotFileErrorStatus), UnlinkDotFileErrorStatus);

    ERROR_STATUSES WriteBufferToDotFileErrorStatus = WriteBufferToFile(DotFilename, buffer, bufferSize);

    ASSERT(WriteBufferToDotFileErrorStatus == OK, GetErrorString(WriteBufferToDotFileErrorStatus),
           WriteBufferToDotFileErrorStatus);

    char* dotCallLine = (char*) calloc(strlen(DotSystemCallTemplate) + MaxFilenameLen, 
                                       sizeof(dotCallLine[0]));
    
    ASSERT(dotCallLine != NULL, GetErrorString(NOT_ENOUGH_MEMORY), NOT_ENOUGH_MEMORY);
    
    int dotCallLineInd = 0;

    strcpy(dotCallLine + dotCallLineInd, DotSystemCallTemplate);
    dotCallLineInd += strlen(DotSystemCallTemplate);

    char* curDumpFilename = NULL;

    RUN_SAFE(GenerateDumpFilename(&curDumpFilename, PNG));
        
    ON_DEBUG(fprintf(stderr, "dump filename: <%s>\n", curDumpFilename);)

    strcpy(dotCallLine + dotCallLineInd, curDumpFilename);
    dotCallLineInd += strlen(curDumpFilename);

    ON_DEBUG(fprintf(stderr, "dotCallLineInd: <%s>\n", dotCallLine);)

    int SystemCallErrorStatus = system(dotCallLine);

    ASSERT(SystemCallErrorStatus == 0, GetErrorString(SYSTEM_CALL_ERROR), SYSTEM_CALL_ERROR);

    free(buffer);
    free(dotCallLine);
    free(curDumpFilename);

    return OK;
}

ERROR_STATUSES RecNodeVizDump(Node* ptrNode, char* buffer, size_t* ptrBufferInd, char* curLine, size_t* ptrCurLineInd) {

    sprintf(curLine, "\t %zu [color=\"#000000\", fillcolor=\"#ffea5f\", label=\"{address = %p | node type = %i | op type = %c | info = %lf | varName = %s}\"];\n",
            ptrNode, ptrNode, (NODE_TYPES)ptrNode->nodeType, (char)(ptrNode->opType), ptrNode->value, ptrNode->varName);
    
    RUN_SAFE(AddLineClean(buffer, ptrBufferInd, curLine, ptrCurLineInd));

    if (ptrNode->left != NULL) {
        RecNodeVizDump(ptrNode->left, buffer, ptrBufferInd, curLine, ptrCurLineInd);

        sprintf(curLine, "\t %zu->%zu[color=\"#3ba0ff\"];\n", ptrNode, ptrNode->left);

        RUN_SAFE(AddLineClean(buffer, ptrBufferInd, curLine, ptrCurLineInd));

    }
    if (ptrNode->right != NULL) {
        RecNodeVizDump(ptrNode->right, buffer, ptrBufferInd, curLine, ptrCurLineInd);

        sprintf(curLine, "\t %zu->%zu[color=\"#ff3b3b\"];\n", ptrNode, ptrNode->right);

        RUN_SAFE(AddLineClean(buffer, ptrBufferInd, curLine, ptrCurLineInd));

    }

    return OK;
}

ERROR_STATUSES GenerateDotFile(Tree* ptrTree, char** ptrBuffer, size_t* ptrBufferSize) {

    char* buffer = (char*)calloc(DotFileSize, sizeof(buffer[0]));
    
    ASSERT(buffer != NULL, GetErrorString(NOT_ENOUGH_MEMORY), NOT_ENOUGH_MEMORY);
    
    size_t bufferInd = 0;

    strcpy(buffer + bufferInd, DotFileTemplate);
    bufferInd += strlen(DotFileTemplate);

    char* curLine = (char*)calloc(MaxTexLineSize, sizeof(curLine[0]));
   
    ASSERT(curLine != NULL, GetErrorString(NOT_ENOUGH_MEMORY), NOT_ENOUGH_MEMORY);

    size_t curLineInd = 0;

    RUN_SAFE(RecNodeVizDump(ptrTree->root, buffer, &bufferInd, curLine, &curLineInd));    

    sprintf(curLine, "}");

    RUN_SAFE(AddLineClean(buffer, &bufferInd, curLine, &curLineInd));

    *ptrBuffer     = buffer;
    *ptrBufferSize = bufferInd;

    return OK;
}

ERROR_STATUSES GenerateDumpFilename(char** ptrFilename, EXTENSIONS extension) {
    // static int DUMP_CNT = 1;

    ASSERT(ptrFilename != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    char* curDumpFilename = (char*) calloc(MaxFilenameLen, sizeof(curDumpFilename[0]));
    
    ASSERT(curDumpFilename != NULL, GetErrorString(NOT_ENOUGH_MEMORY), NOT_ENOUGH_MEMORY);
    
    int curDumpFilenameInd = 0;

    switch (extension) {
        case PNG: {
            strcpy(curDumpFilename + curDumpFilenameInd, VizDumpFilename);
            curDumpFilenameInd += strlen(VizDumpFilename);
            break;
        }
        case TEX: {
            strcpy(curDumpFilename + curDumpFilenameInd, TexDumpFilename);
            curDumpFilenameInd += strlen(TexDumpFilename);
            break;
        }
        default: {
            return UNKNOWN_EXTENSION;
        }
    }

    char* numberLine = (char*) calloc(MaxNumberLineSize, sizeof(numberLine[0]));

    ASSERT(numberLine != NULL, GetErrorString(NOT_ENOUGH_MEMORY), NOT_ENOUGH_MEMORY);

    sprintf(numberLine, "%i", DUMP_CNT);

    strcpy(curDumpFilename + curDumpFilenameInd, numberLine);
    curDumpFilenameInd += strlen(numberLine);

    switch (extension) {
        case PNG: {
            strcpy(curDumpFilename + curDumpFilenameInd, VizDumpExtension);
            curDumpFilenameInd += strlen(VizDumpExtension);
            break;
        }
        case TEX: {
            strcpy(curDumpFilename + curDumpFilenameInd, TexDumpExtension);
            curDumpFilenameInd += strlen(TexDumpExtension);
            break;
        }
        default: {
            return UNKNOWN_EXTENSION;
        }
    }

    *ptrFilename = curDumpFilename;

    DUMP_CNT++;

    return OK;
}

ERROR_STATUSES ClearLine(char* line) {
    ASSERT(line != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    for (; *line != '\0'; line++) {
        *line = '\0';
    }

    return OK;
}

ERROR_STATUSES AddLine(char* buffer, size_t* ptrBufferSize, const char* toAdd) {
    ASSERT(buffer        != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrBufferSize != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(toAdd         != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    int toAddLen = strlen(toAdd);  //  BUG (When curLine 2.000000, smth strange happens, after strcpy string disappears)

    // fprintf(stderr, "(AddLine): BEFORE buffer: <%s>, size: %zu, wanna add: <%s> with size %zu\n", 
    //                  buffer, *ptrBufferSize, toAdd, strlen(toAdd));

    // fprintf(stderr, "(AddLine) toAdd BEFORE strcpy\n");

    // for (int i = 0; i < toAddLen; i++) {
    //     fprintf(stderr, "(AddLine): toAdd[%i]: <%c>\n", i, toAdd[i]);
    // }

    // fprintf(stderr, "(AddLine) BEFORE next %i bytes of buffer\n", toAddLen);

    // for (int i = 0; i < strlen(toAdd); i++) {
    //     fprintf(stderr, "(AddLine): buffer[%i]: <%c>\n", i, buffer[*ptrBufferSize + i]);
    // }

    char* ptrDest = buffer + *ptrBufferSize;
    
    // fprintf(stderr, "toAdd before copy: %p\n", toAdd);

    strcpy(ptrDest, toAdd);

    // fprintf(stderr, "toAdd after copy: %p\n", toAdd);

    // fprintf(stderr, "(AddLine) toAdd AFTER strcpy\n");

    // for (int i = 0; i < toAddLen; i++) {
    //     fprintf(stderr, "(AddLine): toAdd[%i]: <%c>\n", i, toAdd[i]);
    // }

    // fprintf(stderr, "(AddLine): toAdd after strcpy: <%s>\n", toAdd);
    
    *ptrBufferSize += toAddLen;

    // fprintf(stderr, "(AddLine): AFTER buffer: <%s>, size: %zu, added: <%s>\n", 
    //                  buffer, *ptrBufferSize, toAdd);
    return OK;
}

ERROR_STATUSES AddLineClean(char* buffer, size_t* ptrBufferSize, char* toAdd, size_t* ptrToAddSize) {
    ASSERT(ptrToAddSize != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE)

    ADD_LINE(buffer, ptrBufferSize, (const char*)toAdd);

    RUN_SAFE(ClearLine(toAdd));

    *ptrToAddSize = 0;

    return OK;
}

ERROR_STATUSES StringToDouble(char* curLine, double* ptrRes) {
    ASSERT(curLine != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrRes  != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    fprintf(stderr, "(StringToDouble): curLine: <%s>\n", curLine);

    *ptrRes = NAN;
    
    char* ch = curLine;

    bool sign = true;

    if (*ch == '-') {
        sign = false;
        ch++;
    }

    long long num = 0;
    long long power = 1;

    bool afterDot = false;

    for (; *ch != '\0'; ch++) {
        if (*ch == '.') {
            afterDot = true;
            continue;
        } 

        num *= 10;
        if (*ch >= '0' && *ch <= '9') {
            num += (*ch - '0');

            if (afterDot) {
                power *= 10;
            }
        }
        else {
            return STRING_TO_DOUBLE_ERROR;
        }
    }

    double res = (double)num / power;

    res = (sign ? 1 : -1) * res;

    *ptrRes = res;

    return OK;
}

ERROR_STATUSES UnlinkFile(const char* filename) {
    ASSERT(filename != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    fprintf(stderr, "(UnlinkFile): wanna unlink (or create) file: <%s>\n", filename);

    int fileDesc = open(filename, O_WRONLY | O_CREAT | O_TRUNC, S_IRWXU); //  unlink

    ASSERT(fileDesc >= 0, GetErrorString(FILE_ACCESS_DENIED), FILE_ACCESS_DENIED);

    close(fileDesc);

    return OK;
}

ERROR_STATUSES WriteBufferToFile(const char* filename, char* buffer, size_t bufferSize) {
    ASSERT(filename != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    
    ASSERT(buffer   != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    int fileDesc = open(filename, O_CREAT | O_WRONLY);  // Дед, почему нельзя ставить просто w

    ASSERT(fileDesc >= 0, GetErrorString(FILE_ACCESS_DENIED), FILE_ACCESS_DENIED);

    ON_DEBUG(fprintf(stderr, "(WriteBufferToFile): bufferSize: %zu\n", bufferSize);)
    ON_DEBUG(fprintf(stderr, "(WriteBufferToFile): buffer:\n");)

    for (int i = 0; i < bufferSize; i++) {
        ON_DEBUG(fprintf(stderr, "<%c> has number %i\n", buffer[i], buffer[i]);)
    }
    // const char* s = "MEOW\n";
    write(fileDesc, buffer, sizeof(buffer[0]) * bufferSize);  //  Почему не пишет, коли в буфере все ок
    
    close(fileDesc);

    return OK;
}

ERROR_STATUSES SaveTree(Tree* ptrTree) {
    ERROR_STATUSES TreeVerifyErrorStatus = TreeVerify(ptrTree);

    ASSERT(TreeVerifyErrorStatus == OK, GetErrorString(TreeVerifyErrorStatus),
           TreeVerifyErrorStatus);
    
    char* buffer = NULL;

    size_t bufferSize = 0;

    ERROR_STATUSES GenerateTreeFileErrorStatus = GenerateTreeFile(ptrTree, &buffer, &bufferSize);

    ASSERT(GenerateTreeFileErrorStatus == OK, GetErrorString(GenerateTreeFileErrorStatus),
           GenerateTreeFileErrorStatus);

    ERROR_STATUSES UnlinkFileErrorStatus = UnlinkFile(TreeSaveFilename);

    ASSERT(UnlinkFileErrorStatus == OK, GetErrorString(UnlinkFileErrorStatus), UnlinkFileErrorStatus);

    ERROR_STATUSES WriteBufferToFileErrorStatus = WriteBufferToFile(TreeSaveFilename, buffer, bufferSize);

    ASSERT(WriteBufferToFileErrorStatus == OK, GetErrorString(WriteBufferToFileErrorStatus),
           WriteBufferToFileErrorStatus);

    return OK;
}

ERROR_STATUSES LoadTree(Tree* ptrTree) {
    char* buffer      = NULL;
    size_t bufferSize = 0;

    ERROR_STATUSES ReadFileErrorStatus = ReadFile(TreeFilename, &buffer, &bufferSize);

    ASSERT(ReadFileErrorStatus == OK, GetErrorString(ReadFileErrorStatus), ReadFileErrorStatus);

    fprintf(stderr, "(LoadTree): buffer: <%s>\n", buffer);

    char* curLine = (char*)calloc(MaxObjectLineSize, sizeof(*curLine));

    ASSERT(curLine != NULL, GetErrorString(NOT_ENOUGH_MEMORY), NOT_ENOUGH_MEMORY);

    TreeElement_t curValue = NAN;
    char info              = '\0';

    size_t bufferInd = 1;  //  wanna skip first '(', because we are already in root

    TreeInit(ptrTree);

    Node* curNode = ptrTree->root;

    int nNodes = 1;

    fprintf(stderr, "bufferSize: %zu\n", bufferSize);

    for (; bufferInd < bufferSize && *(buffer + bufferInd) != '\0'; ) {
        ClearLine(curLine);
        curValue =  NAN;
        info     = '\0';
        
        if (*(buffer + bufferInd) == ')') {
            fprintf(stderr, "(LoadTree): Added )\n");

            curNode = curNode->parent;
            
            bufferInd++;
            continue;
        }

        if (*(buffer + bufferInd) == '(') {
            fprintf(stderr, "(LoadTree): going to new node!\n");
            fprintf(stderr, "(LoadTree): curNode: %p, left: %p, right: %p!\n", 
                           curNode, curNode->left, curNode->right);

            
            bool isLeftSon = false;

            if (curNode->left == NULL) {
                isLeftSon = true;
            } 
            else {
                isLeftSon = false;
            }

            ERROR_STATUSES NodeAddErrorStatus = NodeAdd(curNode, isLeftSon);

            ASSERT(NodeAddErrorStatus == OK, GetErrorString(NodeAddErrorStatus), NodeAddErrorStatus);

            nNodes++;

            bufferInd++;

            if (isLeftSon) {
                curNode = curNode->left;
            } else {
                curNode = curNode->right;
            }
        }

        if (!sscanf(buffer + bufferInd, "\"%[^\"]\"", curLine)) {
            fprintf(stderr, "(LoadTree): cannot read expression, buffer: <%s>\n", buffer + bufferInd);

            if (sscanf(buffer + bufferInd, "%[^)]", curLine) && strcmp(curLine, "nil") == 0) {
                fprintf(stderr, "(LoadTree): curLine: <%s>\n", curLine);
                fprintf(stderr, "(LoadTree): (nil) found!\n");
                
                bufferInd += 3;
                continue;
            }

            return UNKNOWN_STRING_LOAD_TREE;                            
        } 

        // *(curLine + strlen(curLine) - 1) =1 '\0';

        info = curLine[0];

        fprintf(stderr, "(LoadTree): bufferInd before: %zu, buffer: <%s>, curLine: <%s>, info: <%c>\n", 
            bufferInd, buffer + bufferInd, curLine, info);

        switch (info) {
            case ('+'): {
                fprintf(stderr, "Found +!\n");

                curNode->nodeType = OP;
                curNode->opType   = OP_ADD;
                break;
            }
            case ('-'): {
                fprintf(stderr, "Found -!\n");

                curNode->nodeType = OP;
                curNode->opType   = OP_SUB;
                break;
            }
            case ('*'): {
                fprintf(stderr, "Found *!\n");

                curNode->nodeType = OP;
                curNode->opType   = OP_MUL;
                break;
            }
            case ('/'): {
                fprintf(stderr, "Found /!\n");

                curNode->nodeType = OP;
                curNode->opType   = OP_DIV;
                break;
            }
            case ('^'): {
                fprintf(stderr, "Found ^!\n");

                curNode->nodeType = OP;
                curNode->opType   = OP_POW;
                break;
            }
            default: {
                if (isalpha(info) || isdigit(info)) {
                    break;
                }
                else {
                    return LOAD_TREE_UNKNOWN_LINE_ERROR;
                }
            }
        }

        if (info != '\0' && !isalnum(info)) {
            fprintf(stderr, "Short operator found! Continue...\n");

            bufferInd += 4;  // -, + и т д
            continue;
        }

        if (strcmp(curLine, "log") == 0) {
            fprintf(stderr, "Found log!\n");

            curNode->nodeType = OP;
            curNode->opType   = OP_LOG;
        }
        else if (strcmp(curLine, "sin") == 0) {
            fprintf(stderr, "Found sin!\n");

            curNode->nodeType = OP;
            curNode->opType   = OP_SIN;
        }
        else if (strcmp(curLine, "cos") == 0) {
            fprintf(stderr, "Found cos!\n");

            curNode->nodeType = OP;
            curNode->opType   = OP_COS;
        }
        else if (strcmp(curLine, "tg") == 0) {
            fprintf(stderr, "Found tg!\n");

            curNode->nodeType = OP;
            curNode->opType   = OP_TG;
        }
        else if (strcmp(curLine, "ctg") == 0) {
            fprintf(stderr, "Found ctg!\n");

            curNode->nodeType = OP;
            curNode->opType   = OP_CTG;
        }
        else if (strcmp(curLine, "arcsin") == 0) {
            fprintf(stderr, "Found arcsin!\n");

            curNode->nodeType = OP;
            curNode->opType   = OP_ARCSIN;
        }
        else if (strcmp(curLine, "arccos") == 0) {
            fprintf(stderr, "Found arccos!\n");

            curNode->nodeType = OP;
            curNode->opType   = OP_ARCCOS;
        }
        else if (strcmp(curLine, "arctg") == 0) {
            fprintf(stderr, "Found arctg!\n");

            curNode->nodeType = OP;
            curNode->opType   = OP_ARCTG;
        }
        else if (strcmp(curLine, "arcctg") == 0) {
            fprintf(stderr, "Found sin!\n");

            curNode->nodeType = OP;
            curNode->opType   = OP_ARCCTG;
        }
        else if (strcmp(curLine, "sh") == 0) {
            fprintf(stderr, "Found sh!\n");

            curNode->nodeType = OP;
            curNode->opType   = OP_SH;
        }
        else if (strcmp(curLine, "ch") == 0) {
            fprintf(stderr, "Found ch (function)!\n");

            curNode->nodeType = OP;
            curNode->opType   = OP_CH;
        }
        else if (strcmp(curLine, "th") == 0) {
            fprintf(stderr, "Found th!\n");

            curNode->nodeType = OP;
            curNode->opType   = OP_TH;
        }

        if (curNode->nodeType == OP && isalpha(info)) {
            fprintf(stderr, "Found an operator! Continue...\n");

            bufferInd += strlen(curLine) + 3;
            continue;
        }

        ERROR_STATUSES StringToDoubleErrorStatus = StringToDouble(curLine, &curValue);

        ASSERT(StringToDoubleErrorStatus == OK || StringToDoubleErrorStatus == STRING_TO_DOUBLE_ERROR,
               GetErrorString(StringToDoubleErrorStatus), StringToDoubleErrorStatus);

        if (isnan(curValue)) {
            fprintf(stderr, "(LoadTree): <%s> is not a number!\n", curLine);

            curNode->nodeType = VAR;
            curNode->varName  = strdup(curLine);

            fprintf(stderr, "(LoadTree): found variable with name: <%s>\n", curLine);
        }
        else {
            fprintf(stderr, "(LoadTree): value %lf!\n", curValue);

            curNode->nodeType = CONST;
            curNode->value    = curValue;

            fprintf(stderr, "(LoadTree): found value: %lf\n", curValue);
        }

        bufferInd += 3 + strlen(curLine);

        fprintf(stderr, "(LoadTree): curNode: %p, curLine: <%s>, info: <%c>\n", curNode, curLine, info);

        fprintf(stderr, "(LoadTree): bufferInd after : %zu\n", bufferInd);
    }

    ptrTree->size = nNodes;

    return OK;
}

ERROR_STATUSES ReadFile(const char* filename, char** ptrBuffer, size_t* ptrBufferSize) {
    ASSERT(filename != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    int fileDesc = open(filename, O_RDONLY);

    ASSERT(fileDesc >= 0, GetErrorString(FILE_ACCESS_DENIED), FILE_ACCESS_DENIED);

    size_t fileSize = 0;

    ERROR_STATUSES GetFileSizeErrorStatus = GetFileSize(fileDesc, &fileSize);

    ASSERT(GetFileSizeErrorStatus == OK, GetErrorString(GetFileSizeErrorStatus),
           GetFileSizeErrorStatus);

    size_t bufferSize = fileSize + sizeof(char);

    ON_DEBUG(fprintf(stderr, "bufferSize: %zu\n", bufferSize);)

    char* buffer = (char*)calloc(bufferSize, sizeof(buffer[0]));
    
    int charsRead = read(fileDesc, buffer, sizeof(buffer[0]) * bufferSize);
    // fclose(ptrFile);

    buffer[bufferSize - 1] = '\0';

    *ptrBuffer     = buffer;
    *ptrBufferSize = bufferSize;

    return OK;
}

ERROR_STATUSES ReadFileReady(const char* filename, char* buffer, size_t* ptrBufferSize) {
    ASSERT(filename      != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(buffer        != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrBufferSize != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    int fileDesc = open(filename, O_RDONLY);

    ASSERT(fileDesc >= 0, GetErrorString(FILE_ACCESS_DENIED), FILE_ACCESS_DENIED);

    size_t fileSize = 0;

    ERROR_STATUSES GetFileSizeErrorStatus = GetFileSize(fileDesc, &fileSize);

    ASSERT(GetFileSizeErrorStatus == OK, GetErrorString(GetFileSizeErrorStatus),
           GetFileSizeErrorStatus);

    size_t addSize = fileSize + sizeof(char);

    ON_DEBUG(fprintf(stderr, "addSize: %zu\n", addSize);)
    
    int charsRead = read(fileDesc, buffer + *ptrBufferSize, sizeof(buffer[0]) * addSize);
    // fclose(ptrFile);

    buffer[*ptrBufferSize + addSize - 1] = '\0';

    *ptrBufferSize = *ptrBufferSize + addSize;

    return OK;
}

ERROR_STATUSES GetFileSize(int fileDesc, size_t* ptrFileSize) {
    struct stat fileStats = {};

    // fprintf(stderr, "File descriptor: %i\n", fileno(ptrFile));

    int fstatStatus = fstat(fileDesc, &fileStats);

    ASSERT(fstatStatus == 0, GetErrorString(FILE_FSTAT_ERROR), FILE_FSTAT_ERROR);

    *ptrFileSize = fileStats.st_size;
    
    return OK;
}


ERROR_STATUSES GenerateTreeFile(Tree* ptrTree, char** ptrBuffer, size_t* ptrBufferSize) {
    char* buffer = (char*)calloc(TreeFileSize, sizeof(buffer[0]));
    
    ASSERT(buffer != NULL, GetErrorString(NOT_ENOUGH_MEMORY), NOT_ENOUGH_MEMORY);
    
    size_t bufferInd = 0;

    char* curLine = (char*)calloc(MaxTreeLineSize, sizeof(curLine[0]));
   
    ASSERT(curLine != NULL, GetErrorString(NOT_ENOUGH_MEMORY), NOT_ENOUGH_MEMORY);

    size_t curLineInd = 0;

    RUN_SAFE(RecNodePrintToLine(ptrTree->root, curLine, &curLineInd));

    fprintf(stderr, "curLine after all recursive calls: <%s>\n", curLine);

    // if (ptrTree->root->left != NULL) {
        //     RecNodePrintToLineErrorStatus = RecNodePrintToLine(ptrTree->root->left, buffer, &bufferInd, curLine);    

        // ASSERT(RecNodePrintToLineErrorStatus == OK, GetErrorString(RecNodePrintToLineErrorStatus), 
        //    RecNodePrintToLineErrorStatus);
    // }
    // if (ptrTree->root->right != NULL) {
    //         RecNodePrintToLineErrorStatus = RecNodePrintToLine(ptrTree->root->right, buffer, &bufferInd, curLine);    

    //     ASSERT(RecNodePrintToLineErrorStatus == OK, GetErrorString(RecNodePrintToLineErrorStatus), 
    //        RecNodePrintToLineErrorStatus);
    // }

    RUN_SAFE(AddLineClean(buffer, &bufferInd, curLine, &curLineInd));

    *ptrBuffer     = buffer;
    *ptrBufferSize = bufferInd;

    return OK;
}

ERROR_STATUSES CropLastChar(char* curLine, size_t* ptrCurLineInd) {
    ASSERT(curLine       != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrCurLineInd != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    // fprintf(stderr, "(CropLastChar): BEFORE curLine: <%s>, ind: %zu\n", curLine, *ptrCurLineInd);

    curLine[*ptrCurLineInd - 1] = '\0';
    *ptrCurLineInd = *ptrCurLineInd - 1;

    // fprintf(stderr, "(CropLastChar): AFTER curLine: <%s>, ind: %zu\n", curLine, *ptrCurLineInd);
    
    return OK;
}

ERROR_STATUSES GetVizLen(   char* curLine, size_t* ptrRes) {
    ASSERT(curLine != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrRes  != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    size_t res = 0;

    char* ch = curLine;

    for (; *ch != '\0'; ch++) {
        res++;
        if ((*ch) & 0x80) {
            ch++;  // skip one byte, if cyrillic
        }
    }

    *ptrRes = res;

    return OK;
}

ERROR_STATUSES PrintOpType(OP_TYPES opType, char* buffer, size_t* ptrBufferSize) {
    ASSERT(ptrBufferSize != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    size_t bufferSize = *ptrBufferSize;
    
    switch (opType) {
        case (OP_ADD):    strcpy(buffer + bufferSize, "+");  bufferSize += strlen("+"); break;

        case (OP_SUB):    strcpy(buffer + bufferSize,  "-"); bufferSize += strlen("-"); break;

        case (OP_MUL):    strcpy(buffer + bufferSize,  "*"); bufferSize += strlen("*"); break;

        case (OP_DIV):    strcpy(buffer + bufferSize,  "/"); bufferSize += strlen("/"); break;

        case (OP_POW):    strcpy(buffer + bufferSize,  "^"); bufferSize += strlen("^"); break;

        case (OP_LOG):    strcpy(buffer + bufferSize, "log"); bufferSize += strlen("log"); break;

        case (OP_SIN):    strcpy(buffer + bufferSize, "sin"); bufferSize += strlen("sin"); break;

        case (OP_COS):    strcpy(buffer + bufferSize, "cos"); bufferSize += strlen("cos"); break;

        case (OP_TG):     strcpy(buffer + bufferSize, "tg"); bufferSize += strlen("tg"); break;

        case (OP_CTG):    strcpy(buffer + bufferSize, "ctg"); bufferSize += strlen("ctg"); break;

        case (OP_ARCSIN): strcpy(buffer + bufferSize, "arcsin"); bufferSize += strlen("arcsin"); break;

        case (OP_ARCCOS): strcpy(buffer + bufferSize, "arccos"); bufferSize += strlen("arccos"); break;

        case (OP_ARCTG):  strcpy(buffer + bufferSize, "arctg"); bufferSize += strlen("arctg"); break;

        case (OP_ARCCTG): strcpy(buffer + bufferSize, "arcctg"); bufferSize += strlen("arcctg"); break;

        case (OP_SH):     strcpy(buffer + bufferSize, "sh"); bufferSize += strlen("sh"); break;

        case (OP_CH):     strcpy(buffer + bufferSize, "ch"); bufferSize += strlen("ch"); break;

        case (OP_TH):     strcpy(buffer + bufferSize, "th"); bufferSize += strlen("th"); break;
        default:
            return UNKNOWN_OP_TYPE;
    }

    *ptrBufferSize = bufferSize;

    return OK;
}

ERROR_STATUSES PrintDouble(double value, char* buffer, size_t* ptrBufferSize) {
    ASSERT(buffer        != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrBufferSize != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    char* tempBuffer = (char*) calloc(MaxConstLineSize, sizeof(tempBuffer[0]));

    ASSERT(tempBuffer != NULL, GetErrorString(NOT_ENOUGH_MEMORY), NOT_ENOUGH_MEMORY);

    sprintf(tempBuffer, "%lf", value);

    strcpy(buffer, tempBuffer);

    *ptrBufferSize = *ptrBufferSize + strlen(tempBuffer);

    free(tempBuffer);

    return OK;
}

ERROR_STATUSES NodeCopy(Node** ptrNode, Node* node) {
    ASSERT(ptrNode != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    if (!node) {
        return OK;
    }

    Node* curNode = (Node*) calloc(1, sizeof(*curNode));

    ASSERT(curNode != NULL, GetErrorString(NOT_ENOUGH_MEMORY),
           NOT_ENOUGH_MEMORY);
    
    curNode->nodeType = node->nodeType;
    curNode->opType   = node->opType;
    curNode->value    = node->value;

    if (node->varName) {
        curNode->varName = strdup(node->varName);
    }

    ERROR_STATUSES NodeCopyErrorStatus = NodeCopy(&curNode->left, node->left);

    ASSERT(NodeCopyErrorStatus == OK, GetErrorString(NodeCopyErrorStatus),
           NodeCopyErrorStatus);
    
    NodeCopyErrorStatus = NodeCopy(&curNode->right, node->right);

    ASSERT(NodeCopyErrorStatus == OK, GetErrorString(NodeCopyErrorStatus),
           NodeCopyErrorStatus);
        
    *ptrNode = curNode;

    return OK;
}

ERROR_STATUSES NodeReplace(Node** dest, Node* src) {
    ASSERT(dest != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(src  != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    src->parent = (*dest)->parent;

    *dest = src;

    return OK;
}

ERROR_STATUSES SwapChildren(Node** ptrNode) {
    Node* node = *ptrNode;

    Node* buffer = node->left;
    node->left   = node->right;   
    node->right  = buffer;

    return OK;
}

ERROR_STATUSES TreeTexDump(Tree* ptrTree) {
    RUN_SAFE(TreeVerify(ptrTree));

    Tree diffTree = {};
    RUN_SAFE(TreeInit(&diffTree));

    Tree taylorTree = {};
    RUN_SAFE(TreeInit(&taylorTree));

    fprintf(stderr, "(TreeTexDump): started, verification done succesfully!\n");
    
    char* buffer = (char*)calloc(TexFileSize, sizeof(buffer[0]));
    
    ASSERT(buffer != NULL, GetErrorString(NOT_ENOUGH_MEMORY), NOT_ENOUGH_MEMORY);
    
    fprintf(stderr, "(GenerateTexFile) buffer: %zu, end of allocated memory: %zu\n", buffer, buffer + TexFileSize - 1);

    size_t bufferInd = 0;


    RUN_SAFE(ReadFileReady(TexFileTemplate, buffer, &bufferInd));

    fprintf(stderr, "(GenerateTexFile): read .tex template succesfully: buffer: <%s>!\n", buffer);
    
    fprintf(stderr, "(GenerateTexFile) buffer: %zu, end of allocated memory: %zu\n", buffer, buffer + TexFileSize - 1);

    buffer[bufferInd - 1] = ' ';

    char* curLine = (char*)calloc(MaxTexLineSize, sizeof(curLine[0]));
    ASSERT(curLine != NULL, GetErrorString(NOT_ENOUGH_MEMORY), NOT_ENOUGH_MEMORY);
    
    size_t curLineInd = 0;
    
    fprintf(stderr, "(GenerateTexFile) curLine: %zu, end of allocated memory: %zu\n", curLine, curLine + MaxTexLineSize - 1);
    
    GenerateIntroduction(buffer, &bufferInd);    

    ADD_LINE(buffer, &bufferInd, "\\begin{dmath*}\n");    
    RUN_SAFE(TreeDumpBuf(ptrTree, &buffer, &bufferInd, curLine));
    ADD_LINE(buffer, &bufferInd, "\\end{dmath*}\n");    


    GenerateDerivative(buffer, &bufferInd, curLine, ptrTree, &diffTree);

    GenerateDerivative(buffer, &bufferInd, curLine, &diffTree, &diffTree);

    GenerateDerivative(buffer, &bufferInd, curLine, &diffTree, &diffTree);

    GenerateGraphicReport(buffer, &bufferInd, ptrTree);

    ADD_LINE(buffer, &bufferInd, "\\end{document}\n");
    
    fprintf(stderr, "(TreeDumpBuf) curLine: <%s>\n", curLine);
        
    
    fprintf(stderr, "(TreeTexDump): generated .tex file succesfully!\n");
    
    RUN_SAFE(UnlinkFile(TexSrcFilename));
    
    RUN_SAFE(WriteBufferToFile(TexSrcFilename, buffer, bufferInd));
    
    char* texCallLine = (char*)calloc(strlen(TexSystemCallTemplate) + 2 * MaxFilenameLen, 
    sizeof(texCallLine[0]));
    // exit(0);
    
    ASSERT(texCallLine != NULL, GetErrorString(NOT_ENOUGH_MEMORY), NOT_ENOUGH_MEMORY);
    
    size_t texCallLineInd = 0;
    
    ADD_LINE(texCallLine, &texCallLineInd, (char*)TexSystemCallTemplate);
    
    char* curDumpFilename = NULL;

    RUN_SAFE(GenerateDumpFilename(&curDumpFilename, TEX));

    ON_DEBUG(fprintf(stderr, "dump filename: <%s>\n", curDumpFilename);)

    ADD_LINE(texCallLine, &texCallLineInd, curDumpFilename);
    ADD_LINE(texCallLine, &texCallLineInd, " ");
    
    ADD_LINE(texCallLine, &texCallLineInd, TexSrcFilename);

    ON_DEBUG(fprintf(stderr, "texCallLineInd: <%s>\n", texCallLine);)

    int SystemCallErrorStatus = system(texCallLine);

    ASSERT(SystemCallErrorStatus == 0, GetErrorString(SYSTEM_CALL_ERROR), SYSTEM_CALL_ERROR);

    free(curLine);
    free(buffer);

    return OK;
}

ERROR_STATUSES TreeDumpBuf(Tree* ptrTree, char** ptrBuffer, size_t* ptrBufferSize, char* curLine) {
    
    ASSERT(ptrTree != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrBuffer  != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrBufferSize != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    size_t curLineInd = 0;

    fprintf(stderr, "(TreeDumpBuf): started!\n");

    char* buffer     = *ptrBuffer; 
    size_t bufferInd = *ptrBufferSize;

    
    fprintf(stderr, "(TreeDumpBuf) BEFORE RECURSIVE CALLS\n");
    fprintf(stderr, "(TreeDumpBuf) buffer: %zu, end of allocated memory: %zu\n", buffer, buffer + TexFileSize - 1);
    fprintf(stderr, "(TreeDumpBuf) curLine: %zu, end of allocated memory: %zu\n", curLine, curLine + MaxTexLineSize - 1);
    
    RUN_SAFE(RecNodeTexDump(ptrTree->root, buffer, &bufferInd, curLine, &curLineInd));    
    
    fprintf(stderr, "(TreeDumpBuf) AFTER RECURSIVE CALLS\n");
    fprintf(stderr, "(TreeDumpBuf) buffer: %zu, end of allocated memory: %zu\n", buffer, buffer + TexFileSize - 1);
    fprintf(stderr, "(TreeDumpBuf) curLine: %zu, end of allocated memory: %zu\n", curLine, curLine + MaxTexLineSize - 1);

    // fprintf(stderr, "ALL BUFFER\n");
    
    // for (int i = 0; i < bufferInd; i++) {
        //     fprintf(stderr, "buffer[%i]: <%c>\n", i, buffer[i]);
        // }
        // exit(0);

    // fprintf(stderr, "(TreeDumpBuf) BEFORE SPRINTF next %i bytes of buffer\n", 20);

    // for (int i = 0; i < 20; i++) {
    //     fprintf(stderr, "(TreeDumpBuf): buffer[%i]: <%c>\n", i + bufferInd, buffer[i + bufferInd]);
    // }

    // fprintf(stderr, "(TreeDumpBuf) AFTER SPRINTF next %i bytes of buffer\n", 20);

    // for (int i = 0; i < 20; i++) {
    //     fprintf(stderr, "(TreeDumpBuf): buffer[%i]: <%c>\n", i + bufferInd, buffer[i + bufferInd]);
    // }

    // fprintf(stderr, "buffer: %zu, buffer + bufferInd: %zu, curLine: %zu\n", buffer, buffer + bufferInd, curLine);

    // exit(0);

    // fprintf(stderr, "(AddLine) AFTERnext %i bytes of buffer\n", 20);
    
    // for (int i = 0; i < 20; i++) {
    //     fprintf(stderr, "(AddLine): buffer[%i]: <%c>\n", i, buffer[i + bufferInd]);
    // }

    // exit(0);

    
    fprintf(stderr, "(TreeDumpBuf): buffer: <%s>, size: %zu\n", buffer, bufferInd);
    
    // exit(0);
    *ptrBuffer     = buffer;
    *ptrBufferSize = bufferInd;

    return OK;
}

ERROR_STATUSES RecNodeTexDump(Node* ptrNode, char* buffer, size_t* ptrBufferInd, char* curLine, size_t* ptrCurLineInd) {
    fprintf(stderr, "(RecNodeTexDump): started in ptrNode: %p, nodeType: %c, opType: %c,  value: %lf, varName: <%s>, left: %p, right: %p\n",
                    ptrNode, ptrNode->nodeType, ptrNode->opType, ptrNode->value, ptrNode->varName, ptrNode->left, ptrNode->right);
    
    fprintf(stderr, "(RecNodeTexDump): curBuffer <%s> having size %zu \n", buffer, *ptrBufferInd);
                    
    if (ptrNode->nodeType == OP) {
        ADD_LINE(buffer, ptrBufferInd, "(");
        fprintf(stderr, "(RecNodeTexDump): wanna print <%s> \n", "(");
    }
    
    
    switch (ptrNode->nodeType) {
        case CONST: {
            fprintf(stderr, "(RecNodeTexDump): CONST found\n");
            
            sprintf(curLine, "%lg", ptrNode->value);
            fprintf(stderr, "(RecNodeTexDump): wanna print <%s>, with size %zu \n", curLine, strlen(curLine));
            ADD_LINE_CLEAN(buffer, ptrBufferInd, curLine, ptrCurLineInd);
            fprintf(stderr, "(RecNodeTexDump): buffer after adding <%s>, size: %zu \n", buffer, *ptrBufferInd);
            break;
        }
        case VAR: {
            fprintf(stderr, "(RecNodeTexDump): VAR found\n");

            sprintf(curLine, "%s", ptrNode->varName);
            fprintf(stderr, "(RecNodeTexDump): wanna print <%s> \n", curLine);
            ADD_LINE_CLEAN(buffer, ptrBufferInd, curLine, ptrCurLineInd);
            break;
        }
        case OP: {
            fprintf(stderr, "(RecNodeTexDump): OP found\n");

            int syntaxGroup = 0;

            switch (ptrNode->opType) {
                case OP_ADD: {
                    syntaxGroup = 1;
                    break;
                }
                case OP_SUB: {
                    syntaxGroup = 1;
                    break;                    
                }
                case OP_MUL: {
                    syntaxGroup = 1;
                    break;
                }
                case OP_DIV: {
                    syntaxGroup = 2;
                    break;
                }
                case OP_POW: {
                    syntaxGroup = 2;
                    break;
                }
                case OP_LOG: {
                    syntaxGroup = 2;
                    break;
                } 
                default: {
                    syntaxGroup = 3;
                    break;
                }
            }

            switch (syntaxGroup) {
                case 1: {
                    fprintf(stderr, "(RecNodeTexDump): FIRST syntax group\n");

                    if (ptrNode->left != NULL) {
                        RecNodeTexDump(ptrNode->left, buffer, ptrBufferInd, curLine, ptrCurLineInd);
                    }

                    fprintf(stderr, "(RecNodeTexDump): left son called successfully\n");

                    switch (ptrNode->opType) {
                        case OP_ADD: sprintf(curLine, "+ ");      break;
                        case OP_SUB: sprintf(curLine, "- ");      break;
                        case OP_MUL: sprintf(curLine, "\\times ");  break;
                    }

                    ADD_LINE_CLEAN(buffer, ptrBufferInd, curLine, ptrCurLineInd);
                    
                    if (ptrNode->right != NULL) {
                        RecNodeTexDump(ptrNode->right, buffer, ptrBufferInd, curLine, ptrCurLineInd);
                    }
                    break;

                }
                case 2: {
                    fprintf(stderr, "(RecNodeTexDump): SECOND syntax group\n");

                    switch (ptrNode->opType) {
                        case OP_DIV: sprintf(curLine, "\\frac{"); break;
                        case OP_POW: sprintf(curLine, "\\left("); break;
                        case OP_LOG: sprintf(curLine, "\\log_");  break;
                    }
                    ADD_LINE_CLEAN(buffer, ptrBufferInd, curLine, ptrCurLineInd);
                    
                    if (ptrNode->left != NULL) {
                        RecNodeTexDump(ptrNode->left, buffer, ptrBufferInd, curLine, ptrCurLineInd);
                    }

                    fprintf(stderr, "(RecNodeTexDump): left son proceed successfully\n");

                    switch (ptrNode->opType) {
                        case OP_DIV: sprintf(curLine, "}{");         break;
                        case OP_POW: sprintf(curLine, "\\right)^{"); break;
                        case OP_LOG: sprintf(curLine, " ");          break;
                    }
                
                    ADD_LINE_CLEAN(buffer, ptrBufferInd, curLine, ptrCurLineInd);

                    if (ptrNode->right != NULL) {
                        RecNodeTexDump(ptrNode->right, buffer, ptrBufferInd, curLine, ptrCurLineInd);
                    }

                    fprintf(stderr, "(RecNodeTexDump): right son proceed successfully\n");

                    switch(ptrNode->opType) {
                        case OP_DIV: sprintf(curLine, "}"); break;
                        case OP_POW: sprintf(curLine, "}"); break;
                    }

                    ADD_LINE_CLEAN(buffer, ptrBufferInd, curLine, ptrCurLineInd);
                    break;
                }
                case 3:
                    fprintf(stderr, "(RecNodeTexDump): THIRD syntax group\n");

                    sprintf(curLine, "\\");
                    ADD_LINE_CLEAN(buffer, ptrBufferInd, curLine, ptrCurLineInd);


                    PrintOpType(ptrNode->opType, buffer, ptrBufferInd);

                    sprintf(curLine, " ");
                    ADD_LINE_CLEAN(buffer, ptrBufferInd, curLine, ptrCurLineInd);
                    
                    fprintf(stderr, "(RecNodeTexDump): wanna print <%s>\n", curLine);
                    ADD_LINE_CLEAN(buffer, ptrBufferInd, curLine, ptrCurLineInd);

                    if (ptrNode->left != NULL) {
                        RecNodeTexDump(ptrNode->left, buffer, ptrBufferInd, curLine, ptrCurLineInd);
                    }

                    break;

                default:
                    return UNKNOWN_OP_TYPE;
            }
            break;
        }
        default: {
            return UNKNOWN_NODE_TYPE;
        }
    }

    if (ptrNode->nodeType == OP) {
        sprintf(curLine, ") ");
        fprintf(stderr, "(RecNodeTexDump): don't wanna print <%s> \n", curLine); 
    }

    ADD_LINE_CLEAN(buffer, ptrBufferInd, curLine, ptrCurLineInd);

    fprintf(stderr, "(RecNodeTexDump): curBuffer <%s> having size %zu \n", buffer, *ptrBufferInd);

    fprintf(stderr, "(RecNodeTexDump): ended in ptrNode: %p\n", ptrNode);

    return OK;
}

ERROR_STATUSES Sketch(Tree* ptrTree, double xL, double xR, double step, const char* filename) {    
    char* buffer     = NULL;
    size_t bufferInd = 0;

    RUN_SAFE(GenerateGraphicFile(ptrTree, &buffer, &bufferInd, xL, xR, step));

    RUN_SAFE(UnlinkFile(filename));
    
    RUN_SAFE(WriteBufferToFile(filename, buffer, bufferInd));
    
    RUN_SAFE(GetImage());
    // exit(0);

    free(buffer);

    return OK;
}

ERROR_STATUSES GetImage() {
    int SystemCallErrorStatus = system(PlotSystemCallLine);

    ASSERT(SystemCallErrorStatus == 0, GetErrorString(SYSTEM_CALL_ERROR), SYSTEM_CALL_ERROR);

    return OK;
}

ERROR_STATUSES GenerateGraphicFile(Tree* ptrTree, char** ptrBuffer, size_t* ptrBufferSize, double xL, double xR, double step) {
    ASSERT(ptrTree      != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrBuffer    != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrBufferSize != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    fprintf(stderr, "(GenerateGraphicFile): started\n");

    RUN_SAFE(TreeVerify(ptrTree));

    char* buffer = (char*)calloc(DatFileSize, sizeof(buffer[0]));
    
    ASSERT(buffer != NULL, GetErrorString(NOT_ENOUGH_MEMORY), NOT_ENOUGH_MEMORY);
    
    size_t bufferInd = 0;
    
    char* curLine = (char*)calloc(MaxDatLineSize, sizeof(curLine[0]));
    
    ASSERT(curLine != NULL, GetErrorString(NOT_ENOUGH_MEMORY), NOT_ENOUGH_MEMORY);
    
    RUN_SAFE(GetGraphicPoints(ptrTree->root, buffer, &bufferInd, curLine, xL, xR, step));    
    
    *ptrBuffer     = buffer;
    *ptrBufferSize = bufferInd;

    fprintf(stderr, "(GenerateGraphicFile): buffer: <%s>, buffer size: %zu\n", 
                     buffer, bufferInd);

    fprintf(stderr, "(GenerateGraphicFile): ended\n");

    return OK;
}

ERROR_STATUSES GetGraphicPoints(Node* node, char* buffer, size_t* ptrBufferSize,
                                char* curLine, double xL, double xR, double step) {
    double y = 0;

    size_t curLineInd = 0;

    fprintf(stderr, "(GetGraphicPoints): buffer BEFORE ALL calculations: <%s>, buffer size: %zu\n", 
                buffer, *ptrBufferSize);

    sprintf(curLine, "x\ty\n");
    RUN_SAFE(AddLineClean(buffer, ptrBufferSize, curLine, &curLineInd));

    for (double x = xL; x < xR; x += step) {
        RUN_SAFE(Calculate(node, x, &y));
        
        sprintf(curLine, "%lg\t %lg\n", x, y);

        fprintf(stderr, "(GetGraphicPoints): got point(%lg, %lg)\n", x, y);
        fprintf(stderr, "(GetGraphicPoints): curLine<%s>\n", curLine);

        RUN_SAFE(AddLineClean(buffer, ptrBufferSize, curLine, &curLineInd));
        // exit(0);
    }

    fprintf(stderr, "(GetGraphicPoints): buffer after ALL calculations: <%s>, buffer size: %zu\n", 
                    buffer, *ptrBufferSize);

    return OK;
}

ERROR_STATUSES Calculate(Node* node, double x, double* ptrY) {
    //  assuming that all variables are X, and we got X value, have to find result of tree
    int syntaxGroup = 0;

    switch (node->nodeType) {
        case (CONST): {
            *ptrY = node->value;
            return OK;       
        }
        case (OP): {
            switch (node->opType) {
                case OP_ADD: syntaxGroup = 1; break;
                case OP_SUB: syntaxGroup = 1; break;
                case OP_MUL: syntaxGroup = 1; break;
                case OP_DIV: syntaxGroup = 1; break;
                case OP_POW: syntaxGroup = 1; break;
                case OP_LOG: syntaxGroup = 1; break;
                default:     syntaxGroup = 2; break;
            }
            break;
        }
        case (VAR): {
            *ptrY = x;
            return OK;
        } 
        default: 
            return UNKNOWN_NODE_TYPE;
    }

    double y1 = 0, y2 = 0;

    switch (syntaxGroup) {
        case 1: {
            ASSERT(node->left && node->right, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

            RUN_SAFE(Calculate(node->left, x, &y1));
            
            RUN_SAFE(Calculate(node->right, x, &y2));

            switch (node->opType) {
                case (OP_ADD): *ptrY = y1 + y2; break;
                case (OP_SUB): *ptrY = y1 - y2; break;
                case (OP_MUL): *ptrY = y1 * y2; break;
                case (OP_DIV): *ptrY = y1 / y2; break;
                case (OP_POW): *ptrY = pow(y1, y2); break;
                case (OP_LOG): *ptrY = log(y2) / log(y1); break;
                default: return UNKNOWN_OP_TYPE;
            }
            break;
        }   
        case 2: {
            ASSERT(node->left, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

            RUN_SAFE(Calculate(node->left, x, &y1));

            switch (node->opType) {
                case (OP_SIN): *ptrY = sin(y1); break;
                case (OP_COS): *ptrY = cos(y1); break;
                case (OP_TG ): *ptrY = tan(y1); break;
                case (OP_CTG): *ptrY = 1 / tan(y1); break;
                case (OP_ARCSIN): *ptrY = asin(y1); break;
                case (OP_ARCCOS): *ptrY = acos(y1); break;
                case (OP_ARCTG):  *ptrY = atan(y1); break;
                case (OP_ARCCTG): *ptrY = atan2(1.0, y1); break;
                case (OP_SH):     *ptrY = sinh(y1); break;
                case (OP_CH):     *ptrY = cosh(y1); break;
                case (OP_TH):     *ptrY = tanh(y1); break;
                default: return UNKNOWN_OP_TYPE;
            }
            break;
        }
        default:
            return UNKNOWN_OP_TYPE;
    }

    return OK;
}

ERROR_STATUSES Diff(Node* node, Node** ptrRes) {
    ASSERT(node   != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrRes != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    ON_DEBUG(fprintf(stderr, "(Diff): node: %p, ptrRes: %p\n", node, ptrRes);)

    switch (node->nodeType) {
        case CONST: {
            RUN_SAFE(DiffConst(node, ptrRes));

            break;
        }  
        case VAR: {
            RUN_SAFE(DiffVar(node, ptrRes));

            break;
        }
        case OP: {
            RUN_SAFE(DiffOp(node, ptrRes));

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

ERROR_STATUSES GetTaylor(Tree* ptrTree, Tree* ptrRes, double x0, int nTaylor) {
    ERROR_STATUSES NodeCreateErrorStatus = OK;
    
    // printf("Введите степень разложения: ");

    // if (!scanf("%i", &nTaylor)) {
    //     printf("Ты не так ввёл число, пока\n");
    //     return DIFF_INPUT_ERROR;
    // }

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

bool IsEqual(double val1, double val2) {
    return fabs(val1 - val2) < eps;
}

ERROR_STATUSES GenerateIntroduction(char* buffer, size_t* ptrBufferInd) {
    ASSERT(buffer       != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrBufferInd != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    size_t bufferInd = *ptrBufferInd;

    ADD_LINE(buffer, &bufferInd, "\\title{Отчёт о вычислении производной функции}\n");
    ADD_LINE(buffer, &bufferInd, "\\author{Black Samorezus}\n");
    ADD_LINE(buffer, &bufferInd, "\\date{\\today}\n");
    ADD_LINE(buffer, &bufferInd, "\\begin{document}\n\\maketitle\n");
    
    
    ADD_LINE(buffer, &bufferInd, "\\section{Введение}\n");
    ADD_LINE(buffer, &bufferInd, "Это методическое пособие предназначено для первого семинара по математическому анализу.");
    ADD_LINE(buffer, &bufferInd, "Оно обеспечивает быстрый старт, благодаря структурированной и последовательной подаче информации.");
    ADD_LINE(buffer, &bufferInd, "В ходе работы с ним первокурсник технического вуза научится брать производные и решать простейшие задачи.");
    
    ADD_LINE(buffer, &bufferInd, "\\section{Разминка}\n");
    ADD_LINE(buffer, &bufferInd, "Начнём с несложного выражения:\n");
    
    *ptrBufferInd = bufferInd;

    return OK;
}

ERROR_STATUSES GenerateDerivative(char* buffer, size_t* ptrBufferInd, char* curLine, Tree* from, Tree* to) {

    size_t bufferInd = *ptrBufferInd;

    int randInd = rand() % (sizeof(CommentsArr) / sizeof(CommentsArr[0]));

    ADD_LINE(buffer, &bufferInd, CommentsArr[randInd]);


    RUN_SAFE(Diff(from->root, &(to->root)));
    RUN_SAFE(FoldConst(&to->root));
    
    ADD_LINE(buffer, &bufferInd, "\\begin{dmath*}\n");    
    RUN_SAFE(TreeDumpBuf(to, &buffer, &bufferInd, curLine));
    ADD_LINE(buffer, &bufferInd, "\\end{dmath*}\n");
    
    *ptrBufferInd = bufferInd;
    
    return OK;
}

ERROR_STATUSES GenerateGraphicReport(char* buffer, size_t* ptrBufferInd, Tree* ptrTree) {
    size_t bufferInd = *ptrBufferInd;

    Tree diffTree = {}, taylorTree = {};
    
    RUN_SAFE(TreeInit(&diffTree));
    RUN_SAFE(TreeInit(&taylorTree));


    Diff(ptrTree->root, &diffTree.root);
    FoldConst(&diffTree.root);

    GetTaylor(ptrTree, &taylorTree, 1.0, 2);

    RUN_SAFE(Sketch(ptrTree,   0, 2, 0.001, "GraphicDataF.dat"));
    RUN_SAFE(Sketch(&diffTree,   0, 2, 0.001, "GraphicDataD.dat"));
    RUN_SAFE(Sketch(&taylorTree, 0, 2, 0.001, "GraphicDataT.dat"));

    RUN_SAFE(GetImage());

    ADD_LINE(buffer, &bufferInd, "\\begin{figure}\n");

    ADD_LINE(buffer, &bufferInd, "\\centering\n");
    ADD_LINE(buffer, &bufferInd, "\\includegraphics[scale=0.5]{graphic.png}\n");

    ADD_LINE(buffer, &bufferInd, "\\end{figure}\n");

    *ptrBufferInd = bufferInd;
    
    return OK;
}