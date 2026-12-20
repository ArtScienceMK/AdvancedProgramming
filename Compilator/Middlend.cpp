#include <stdio.h>
#include "Tree.h"
#include "MyAssert.h"
#include "Lib.h"

int main() {
    Tree tree = {};

    RUN_SAFE(TreeInit(&tree));
    RUN_SAFE(LoadTree(&tree));

    RUN_SAFE(FoldConst(&(tree.root)));

    RUN_SAFE(SaveTree(&tree));

    RUN_SAFE(TreeDestroy(&tree));

    return 0;
}