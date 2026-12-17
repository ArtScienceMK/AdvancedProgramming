#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <glib.h>

#include "MyError.h"
#include "MyAssert.h"

#include "Reader.h"
#include "Tree.h"

#include "Lib.h"
#include "Lexer.h"

#define SWITCH_OP(ind, type) HandleOp(&ch, ptrTokens, row, pos, ptrText->index, ind, type);
#define RET_SYN_ERROR return SyntaxError(row, pos, index);
#define RES_CMP(s, i) (strncmp(s, ReservedNames[i].line, ReservedNames[i].size) == 0)

const String ReservedNames[] = {
    {.line = "дружба",  .size =  strlen("дружба")},
    {.line = "рознь",   .size =  strlen("рознь")},
    {.line = "мороз",   .size =  strlen("мороз")},
    {.line = "копьё",   .size =  strlen("копьё")},
    {.line = "ров"  ,   .size =  strlen("ров")},
    {.line = ";"    ,   .size =  strlen(";")},
    {.line = "ежели",   .size =  strlen("ежели")},
    {.line = "пока",    .size =  strlen("пока")},
    {.line = "труд",    .size =  strlen("труд")},
    {.line = "зов",     .size =  strlen("зов")},
    {.line = "внимать", .size =  strlen("внимать")},
    {.line = "молвить", .size =  strlen("молвить")},
    {.line = "возврат", .size =  strlen("возврат")},
};


ERROR_STATUSES RunLexer(Text* ptrText, ArrToken* ptrTokens) {
    ASSERT(ptrText,   GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrTokens, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    
    size_t row = 0, pos = 0, curBegin = 0;
    char* ch = ptrText->buffer;

    while (*ch != '$') {
        fprintf(stderr, "(RunLexer) ch: <%s>, pos: %i\n", ch, pos);
        
        if (*ch == '\n') {
            row++;
            curBegin = (ch - ptrText->buffer);
        }   
        pos = (ch - ptrText->buffer) - curBegin;

        if (isspace(*ch)) {
            ERRLOG("found space!\n");
            SkipSpaces(&ch);
        } 
        else if (IsBrace(*ch)) {
            ERRLOG("found brace!\n");
            HandleBrace(&ch, ptrTokens, row, pos, ptrText->index);
        }
        else if (isdigit(*ch)) {
            ERRLOG("found num!\n");
            HandleN(&ch, ptrTokens, row, pos, ptrText->index);
        } 
        else if (RES_CMP(ch, 0)) {
            ERRLOG("found +!\n");
            SWITCH_OP(0, OP_ADD);
        }
        else if (RES_CMP(ch, 1)) {
            ERRLOG("found -!\n");
            SWITCH_OP(1, OP_SUB);
        }
        else if (RES_CMP(ch, 2)) {
            ERRLOG("found *!\n");
            SWITCH_OP(2, OP_MUL);
        }
        else if (RES_CMP(ch, 3)) {
            ERRLOG("found /!\n");
            SWITCH_OP(3, OP_DIV);
        }
        else if (RES_CMP(ch, 4)) {
            ERRLOG("found =!\n");
            SWITCH_OP(4, OP_ASS);
        }
        else if (RES_CMP(ch, 5)) {
            ERRLOG("found ;!\n");
            SWITCH_OP(5, OP_SEP);
        }
        else if (RES_CMP(ch, 6)) {
            ERRLOG("found if!\n");
            SWITCH_OP(6, OP_IF);
        }
        else if (RES_CMP(ch, 7)) {
            ERRLOG("found while!\n");
            SWITCH_OP(7, OP_WHILE);
        }
        else if (RES_CMP(ch, 8)) {
            ERRLOG("found func def!\n"); 
            SWITCH_OP(8, OP_F_DEF);
        }
        else if (RES_CMP(ch, 9)) {
            ERRLOG("found func call!\n");
            SWITCH_OP(9, OP_F_CALL);
        }
        else if (RES_CMP(ch, 10)) {
            ERRLOG("found input!\n");
            SWITCH_OP(10, OP_IN);
        }
        else if (RES_CMP(ch, 11)) {
            ERRLOG("found output!\n");
            SWITCH_OP(11, OP_OUT);
        }
        else if (RES_CMP(ch, 12)) {
            ERRLOG("found return!\n");
            SWITCH_OP(12, OP_RET);
        }
        else if (IsVar(ch)) {
            ERRLOG("found var!\n");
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

ERROR_STATUSES SkipSpaces(char** ptrBuffer) {
    ASSERT(ptrBuffer, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    char* buffer = *ptrBuffer;
    
    for (;isspace(*buffer); buffer++) ;

    *ptrBuffer = buffer;
    return OK;
}

ERROR_STATUSES HandleN(char** ptrBuffer, ArrToken* ptrTokens, size_t row, size_t pos, String* index) {
    ASSERT(ptrBuffer, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrTokens, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    char* buffer      = *ptrBuffer;
    char* afterBuffer = NULL;

    TreeElement_t val = strtol(buffer, &afterBuffer, 10);

    fprintf(stderr, "(HandleN): started, buffer: %p, afterBuffer: %p, val: %i\n", buffer, afterBuffer, val);
    fprintf(stderr, "(HandleN): started, buffer: <%s>, afterBuffer: <%s>\n", buffer, afterBuffer);
    
    if (afterBuffer != buffer) {
        fprintf(stderr, "(HandleN): scanned number successfully, got %i\n", val);
        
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

    fprintf(stderr, "(HandleN): ended, buffer: %p\n", *ptrBuffer);
    
    return OK;
}

ERROR_STATUSES HandleOp(char** ptrBuffer, ArrToken* ptrTokens, size_t row, size_t pos, 
                        String* index, size_t opInd, OP_TYPES opType) {

    ASSERT(ptrBuffer, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrTokens, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    char* buffer      = *ptrBuffer;

    fprintf(stderr, "(HandleOp): started buffer: %p, <%s>\n", buffer, buffer);

    ArrInsert(ptrTokens, OP, opType, 0, NULL);

    *ptrBuffer = buffer + ReservedNames[opInd].size;

    return OK;
}

ERROR_STATUSES HandleBrace(char** ptrBuffer, ArrToken* ptrTokens, size_t row, size_t pos, 
                        String* index) {

    ASSERT(ptrBuffer, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrTokens, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    char* buffer      = *ptrBuffer;
    
    fprintf(stderr, "(HandleOp): started buffer: %p, <%s>\n", buffer, buffer);
    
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
    
    fprintf(stderr, "(HandleVar): started buffer: %p, <%s>\n", buffer, buffer);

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

    fprintf(stderr, "(ArrInsert): started, ptrTokens: %p, nodeType: %i, opType: %c, val: %i, varName: <%s>\n", 
                     ptrTokens, nodeType, opType, val, varName);

                     
    if (ptrTokens->size + 1 == ptrTokens->capacity) {
        ArrRealloc(ptrTokens);
    }
    
    Node* node = ptrTokens->arr[ptrTokens->size].node;

    RUN_SAFE(NodeCreate(&node, nodeType, opType, val, varName, NULL, NULL, NULL));

    fprintf(stderr, "(ArrInsert): node created: %p on ind: %i\n", node, ptrTokens->size); 

    fprintf(stderr, "(ArrInsert): info about node: (type: %i, opType: %c, val: %i)\n",
                     node->nodeType, node->opType, node->value); 

    ptrTokens->arr[ptrTokens->size].node = node;
    // exit(0);

    if (ptrTokens->size > 0) {
        Node* prevNode = ptrTokens->arr[ptrTokens->size - 1].node;
        
        fprintf(stderr, "prevNode: %p\n", prevNode);

        if (prevNode != NULL) {
            fprintf(stderr, "(ArrInsert): previous node: nodeType: %i, opType: %c, val: %i\n",
                prevNode->nodeType, prevNode->opType, prevNode->value); 

            // exit(0);
            fprintf(stderr, "(ArrInsert): previous node: nodeType: %i, opType: %c, val: %i, varName: %p\n",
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
