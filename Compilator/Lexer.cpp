#define MAINFILE

#include <stdio.h>
#include <ctype.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#include "MyError.h"
#include "MyAssert.h"
#include "Tree.h"
#include "Lib.h"

struct String {
    size_t size;
    char* line;
};

struct Text {
    size_t bufferSize, maxLines;

    char* buffer;
    String* index;
};

const int SynTreeSize = 1024;

const char* sourceFilename = "code.ru";

const char* LogFilename = "main.log";
FILE* ptrLog = NULL;

const char* line = NULL;
int   p = 0;

//33

// ERROR_STATUSES GetG(const char* str, int* ptrVal);
// ERROR_STATUSES GetE(int* ptrVal);
// ERROR_STATUSES GetT(int* ptrVal);
// ERROR_STATUSES GetP(int* ptrVal);
// ERROR_STATUSES GetN(int* ptrVal);

ERROR_STATUSES RunLexer(const char* string, Node** ptrNodes);

ERROR_STATUSES ReadText(const char* filename, bool fillIndex, Text* ptrRes);
ERROR_STATUSES ReadLinesText(Text* ptrText);

ERROR_STATUSES ReadFile(const char* filename, char** ptrBuffer, size_t* ptrBufferSize);
ERROR_STATUSES GetFileSize(int fileDesc, size_t* ptrFileSize);

size_t CountChar(char* buffer, char toFind);

int main() {
    ptrLog = fopen(LogFilename, "w+");

    // const char* string = "(2+3-6)*6$";

    Text srcText = {};

    RUN_SAFE(ReadText(sourceFilename, true, &srcText));

    // Node* synNodes = (Node*) calloc(SynTreeSize, sizeof(synNodes[0]));
    
    // ASSERT(synNodes != NULL, GetErrorString(NOT_ENOUGH_MEMORY), NOT_ENOUGH_MEMORY);
    
    // RUN_SAFE(RunLexer(string, &synNodes));
    

    // Tree synTree = {};
    // RUN_SAFE(TreeInit(&synTree));

    // RUN_SAFE(RunSyntaxAnalysis(synNodes, &synTree));
    
    // RUN_SAFE(TreeVizDump(&synTree));

    // RUN_SAFE(TreeDestroy(&synTree));
    // int val = 0;

    // GetG(string, &val);

    // printf("GetG(<%s>): %i\n", string, val);

    return 0;
}

// ERROR_STATUSES GetG(const char* str, int* ptrVal) {

//     fprintf(ptrLog, "Started GetG: str: <%s>\n", str);
//     s = str;
//     p = 0;
    
//     int val = 0;
    
//     RUN_SAFE(GetE(&val));

//     if (s[p] != '$') {
//         return SYNTAX_ERROR;
//     }
//     p++;

//     *ptrVal = val;

//     fprintf(ptrLog, "Ended GetG: val: %i\n", val);

//     return OK;
// }

// ERROR_STATUSES GetE(int* ptrVal) {
//     fprintf(ptrLog, "Started GetE\n");

//     int val  = 0;
//     int val2 = 0;

//     RUN_SAFE(GetT(&val));

//     while (s[p] == '-' || s[p] == '+') {
//         int op = s[p];
//         p++;
        
//         RUN_SAFE(GetT(&val2));

//         if (op == '-') {
//             val -= val2;
//         } else {
//             val += val2;
//         }
//     }

//     *ptrVal = val;

//     fprintf(ptrLog, "Ended GetE: val: %i\n", val);

//     return OK;
// }

// ERROR_STATUSES GetT(int* ptrVal) {
//     fprintf(ptrLog, "Started GetT\n");

//     int val  = 0;
//     int val2 = 0;

//     RUN_SAFE(GetP(&val));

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

// ERROR_STATUSES GetN(int* ptrVal) {
//     fprintf(ptrLog, "Started GetN\n");

//     int val = 0;

//     int p0 = p;

//     while ('0' <= s[p] && s[p] <= '9') {
//         val = val * 10 + (s[p] - '0');
//         p++;
//     }

//     if (p0 == p) {
//         return SYNTAX_ERROR;
//     }

//     *ptrVal = val;

//     fprintf(ptrLog, "Ended GetN val: %i\n", val);
    
//     return OK;
// }

ERROR_STATUSES RunLexer(const char* line, Node** ptrNodes) {
    ASSERT(line,   GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);
    ASSERT(ptrNodes, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    // int p = 0;
    
    // while (line[p] != '$') {
    //     if (isdigit(line[p])) {
    //         //
    //     } else {
    //         switch (line[p]) {
    //             case '+': break;
    //             case '-': break;
    //             case '*': break;
    //             case 
    //         }
    //     }
    // }
    return OK;
}
// bool IsCyr(char c) {
//     return c >= 'а'&& c <= ''
// }
ERROR_STATUSES ReadText(const char* filename, bool fillIndex, Text* ptrRes) {
    ASSERT(filename != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    int fileDesc = open(filename, O_RDONLY);

    ASSERT(fileDesc >= 0, GetErrorString(FILE_ACCESS_DENIED), FILE_ACCESS_DENIED);

    Text text = {};

    ON_DEBUG(fprintf(ptrLog, "text.bufferSize: %zu\n", text.bufferSize));

    ReadFile(filename, &text.buffer, &text.bufferSize);
    
    // fprintf(ptrLog, "(ReadText): full buffer: <");
    // for (int i = 0; i < text.bufferSize; i++) {
    //     fprintf(ptrLog, "%c", text.buffer[i]);
    // }
    // fprintf(ptrLog, ">");
    // return text;

    if (fillIndex) {
        RUN_SAFE(ReadLinesText(&text));
    // fprintf(ptrLog, "(ReadText): text.index[maxLines - 1].size %i\n", text.index[text.maxLines - 1].size);    
    }
    
    ON_DEBUG(fprintf(ptrLog, "(ReadText): finished\n");)

    close(fileDesc);  
    
    // fprintf(ptrLog, "(ReadText): full index: <");
    // for (int i = text.maxLines - 10; i < text.maxLines; i++) {
    //     printf("<%s>", text.index[i].line);
    // }
    // PrintLine(text.index[text.maxLines - 1].line);
    // fprintf(ptrLog, ">");
    *ptrRes = text;

    return OK;
}

ERROR_STATUSES ReadLinesText(Text* ptrText) {
    ASSERT(ptrText != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    ptrText->maxLines = CountChar(ptrText->buffer, '\n') + 1;

    ON_DEBUG(fprintf(ptrLog, "maxLines: %zu\n", ptrText->maxLines);)

    ptrText->index = (String*)calloc(ptrText->maxLines, sizeof(ptrText->index[0]));


    size_t indexCnt = 0;

    ptrText->index[indexCnt++].line = &ptrText->buffer[0];

    for (size_t i = 0; i + 1 < ptrText->bufferSize && indexCnt < ptrText->maxLines; i++) {
        
        // fprintf(ptrLog, "i: %i, indexCnt: %i\n", i, indexCnt);
        
        ASSERT(0 <= indexCnt && indexCnt < ptrText->maxLines, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

        if (ptrText->buffer[i] == '\n') {

            ptrText->index[indexCnt - 1].size = (size_t)((ptrText->buffer + i) - ptrText->index[indexCnt - 1].line) + 1;

            ON_DEBUG(fprintf(ptrLog, "(ReadText): ptrText->index[Cnt - 1].size %zu\n", ptrText->index[indexCnt - 1].size);)
           
            ptrText->index[indexCnt].line = &(ptrText->buffer[i+1]);
            indexCnt++;
        }
    }

    // fprintf(ptrLog, "(ReadText): ptrText->index[0].line: %i\n", ptrText->index[0].line - ptrText->buffer);

    // ptrText->index[ptrText->maxLines - 1].size = (ptrText->buffer + ptrText->bufferSize - 2)
    //                                     - ptrText->index[ptrText->maxLines - 1].line + 1 + 1;
    
    // ptrText->index[ptrText->maxLines - 1].line = &ptrText->buffer[ptrText->bufferSize - 1];
    ptrText->index[ptrText->maxLines - 1].size = 1;

    return OK;
}

size_t CountChar(char* buffer, char toFind) {
    ASSERT(buffer != NULL, GetErrorString(OUT_OF_RANGE), OUT_OF_RANGE);

    //  Note, that file should end with a newline character
    int lines = 0;
    for (; *buffer; buffer++) {

        if (*buffer == toFind) {
            lines++;
        }

    }

    return lines;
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

ERROR_STATUSES GetFileSize(int fileDesc, size_t* ptrFileSize) {
    struct stat fileStats = {};

    // fprintf(stderr, "File descriptor: %i\n", fileno(ptrFile));

    int fstatStatus = fstat(fileDesc, &fileStats);

    ASSERT(fstatStatus == 0, GetErrorString(FILE_FSTAT_ERROR), FILE_FSTAT_ERROR);

    *ptrFileSize = fileStats.st_size;
    
    return OK;
}
