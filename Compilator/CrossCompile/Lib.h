#ifndef _LIB_H
#define _LIB_H

#include "Reader.h"

// #ifdef MAINFILE
//     #define EXTERN_TYPE(type) type
// #else
//     #define EXTERN_TYPE(type) type
// #endif

// EXTERN_TYPE(ERROR_STATUSES) ErrorStatusGlob = OK;

#define RUN_SAFE(...) do {ERROR_STATUSES ErrorStatusMacros = (__VA_ARGS__);\
                    ASSERT(ErrorStatusMacros == OK, GetErrorString(ErrorStatusMacros), ErrorStatusMacros);}while (0);

#define GET_SOURCE_LOCATION(sourceLocation, varName)\
    sourceLocation.file = strdup(__FILE__);\
    sourceLocation.function = strdup(__FUNCTION__);\
    sourceLocation.line = __LINE__;\
    sourceLocation.name = strdup(STRINGIFY(varName));

#define STRINGIFY( x ) (# x)

#ifdef DEBUG

#define ON_DEBUG(...)  __VA_ARGS__

#else

#define ON_DEBUG(...)

#endif

#define CHECK_PTR(ptr) ASSERT(ptr, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

#define CHECK_MEM(ptr) ASSERT(ptr, GetErrorString(NOT_ENOUGH_MEMORY), NOT_ENOUGH_MEMORY);

#define ADD_LINE(buffer, ptrBufferInd, curLine) RUN_SAFE(AddLine(buffer, ptrBufferInd, curLine));

#define ADD_LINE_CLEAN(buffer, ptrBufferInd, curLine, ptrCurLineInd) RUN_SAFE(AddLineClean(buffer, ptrBufferInd, curLine, ptrCurLineInd));


ERROR_STATUSES ClearLine(char* line);
ERROR_STATUSES AddLine(     char* buffer, size_t* ptrBufferSize, const char* toAdd);
ERROR_STATUSES AddLineClean(char* buffer, size_t* ptrBufferSize,       char* toAdd, size_t* ptrToAddSize);

ERROR_STATUSES UnlinkFile(const char* filename);

ERROR_STATUSES WriteBufferToFile(const char* filename, char* buffer, size_t bufferSize);
ERROR_STATUSES GetVizLen(   char* curLine, size_t* res);
ERROR_STATUSES LogNode(Node* ptrNode);

bool IsBrace(char ch);
bool IsVar  (char* buffer);

ERROR_STATUSES SyntaxError(size_t row, size_t pos, String* index);
ERROR_STATUSES MyFprintf(FILE* ptrFile, char* buffer);

#endif /* _LIB_H */