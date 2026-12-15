#define MAINFILE

#include <stdio.h>
#include <ctype.h>
#include <string.h>

#include "MyError.h"
#include "MyAssert.h"
#include "Tree.h"
#include "Lib.h"
#include "Reader.h"

#define CONST(node, value, parent) RUN_SAFE(NodeCreate(&node, CONST, EMPTY_OP, value, NULL, NULL, NULL, parent));

#define RES_CMP(s, i) (strncmp(s, ReservedNames[i].line, ReservedNames[i].size) == 0)

struct Token {
    Node* node;
    size_t row, pos;
};

struct ArrToken{
    size_t size, capacity;
    Token* arr;
};

const int MaxTokens = 1024;

const char* sourceFilename = "code.ru";

const char* LogFilename = "Lexer.log";
FILE* ptrLog = NULL;

const String ReservedNames[] = {
    {.line = "дружба", .size = strlen("дружба")},
    {.line = "рознь", .size =  strlen("рознь")},
    {.line = "мороз", .size =  strlen("мороз")},
    {.line = "копьё", .size =  strlen("копьё")},
};

// String s = {.line = "мяу", .size = sizeof("мяу") / sizeof("а")};
// const char* line = NULL;
// int   p = 0;

//33

ERROR_STATUSES GetG(Token** ptrToken, Node** ptrNode, String* index);
ERROR_STATUSES GetE(Token** ptrToken, Node** ptrNode, String* index);
// ERROR_STATUSES GetT(int* ptrVal);
// ERROR_STATUSES GetP(int* ptrVal);
ERROR_STATUSES GetN(Token** ptrToken, Node** ptrNode, String* index);

ERROR_STATUSES RunLexer(Text* ptrText, ArrToken* ptrTokens);
ERROR_STATUSES SyntaxError(size_t row, size_t pos, String* index);

ERROR_STATUSES HandleN(   char** ptrBuffer, ArrToken* ptrTokens, size_t row, size_t pos, String* index);
ERROR_STATUSES HandleOp(char** ptrBuffer, ArrToken* ptrTokens, size_t row, size_t pos,
                        String* index, size_t opInd, OP_TYPES opType);

ERROR_STATUSES ArrInsert(ArrToken* ptrTokens, NODE_TYPES nodeType, OP_TYPES opType, 
                         TreeElement_t val, char* varName);

ERROR_STATUSES ArrRealloc(ArrToken* ptrTokens);

ERROR_STATUSES RunSyntaxAnalysis(ArrToken tokens, Tree* ptrTree, String* index);

int main() {
    ptrLog = fopen(LogFilename, "w+");

    // fprintf(ptrLog, "size of дружба %zu\n", ReservedNames[0].size);
    // exit(0);
    // const char* string = "(2+3-6)*6$";

    Text srcText = {};

    RUN_SAFE(ReadText(sourceFilename, true, &srcText));

    ArrToken tokens = {};
    tokens.capacity = MaxTokens;
    tokens.arr = (Token*) calloc(MaxTokens, sizeof(tokens.arr[0]));
    
    ASSERT(tokens.arr != NULL, GetErrorString(NOT_ENOUGH_MEMORY), NOT_ENOUGH_MEMORY);
    
    RUN_SAFE(RunLexer(&srcText, &tokens));
    
    for (int i = 0; i < tokens.size; i++) {
        Token token = tokens.arr[i];
        Node* node  = token.node;
        
        // fprintf(stderr, "token[%i]: node: %p\n", i, tokens.arr[i].node);
        fprintf(stderr, "Tokens[%i]: node: %p, nodeType: %c, opType: %c, val: %i\n",
            i, node, node->nodeType, node->opType, node->value);
    }
    
    // exit(0);

    Tree synTree = {};
    RUN_SAFE(TreeInit(&synTree));

    RUN_SAFE(RunSyntaxAnalysis(tokens, &synTree, srcText.index));
    
    RUN_SAFE(TreeVizDump(&synTree));

    RUN_SAFE(TreeDestroy(&synTree));

    return 0;
}

ERROR_STATUSES GetG(Token** ptrToken, Node** ptrNode, String* index) {
    Node node = *((**ptrToken).node);

    fprintf(ptrLog, "Started GetG: ptrToken: <%p>, nodeType: %i\n", ptrToken, node.nodeType);
    // exit(0);
    RUN_SAFE(GetE(ptrToken, ptrNode, index));

    fprintf(ptrLog, "Ended GetG: ptrToken: <%p>\n", ptrToken);
    fflush(ptrLog);

    return OK;
}

ERROR_STATUSES GetE(Token** ptrToken, Node** ptrNode, String* index) {    
    Node debugNode = *((**ptrToken).node);

    fprintf(ptrLog, "Started GetE, ptrToken: %p, nodeType: %i\n",
                     ptrToken, debugNode.nodeType);
    fflush(ptrLog);

    RUN_SAFE(GetN(ptrToken, ptrNode, index));

    Node* node = (*ptrToken)->node;

    debugNode = *((**ptrToken).node);

    fprintf(ptrLog, "GetE after calling first GetN, token:%p, node: {nodeType: %c, opType: %c}\n", *ptrToken, node->nodeType, node->opType);

    fprintf(ptrLog, "current node nodeType: %i, opType: %c\n", debugNode.nodeType, debugNode.opType);
    // exit(0);

    while (*ptrToken && (**ptrToken).node &&  ((**ptrToken).node->opType == OP_ADD ||
          (**ptrToken).node->opType == OP_SUB)) {

        fprintf(ptrLog, "1 part +- FOUND\n");
        
        Node* leftSon = *ptrNode; 
        
        *ptrNode = (*ptrNode)->parent;

        Node curNode = *((**ptrToken).node);
        
        NodeCreate(&(*ptrNode), curNode.nodeType, curNode.opType, curNode.value, curNode.varName, 
                   NULL, NULL, NULL);

        fprintf(ptrLog, "ptrNode: %p\n", *ptrNode);

        // exit(0);
        **ptrNode = *((**ptrToken).node);

        debugNode = **ptrNode;

        fprintf(ptrLog, "+- FOUND: have node: %p, nodeType: %i, opType: %c\n",
                         *ptrNode, debugNode.nodeType, debugNode.opType);

        (**ptrNode).left = leftSon;

        *ptrToken = *ptrToken + 1;

        RUN_SAFE(GetN(ptrToken, &(**ptrNode).right, index)); // ЗАМЕНИ НА T для поддержки */

        fprintf(ptrLog, "Just after N: %p\n", *ptrToken);
        fprintf(ptrLog, "Just after N: token %p\n", (**ptrToken).node);
        
        fflush(ptrLog);
    }

    fprintf(ptrLog, "Ended GetE: ptrToken: %p\n", ptrToken);
    fflush(ptrLog);

    return OK;
}

// ERROR_STATUSES GetT(Token** ptrToken, Node** ptrNode, String* index) {
//     fprintf(ptrLog, "Started GetT, ptrToken: %p\n", ptrToken);

//     RUN_SAFE(GetN(ptrToken, ptrNode, index)); // Сделай GetP, чтоб со скобочками и перемными

//     while (s[p] == '*' || s[p] == '/') {
//         int op = s[p];
//         p++;
        
//         RUN_SAFE(GetP(&val2));

//         if (op == '*') {
//             val *= val2;
//         } else {
//             val /= val2;
//         }
//     }

//     *ptrVal = val;

//     fprintf(ptrLog, "Ended GetT: %i\n", val);

//     return OK;
// }

// ERROR_STATUSES GetP(int* ptrVal) {
//     fprintf(ptrLog, "Started GetP\n");

//     int   val     = 0;
//     char* varName = NULL;

//     if (s[p] == '(') {
//         p++;

//         RUN_SAFE(GetE(&val));

//         ASSERT(s[p] == ')', GetErrorString(SYNTAX_ERROR), SYNTAX_ERROR);
//         p++;
//     } else if (isdigit(s[p])) {
//         RUN_SAFE(GetN(&val));
//     } else {
//         return SYNTAX_ERROR;
//     }

//     *ptrVal = val;

//     fprintf(ptrLog, "Ended GetP val: %i\n", val);

//     return OK;
// }

ERROR_STATUSES GetN(Token** ptrToken, Node** ptrNode, String* index) {
    fprintf(ptrLog, "Started GetN token: %p\n", *ptrToken);

    Token token = **ptrToken;
    Node  node  = *(token.node);

    if (!(node.nodeType == CONST && node.opType == EMPTY_OP)) {
        return SyntaxError(token.row, token.pos, index);
    }

    fprintf(ptrLog, "Just before insertion to tree token: %p\n", *ptrToken);

    CONST(*ptrNode, token.node->value, NULL);

    Node debugNode = **ptrNode;

    fprintf(ptrLog, "Added node to tree: (type: %i, opType: %c, val: %i, varName: %p)\n",
                     debugNode.nodeType, debugNode.opType, debugNode.value, debugNode.varName);
    // exit(0);
    *ptrToken = *ptrToken + 1;

    fprintf(ptrLog, "Ended GetN token: %p\n", *ptrToken);
    fflush(ptrLog);
        
    return OK;
}

ERROR_STATUSES RunLexer(Text* ptrText, ArrToken* ptrTokens) {
    ASSERT(ptrText,   GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrTokens, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    size_t pos = 0;
    for (size_t row = 0; row < ptrText->maxLines; row++) {
        char* ch = ptrText->index[row].line;
        while (*ch != '$') {
            pos = ch - ptrText->index[row].line;
            fprintf(ptrLog, "(RunLexer) ch: <%s>, pos: %i\n", ch, pos);

            if (isspace(*ch)) {
                ch++;
            } 
            else if (isdigit(*ch)) {
                HandleN(&ch, ptrTokens, row, pos, ptrText->index);
            } 
            else if (RES_CMP(ch, 0)) {
                HandleOp(&ch, ptrTokens, row, pos, ptrText->index, 0, OP_ADD);
            }
            else if (RES_CMP(ch, 1)) {
                HandleOp(&ch, ptrTokens, row, pos, ptrText->index, 1, OP_SUB);
            }
            else if (RES_CMP(ch, 2)) {
                HandleOp(&ch, ptrTokens, row, pos, ptrText->index, 2, OP_MUL);
            }
            else if (RES_CMP(ch, 3)) {
                HandleOp(&ch, ptrTokens, row, pos, ptrText->index, 3, OP_DIV);
            }
            else {
                return SyntaxError(row, pos, ptrText->index);
            }
            ch++;
        }
    }

    fprintf(stderr, "----------END OF RUN LEXER----------\n");

    // exit(0);

    for (int i = 0; i < ptrTokens->size; i++) {
        Token token = ptrTokens->arr[i];
        Node* node  = token.node;

        // fprintf(stderr, "token[%i]: node: %p\n", i, ptrTokens->arr[i].node);
        fprintf(stderr, "Tokens[%i]: node: %p, nodeType: %c, opType: %c, val: %i\n",
                         i, node, node->nodeType, node->opType, node->value);
    }

    fprintf(stderr, "----------END OF RUN LEXER----------\n");

    return OK;
}
// bool IsCyr(char c) {
//     return c >= 'а'&& c <= ''
// }

ERROR_STATUSES SyntaxError(size_t row, size_t pos, String* index) {
    fprintf(ptrLog, "------SYNTAX ERROR START-----\n");
    fprintf(ptrLog, "%s\n", index[row].line + pos);
    fprintf(ptrLog, "SYNTAX ERROR on %zu row, %zu pos\n", row, pos);
    fprintf(ptrLog, "------SYNTAX ERROR END-----\n");
    return SYNTAX_ERROR;
}

ERROR_STATUSES HandleN(char** ptrBuffer, ArrToken* ptrTokens, size_t row, size_t pos, String* index) {
    ASSERT(ptrBuffer, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrTokens, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    char* buffer      = *ptrBuffer;
    char* afterBuffer = NULL;

    TreeElement_t val = strtol(buffer, &afterBuffer, 10);

    fprintf(ptrLog, "(HandleN): started, buffer: %p, afterBuffer: %p, val: %i\n", buffer, afterBuffer, val);
    fprintf(ptrLog, "(HandleN): started, buffer: <%s>, afterBuffer: <%s>\n", buffer, afterBuffer);
    
    if (afterBuffer != buffer) {
        fprintf(ptrLog, "(HandleN): scanned number successfully, got %i\n", val);
        
        ArrInsert(ptrTokens, CONST, EMPTY_OP, val, NULL);
    } else {
        return SyntaxError(row, pos, index);
    }

    *ptrBuffer = afterBuffer;

    fprintf(ptrLog, "(HandleN): ended, buffer: %p\n", *ptrBuffer);
    
    return OK;
}

ERROR_STATUSES HandleOp(char** ptrBuffer, ArrToken* ptrTokens, size_t row, size_t pos, 
                        String* index, size_t opInd, OP_TYPES opType) {

    ASSERT(ptrBuffer, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrTokens, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    char* buffer      = *ptrBuffer;

    fprintf(ptrLog, "(HandleOp): started buffer: %p, <%s>\n", buffer, buffer);

    ArrInsert(ptrTokens, OP, opType, 0, NULL);

    *ptrBuffer = buffer + ReservedNames[opInd].size;

    return OK;
}

ERROR_STATUSES ArrInsert(ArrToken* ptrTokens, NODE_TYPES nodeType,
                         OP_TYPES opType, TreeElement_t val, char* varName) {
    ASSERT(ptrTokens, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    fprintf(ptrLog, "(ArrInsert): started, ptrTokens: %p, nodeType: %i, opType: %c, val: %i, varName: <%s>\n", 
                     ptrTokens, nodeType, opType, val, varName);

                     
    if (ptrTokens->size + 1 == ptrTokens->capacity) {
        ArrRealloc(ptrTokens);
    }
    
    Node* node = ptrTokens->arr[ptrTokens->size].node;

    RUN_SAFE(NodeCreate(&node, nodeType, opType, val, varName, NULL, NULL, NULL));

    fprintf(ptrLog, "(ArrInsert): node created: %p on ind: %i\n", node, ptrTokens->size); 

    fprintf(ptrLog, "(ArrInsert): info about node: (type: %i, opType: %c, val: %i)\n",
                     node->nodeType, node->opType, node->value); 

    ptrTokens->arr[ptrTokens->size].node = node;
    // exit(0);

    if (ptrTokens->size > 0) {
        Node* prevNode = ptrTokens->arr[ptrTokens->size - 1].node;
        
        fprintf(ptrLog, "prevNode: %p\n", prevNode);

        if (prevNode != NULL) {
            fprintf(ptrLog, "(ArrInsert): previous node: nodeType: %i, opType: %c, val: %i\n",
                prevNode->nodeType, prevNode->opType, prevNode->value); 

            // exit(0);
            fprintf(ptrLog, "(ArrInsert): previous node: nodeType: %i, opType: %c, val: %i, varName: %p\n",
                prevNode->nodeType, prevNode->opType, prevNode->value, prevNode->varName); 
        }
    }
    // exit(0);
        

    ptrTokens->size++;

    return OK;
}

ERROR_STATUSES ArrRealloc(ArrToken* ptrTokens) {
    ASSERT(ptrTokens, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    if (ptrTokens->size + 1 == ptrTokens->capacity) {
        ptrTokens->arr = (Token*) realloc(ptrTokens->arr, ptrTokens->capacity * 2 * sizeof(ptrTokens->arr[0]));

        ASSERT(ptrTokens->arr, GetErrorString(NOT_ENOUGH_MEMORY), NOT_ENOUGH_MEMORY);

        ptrTokens->capacity *= 2;
    }

    return OK;
}

ERROR_STATUSES RunSyntaxAnalysis(ArrToken tokens, Tree* ptrTree, String* index) {
    ASSERT(tokens.capacity >= tokens.size,  GetErrorString(ARR_CAP_SIZE), ARR_CAP_SIZE);

    ASSERT(tokens.arr,  GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrTree, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    ptrTree->size = tokens.size;
    
    RUN_SAFE(GetG(&tokens.arr, &ptrTree->root, index));

    fprintf(ptrLog, "GetG callback successfully!\n");
    
    Node root = *(ptrTree->root);

    fprintf(ptrLog, "node: %p, nodeType: %i, opType: %c, val: %i, varName: %p, left: %p, right: %p\n",
                     ptrTree->root, root.nodeType, root.opType, root.value, root.varName, root.left, root.right);
    
    fflush(ptrLog);

    return OK;
}
