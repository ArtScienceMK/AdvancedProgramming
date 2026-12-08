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

#define ADD_LINE_CHECK ASSERT(AddLineErrorStatus == OK, GetErrorString(AddLineErrorStatus), AddLineErrorStatus);

#define ADD_LINE(buffer, ptrBufferInd, curLine) AddLineErrorStatus = AddLine(buffer, ptrBufferInd, curLine);\
        ADD_LINE_CHECK

#define ADD_LINE_CLEAN_CHECK ASSERT(AddLineCleanErrorStatus == OK, GetErrorString(AddLineCleanErrorStatus), AddLineCleanErrorStatus);

#define ADD_LINE_CLEAN(buffer, ptrBufferInd, curLine) AddLineCleanErrorStatus = AddLineClean(buffer, ptrBufferInd, curLine);\
        ADD_LINE_CLEAN_CHECK        


int DUMP_CNT = 1;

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

const int   TexFileSize      = 30000;
const int MaxTexLineSize     = 300;

const char* DatFilename      = "GraphicData.dat";
const int   DatFileSize      = 10000;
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
const char* PlotSystemCallLine   = "gnuplot -p -e \"set autoscale; plot 'GraphicData.dat' using 1:2\"\n";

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

    ERROR_STATUSES RecNodeDestroyErrorStatus = RecNodeDestroy(ptrTree->root);

    ASSERT(RecNodeDestroyErrorStatus == OK, GetErrorString(RecNodeDestroyErrorStatus),
           RecNodeDestroyErrorStatus);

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

    ERROR_STATUSES NodeInsertErrorStatus = NodeInsert(ptrTree->root, value);

    ASSERT(NodeInsertErrorStatus == OK, GetErrorString(NodeInsertErrorStatus),
            NodeInsertErrorStatus);

    ptrTree->size = ptrTree->size + 1;

    return OK;
}

ERROR_STATUSES NodeInsert(Node* ptrNode, TreeElement_t value) {
    
    ERROR_STATUSES NodeVerifyErrorStatus = NodeVerify(ptrNode);

    ASSERT(NodeVerifyErrorStatus == OK, GetErrorString(NodeVerifyErrorStatus),
           NodeVerifyErrorStatus);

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

    ERROR_STATUSES NodeAddErrorStatus = NodeAdd(ptrNode, isLeftSon);

    if (isLeftSon) {
        ptrNode->left->value = value;
    } else {
        ptrNode->right->value = value;
    }

    ASSERT(NodeAddErrorStatus == OK, GetErrorString(NodeAddErrorStatus),
            NodeAddErrorStatus);

    return OK;
}

ERROR_STATUSES NodeAdd(Node* ptrParent, bool isLeftSon) {

    ERROR_STATUSES NodeVerifyErrorStatus = NodeVerify(ptrParent);

    ASSERT(NodeVerifyErrorStatus == OK, GetErrorString(NodeVerifyErrorStatus),
           NodeVerifyErrorStatus);

    Node* ptrNode = NULL;

    ERROR_STATUSES NodeCreateErrorStatus = NodeCreate(&ptrNode, EMPTY_NODE, EMPTY_OP, NAN, NULL, NULL, NULL, ptrParent);

    ASSERT(NodeCreateErrorStatus == OK, GetErrorString(NodeCreateErrorStatus), NodeCreateErrorStatus);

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
    ERROR_STATUSES NodeVerifyErrorStatus = NodeVerify(ptrNode);

    ASSERT(NodeVerifyErrorStatus == OK, GetErrorString(NodeVerifyErrorStatus),
           NodeVerifyErrorStatus);

    if (ptrNode->left != NULL) {
        NodeVerifyErrorStatus = RecNodeVerify(ptrNode->left);

        ASSERT(NodeVerifyErrorStatus == OK, GetErrorString(NodeVerifyErrorStatus),
               NodeVerifyErrorStatus);
    }
    if (ptrNode->right != NULL) {
        NodeVerifyErrorStatus = RecNodeVerify(ptrNode->right);

        ASSERT(NodeVerifyErrorStatus == OK, GetErrorString(NodeVerifyErrorStatus),
               NodeVerifyErrorStatus);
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
    ERROR_STATUSES TreeVerifyErrorStatus = TreeVerify(ptrTree);

    ASSERT(TreeVerifyErrorStatus == OK, GetErrorString(TreeVerifyErrorStatus),
           TreeVerifyErrorStatus);
    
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
    ERROR_STATUSES TreeVerifyErrorStatus = TreeVerify(ptrTree);

    ASSERT(TreeVerifyErrorStatus == OK, GetErrorString(TreeVerifyErrorStatus),
           TreeVerifyErrorStatus);
    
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

    sprintf(curLine + curLineInd, "(");
    curLineInd++;
    
    if (!ptrNode) {

        sprintf(curLine + curLineInd, "nil)");
        curLineInd += strlen("nil)");

        *ptrCurLineInd = curLineInd;
        
        fprintf(stderr, "(RecNodePrintToLine): IS LEAF ptrNode: %p, curLine: <%s>, curLineInd: %zu\n", 
                          ptrNode, curLine, *ptrCurLineInd);

        return OK;
    }
    
    char* line      = NULL;
    size_t lineSize = 0;

    switch (ptrNode->nodeType) {
        case OP: {
            ERROR_STATUSES PrintOpTypeErrorStatus = PrintOpType(ptrNode->opType, &line, &lineSize);

            ASSERT(PrintOpTypeErrorStatus == OK, GetErrorString(PrintOpTypeErrorStatus),
                   PrintOpTypeErrorStatus);
            break;
        }
        case CONST: {

            ERROR_STATUSES PrintDoubleErrorStatus = PrintDouble(ptrNode->value, &line, &lineSize);

            ASSERT(PrintDoubleErrorStatus == OK, GetErrorString(PrintDoubleErrorStatus), 
                   PrintDoubleErrorStatus);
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

    if (ptrNode->nodeType != VAR) {
        sprintf(curLine + curLineInd, "\"%s\" ", line);
        curLineInd += lineSize + 3;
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

    sprintf(curLine + curLineInd, ")");
    curLineInd++;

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

    ERROR_STATUSES GenerateDumpFilenameErrorStatus = GenerateDumpFilename(&curDumpFilename, PNG);
    
    ASSERT(GenerateDumpFilenameErrorStatus == OK, GetErrorString(GenerateDumpFilenameErrorStatus), 
           GenerateDumpFilenameErrorStatus);
    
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

ERROR_STATUSES RecNodeVizDump(Node* ptrNode, char* buffer, size_t* ptrBufferInd, char* curLine) {

    sprintf(curLine, "\t %zu [color=\"#000000\", fillcolor=\"#ffea5f\", label=\"{address = %p | node type = %i | op type = %c | info = %lf | varName = %s}\"];\n",
            ptrNode, ptrNode, (NODE_TYPES)ptrNode->nodeType, (char)(ptrNode->opType), ptrNode->value, ptrNode->varName);
    
    ERROR_STATUSES AddLineCleanErrorStatus = AddLineClean(buffer, ptrBufferInd, curLine);

    ASSERT(AddLineCleanErrorStatus == OK, GetErrorString(AddLineCleanErrorStatus),
           AddLineCleanErrorStatus);

    if (ptrNode->left != NULL) {
        RecNodeVizDump(ptrNode->left, buffer, ptrBufferInd, curLine);

        sprintf(curLine, "\t %zu->%zu[color=\"#3ba0ff\"];\n", ptrNode, ptrNode->left);

        AddLineCleanErrorStatus = AddLineClean(buffer, ptrBufferInd, curLine);

        ASSERT(AddLineCleanErrorStatus == OK, GetErrorString(AddLineCleanErrorStatus),
           AddLineCleanErrorStatus);
    }
    if (ptrNode->right != NULL) {
        RecNodeVizDump(ptrNode->right, buffer, ptrBufferInd, curLine);

        sprintf(curLine, "\t %zu->%zu[color=\"#ff3b3b\"];\n", ptrNode, ptrNode->right);

        AddLineCleanErrorStatus = AddLineClean(buffer, ptrBufferInd, curLine);

        ASSERT(AddLineCleanErrorStatus == OK, GetErrorString(AddLineCleanErrorStatus),
           AddLineCleanErrorStatus);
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

    ERROR_STATUSES RecNodeVizDumpErrorStatus = RecNodeVizDump(ptrTree->root, buffer, &bufferInd, curLine);    

    ASSERT(RecNodeVizDumpErrorStatus == OK, GetErrorString(RecNodeVizDumpErrorStatus), 
           RecNodeVizDumpErrorStatus);

    sprintf(curLine, "}");

    ERROR_STATUSES AddLineCleanErrorStatus = AddLineClean(buffer, &bufferInd, curLine);

    ASSERT(AddLineCleanErrorStatus == OK, GetErrorString(AddLineCleanErrorStatus), AddLineCleanErrorStatus);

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

ERROR_STATUSES AddLineClean(char* buffer, size_t* ptrBufferSize, char* toAdd) {
    ERROR_STATUSES AddLineErrorStatus = AddLine(buffer, ptrBufferSize, (const char*)toAdd);

    ASSERT(AddLineErrorStatus == OK, GetErrorString(AddLineErrorStatus),
           AddLineErrorStatus);

    ERROR_STATUSES ClearLineErrorStatus = ClearLine(toAdd);

    ASSERT(ClearLineErrorStatus == OK, GetErrorString(ClearLineErrorStatus),
           ClearLineErrorStatus);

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

    ON_DEBUG(fprintf(stderr, "(WriteBufferToFile): bufferSize: %i\n", bufferSize);)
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

        fprintf(stderr, "(LoadTree): bufferInd before: %i, buffer: <%s>, curLine: <%s>, info: <%c>\n", 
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

        fprintf(stderr, "(LoadTree): bufferInd after : %i\n", bufferInd);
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

    ERROR_STATUSES RecNodePrintToLineErrorStatus = RecNodePrintToLine(ptrTree->root, curLine, &curLineInd);

    ASSERT(RecNodePrintToLineErrorStatus == OK, GetErrorString(RecNodePrintToLineErrorStatus), 
           RecNodePrintToLineErrorStatus);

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

    ERROR_STATUSES AddLineCleanErrorStatus = AddLineClean(buffer, &bufferInd, curLine);

    ASSERT(AddLineCleanErrorStatus == OK, GetErrorString(AddLineCleanErrorStatus), AddLineCleanErrorStatus);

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

ERROR_STATUSES PrintOpType(OP_TYPES opType, char** ptrBuffer, size_t* ptrBufferSize) {
    ASSERT(ptrBuffer     != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrBufferSize != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    char* buffer = (char*) calloc(MaxOpLineSize, sizeof(buffer[0]));

    ASSERT(buffer != NULL, GetErrorString(NOT_ENOUGH_MEMORY), NOT_ENOUGH_MEMORY);
    
    switch (opType) {
        case (OP_ADD):    strcpy(buffer, "+"); break;
        case (OP_SUB):    strcpy(buffer,  "-"); break;
        case (OP_MUL):    strcpy(buffer,  "*"); break;
        case (OP_DIV):    strcpy(buffer,  "/"); break;
        case (OP_POW):    strcpy(buffer,  "^"); break;
        case (OP_LOG):    strcpy(buffer, "log"); break;
        case (OP_SIN):    strcpy(buffer, "sin"); break;
        case (OP_COS):    strcpy(buffer, "cos"); break;
        case (OP_TG):     strcpy(buffer, "tg"); break;
        case (OP_CTG):    strcpy(buffer, "ctg"); break;
        case (OP_ARCSIN): strcpy(buffer, "arcsin"); break;
        case (OP_ARCCOS): strcpy(buffer, "arccos"); break;
        case (OP_ARCTG):  strcpy(buffer, "arctg"); break;
        case (OP_ARCCTG): strcpy(buffer, "arcctg"); break;
        case (OP_SH):     strcpy(buffer, "sh"); break;
        case (OP_CH):     strcpy(buffer, "ch"); break;
        case (OP_TH):     strcpy(buffer, "th"); break;
        default:
            return UNKNOWN_OP_TYPE;
    }

    *ptrBuffer     = buffer;
    *ptrBufferSize = strlen(buffer);

    return OK;
}

ERROR_STATUSES PrintDouble(double value, char** ptrBuffer, size_t* ptrBufferSize) {
    ASSERT(ptrBuffer     != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrBufferSize != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    char* buffer = (char*) calloc(MaxConstLineSize, sizeof(buffer[0]));

    ASSERT(buffer != NULL, GetErrorString(NOT_ENOUGH_MEMORY), NOT_ENOUGH_MEMORY);

    sprintf(buffer, "%lf", value);

    *ptrBuffer     = buffer;
    *ptrBufferSize = strlen(buffer);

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
    ERROR_STATUSES TreeVerifyErrorStatus = TreeVerify(ptrTree);

    ASSERT(TreeVerifyErrorStatus == OK, GetErrorString(TreeVerifyErrorStatus),
           TreeVerifyErrorStatus);

    fprintf(stderr, "(TreeTexDump): started, verification done succesfully!\n");
    
    char* buffer = NULL;

    size_t bufferSize = 0;

    ERROR_STATUSES GenerateTexFileErrorStatus = GenerateTexFile(ptrTree, &buffer, &bufferSize);

    ASSERT(GenerateTexFileErrorStatus == OK, GetErrorString(GenerateTexFileErrorStatus),
           GenerateTexFileErrorStatus);

    fprintf(stderr, "(TreeTexDump): generated .tex file succesfully!\n");
   
    ERROR_STATUSES UnlinkTexFileErrorStatus = UnlinkFile(TexSrcFilename);
    
    ASSERT(UnlinkTexFileErrorStatus == OK, GetErrorString(UnlinkTexFileErrorStatus), UnlinkTexFileErrorStatus);
    
    ERROR_STATUSES WriteBufferToTexFileErrorStatus = WriteBufferToFile(TexSrcFilename, buffer, bufferSize);
    
    ASSERT(WriteBufferToTexFileErrorStatus == OK, GetErrorString(WriteBufferToTexFileErrorStatus),
    WriteBufferToTexFileErrorStatus);
    
    // exit(0);

    char* texCallLine = (char*) calloc(strlen(TexSystemCallTemplate) + 2 * MaxFilenameLen, 
                                       sizeof(texCallLine[0]));
    
    ASSERT(texCallLine != NULL, GetErrorString(NOT_ENOUGH_MEMORY), NOT_ENOUGH_MEMORY);
    
    size_t texCallLineInd = 0;

    ERROR_STATUSES AddLineErrorStatus = OK;

    ADD_LINE(texCallLine, &texCallLineInd, (char*)TexSystemCallTemplate);

    char* curDumpFilename = NULL;

    ERROR_STATUSES GenerateDumpFilenameErrorStatus = GenerateDumpFilename(&curDumpFilename, TEX);
    
    ASSERT(GenerateDumpFilenameErrorStatus == OK, GetErrorString(GenerateDumpFilenameErrorStatus), 
           GenerateDumpFilenameErrorStatus);
    
    ON_DEBUG(fprintf(stderr, "dump filename: <%s>\n", curDumpFilename);)

    ADD_LINE(texCallLine, &texCallLineInd, curDumpFilename);
    ADD_LINE(texCallLine, &texCallLineInd, " ");
    
    ADD_LINE(texCallLine, &texCallLineInd, TexSrcFilename);

    ON_DEBUG(fprintf(stderr, "texCallLineInd: <%s>\n", texCallLine);)

    int SystemCallErrorStatus = system(texCallLine);

    ASSERT(SystemCallErrorStatus == 0, GetErrorString(SYSTEM_CALL_ERROR), SYSTEM_CALL_ERROR);

    free(buffer);

    return OK;

}

ERROR_STATUSES GenerateTexFile(Tree* ptrTree, char** ptrBuffer, size_t* ptrBufferSize) {
    
    fprintf(stderr, "(GenerateTexFile): started!\n");

    char* buffer = (char*)calloc(TexFileSize, sizeof(buffer[0]));
    
    ASSERT(buffer != NULL, GetErrorString(NOT_ENOUGH_MEMORY), NOT_ENOUGH_MEMORY);
    
    fprintf(stderr, "(GenerateTexFile) buffer: %zu, end of allocated memory: %zu\n", buffer, buffer + TexFileSize - 1);

    size_t bufferInd = 0;

    ERROR_STATUSES AddLineCleanErrorStatus = OK;

    ERROR_STATUSES ReadFileReadyErrorStatus = ReadFileReady(TexFileTemplate, buffer, &bufferInd);

    ASSERT(ReadFileReadyErrorStatus == OK, GetErrorString(ReadFileReadyErrorStatus), 
           ReadFileReadyErrorStatus);

    fprintf(stderr, "(GenerateTexFile): read .tex template succesfully: buffer: <%s>!\n", buffer);
    
    fprintf(stderr, "(GenerateTexFile) buffer: %zu, end of allocated memory: %zu\n", buffer, buffer + TexFileSize - 1);

    buffer[bufferInd - 1] = ' ';

    char* curLine = (char*)calloc(MaxTexLineSize, sizeof(curLine[0]));
    
    ASSERT(curLine != NULL, GetErrorString(NOT_ENOUGH_MEMORY), NOT_ENOUGH_MEMORY);

    fprintf(stderr, "(GenerateTexFile) curLine: %zu, end of allocated memory: %zu\n", curLine, curLine + MaxTexLineSize - 1);

    // exit(0);

    fprintf(stderr, "(GenerateTexFile) BEFORE RECURSIVE CALLS\n");
    fprintf(stderr, "(GenerateTexFile) buffer: %zu, end of allocated memory: %zu\n", buffer, buffer + TexFileSize - 1);
    fprintf(stderr, "(GenerateTexFile) curLine: %zu, end of allocated memory: %zu\n", curLine, curLine + MaxTexLineSize - 1);


    ERROR_STATUSES RecNodeTexDumpErrorStatus = RecNodeTexDump(ptrTree->root, buffer, &bufferInd, curLine);    

    ASSERT(RecNodeTexDumpErrorStatus == OK, GetErrorString(RecNodeTexDumpErrorStatus), 
           RecNodeTexDumpErrorStatus);

    fprintf(stderr, "(GenerateTexFile) AFTER RECURSIVE CALLS\n");
    fprintf(stderr, "(GenerateTexFile) buffer: %zu, end of allocated memory: %zu\n", buffer, buffer + TexFileSize - 1);
    fprintf(stderr, "(GenerateTexFile) curLine: %zu, end of allocated memory: %zu\n", curLine, curLine + MaxTexLineSize - 1);
    // fprintf(stderr, "ALL BUFFER\n");

    // for (int i = 0; i < bufferInd; i++) {
    //     fprintf(stderr, "buffer[%i]: <%c>\n", i, buffer[i]);
    // }
    // exit(0);

    // fprintf(stderr, "(GenerateTexFile) BEFORE SPRINTF next %i bytes of buffer\n", 20);

    // for (int i = 0; i < 20; i++) {
    //     fprintf(stderr, "(GenerateTexFile): buffer[%i]: <%c>\n", i + bufferInd, buffer[i + bufferInd]);
    // }

    sprintf(curLine, "\n\\end{dmath*}\n\n\\end{document}\n");

    // fprintf(stderr, "(GenerateTexFile) AFTER SPRINTF next %i bytes of buffer\n", 20);

    // for (int i = 0; i < 20; i++) {
    //     fprintf(stderr, "(GenerateTexFile): buffer[%i]: <%c>\n", i + bufferInd, buffer[i + bufferInd]);
    // }

    // fprintf(stderr, "buffer: %zu, buffer + bufferInd: %zu, curLine: %zu\n", buffer, buffer + bufferInd, curLine);

    // exit(0);

    // fprintf(stderr, "(AddLine) AFTERnext %i bytes of buffer\n", 20);
    
    // for (int i = 0; i < 20; i++) {
    //     fprintf(stderr, "(AddLine): buffer[%i]: <%c>\n", i, buffer[i + bufferInd]);
    // }

    // exit(0);
    fprintf(stderr, "(GenerateTexFile) curLine: <%s>\n", curLine);

    ADD_LINE_CLEAN(buffer, &bufferInd, curLine);

    fprintf(stderr, "(GenerateTexFile): buffer: <%s>, size: %zu\n", buffer, bufferInd);

    *ptrBuffer     = buffer;
    *ptrBufferSize = bufferInd;

    return OK;
}

ERROR_STATUSES RecNodeTexDump(Node* ptrNode, char* buffer, size_t* ptrBufferInd, char* curLine) {
    fprintf(stderr, "(RecNodeTexDump): started in ptrNode: %p, nodeType: %c, opType: %c,  value: %lf, varName: <%s>, left: %p, right: %p\n",
                    ptrNode, ptrNode->nodeType, ptrNode->opType, ptrNode->value, ptrNode->varName, ptrNode->left, ptrNode->right);
    
    // fprintf(stderr, "(RecNodeTexDump): curBuffer <%s> having size %zu \n", buffer, *ptrBufferInd);
                    
    if (ptrNode->nodeType == OP) {
        sprintf(curLine, "(");
        fprintf(stderr, "(RecNodeTexDump): wanna print <%s> \n", curLine);
    }

    size_t curLineInd = 0;

    ERROR_STATUSES AddLineCleanErrorStatus = OK;
    
    ADD_LINE_CLEAN(buffer, ptrBufferInd, curLine);
    
    switch (ptrNode->nodeType) {
        case CONST: {
            fprintf(stderr, "(RecNodeTexDump): CONST found\n");
            
            sprintf(curLine, "%lg", ptrNode->value);
            fprintf(stderr, "(RecNodeTexDump): wanna print <%s>, with size %zu \n", curLine, strlen(curLine));
            ADD_LINE_CLEAN(buffer, ptrBufferInd, curLine);
            fprintf(stderr, "(RecNodeTexDump): buffer after adding <%s>, size: %zu \n", buffer, *ptrBufferInd);
            break;
        }
        case VAR: {
            fprintf(stderr, "(RecNodeTexDump): VAR found\n");

            sprintf(curLine, "%s", ptrNode->varName);
            fprintf(stderr, "(RecNodeTexDump): wanna print <%s> \n", curLine);
            ADD_LINE_CLEAN(buffer, ptrBufferInd, curLine);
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

            char* opLine      = NULL;
            size_t opLineSize = 0;

            switch (syntaxGroup) {
                case 1: {
                    fprintf(stderr, "(RecNodeTexDump): FIRST syntax group\n");

                    if (ptrNode->left != NULL) {
                        RecNodeTexDump(ptrNode->left, buffer, ptrBufferInd, curLine);
                    }

                    fprintf(stderr, "(RecNodeTexDump): left son called successfully\n");

                    switch (ptrNode->opType) {
                        case OP_ADD: sprintf(curLine, "+ ");      break;
                        case OP_SUB: sprintf(curLine, "- ");      break;
                        case OP_MUL: sprintf(curLine, "\\times ");  break;
                    }

                    ADD_LINE_CLEAN(buffer, ptrBufferInd, curLine);
                    
                    if (ptrNode->right != NULL) {
                        RecNodeTexDump(ptrNode->right, buffer, ptrBufferInd, curLine);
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
                    ADD_LINE_CLEAN(buffer, ptrBufferInd, curLine);
                    
                    if (ptrNode->left != NULL) {
                        RecNodeTexDump(ptrNode->left, buffer, ptrBufferInd, curLine);
                    }

                    fprintf(stderr, "(RecNodeTexDump): left son proceed successfully\n");

                    switch (ptrNode->opType) {
                        case OP_DIV: sprintf(curLine, "}{");         break;
                        case OP_POW: sprintf(curLine, "\\right)^{"); break;
                        case OP_LOG: sprintf(curLine, " ");          break;
                    }
                
                    ADD_LINE_CLEAN(buffer, ptrBufferInd, curLine);

                    if (ptrNode->right != NULL) {
                        RecNodeTexDump(ptrNode->right, buffer, ptrBufferInd, curLine);
                    }

                    fprintf(stderr, "(RecNodeTexDump): right son proceed successfully\n");

                    switch(ptrNode->opType) {
                        case OP_DIV: sprintf(curLine, "}"); break;
                        case OP_POW: sprintf(curLine, "}"); break;
                    }

                    ADD_LINE_CLEAN(buffer, ptrBufferInd, curLine);
                    break;
                }
                case 3:
                    fprintf(stderr, "(RecNodeTexDump): THIRD syntax group\n");

                    sprintf(curLine, "\\");
                    curLineInd = 1;


                    PrintOpType(ptrNode->opType, &opLine, &opLineSize);

                    fprintf(stderr, "(RecNodeTexDump): opLine <%s> \n", opLine);

                    strcpy(curLine + curLineInd, opLine);
                    curLineInd += opLineSize;

                    sprintf(curLine + curLineInd, " ");
                    curLineInd += 1;
                    
                    fprintf(stderr, "(RecNodeTexDump): wanna print <%s>\n", curLine);
                    ADD_LINE_CLEAN(buffer, ptrBufferInd, curLine);

                    if (ptrNode->left != NULL) {
                        RecNodeTexDump(ptrNode->left, buffer, ptrBufferInd, curLine);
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

    ADD_LINE_CLEAN(buffer, ptrBufferInd, curLine);

    fprintf(stderr, "(RecNodeTexDump): curBuffer <%s> having size %zu \n", buffer, *ptrBufferInd);

    fprintf(stderr, "(RecNodeTexDump): ended in ptrNode: %p\n", ptrNode);

    return OK;
}

ERROR_STATUSES Sketch(Tree* ptrTree, double xL, double xR, double step) {    
    char* buffer     = NULL;
    size_t bufferInd = 0;

    ERROR_STATUSES ErrorStatusMacros = OK;

    RUN_SAFE(GenerateGraphicFile(ptrTree, &buffer, &bufferInd, xL, xR, step));

    RUN_SAFE(UnlinkFile(DatFilename));
    
    RUN_SAFE(WriteBufferToFile(DatFilename, buffer, bufferInd));
        
    // exit(0);

    int SystemCallErrorStatus = system(PlotSystemCallLine);

    ASSERT(SystemCallErrorStatus == 0, GetErrorString(SYSTEM_CALL_ERROR), SYSTEM_CALL_ERROR);

    free(buffer);

    return OK;
}

ERROR_STATUSES GenerateGraphicFile(Tree* ptrTree, char** ptrBuffer, size_t* ptrBufferSize, double xL, double xR, double step) {
    ASSERT(ptrTree      != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrBuffer    != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrBufferSize != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    fprintf(stderr, "(GenerateGraphicFile): started\n");

    ERROR_STATUSES ErrorStatusMacros = OK;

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

    static ERROR_STATUSES ErrorStatusMacros = OK;

    sprintf(curLine, "x\ty\n");
    RUN_SAFE(AddLineClean(buffer, ptrBufferSize, curLine));

    for (double x = xL; x < xR; x += step) {
        RUN_SAFE(Calculate(node, x, &y));
        
        sprintf(curLine, "%lg\t %lg\n", x, y);

        fprintf(stderr, "(GetGraphicPoints): got point(%lg, %lg)\n", x, y);
        fprintf(stderr, "(GetGraphicPoints): curLine<%s>\n", curLine);

        RUN_SAFE(AddLineClean(buffer, ptrBufferSize, curLine));
    }

    fprintf(stderr, "(GetGraphicPoints): buffer after ALL calculations: <%s>, buffer size: %zu\n", 
                    buffer, *ptrBufferSize);

    return OK;
}

ERROR_STATUSES Calculate(Node* node, double x, double* ptrY) {
    //  assuming that all variables are X, and we got X value, have to find result of tree
    int syntaxGroup = 0;

    static ERROR_STATUSES ErrorStatusMacros = OK;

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

