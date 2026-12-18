#define MAINFILE

#include <stdio.h>
#include <ctype.h>
#include <string.h>

#include "MyError.h"
#include "MyAssert.h"
#include "Tree.h"

#include "Reader.h"
#include "Lib.h"
#include "Lexer.h"

#define CHECK_TYPE(nType, oType) if (!((*ptrToken && (**ptrToken).node &&  (**ptrToken).node->nodeType == nType)\
                        && (**ptrToken).node->opType == oType)) {\
                return SyntaxError((**ptrToken).row, (**ptrToken).pos, index);}

const int MaxVarLen = 31;

const char* sourceFilename = "code.ru";

const char* LogFilename = "Frontend.log";
FILE* ptrLog = NULL;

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

ERROR_STATUSES GetIn   ( Token** ptrToken, Node** ptrNode, String* index);
ERROR_STATUSES GetOut  ( Token** ptrToken, Node** ptrNode, String* index);

ERROR_STATUSES GetRet(   Token** ptrToken, Node** ptrNode, String* index);
ERROR_STATUSES GetPow(   Token** ptrToken, Node** ptrNode, String* index);

ERROR_STATUSES GetSqrt(  Token** ptrToken, Node** ptrNode, String* index);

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
    // exit(0);

    RUN_SAFE(TreeVizDump(&synTree));
    RUN_SAFE(SaveTree(&synTree));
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

    RUN_SAFE(GetPow(ptrToken, ptrNode, index)); 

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

        RUN_SAFE(GetPow(ptrToken, &(**ptrNode).right, index));
        
        // debugNode = *((**ptrToken).node);

        fprintf(stderr, "Just after Pow: %p\n", *ptrToken);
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
    else if (curNode.nodeType == OP && curNode.opType == OP_F_CALL) {
        RUN_SAFE(GetFCall(ptrToken, ptrNode, index));
    } 
    else if (curNode.nodeType == OP && curNode.opType == OP_SQRT) {
        RUN_SAFE(GetSqrt(ptrToken, ptrNode, index));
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
       (**ptrToken).node->opType == OP_F_CALL || (**ptrToken).node->opType == OP_IN || 
       (**ptrToken).node->opType == OP_OUT    || (**ptrToken).node->opType == OP_RET ||
       (**ptrToken).node->opType == OP_SQRT || (**ptrToken).node->nodeType == VAR)) {
         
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
        else if ((**ptrToken).node->opType == OP_IN) {
            fprintf(stderr, "GetOp: found OP_IN!\n");
            RUN_SAFE(GetIn(ptrToken, ptrNode, index));
        }
        else if ((**ptrToken).node->opType == OP_OUT) {
            fprintf(stderr, "GetOp: found OP_OUT!\n");
            RUN_SAFE(GetOut(ptrToken, ptrNode, index));
        }
        else if ((**ptrToken).node->opType == OP_RET) {
            fprintf(stderr, "GetOp: found OP_RET!\n");
            RUN_SAFE(GetRet(ptrToken, ptrNode, index));
        }
        else if ((**ptrToken).node->opType == OP_SQRT) {
            fprintf(stderr, "GetOp: found OP_SQRT!\n");
            RUN_SAFE(GetSqrt(ptrToken, ptrNode, index));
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
           (**ptrToken).node->opType == OP_F_CALL || (**ptrToken).node->opType == OP_IN ||
           (**ptrToken).node->opType == OP_OUT || (**ptrToken).node->opType == OP_RET || 
           (**ptrToken).node->opType == OP_SQRT || (**ptrToken).node->nodeType == VAR)) {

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

        fprintf(stderr, "GetFCall after all CALL, *ptrToken:%p\n", *ptrToken);

        fprintf(stderr, "GetFCall after all CALL, *node:%p\n", debugNode);
    }

    fprintf(ptrLog, "Ended GetFCall token: %p\n", *ptrToken);
    fflush(ptrLog);
        
    return OK;
}

ERROR_STATUSES GetIn(Token** ptrToken, Node** ptrNode, String* index) {
    CHECK_MEM(ptrToken);
    CHECK_MEM(*ptrToken);
    CHECK_MEM(ptrNode);
    CHECK_MEM(index);

    
    Node* debugNode = (**ptrToken).node;

    fprintf(ptrLog, "Started GetIn token: %p\n", *ptrToken);    

    if (*ptrToken && (**ptrToken).node && (**ptrToken).node->opType == OP_IN) {
        CHECK_TYPE(OP, OP_IN);
        *ptrToken += 1;

        CHECK_TYPE(OP, OP_OP_C_BRACE);
        *ptrToken += 1;

        RUN_SAFE(GetVar(ptrToken, ptrNode, index));

        Node* leftSon = *ptrNode;

        *ptrNode = (*ptrNode)->parent;

        RUN_SAFE(NodeCreate(&*ptrNode, OP, OP_IN, 0, NULL, NULL, NULL, NULL));

        (**ptrNode).left = leftSon; 
        
        fprintf(ptrLog, "ptrNode: %p\n", *ptrNode);
        debugNode = *ptrNode;
        LogNode(debugNode);

        CHECK_TYPE(OP, OP_CL_C_BRACE);
        *ptrToken += 1;

        CHECK_TYPE(OP, OP_SEP);
        *ptrToken += 1;

        fprintf(stderr, "GetIn after all IN, *ptrToken:%p\n", *ptrToken);

        fprintf(stderr, "GetIn after all IN, *node:%p\n", debugNode);
    }

    fprintf(ptrLog, "Ended GetIn token: %p\n", *ptrToken);
    fflush(ptrLog);
        
    return OK;
}

ERROR_STATUSES GetOut(Token** ptrToken, Node** ptrNode, String* index) {
    CHECK_MEM(ptrToken);
    CHECK_MEM(*ptrToken);
    CHECK_MEM(ptrNode);
    CHECK_MEM(index);

    
    Node* debugNode = (**ptrToken).node;

    fprintf(ptrLog, "Started GetOut token: %p\n", *ptrToken);    

    if (*ptrToken && (**ptrToken).node && (**ptrToken).node->opType == OP_OUT) {
        CHECK_TYPE(OP, OP_OUT);
        *ptrToken += 1;

        CHECK_TYPE(OP, OP_OP_C_BRACE);
        *ptrToken += 1;

        RUN_SAFE(GetE(ptrToken, ptrNode, index));

        Node* leftSon = *ptrNode;

        *ptrNode = (*ptrNode)->parent;

        RUN_SAFE(NodeCreate(&*ptrNode, OP, OP_OUT, 0, NULL, NULL, NULL, NULL));

        (**ptrNode).left = leftSon; 
        
        fprintf(ptrLog, "ptrNode: %p\n", *ptrNode);
        debugNode = *ptrNode;
        LogNode(debugNode);

        CHECK_TYPE(OP, OP_CL_C_BRACE);
        *ptrToken += 1;

        CHECK_TYPE(OP, OP_SEP);
        *ptrToken += 1;

        fprintf(stderr, "GetOut after all OUT, *ptrToken:%p\n", *ptrToken);

        fprintf(stderr, "GetOut after all OUT, *node:%p\n", debugNode);
    }

    fprintf(ptrLog, "Ended GetOut token: %p\n", *ptrToken);
    fflush(ptrLog);
        
    return OK;
}

ERROR_STATUSES GetRet(Token** ptrToken, Node** ptrNode, String* index) {
    CHECK_MEM(ptrToken);
    CHECK_MEM(*ptrToken);
    CHECK_MEM(ptrNode);
    CHECK_MEM(index);

    
    Node* debugNode = (**ptrToken).node;

    fprintf(ptrLog, "Started GetRet token: %p\n", *ptrToken);    

    if (*ptrToken && (**ptrToken).node && (**ptrToken).node->opType == OP_RET) {
        CHECK_TYPE(OP, OP_RET);
        *ptrToken += 1;

        CHECK_TYPE(OP, OP_OP_C_BRACE);
        *ptrToken += 1;

        RUN_SAFE(GetE(ptrToken, ptrNode, index));

        Node* leftSon = *ptrNode;

        *ptrNode = (*ptrNode)->parent;

        RUN_SAFE(NodeCreate(&*ptrNode, OP, OP_RET, 0, NULL, NULL, NULL, NULL));

        (**ptrNode).left = leftSon; 
        
        fprintf(ptrLog, "ptrNode: %p\n", *ptrNode);
        debugNode = *ptrNode;
        LogNode(debugNode);

        CHECK_TYPE(OP, OP_CL_C_BRACE);
        *ptrToken += 1;

        CHECK_TYPE(OP, OP_SEP);
        *ptrToken += 1;

        fprintf(stderr, "GetRet after all RET, *ptrToken:%p\n", *ptrToken);

        fprintf(stderr, "GetRet after all RET, *node:%p\n", debugNode);
    }

    fprintf(ptrLog, "Ended GetRet token: %p\n", *ptrToken);
    fflush(ptrLog);
        
    return OK;
}

ERROR_STATUSES GetPow(Token** ptrToken, Node** ptrNode, String* index) {    
    Node* debugNode = (**ptrToken).node;

    fprintf(ptrLog, "Started GetPow, ptrToken: %p\n", ptrToken);
    LogNode(debugNode);

    fflush(ptrLog);

    RUN_SAFE(GetP(ptrToken, ptrNode, index));

    debugNode = (**ptrToken).node;

    fprintf(stderr, "GetE after calling first GetP, *ptrToken:%p\n", *ptrToken);

    fprintf(stderr, "GetE after calling first GetP, *node:%p\n", debugNode);

    LogNode(debugNode);
    // exit(0);

    while (*ptrToken && (**ptrToken).node && (**ptrToken).node->opType == OP_POW) {

        fprintf(stderr, "1 part ^ FOUND\n");
        
        Node* leftSon = *ptrNode; 
        
        *ptrNode = (*ptrNode)->parent;

        *ptrNode = (**ptrToken).node;

        fprintf(ptrLog, "ptrNode: %p\n", *ptrNode);

        debugNode = *ptrNode;

        fprintf(ptrLog, "^ FOUND\n");
        LogNode(debugNode);

        (**ptrNode).left = leftSon;

        *ptrToken = *ptrToken + 1;

        RUN_SAFE(GetP(ptrToken, &(**ptrNode).right, index)); 

        fprintf(stderr, "(GetPow): AFTER GetE\n");
        fprintf(stderr, "(GetPow): Just after GetP: ptrToken: %p\n", ptrToken);
        fprintf(stderr, "(GetPow): Just after GetP: *ptrToken: %p\n", *ptrToken);
        
        debugNode = (**ptrToken).node;
        
        fprintf(stderr, "Just after GetE: **ptrToken.node: %p\n", debugNode);

        
        LogNode(debugNode);

        fprintf(stderr, "END OF DEBUG OUTPUT\n");
        // exit(0);
        
        fflush(ptrLog);
    }
    
    fprintf(stderr, "Ended GetPow: ptrToken: %p\n", ptrToken);
    fflush(ptrLog);

    return OK;
}

ERROR_STATUSES GetSqrt(Token** ptrToken, Node** ptrNode, String* index) {
    CHECK_MEM(ptrToken);
    CHECK_MEM(*ptrToken);
    CHECK_MEM(ptrNode);
    CHECK_MEM(index);

    
    Node* debugNode = (**ptrToken).node;

    fprintf(ptrLog, "Started GetSqrt token: %p\n", *ptrToken);    

    if (*ptrToken && (**ptrToken).node && (**ptrToken).node->opType == OP_SQRT) {
        CHECK_TYPE(OP, OP_SQRT);
        *ptrToken += 1;

        CHECK_TYPE(OP, OP_OP_C_BRACE);
        *ptrToken += 1;

        RUN_SAFE(GetVar(ptrToken, ptrNode, index));

        Node* leftSon = *ptrNode;

        *ptrNode = (*ptrNode)->parent;

        RUN_SAFE(NodeCreate(&*ptrNode, OP, OP_SQRT, 0, NULL, NULL, NULL, NULL));

        (**ptrNode).left = leftSon; 
        
        fprintf(ptrLog, "ptrNode: %p\n", *ptrNode);
        debugNode = *ptrNode;
        LogNode(debugNode);

        CHECK_TYPE(OP, OP_CL_C_BRACE);
        *ptrToken += 1;

        CHECK_TYPE(OP, OP_SEP);
        *ptrToken += 1;

        fprintf(stderr, "GetSqrt after all SQRT, *ptrToken:%p\n", *ptrToken);

        fprintf(stderr, "GetSqrt after all SQRT, *node:%p\n", debugNode);
    }

    fprintf(ptrLog, "Ended GetSqrt token: %p\n", *ptrToken);
    fflush(ptrLog);
        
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
