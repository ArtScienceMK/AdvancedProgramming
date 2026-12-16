#include <stdio.h>
#include <ctype.h>
#include <string.h>

#include "MyError.h"
#include "MyAssert.h"
#include "Reader.h"
#include "Tree.h"
#include "Lib.h"

const char* LogFilename = "Backend.log";
FILE* ptrLog = NULL;

int main() {
    ptrLog = fopen(LogFilename, "w+");

    Tree synTree = {};

    RUN_SAFE(LoadTree(&synTree));

    RUN_SAFE(TreeVizDump(&synTree));
    RUN_SAFE(TreeDestroy(&synTree));

    return 0;
}

// RAX - return value reg
// RBX - reserved for base value
// RCX...RHX - reserved for variables