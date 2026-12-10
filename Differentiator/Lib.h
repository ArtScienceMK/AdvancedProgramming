#ifndef _LIB_H
#define _LIB_H

// #ifdef MAINFILE
//     #define EXTERN_TYPE(type) type
// #else
//     #define EXTERN_TYPE(type) type
// #endif

// EXTERN_TYPE(ERROR_STATUSES) ErrorStatusGlob = OK;

#define RUN_SAFE(...) do {ERROR_STATUSES ErrorStatusMacros = (__VA_ARGS__);\
                    ASSERT(ErrorStatusMacros == OK, GetErrorString(ErrorStatusMacros), ErrorStatusMacros);}while (0);

ERROR_STATUSES ClearLine(char* line);
ERROR_STATUSES AddLine(     char* buffer, size_t* ptrBufferSize, const char* toAdd);
ERROR_STATUSES AddLineClean(char* buffer, size_t* ptrBufferSize,       char* toAdd, size_t* ptrToAddSize);

ERROR_STATUSES StringToDouble(char* curLine, TreeElement_t* ptrRes);

ERROR_STATUSES UnlinkFile(const char* filename);

ERROR_STATUSES WriteBufferToFile(const char* filename, char* buffer, size_t bufferSize);
ERROR_STATUSES GetVizLen(   char* curLine, size_t* res);

ERROR_STATUSES GetTaylor(Tree* ptrTree, Tree* ptrRes, double x0);


#endif