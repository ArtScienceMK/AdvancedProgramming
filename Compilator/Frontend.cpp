#define MAINFILE

#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <glib.h>

#include "MyError.h"
#include "MyAssert.h"
#include "Tree.h"
#include "Lib.h"
#include "Reader.h"

#define CHECK_TYPE(nType, oType) if (!((*ptrToken && (**ptrToken).node &&  (**ptrToken).node->nodeType == nType)\ 
                        && (**ptrToken).node->opType == oType)) {\
                return SyntaxError((**ptrToken).row, (**ptrToken).pos, index);}

#define SWITCH_OP(ind, type) HandleOp(&ch, ptrTokens, row, pos, ptrText->index, ind, type);

#define RET_SYN_ERROR return SyntaxError(row, pos, index);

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
const int MaxVarLen = 31;

const char* sourceFilename = "code.ru";

const char* LogFilename = "Lexer.log";
FILE* ptrLog = NULL;

const String ReservedNames[] = {
    {.line = "дружба", .size = strlen("дружба")},
    {.line = "рознь", .size =  strlen("рознь")},
    {.line = "мороз", .size =  strlen("мороз")},
    {.line = "копьё", .size =  strlen("копьё")},
    {.line = "ров"  , .size =  strlen("ров")},
    {.line = ";"    , .size =  strlen(";")},
    {.line = "ежели", .size =  strlen("ежели")},
    {.line = "пока",  .size =  strlen("пока")},
    {.line = "труд",  .size =  strlen("труд")},
    {.line = "зов",   .size =  strlen("зов")},
};

// String s = {.line = "мяу", .size = sizeof("мяу") / sizeof("а")};
// const char* line = NULL;
// int   p = 0;

//33

ERROR_STATUSES GetG(     Token** ptrToken, Node** ptrNode, String* index);
ERROR_STATUSES GetE(     Token** ptrToken, Node** ptrNode, String* index);
ERROR_STATUSES GetT(     Token** ptrToken, Node** ptrNode, String* index);

ERROR_STATUSES GetP(     Token** ptrToken, Node** ptrNode, String* index);
ERROR_STATUSES GetN(     Token** ptrToken, Node** ptrNode, String* index);

ERROR_STATUSES GetVar(   Token** ptrToken, Node** ptrNode, String* index);
ERROR_STATUSES GetEmp(   Token** ptrToken, Node** ptrNode, String* index);
ERROR_STATUSES GetA(     Token** ptrToken, Node** ptrNode, String* index);

ERROR_STATUSES GetIf(    Token** ptrToken, Node** ptrNode, String* index);
ERROR_STATUSES GetOp(    Token** ptrToken, Node** ptrNode, String* index);
ERROR_STATUSES GetBlk(   Token** ptrToken, Node** ptrNode, String* index);
ERROR_STATUSES GetWhile( Token** ptrToken, Node** ptrNode, String* index);
ERROR_STATUSES GetFDef(  Token** ptrToken, Node** ptrNode, String* index);
ERROR_STATUSES GetFunc(  Token** ptrToken, Node** ptrNode, String* index);
ERROR_STATUSES GetFCall( Token** ptrToken, Node** ptrNode, String* index);

ERROR_STATUSES RunLexer(Text* ptrText, ArrToken* ptrTokens);
ERROR_STATUSES SyntaxError(size_t row, size_t pos, String* index);

ERROR_STATUSES HandleN(    char** ptrBuffer, ArrToken* ptrTokens, size_t row, size_t pos, String* index);
ERROR_STATUSES HandleOp(   char** ptrBuffer, ArrToken* ptrTokens, size_t row, size_t pos,
                          String* index, size_t opInd, OP_TYPES opType);

ERROR_STATUSES HandleBrace(char** ptrBuffer, ArrToken* ptrTokens, size_t row, size_t pos,
                          String* index);

ERROR_STATUSES HandleVar( char** ptrBuffer, ArrToken* ptrTokens, size_t row, size_t pos, 
                          String* index);

ERROR_STATUSES ArrInsert(ArrToken* ptrTokens, NODE_TYPES nodeType, OP_TYPES opType, 
                         TreeElement_t val, char* varName);

ERROR_STATUSES ArrRealloc(ArrToken* ptrTokens);

ERROR_STATUSES RunSyntaxAnalysis(ArrToken tokens, Tree* ptrTree, String* index);

ERROR_STATUSES SkipSpaces(char** ptrBuffer);

bool IsBrace(char ch);
bool IsVar  (char* buffer);

ERROR_STATUSES LogNode(Node* ptrNode);

ERROR_STATUSES MyFprintf(FILE* ptrFile, char* buffer);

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
    // exit(0);

    RUN_SAFE(TreeVizDump(&synTree));

    RUN_SAFE(TreeDestroy(&synTree));

    return 0;
}

ERROR_STATUSES GetG(Token** ptrToken, Node** ptrNode, String* index) {
    Node node = *((**ptrToken).node);

    fprintf(ptrLog, "Started GetG: ptrToken: <%p>, nodeType: %i\n", ptrToken, node.nodeType);
    // exit(0);
    RUN_SAFE(GetBlk(ptrToken, ptrNode, index));

    fprintf(ptrLog, "Ended GetG: ptrToken: <%p>\n", ptrToken);
    fflush(ptrLog);

    return OK;
}

ERROR_STATUSES GetE(Token** ptrToken, Node** ptrNode, String* index) {    
    Node* debugNode = (**ptrToken).node;

    fprintf(ptrLog, "Started GetE, ptrToken: %p\n", ptrToken);
    LogNode(debugNode);

    fflush(ptrLog);

    RUN_SAFE(GetT(ptrToken, ptrNode, index));

    debugNode = (**ptrToken).node;

    fprintf(stderr, "GetE after calling first GetT, *ptrToken:%p\n", *ptrToken);

    fprintf(stderr, "GetE after calling first GetT, *node:%p\n", debugNode);

    LogNode(debugNode);
    // exit(0);

    while (*ptrToken && (**ptrToken).node &&  ((**ptrToken).node->opType == OP_ADD ||
          (**ptrToken).node->opType == OP_SUB)) {

        fprintf(stderr, "1 part +- FOUND\n");
        
        Node* leftSon = *ptrNode; 
        
        *ptrNode = (*ptrNode)->parent;

        *ptrNode = (**ptrToken).node;

        fprintf(ptrLog, "ptrNode: %p\n", *ptrNode);

        debugNode = *ptrNode;

        fprintf(ptrLog, "+- FOUND\n");
        LogNode(debugNode);

        (**ptrNode).left = leftSon;

        *ptrToken = *ptrToken + 1;

        RUN_SAFE(GetT(ptrToken, &(**ptrNode).right, index)); 

        fprintf(stderr, "(GetE): AFTER GetT\n");
        fprintf(stderr, "(GetE): Just after T: ptrToken: %p\n", ptrToken);
        fprintf(stderr, "(GetE): Just after T: *ptrToken: %p\n", *ptrToken);
        
        debugNode = (**ptrToken).node;
        
        fprintf(stderr, "Just after T: **ptrToken.node: %p\n", debugNode);

        
        LogNode(debugNode);

        fprintf(stderr, "END OF DEBUG OUTPUT\n");
        // exit(0);
        
        fflush(ptrLog);
    }
    
    fprintf(stderr, "Ended GetE: ptrToken: %p\n", ptrToken);
    fflush(ptrLog);

    return OK;
}

ERROR_STATUSES GetT(Token** ptrToken, Node** ptrNode, String* index) {
    Node* debugNode = (**ptrToken).node;

    fprintf(ptrLog, "Started GetT, ptrToken: %p\n", ptrToken);

    RUN_SAFE(GetP(ptrToken, ptrNode, index)); 

    debugNode = (**ptrToken).node;

    LogNode(debugNode);

    while (*ptrToken && (**ptrToken).node &&  ((**ptrToken).node->opType == OP_MUL ||
          (**ptrToken).node->opType == OP_DIV)) {

        fprintf(ptrLog, "1 part */ FOUND\n");
        
        Node* leftSon = *ptrNode; 
        
        *ptrNode = (*ptrNode)->parent;

        *ptrNode = (**ptrToken).node;

        fprintf(ptrLog, "ptrNode: %p\n", *ptrNode);
        
        debugNode = *ptrNode;

        fprintf(stderr, "*/ FOUND:\n");
        LogNode(debugNode);

        (**ptrNode).left = leftSon;

        *ptrToken += 1;

        fprintf(stderr, "MOVE *ptrToken AFTER */\n");
        fprintf(stderr, "*ptrToken: %p\n", *ptrToken);
        
        debugNode = (**ptrToken).node;
        fprintf(stderr, "*node: %p\n", debugNode);

        LogNode(debugNode);

        RUN_SAFE(GetP(ptrToken, &(**ptrNode).right, index));
        
        // debugNode = *((**ptrToken).node);

        fprintf(stderr, "Just after P: %p\n", *ptrToken);
        // LogNode(debugNode);

        fflush(ptrLog);
    }

    // exit(0);

    fprintf(ptrLog, "Ended GetT: ptrToken: %p\n",  ptrToken);
    fprintf(ptrLog, "Ended GetT: *ptrToken: %p\n", *ptrToken);
    
    debugNode = (**ptrToken).node;
    LogNode(debugNode);

    fflush(ptrLog);

    return OK;
}

ERROR_STATUSES GetP(Token** ptrToken, Node** ptrNode, String* index) {
    Node* debugNode = (**ptrToken).node;

    fprintf(ptrLog, "Started GetP, ptrToken: %p\n", *ptrToken);

    Token token = **ptrToken;
    Node  curNode = *(token.node);

    while (curNode.nodeType == EMPTY_NODE && curNode.opType == EMPTY_OP) {
        RUN_SAFE(GetEmp(ptrToken, ptrNode, index));
        token = **ptrToken;
        curNode = *(token.node);
    }
    if (curNode.nodeType == OP && curNode.opType == OP_OP_C_BRACE) {
        fprintf(ptrLog, "FOUND (\n");    
    
        *ptrToken += 1;
        RUN_SAFE(GetE(ptrToken, ptrNode, index));
        
        fprintf(stderr, "END OF BRACE RECURSION\n");    

        ASSERT((**ptrToken).node->nodeType == OP && (**ptrToken).node->opType == OP_CL_C_BRACE, 
               GetErrorString(SYNTAX_ERROR), SyntaxError(token.row, token.pos, index));
        fprintf(stderr, "FOUND )\n");    

        *ptrToken += 1;

        fprintf(stderr, "ptrToken after moving ptr after ): %p\n", ptrToken);
        fprintf(stderr, "*ptrToken: %p\n", *ptrToken);
        
        debugNode = (**ptrToken).node;
        fprintf(stderr, "*node: %p\n", debugNode);

        LogNode(debugNode);
    }
    else if (curNode.nodeType == CONST && curNode.opType == EMPTY_OP) {
            RUN_SAFE(GetN(ptrToken, ptrNode, index));
        }
    else if (curNode.nodeType == VAR && curNode.opType == EMPTY_OP) {
        RUN_SAFE(GetVar(ptrToken, ptrNode, index));
    } 
    else {
        return SyntaxError(token.row, token.pos, index);
    }


    fprintf(ptrLog, "Ended GetP val: ptrToken %p\n",  ptrToken);    
    fprintf(ptrLog, "Ended GetP val: *ptrToken %p\n", *ptrToken);

    debugNode = (**ptrToken).node;

    fprintf(ptrLog, "Ended GetP val: *node %p\n", debugNode);
    
    fflush(ptrLog);
    LogNode((**ptrToken).node);

    fflush(ptrLog);

    return OK;
}

ERROR_STATUSES GetN(Token** ptrToken, Node** ptrNode, String* index) {
    fprintf(ptrLog, "Started GetN token: %p\n", *ptrToken);

    Token token = **ptrToken;
    Node  node  = *(token.node);
    
    if (!(node.nodeType == CONST && node.opType == EMPTY_OP)) {
        return SyntaxError(token.row, token.pos, index);
    }

    fprintf(ptrLog, "Just before insertion to tree token: %p\n", *ptrToken);

    *ptrNode = token.node;
    // CONST(*ptrNode, token.node->value, NULL);

    Node *debugNode = *ptrNode;

    fprintf(ptrLog, "Added node to tree\n");

    LogNode(debugNode);

    // exit(0);
    *ptrToken = *ptrToken + 1;

    fprintf(ptrLog, "Ended GetN token: %p\n", *ptrToken);
    fflush(ptrLog);
        
    return OK;
}

ERROR_STATUSES GetVar(Token** ptrToken, Node** ptrNode, String* index) {
    fprintf(ptrLog, "Started GetVar token: %p\n", *ptrToken);

    Token token = **ptrToken;
    Node  node  = *(token.node);

    LogNode(&node);
    
    if (!(node.nodeType == VAR && node.opType == EMPTY_OP)) {
        return SyntaxError(token.row, token.pos, index);
    }

    fprintf(ptrLog, "(GetVar): Just before insertion to tree token: %p\n", *ptrToken);

    *ptrNode = token.node;
    // CONST(*ptrNode, token.node->value, NULL);

    Node *debugNode = *ptrNode;

    fprintf(ptrLog, "Added node to tree\n");

    LogNode(debugNode);

    // exit(0);
    *ptrToken = *ptrToken + 1;

    fprintf(ptrLog, "Ended GetVar token: %p\n", *ptrToken);
    fflush(ptrLog);
        
    return OK;
}

ERROR_STATUSES GetEmp(Token** ptrToken, Node** ptrNode, String* index) {
    fprintf(ptrLog, "Started GetEmp token: %p\n", *ptrToken);

    Token token = **ptrToken;
    Node  node  = *(token.node);
    
    if (!(node.nodeType == EMPTY_NODE && node.opType == EMPTY_OP)) {
        return SyntaxError(token.row, token.pos, index);
    }

    fprintf(ptrLog, "(GetEmp): Just before skipping: %p\n", *ptrToken);

    *ptrToken = *ptrToken + 1;

    fprintf(ptrLog, "Ended GetEmp token: %p\n", *ptrToken);
    fflush(ptrLog);
        
    return OK;
}

ERROR_STATUSES GetA(Token** ptrToken, Node** ptrNode, String* index) {
    ASSERT(ptrToken,  GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(*ptrToken, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrNode,   GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(index,     GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    
    Node* debugNode = (**ptrToken).node;

    fprintf(ptrLog, "Started GetA token: %p\n", *ptrToken);    
    fprintf(stderr, "Started GetA token: %p\n", *ptrToken);    

    if (*ptrToken && (**ptrToken).node && (**ptrToken).node->nodeType == VAR) {
        RUN_SAFE(GetVar(ptrToken, ptrNode, index));

        debugNode = (**ptrToken).node;

        fprintf(stderr, "GetA after calling GetVar, *ptrToken:%p\n", *ptrToken);

        fprintf(stderr, "GetA after calling GetVar, *node:%p\n", debugNode);

        if (!(*ptrToken && (**ptrToken).node &&  (**ptrToken).node->opType == OP_ASS)) {
            return SyntaxError((**ptrToken).row, (**ptrToken).pos, index);
        }

        fprintf(stderr, "1 part := FOUND\n");
            
        Node* leftSon = *ptrNode; 
        
        *ptrNode = (*ptrNode)->parent;

        *ptrNode = (**ptrToken).node;

        fprintf(ptrLog, "ptrNode: %p\n", *ptrNode);

        debugNode = *ptrNode;

        fprintf(ptrLog, ":= FOUND\n");
        LogNode(debugNode);

        (**ptrNode).left = leftSon;

        *ptrToken = *ptrToken + 1;

        RUN_SAFE(GetE(ptrToken, &(**ptrNode).right, index)); 

        debugNode = (**ptrToken).node;

        fprintf(stderr, "GetA after calling GetE, *ptrToken:%p\n", *ptrToken);

        fprintf(stderr, "GetA after calling GetE, *node:%p\n", debugNode);

        CHECK_TYPE(OP, OP_SEP);
        *ptrToken += 1;
    }

    fprintf(ptrLog, "Ended GetA token: %p\n", *ptrToken);
    fflush(ptrLog);
        
    return OK;
}

ERROR_STATUSES GetIf(Token** ptrToken, Node** ptrNode, String* index) {
    ASSERT(ptrToken,  GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(*ptrToken, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrNode,   GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(index,     GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    
    Node* debugNode = (**ptrToken).node;

    fprintf(ptrLog, "Started GetIf token: %p\n", *ptrToken);    

    if (!(*ptrToken && (**ptrToken).node)) {
        return OK;  //  Что-то по типу EMPTY_EXP???
    }
    do {
        CHECK_TYPE(OP, OP_IF);
        *ptrNode = (**ptrToken).node;
        
        fprintf(ptrLog, "ptrNode: %p\n", *ptrNode);
        debugNode = *ptrNode;
        LogNode(debugNode);
        
        *ptrToken += 1;

        CHECK_TYPE(OP, OP_OP_C_BRACE);
        *ptrToken += 1;

        fprintf(stderr, "( part FOUND\n");
        
        RUN_SAFE(GetE(ptrToken, &(**ptrNode).left, index));
        fprintf(ptrLog, "EXPRESSION FOUND\n");

        CHECK_TYPE(OP, OP_CL_C_BRACE);
        *ptrToken += 1;

        CHECK_TYPE(OP, OP_OP_F_BRACE);
        *ptrToken += 1;

        RUN_SAFE(GetBlk(ptrToken, &(**ptrNode).right, index)); 
        debugNode = (**ptrToken).node;

        CHECK_TYPE(OP, OP_CL_F_BRACE);
        *ptrToken += 1;

        fprintf(stderr, "GetIF after all IF, *ptrToken:%p\n", *ptrToken);

        fprintf(stderr, "GetIF after all IF, *node:%p\n", debugNode);
    } while (*ptrToken && (**ptrToken).node && (**ptrToken).node->nodeType == VAR);

    fprintf(ptrLog, "Ended GetIf token: %p\n", *ptrToken);
    fflush(ptrLog);
        
    return OK;
}

ERROR_STATUSES GetOp(Token** ptrToken, Node** ptrNode, String* index) {
    ASSERT(ptrToken,  GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(*ptrToken, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrNode,   GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(index,     GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);


    Node* debugNode = (**ptrToken).node;
    
    fprintf(stderr, "GetOp started token: %p\n", *ptrToken);    
    fprintf(ptrLog, "Started GetOp token: %p\n", *ptrToken);    

    LogNode(debugNode);

    if (*ptrToken && (**ptrToken).node && ((**ptrToken).node->opType == OP_IF || 
       (**ptrToken).node->opType == OP_WHILE || (**ptrToken).node->opType == OP_F_DEF || 
       (**ptrToken).node->opType == OP_F_CALL || (**ptrToken).node->nodeType == VAR)) {
         
        if ((**ptrToken).node->opType == OP_IF) {
            fprintf(stderr, "GetOp: found IF!\n");
            RUN_SAFE(GetIf(ptrToken, ptrNode, index));        
        }
        else if ((**ptrToken).node->opType == OP_WHILE) {
            fprintf(stderr, "GetOp: found WHILE!\n");
            RUN_SAFE(GetWhile(ptrToken, ptrNode, index));        
        }
        else if ((**ptrToken).node->opType == OP_F_DEF) {
            fprintf(stderr, "GetOp: found OP_F_DEF! GetFunc!!!\n");
            RUN_SAFE(GetFunc(ptrToken, ptrNode, index));
        }
        else if ((**ptrToken).node->opType == OP_F_CALL) {
            fprintf(stderr, "GetOp: found OP_F_CALL!\n");
            RUN_SAFE(GetFCall(ptrToken, ptrNode, index));
        }
        else if ((**ptrToken).node->nodeType == VAR) {
            fprintf(stderr, "GetOp: found := !\n");
            RUN_SAFE(GetA(ptrToken, ptrNode, index));        
        }

        fprintf(stderr, "GetOp: successfuly callback first part of OP!\n");

        Node* leftSon = *ptrNode; 
        
        *ptrNode = (*ptrNode)->parent;

        RUN_SAFE(NodeCreate(&*ptrNode, OP, OP_OP, 0, NULL, NULL, NULL, NULL));

        fprintf(ptrLog, "ptrNode: %p\n", *ptrNode);
        
        debugNode = *ptrNode;

        fprintf(stderr, "GetOp: OP NODE CREATED:\n");
        LogNode(debugNode);

        fprintf(stderr, "GetOp: Info about left son:\n");
        LogNode(leftSon);

        (**ptrNode).left = leftSon;
        
        fprintf(stderr, "GetOp: after all moves, *ptrToken:%p\n", *ptrToken);

        fprintf(stderr, "GetOp: after all IF, *node:%p\n", debugNode);
    };

    fprintf(ptrLog, "Ended GetOp token: %p\n", *ptrToken);
    fflush(ptrLog);
        
    return OK;
}

ERROR_STATUSES GetBlk(Token** ptrToken, Node** ptrNode, String* index) {
    ASSERT(ptrToken,  GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(*ptrToken, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrNode,   GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(index,     GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);


    Node* debugNode = (**ptrToken).node;
    
    fprintf(stderr, "GetBlk started token: %p\n", *ptrToken);    
    fprintf(ptrLog, "Started GetBlk token: %p\n", *ptrToken);    

    LogNode(debugNode);

    RUN_SAFE(GetOp(ptrToken, ptrNode, index));

    fprintf(stderr, "GetBlk first GetOp done, curNode:\n");    

    debugNode = (**ptrToken).node;
    LogNode(debugNode);

    while (*ptrToken && (**ptrToken).node && ((**ptrToken).node->opType == OP_IF || 
           (**ptrToken).node->opType == OP_WHILE || (**ptrToken).node->opType == OP_F_DEF ||
           (**ptrToken).node->opType == OP_F_CALL || (**ptrToken).node->nodeType == VAR)) {

        Node* leftSon = *ptrNode; 
        
        *ptrNode = (*ptrNode)->parent;

        RUN_SAFE(NodeCreate(&*ptrNode, OP, OP_BLK, 0, NULL, NULL, NULL, NULL));

        fprintf(ptrLog, "ptrNode: %p\n", *ptrNode);
        
        debugNode = *ptrNode;

        fprintf(stderr, "GetOp: OP NODE CREATED:\n");
        LogNode(debugNode);

        fprintf(stderr, "GetOp: Info about left son:\n");
        LogNode(leftSon);

        (**ptrNode).left = leftSon;
        
        // Node* rightSon = NULL;

        RUN_SAFE(GetOp(ptrToken, &(**ptrNode).right, index));

        fprintf(stderr, "GetOp: Info about right son:\n");
        LogNode((**ptrNode).right);

        // (**ptrNode).right = rightSon;

        fprintf(stderr, "GetOp: after all moves, *ptrToken:%p\n", *ptrToken);

        fprintf(stderr, "GetOp: after all IF, *node:%p\n", debugNode);
    };

    fprintf(ptrLog, "Ended GetOp token: %p\n", *ptrToken);
    fflush(ptrLog);
        
    return OK;
}

ERROR_STATUSES GetWhile(Token** ptrToken, Node** ptrNode, String* index) {
    ASSERT(ptrToken,  GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(*ptrToken, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrNode,   GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(index,     GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    
    Node* debugNode = (**ptrToken).node;

    fprintf(ptrLog, "Started GetWhile token: %p\n", *ptrToken);    

    if (*ptrToken && (**ptrToken).node && (**ptrToken).node->opType == OP_WHILE) {
        CHECK_TYPE(OP, OP_WHILE);
        *ptrNode = (**ptrToken).node;
        
        fprintf(ptrLog, "ptrNode: %p\n", *ptrNode);
        debugNode = *ptrNode;
        LogNode(debugNode);
        
        *ptrToken += 1;

        CHECK_TYPE(OP, OP_OP_C_BRACE);
        *ptrToken += 1;

        fprintf(stderr, "( part FOUND\n");
        
        RUN_SAFE(GetE(ptrToken, &(**ptrNode).left, index));
        fprintf(ptrLog, "EXPRESSION FOUND\n");

        CHECK_TYPE(OP, OP_CL_C_BRACE);
        *ptrToken += 1;

        CHECK_TYPE(OP, OP_OP_F_BRACE);
        *ptrToken += 1;

        RUN_SAFE(GetBlk(ptrToken, &(**ptrNode).right, index)); 
        debugNode = (**ptrToken).node;

        CHECK_TYPE(OP, OP_CL_F_BRACE);
        *ptrToken += 1;

        fprintf(stderr, "GetWhile after all WHILE, *ptrToken:%p\n", *ptrToken);

        fprintf(stderr, "GetWhile after all WHILE, *node:%p\n", debugNode);
    }

    fprintf(ptrLog, "Ended GetWhile token: %p\n", *ptrToken);
    fflush(ptrLog);
        
    return OK;
}

ERROR_STATUSES GetFDef(Token** ptrToken, Node** ptrNode, String* index) {
    ASSERT(ptrToken,  GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(*ptrToken, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrNode,   GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(index,     GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    
    Node* debugNode = (**ptrToken).node;

    fprintf(ptrLog, "Started GetFDef token: %p\n", *ptrToken);    

    if (*ptrToken && (**ptrToken).node && (**ptrToken).node->opType == OP_F_DEF) {
        CHECK_TYPE(OP, OP_F_DEF);
        *ptrNode = (**ptrToken).node;
        
        fprintf(ptrLog, "ptrNode: %p\n", *ptrNode);
        debugNode = *ptrNode;
        LogNode(debugNode);
        
        *ptrToken += 1;

        CHECK_TYPE(VAR, EMPTY_OP);
        RUN_SAFE(GetVar(ptrToken, &(**ptrNode).left, index));

        fprintf(stderr, "NAME OF FUNCTION FOUND\n");
        debugNode = (**ptrNode).left;
        LogNode(debugNode);

        fprintf(stderr, "Expecting (:\n");
        debugNode = (**ptrToken).node;
        LogNode(debugNode);

        CHECK_TYPE(OP, OP_OP_C_BRACE);
        *ptrToken += 1;

        fprintf(stderr, "( part FOUND, curNode:\n");
        debugNode = (**ptrToken).node;
        LogNode(debugNode);
        
        RUN_SAFE(NodeCreate(&(**ptrNode).right, OP, OP_PARAM, 0, NULL, NULL, NULL, NULL));

        RUN_SAFE(GetVar(ptrToken, &(((**ptrNode).right)->left), index));
        fprintf(ptrLog, "PARAM FOUND\n");

        CHECK_TYPE(OP, OP_CL_C_BRACE);
        *ptrToken += 1;

        fprintf(stderr, "GetFDef after all DEF, *ptrToken:%p\n", *ptrToken);

        fprintf(stderr, "GetFDef after all DEF, *node:%p\n", debugNode);
    }

    fprintf(ptrLog, "Ended GetFDef token: %p\n", *ptrToken);
    fflush(ptrLog);
        
    return OK;
}

ERROR_STATUSES GetFunc(Token** ptrToken, Node** ptrNode, String* index) {
    ASSERT(ptrToken,  GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(*ptrToken, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrNode,   GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(index,     GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    
    Node* debugNode = (**ptrToken).node;

    fprintf(ptrLog, "Started GetFunc token: %p\n", *ptrToken);    

    if (*ptrToken && (**ptrToken).node && (**ptrToken).node->opType == OP_F_DEF) {
        CHECK_TYPE(OP, OP_F_DEF);
        RUN_SAFE(GetFDef(ptrToken, ptrNode, index));

        Node* leftSon = *ptrNode;

        *ptrNode = (*ptrNode)->parent;

        RUN_SAFE(NodeCreate(&*ptrNode, OP, OP_FUNC, 0, NULL, NULL, NULL, NULL));

        (**ptrNode).left = leftSon; 
        
        fprintf(ptrLog, "ptrNode: %p\n", *ptrNode);
        debugNode = *ptrNode;
        LogNode(debugNode);

        CHECK_TYPE(OP, OP_OP_F_BRACE);
        *ptrToken += 1;

        RUN_SAFE(GetBlk(ptrToken, &(**ptrNode).right, index)); 
        
        fprintf(stderr, "GetFunc: rightSon:\n");
        debugNode = (**ptrToken).node;
        LogNode(debugNode);

        CHECK_TYPE(OP, OP_CL_F_BRACE);
        *ptrToken += 1;

        fprintf(stderr, "GetFunc after all DEF, *ptrToken:%p\n", *ptrToken);

        fprintf(stderr, "GetFunc after all DEF, *node:%p\n", debugNode);
    }

    fprintf(ptrLog, "Ended GetFunc token: %p\n", *ptrToken);
    fflush(ptrLog);
        
    return OK;
}

ERROR_STATUSES GetFCall(Token** ptrToken, Node** ptrNode, String* index) {
    ASSERT(ptrToken,  GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(*ptrToken, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrNode,   GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(index,     GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    
    Node* debugNode = (**ptrToken).node;

    fprintf(ptrLog, "Started GetFCall token: %p\n", *ptrToken);    

    if (*ptrToken && (**ptrToken).node && (**ptrToken).node->opType == OP_F_CALL) {
        CHECK_TYPE(OP, OP_F_CALL);
        *ptrToken += 1;

        RUN_SAFE(GetVar(ptrToken, ptrNode, index));

        Node* leftSon = *ptrNode;

        *ptrNode = (*ptrNode)->parent;

        RUN_SAFE(NodeCreate(&*ptrNode, OP, OP_F_CALL, 0, NULL, NULL, NULL, NULL));

        (**ptrNode).left = leftSon; 
        
        fprintf(ptrLog, "ptrNode: %p\n", *ptrNode);
        debugNode = *ptrNode;
        LogNode(debugNode);

        CHECK_TYPE(OP, OP_OP_C_BRACE);
        *ptrToken += 1;

        RUN_SAFE(GetE(ptrToken, &(**ptrNode).right, index)); 
        
        fprintf(stderr, "GetFunc: rightSon:\n");
        debugNode = (**ptrToken).node;
        LogNode(debugNode);

        CHECK_TYPE(OP, OP_CL_C_BRACE);
        *ptrToken += 1;

        CHECK_TYPE(OP, OP_SEP);
        *ptrToken += 1;

        fprintf(stderr, "GetFCall after all CALL, *ptrToken:%p\n", *ptrToken);

        fprintf(stderr, "GetFCall after all CALL, *node:%p\n", debugNode);
    }

    fprintf(ptrLog, "Ended GetFCall token: %p\n", *ptrToken);
    fflush(ptrLog);
        
    return OK;
}

ERROR_STATUSES RunLexer(Text* ptrText, ArrToken* ptrTokens) {
    ASSERT(ptrText,   GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrTokens, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    size_t row = 0, pos = 0, curBegin = 0;
    char* ch = ptrText->buffer;

    while (*ch != '$') {
        fprintf(ptrLog, "(RunLexer) ch: <%s>, pos: %i\n", ch, pos);

        if (*ch == '\n') {
            row++;
            curBegin = (ch - ptrText->buffer);
        }   
        pos = (ch - ptrText->buffer) - curBegin;

        if (isspace(*ch)) {
            SkipSpaces(&ch);
        } 
        else if (IsBrace(*ch)) {
            HandleBrace(&ch, ptrTokens, row, pos, ptrText->index);
        }
        else if (isdigit(*ch)) {
            HandleN(&ch, ptrTokens, row, pos, ptrText->index);
        } 
        else if (RES_CMP(ch, 0)) {
            SWITCH_OP(0, OP_ADD);
        }
        else if (RES_CMP(ch, 1)) {
            SWITCH_OP(1, OP_SUB);
        }
        else if (RES_CMP(ch, 2)) {
            SWITCH_OP(2, OP_MUL);
        }
        else if (RES_CMP(ch, 3)) {
            SWITCH_OP(3, OP_DIV);
        }
        else if (RES_CMP(ch, 4)) {
            SWITCH_OP(4, OP_ASS);
        }
        else if (RES_CMP(ch, 5)) {
            SWITCH_OP(5, OP_SEP);
        }
        else if (RES_CMP(ch, 6)) {
            SWITCH_OP(6, OP_IF);
        }
        else if (RES_CMP(ch, 7)) {
            SWITCH_OP(7, OP_WHILE);
        }
        else if (RES_CMP(ch, 8)) {
            SWITCH_OP(8, OP_F_DEF);
        }
        else if (RES_CMP(ch, 9)) {
            SWITCH_OP(9, OP_F_CALL);
        }
        else if (IsVar(ch)) {
            HandleVar(&ch, ptrTokens, row, pos, ptrText->index);
        }
        else {
            return SyntaxError(row, pos, ptrText->index);
        }
        // ch++;
    }

    fprintf(stderr, "----------END OF RUN LEXER----------\n");

    // exit(0);

    for (int i = 0; i < ptrTokens->size; i++) {
        Token token = ptrTokens->arr[i];
        Node* node  = token.node;

        // fprintf(stderr, "token[%i]: node: %p\n", i, ptrTokens->arr[i].node);
        fprintf(stderr, "Tokens[%i]: node: %p, nodeType: %i, opType: %c, val: %i, varName: <%s>\n",
                         i, node, node->nodeType, node->opType, node->value, node->varName);
    }

    fprintf(stderr, "----------END OF RUN LEXER----------\n");

    return OK;
}
// bool IsCyr(char c) {
//     return c >= 'а'&& c <= ''
// }

ERROR_STATUSES SyntaxError(size_t row, size_t pos, String* index) {
    fprintf(ptrLog, "------SYNTAX ERROR START-----\n");
    MyFprintf(ptrLog, index[row].line + pos);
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
        
        Token lastToken = ptrTokens->arr[ptrTokens->size - 1];

        if (ptrTokens->size > 0 && (lastToken.node->opType == OP_SUB || lastToken.node->opType == OP_ADD) && 
            (ptrTokens->size == 1 || ptrTokens->arr[ptrTokens->size - 2].node->nodeType == OP)) {

            if (lastToken.node->opType == OP_SUB) {
                val *= -1;
            }

            lastToken.node->nodeType = EMPTY_NODE;
            lastToken.node->opType   = EMPTY_OP;
        }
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

ERROR_STATUSES HandleBrace(char** ptrBuffer, ArrToken* ptrTokens, size_t row, size_t pos, 
                        String* index) {

    ASSERT(ptrBuffer, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrTokens, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    char* buffer      = *ptrBuffer;
    
    fprintf(ptrLog, "(HandleOp): started buffer: %p, <%s>\n", buffer, buffer);
    
    OP_TYPES opType = EMPTY_OP;

    switch (*buffer) {
        case ('('): opType = OP_OP_C_BRACE; break;
        case (')'): opType = OP_CL_C_BRACE; break;
        case ('['): opType = OP_OP_S_BRACE; break;
        case (']'): opType = OP_CL_S_BRACE; break;
        case ('{'): opType = OP_OP_F_BRACE; break;
        case ('}'): opType = OP_CL_F_BRACE; break;
        
        default: {
            RET_SYN_ERROR;
        }
    }

    ArrInsert(ptrTokens, OP, opType, 0, NULL);

    *ptrBuffer = buffer + 1;

    return OK;
}

ERROR_STATUSES HandleVar(char** ptrBuffer, ArrToken* ptrTokens, size_t row, size_t pos, 
                        String* index) {

    ASSERT(ptrBuffer, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrTokens, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    char* buffer      = *ptrBuffer;
    
    fprintf(ptrLog, "(HandleVar): started buffer: %p, <%s>\n", buffer, buffer);

    GMatchInfo *matchInfo = NULL;

    GRegex* regex = g_regex_new("^[А-Яа-яЁё]+[А-Яа-яЁё0-9]*", (GRegexCompileFlags)0, (GRegexMatchFlags)0, NULL);

    if (!g_regex_match(regex, buffer, (GRegexMatchFlags)0, &matchInfo)) {
        RET_SYN_ERROR;
    }

    gchar* varName = g_match_info_fetch(matchInfo, 0);

    g_match_info_free(matchInfo);
    g_regex_unref    (regex);

    fprintf(stderr, "(HandleVar): Got a varName: <%s>\n", varName);

    int sign = 1;

    Token lastToken = ptrTokens->arr[ptrTokens->size - 1];

    if (ptrTokens->size > 0 && (lastToken.node->opType == OP_SUB || lastToken.node->opType == OP_ADD) && 
        (ptrTokens->size == 1 || ptrTokens->arr[ptrTokens->size - 2].node->nodeType == OP)) {

        if (lastToken.node->opType == OP_SUB) {
            sign = -1;
        }

        lastToken.node->nodeType = EMPTY_NODE;
        lastToken.node->opType   = EMPTY_OP;
    }

    ArrInsert(ptrTokens, VAR, EMPTY_OP, sign, varName);

    *ptrBuffer = buffer + strlen(varName);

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

ERROR_STATUSES SkipSpaces(char** ptrBuffer) {
    ASSERT(ptrBuffer, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    char* buffer = *ptrBuffer;
    
    for (;isspace(*buffer); buffer++) ;

    *ptrBuffer = buffer;
    return OK;
}

bool IsBrace(char ch) {
    return ch == '(' || ch == ')' ||
           ch == '[' || ch == ']' ||
           ch == '{' || ch == '}'   ;
}

bool IsVar(char* buffer) {
    ASSERT(buffer && (buffer + 1), GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    unsigned char ch1 = *buffer, ch2 = *(buffer + 1);

    if (ch1 == 0xD0) {
        return ch2 == 0x81 || (ch2 >= 0x90 && ch2 <= 0xBF);
    }
    if (ch1 == 0xD1) {
        return ch2 == 0x91 || (ch2 >= 0x80 && ch2 <= 0x8F);
    }

    return false;
}

ERROR_STATUSES LogNode(Node* ptrNode) {
    if (ptrNode == NULL) {
        fprintf(stderr, "(LogNode): out of range!\n");
        return OK;
    }
    // ASSERT(ptrNode, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    fprintf(stderr, "(LOGNODE) nodeType: %i, opType: %c, val: %i, varName: <%s>\n",
                              ptrNode->nodeType, ptrNode->opType, ptrNode->value, ptrNode->varName);

    fflush(stderr);
    
    return OK;
}

ERROR_STATUSES MyFprintf(FILE* ptrFile, char* buffer) {
    ASSERT(ptrFile, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(buffer,  GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    char* end = buffer;
    for (; *end != '\0' && end - buffer < 10; end++);

    char temp = *end;
    *end = '\0';
    
    fprintf(ptrFile, "%s\n", buffer);
    
    *end = temp;

    return OK;
}
