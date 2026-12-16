#ifndef _LEXER_H
#define _LEXER_H

struct Token {
    Node* node;
    size_t row, pos;
};

struct ArrToken{
    size_t size, capacity;
    Token* arr;
};

const int MaxTokens = 1024;

ERROR_STATUSES RunLexer(Text* ptrText, ArrToken* ptrTokens);

ERROR_STATUSES SkipSpaces(char** ptrBuffer);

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

#endif /* _LEXER_H */