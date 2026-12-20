#ifndef _READER_H
#define _READER_H

#include <stdio.h>
#include "MyError.h"

struct String {
    char* line;
    size_t size;
};

struct Text {
    size_t bufferSize, maxLines;

    char* buffer;
    String* index;
};

ERROR_STATUSES ReadText(const char* filename, bool fillIndex, Text* ptrRes);
ERROR_STATUSES ReadLinesText(Text* ptrText);

ERROR_STATUSES ReadFile(const char* filename, char** ptrBuffer, size_t* ptrBufferSize);
ERROR_STATUSES ReadFileReady(const char* filename, char* buffer, size_t* ptrBufferSize);

ERROR_STATUSES GetFileSize(int fileDesc, size_t* ptrFileSize);

size_t CountChar(char* buffer, char toFind);


#endif /* _READER_H */