#ifdef DEBUG

#define ON_DEBUG(...)  __VA_ARGS__

#else

#define ON_DEBUG(...)

#endif

#define MAINFILE

#define STRINGIFY( x ) (# x)
#define GET_SOURCE_LOCATION(sourceLocation, varName)\
    sourceLocation.file = strdup(__FILE__);\
    sourceLocation.function = strdup(__FUNCTION__);\
    sourceLocation.line = __LINE__;\
    sourceLocation.name = strdup(STRINGIFY(varName));

                   
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <math.h>
#include <sys/stat.h>

#include "MyError.h"
#include "MyAssert.h"
#include "Tree.h"
#include "Lib.h"

const int MaxInputLineSize = 30;

ERROR_STATUSES StartUserCycle(void);

ERROR_STATUSES GetNDerivative(Tree* ptrTree, Tree* ptrRes);

ERROR_STATUSES GetReport(void);


int main() {
    RUN_SAFE(GetReport());
    // StartUserCycle();
    
    // Tree tree = {};

    // LoadTree(&tree);

    // // Tree diffTree = {};
    // // RUN_SAFE(TreeInit(&diffTree));

    // // RUN_SAFE(GetTaylor(&tree, &diffTree, 0));

    // // TreeVizDump(&tree);

    // TreeTexDump(&tree);

    return 0;
}

ERROR_STATUSES StartUserCycle() {
    Tree tree = {};

    LoadTree(&tree);

    Tree diffTree = {};
    RUN_SAFE(TreeInit(&diffTree));

    printf("Будь как дома путник, я ни в чём не откажу!\n");
    printf("Как взять производную, коль желаешь расскажу!\n");
    printf("Сколько раз спрашивать меня будешь?\n");

    int nQueries = 0;

    if (!scanf("%d", &nQueries) || nQueries <= 0) {
        printf("Ты не так ввёл число, пока\n");
        return OK;
    }

    ON_DEBUG(fprintf(stderr, "nQueries: %i\n", nQueries));

    char* inputLine = (char*)calloc(MaxInputLineSize, sizeof(*inputLine));

    ASSERT(inputLine != NULL, GetErrorString(NOT_ENOUGH_MEMORY), NOT_ENOUGH_MEMORY);

    size_t inputLineSize = MaxInputLineSize;
    size_t inputLineInd  = getline(&inputLine, &inputLineSize, stdin); // сброс \n при вводе числа запросов

    for (int i = 0; i < nQueries; i++) {
        printf("Что желаешь?\n");
        printf("[В]зять производную, [Н]ачертить график\n");

        ClearLine(inputLine);
        inputLineInd = 0;

        if ((inputLineInd = getline(&inputLine, &inputLineSize, stdin)) == -1) {
            printf("Ты не так ввёл символ, пока\n");
            return DIFF_MENU_INPUT_ERROR;
        } 

        CropLastChar(inputLine, &inputLineInd);

        ON_DEBUG(fprintf(stderr, "string after cropping: <%s>\n", inputLine);)

        if (strcmp(inputLine, "В") == 0) {
            GetNDerivative(&tree, &diffTree);

            RUN_SAFE(TreeTexDump(&diffTree));
        }
        else if (strcmp(inputLine, "Н") == 0) {
            printf("Что чертим?\n");
            printf("[И]сходная функция, [П]роизводная, [Т]ейлор, [В]сё вышеперечисленное\n");
            
            ClearLine(inputLine);
            inputLineInd = 0;
            
            if ((inputLineInd = getline(&inputLine, &inputLineSize, stdin)) == -1) {
                printf("Ты не так ввёл символ, пока\n");
                return DIFF_MENU_INPUT_ERROR;
            }

            CropLastChar(inputLine, &inputLineInd);

            if (strcmp(inputLine, "И") == 0) {
                RUN_SAFE(Sketch(&tree, 0, 2, 0.001, "Current function"));
            } 
            else if (strcmp(inputLine, "П") == 0) {
                RUN_SAFE(GetNDerivative(&tree, &diffTree));

                RUN_SAFE(Sketch(&diffTree, 0, 2, 0.001, "Derivative"));
            } 
            else if (strcmp(inputLine, "Т") == 0) {
                // RUN_SAFE(GetTaylor(&tree, &diffTree, 1));

                RUN_SAFE(Sketch(&diffTree, 0, 2, 0.001, "Taylor"));
            } 
            else if (strcmp(inputLine, "В") == 0) {
                RUN_SAFE(Sketch(&tree, 0, 2, 0.01,    "Current function"));
                
                RUN_SAFE(GetNDerivative(&tree, &diffTree));
                RUN_SAFE(Sketch(&diffTree, 0, 2, 0.001, "Derivative"));

                // RUN_SAFE(GetTaylor(&tree, &diffTree, 1));
                RUN_SAFE(Sketch(&diffTree, 0, 2, 0.001, "Taylor"));
            }
            else {
                return DIFF_MENU_INPUT_ERROR;
            }
        }
        else {
            printf("Введена неизвестная опция... Не зли меня...\n");
        }
    }

    RUN_SAFE(TreeDestroy(&tree));
    RUN_SAFE(TreeDestroy(&diffTree));

    return OK;
}

ERROR_STATUSES GetNDerivative(Tree* ptrTree, Tree* ptrRes) {    
    int nDiff = 0;
    
    ON_DEBUG(fprintf(stderr, "(GetNDerivative): started \n");)

    printf("Введите порядок производной: ");

    if (!scanf("%i", &nDiff)) {
        printf("Ты не так ввёл число, пока\n");
        return DIFF_INPUT_ERROR;
    }

    if (nDiff == 0) {
        *ptrRes = *ptrTree;
        return OK; 
    }

    Tree diffTree = {};
    RUN_SAFE(TreeInit(&diffTree));


    RUN_SAFE(Diff(ptrTree->root, &(diffTree.root)));            

    for (int i = 1; i < nDiff; i++) {
        RUN_SAFE(Diff(diffTree.root, &(diffTree.root)));            
    }

    RUN_SAFE(FoldConst(&diffTree.root));

    *ptrRes = diffTree; 

    return OK;
}

ERROR_STATUSES GetReport() {
    Tree tree = {};

    RUN_SAFE(LoadTree(&tree));

    
    // Потом сюда добавится текст, комментарии и проч
    RUN_SAFE(TreeTexDump(&tree));

    RUN_SAFE(TreeDestroy(&tree));

    return OK;
}
