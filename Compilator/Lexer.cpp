#define MAINFILE

#include <stdio.h>
#include <ctype.h>

#include "MyError.h"
#include "MyAssert.h"
#include "Tree.h"
#include "Lib.h"
#include "Reader.h"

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
