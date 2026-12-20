#include <stdio.h>
#include <string.h>

#include <fcntl.h>
#include <unistd.h>

#include <sys/stat.h>


#include "MyError.h"
#include "MyAssert.h"

#include "Reader.h"
#include "Tree.h"
#include "Lib.h"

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
    fprintf(stderr, "------LOGNODE-------\n");

    fflush(stderr);
    
    return OK;
}

ERROR_STATUSES SyntaxError(size_t row, size_t pos, String* index) {
    fprintf(stderr, "------SYNTAX ERROR START-----\n");
    MyFprintf(stderr, index[row].line + pos);
    fprintf(stderr, "SYNTAX ERROR on %zu row, %zu pos\n", row, pos);
    fprintf(stderr, "------SYNTAX ERROR END-----\n");
    return SYNTAX_ERROR;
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

// int main() {
//     return 0;
// }