#include "tree.h"


/////////////////////////////////////////////////////////// ----- ///////////////////////////////////////////////////////////
void InitTree(struct bin_tree* tree) {
    HARD_ASSERT(tree != NULL, NULL_ERROR);

    tree->root = NULL;
}

void DestroyTree(struct bin_tree* tree) {
    HARD_ASSERT(tree != NULL, NULL_ERROR);

    _DestroySubTree(tree->root);

    tree->root = NULL;
}

void _DestroySubTree(HNode* HNode) {
    if (HNode == NULL) return;

    _DestroySubTree(HNode->left);
    _DestroySubTree(HNode->right);
    _DestroySubTree(HNode->next);
    AtomFree(&HNode->atom);
    
    free(HNode);
}

void DefaultTree(struct bin_tree* tree) {
    HARD_VERIFY(tree != NULL, NULL_ERROR);

    tree->root = (HNode*)calloc(1, sizeof(HNode));
    HARD_VERIFY(tree->root != NULL, NULL_ERROR);

    tree->root->type = TYPE_VAL;
    tree->root->atom = AtomMakeNum(0);
}

/////////////////////////////////////////////////////////// HNode Makers ///////////////////////////////////////////////////////////

HNode* _calloc_HNode() {
    HNode* hnode = (HNode*)calloc(1, sizeof(HNode));
    HARD_VERIFY(hnode != NULL, NULL_ERROR);
    return hnode;
}

HNode* MakeValHNode(HNode_elem_t val) {
    HNode* HNode = _calloc_HNode();
    HNode->type = TYPE_VAL;
    HNode->atom = AtomMakeNum(val);
    return HNode;
}

HNode* MakeVarHNode(const char* name) {
    HNode* HNode = _calloc_HNode();
    HNode->type = TYPE_VAR;
    HNode->atom = AtomMakeVar(name);
    return HNode;
}

HNode* MakeOpHNode(int op, HNode* left, HNode* right) {
    HNode* HNode = _calloc_HNode();
    HNode->type = TYPE_OP;
    HNode->atom = AtomMakeOp((int)op);

    HNode->left = left;
    if (left) left->parent = HNode;
    
    HNode->right = right;
    if (right) right->parent = HNode;
    
    return HNode;
}

HNode* MakeIfHNode(HNode* cond, HNode* then_branch) {
    HNode* HNode = _calloc_HNode();
    HNode->type = TYPE_IF;
    HNode->left = cond;         
    if (cond) cond->parent = HNode;

    HNode->right = then_branch; 
    if (then_branch) then_branch->parent = HNode;

    return HNode;
}

HNode* MakeWhileHNode(HNode* cond, HNode* body) {
    HNode* HNode = _calloc_HNode();
    HNode->type = TYPE_WHILE;
    HNode->left = cond;
    if (cond) cond->parent = HNode;
    HNode->right = body;
    if (body) body->parent = HNode;

    return HNode;
}

HNode* MakeDeclHNode(const char* name, HNode* init) {
    HNode* HNode = _calloc_HNode();
    HNode->type = TYPE_DECL;
    HNode->atom = AtomMakeVar(name);
    HNode->left = init;
    if (init) init->parent = HNode;

    return HNode;
}

HNode* MakeBlockHNode(HNode* first_stmt) {
    HNode* hnode = _calloc_HNode();
    hnode->type = TYPE_BLOCK;
    hnode->left = first_stmt;
    HNode* s = first_stmt;
    for (; s != NULL; s = s->next)
        s->parent = hnode;
    return hnode;
}

HNode* MakeAssignHNode(HNode* lhs, HNode* rhs) {
    HNode* HNode = _calloc_HNode();
    HNode->type = TYPE_ASSIGN;
    HNode->left = lhs;  if (lhs) lhs->parent = HNode;
    HNode->right = rhs; if (rhs) rhs->parent = HNode;
    return HNode;
}

HNode* MakePrintHNode(HNode* expr) {
    HNode* HNode = _calloc_HNode();
    HNode->type = TYPE_PRINT;
    HNode->left = expr;
    if (expr) expr->parent = HNode;
    return HNode;
}

HNode* MakeInputHNode(const char* name) {
    HARD_ASSERT(name != NULL, NULL_ERROR);

    HNode* HNode = _calloc_HNode();
    HNode->type = TYPE_INPUT;
    HNode->atom = AtomMakeVar(name);
    return HNode;
}

HNode* MakeFuncHNode(const char* name, HNode* params, HNode* body) {
    HARD_ASSERT(name != NULL, NULL_ERROR);
    HNode* hnode = _calloc_HNode();
    hnode->type = TYPE_FUNC;
    hnode->atom = AtomMakeVar(name);
    hnode->left = params;
    for (HNode* par = params; par != NULL; par = par->next)
        par->parent = hnode;
    
    hnode->right = body;
    if (body != NULL) body->parent = hnode;
    return hnode;
}

HNode* MakeCallHNode(const char* name, HNode* args) {
    HARD_ASSERT(name != NULL, NULL_ERROR);
    HNode* hnode = _calloc_HNode();
    hnode->type = TYPE_CALL;
    hnode->atom = AtomMakeVar(name);
    hnode->left = args;
    for (HNode* arg = args; arg != NULL; arg = arg->next) arg->parent = hnode;
    return hnode;
}

HNode* MakeReturnHNode(HNode* expr) {
    HNode* HNode = _calloc_HNode();
    HNode->type = TYPE_RETURN;
    HNode->left = expr;
    if (expr != NULL) expr->parent = HNode;
    return HNode;
}

HNode* CopySubTree(const HNode* hnode) {
    if (hnode == NULL) return NULL;

    HNode* copied = _calloc_HNode();
    copied->type = hnode->type;
    copied->atom = AtomClone(&hnode->atom);

    copied->left  = CopySubTree(hnode->left);
    copied->right = CopySubTree(hnode->right);
    copied->next  = CopySubTree(hnode->next);
    if (copied->left  != NULL) copied->left->parent  = copied;
    if (copied->right != NULL) copied->right->parent = copied;
    if (copied->next  != NULL) copied->next->parent  = copied->parent;

    return copied;
}


/////////////////////////////////////////////////////////// Print ///////////////////////////////////////////////////////////
void PrintHNodeValue(const HNode* HNode, FILE* fileout) {
    switch (HNode->type) {
    case TYPE_VAL:    fprintf(fileout, "%lld", HNode->atom.value.num); return;
    case TYPE_VAR:    fprintf(fileout, "%s",  HNode->atom.value.var_name); return;
    case TYPE_OP:     fprintf(fileout, "%s",  OpCodeName(HNode->atom.value.HOP_code)); return;
    case TYPE_IF:     fprintf(fileout, "if"); return;
    case TYPE_WHILE:  fprintf(fileout, "while"); return;
    case TYPE_DECL:   fprintf(fileout, "decl %s", HNode->atom.value.var_name); return;
    case TYPE_BLOCK:  fprintf(fileout, "block"); return;
    case TYPE_ASSIGN: fprintf(fileout, "="); return;
    case TYPE_PRINT:  fprintf(fileout, "print"); return;
    case TYPE_INPUT:  fprintf(fileout, "input %s", HNode->atom.value.var_name); return;
    case TYPE_FUNC:   fprintf(fileout, "func %s", HNode->atom.value.var_name); return;
    case TYPE_CALL:   fprintf(fileout, "call %s", HNode->atom.value.var_name); return;
    case TYPE_RETURN: fprintf(fileout, "return"); return;
    default:          fprintf(fileout, "?"); return;
    }
}

void PrintTreePreorder(const struct bin_tree* tree, FILE* fileout) {
    HARD_ASSERT(tree != NULL, NULL_ERROR);
    HARD_ASSERT(fileout != NULL, NULL_ERROR);

    _PrintSubTreePreorder(tree->root, fileout);
    fprintf(fileout, "\n");
}

void PrintTreeInorder(const struct bin_tree* tree, FILE* fileout) {
    HARD_ASSERT(tree != NULL, NULL_ERROR);
    HARD_ASSERT(fileout != NULL, NULL_ERROR);

    _PrintSubTreeInorder(tree->root, fileout);
    fprintf(fileout, "\n");
}

void PrintTreePostorder(const struct bin_tree* tree, FILE* fileout) {
    HARD_ASSERT(tree != NULL, NULL_ERROR);
    HARD_ASSERT(fileout != NULL, NULL_ERROR);

    _PrintSubTreePostorder(tree->root, fileout);
    fprintf(fileout, "\n");
}

void _PrintSubTreePreorder(const HNode* HNode, FILE* fileout) {
    HARD_ASSERT(fileout != NULL, NULL_ERROR);

    if (HNode == NULL) {
        fprintf(fileout, "()");
        return;
    }

    fprintf(fileout, "(");

    PrintHNodeValue(HNode, fileout);
    if (HNode->left != NULL || HNode->right != NULL)
        _PrintSubTreePreorder(HNode->left, fileout);
    
    if (HNode->right != NULL)
        _PrintSubTreePreorder(HNode->right, fileout);

    fprintf(fileout, ")");
}

void _PrintSubTreeInorder(const HNode* HNode, FILE* fileout) {
    HARD_ASSERT(fileout != NULL, NULL_ERROR);

    if (HNode == NULL) {
        fprintf(fileout, "()");
        return;
    }

    fprintf(fileout, "(");

    if (HNode->left != NULL || HNode->right != NULL)
        _PrintSubTreeInorder(HNode->left, fileout);
    
    PrintHNodeValue(HNode, fileout);

    if (HNode->right != NULL)
        _PrintSubTreeInorder(HNode->right, fileout);

    fprintf(fileout, ")");
}

void _PrintSubTreePostorder(const HNode* HNode, FILE* fileout) {
    HARD_ASSERT(fileout != NULL, NULL_ERROR);

    if (HNode == NULL) {
        fprintf(fileout, "()");
        return;
    }

    fprintf(fileout, "(");

    if (HNode->left != NULL || HNode->right != NULL)
        _PrintSubTreePostorder(HNode->left, fileout);
    
    if (HNode->right != NULL)
        _PrintSubTreePostorder(HNode->right, fileout);
    
    PrintHNodeValue(HNode, fileout);

    fprintf(fileout, ")");
}

void SaveTree(const struct bin_tree* tree) {
    TreeDump(tree, "save", NO_VIEW);

    FILE* fileout = fopen(SAVE_FILENAME, "w");
    HARD_VERIFY(fileout != NULL, CANT_OPEN_FILE);

    PrintTreeInorder(tree, fileout);

    fclose(fileout);
}

/////////////////////////////////////////////////////////// Dump ///////////////////////////////////////////////////////////
void TreeDump(const struct bin_tree* tree, const char* message, const int view_flag) {
    HARD_ASSERT(message != NULL, NULL_ERROR);
    
    LOGG("%s", message);
    time_t now_time = 0;
    struct tm* time_info = NULL;

    time(&now_time);
    time_info = localtime(&now_time);
    clock_t tik_now = clock();

    char file_name[BASE_STR_LEN] = "";
    strftime(file_name, BASE_STR_LEN, "dump%d_%m_%Y_%H_%M_%S_", time_info);
    snprintf(file_name + strlen(file_name), BASE_STR_LEN - strlen(file_name), "%lu", tik_now);
    int have_err = TreeGraphicDump(tree, file_name);

    if (have_err == HAVE_ERROR) {
        LOGG("dump failed\n");
        return;
    }
}

int TreeGraphicDump(const struct bin_tree* tree, const char* file_name) {
    HARD_ASSERT(file_name != NULL, NULL_ERROR);

    const char* DotSystemCallTemplate = "dot dot.txt -Tpng -o ";

    if (tree == NULL) {
        LOGG("NULL_TREE: TREE is NULL\n");
        return HAVE_ERROR;
    }

    int have_err = 0;

    LOGG("<table border=\"1\">\n");
    LOGG("<tr><td>root</td><td>%p</td></tr>\n", tree->root);
    LOGG("</table>\n");

    if (tree->root == NULL) return have_err;
    
    char file_dot[BASE_STR_LEN] = "";
    snprintf(file_dot, sizeof(file_dot), "%s\\%s.dot", DIR_NAME, file_name);

    FILE* dump_out = fopen(file_dot, "w");
    HARD_VERIFY(dump_out != NULL, CANT_OPEN_FILE);

    fprintf(dump_out, "digraph {\n");
    fprintf(dump_out, "  rankdir = TB;\n  HNode[shape = \"Mrecord\", style = filled, fontsize = 12];\n");
    fprintf(dump_out, "  graph[HNodesep = 1];\n"); //splines = ortho, 
    fprintf(dump_out, "  edge[radius = 5];\n");
    
    _TreeBasePart(tree, dump_out, &have_err);

    fprintf(dump_out, "}\n");

    fclose(dump_out);

    // exit(0);

    char* DotSystemCallLine = (char*)calloc(BASE_STR_LEN + strlen(DotSystemCallTemplate), sizeof(DotSystemCallLine[0]));

    sprintf(DotSystemCallLine, "%s %s.png", DotSystemCallTemplate, file_name);

    system(DotSystemCallLine);


    LOGG("<img src=\"%s\\%s.png\">\n", DUMP_LOGG_REL_PATH, file_name);
    
    return have_err;
}

void SetDumpHNode(FILE* dump_out, const HNode* HNode, const char* color, const char* fillcolor) {
    HARD_ASSERT(dump_out != NULL, NULL_ERROR);
    HARD_ASSERT(HNode != NULL, NULL_ERROR);
    HARD_ASSERT(color != NULL, NULL_ERROR);
    HARD_ASSERT(fillcolor != NULL, NULL_ERROR);

    switch (HNode->type) {
        case TYPE_VAL:
            fprintf(dump_out, "  HNode%p[color = \"%s\", fillcolor = \"%s\", label=\"{ " PRHNode_FOR_GR " }\"];\n", 
            HNode, color, fillcolor, HNode->atom.value.num);
            break;
        
        case TYPE_VAR:
            fprintf(dump_out, "  HNode%p[color = \"%s\", fillcolor = \"%s\", label=\"{ %s }\"];\n", 
            HNode, color, fillcolor, HNode->atom.value.var_name ? HNode->atom.value.var_name : "?");
            break;
        
        case TYPE_OP:
            fprintf(dump_out, "  HNode%p[shape = \"ellipse\", color = \"%s\", fillcolor = \"%s\", label=\" %s \"];\n", 
            HNode, color, fillcolor, OpCodeName(HNode->atom.value.HOP_code));
            break;
        
        case TYPE_ASSIGN:
            fprintf(dump_out, "  HNode%p[color = \"%s\", fillcolor = \"%s\", label=\"{ = }\"];\n", 
            HNode, color, fillcolor);
            break;
        
        case TYPE_IF:
            fprintf(dump_out, "  HNode%p[color = \"%s\", fillcolor = \"%s\", label=\"{ if }\"];\n", 
            HNode, color, fillcolor);
            break;
        
        case TYPE_WHILE:
            fprintf(dump_out, "  HNode%p[color = \"%s\", fillcolor = \"%s\", label=\"{ while }\"];\n", 
            HNode, color, fillcolor);
            break;

        case TYPE_DECL:
            fprintf(dump_out, "  HNode%p[color = \"%s\", fillcolor = \"%s\", label=\"{ decl %s }\"];\n", 
            HNode, color, fillcolor, HNode->atom.value.var_name);
            break;
        
        case TYPE_BLOCK:
            fprintf(dump_out, "  HNode%p[color = \"%s\", fillcolor = \"%s\", label=\"{ block }\"];\n", 
            HNode, color, fillcolor);
            break;
        
        case TYPE_PRINT:
            fprintf(dump_out, "  HNode%p[color = \"%s\", fillcolor = \"%s\", label=\"{ print }\"];\n",
            HNode, color, fillcolor);
            break;
        
        case TYPE_INPUT:
            fprintf(dump_out, "  HNode%p[color=\"%s\", fillcolor=\"%s\", label=\"input %s\"];\n",
            HNode, color, fillcolor, HNode->atom.value.var_name ? HNode->atom.value.var_name : "?");
            break;

        case TYPE_FUNC:
            fprintf(dump_out, "  HNode%p[color=\"%s\", fillcolor=\"%s\", label=\"func %s\"];\n",
            HNode, color, fillcolor, HNode->atom.value.var_name);
            break;

        case TYPE_CALL:
            fprintf(dump_out, "  HNode%p[color=\"%s\", fillcolor=\"%s\", label=\"call %s\"];\n",
            HNode, color, fillcolor, HNode->atom.value.var_name);
            break;

        case TYPE_RETURN:
            fprintf(dump_out, "  HNode%p[color=\"%s\", fillcolor=\"%s\", label=\"return\"];\n",
            HNode, color, fillcolor);
            break;

        default:
            fprintf(dump_out, "  HNode%p[color = \"#ff0000\", fillcolor = \"#ffcccc\", label=\"{ type = %d }\"];\n", 
            HNode, (int)HNode->type);
            break;
    }
}

void _TreeBasePart(const struct bin_tree* tree, FILE* dump_out, int* have_err) {
    HARD_ASSERT(tree != NULL, NULL_ERROR);
    HARD_ASSERT(dump_out != NULL, NULL_ERROR);
    HARD_ASSERT(have_err != NULL, NULL_ERROR);

    _DumpSubTree(tree->root, dump_out);

    fprintf(dump_out, "  ROOT[color = \"#c08000\", fillcolor = \"#FFC000\", label=\"ROOT\"];\n");
    fprintf(dump_out, "  edge[color = \"#c08000\", weight = 5, dir = forward];\n");
    fprintf(dump_out, "  ROOT->HNode%p;\n", tree->root);
}

void _HNodeColors(const HNode* HNode, const char** color, const char** fill) {
    switch (HNode->type) {
        case TYPE_VAL:    *color = "#1B5E20"; *fill = "#C8E6C9"; break; 
        case TYPE_VAR:    *color = "#4A148C"; *fill = "#E1BEE7"; break;
        case TYPE_OP:     *color = "#0D47A1"; *fill = "#BBDEFB"; break; 
        case TYPE_ASSIGN: *color = "#E65100"; *fill = "#FFE0B2"; break; 
        case TYPE_IF:     *color = "#B71C1C"; *fill = "#FFCDD2"; break;
        case TYPE_WHILE:  *color = "#880E4F"; *fill = "#F8BBD0"; break;
        case TYPE_DECL:   *color = "#006064"; *fill = "#B2EBF2"; break;
        case TYPE_BLOCK:  *color = "#37474F"; *fill = "#CFD8DC"; break;
        case TYPE_PRINT:  *color = "#4A148C"; *fill = "#E1BEE7"; break;
        case TYPE_INPUT:  *color = "#1A237E"; *fill = "#C5CAE9"; break;
        case TYPE_FUNC:   *color = "#4E342E"; *fill = "#D7CCC8"; break;
        case TYPE_CALL:   *color = "#33691E"; *fill = "#DCEDC8"; break;
        case TYPE_RETURN: *color = "#B71C1C"; *fill = "#FFCDD2"; break;
        default:          *color = "#800000"; *fill = "#FFC0C0"; break;
    }
}

void _DumpSubTree(const HNode* HNode, FILE* dump_out) {
    HARD_ASSERT(dump_out != NULL, NULL_ERROR);
    if (HNode == NULL) return;

    const char* color = NULL;
    const char* fill  = NULL;
    _HNodeColors(HNode, &color, &fill);
    SetDumpHNode(dump_out, HNode, color, fill);
    if (HNode->left != NULL) {
        fprintf(dump_out, "HNode%p->HNode%p[color = \"#0000b0\", weight = 5, dir = forward, fontcolor = \"#0000b0\"];\n", HNode, HNode->left);
        _DumpSubTree(HNode->left, dump_out);
    }

    if (HNode->right != NULL) {
        fprintf(dump_out, "HNode%p->HNode%p[color = \"#ff8000\", weight = 5, dir = forward, fontcolor = \"#ff8000\"];\n", HNode, HNode->right);
        _DumpSubTree(HNode->right, dump_out);
    }

    if (HNode->next != NULL) {
        fprintf(dump_out,"HNode%p->HNode%p[style=dashed, color=\"#808080\", weight=5, dir=forward];\n", HNode, HNode->next);
        _DumpSubTree(HNode->next, dump_out);
    }
}

/////////////////////////////////////////////////////////// ----- ///////////////////////////////////////////////////////////
int IsVarName(char ch) {
    return ('a' <= ch && ch <= 'z') || ('A' <= ch && ch <= 'Z');
}

int IsVal(HNode* HNode) {
    return HNode != NULL && HNode->type == TYPE_VAL;
}

int GetCntOpOperands(int HOP_code) {
    switch (HOP_code) {
        case HOP_ADD: case HOP_SUB: case HOP_MUL: case HOP_DIV:
        case HOP_LT: case HOP_GT: case HOP_LE: case HOP_GE:
        case HOP_EQ: case HOP_NE: case HOP_AND: case HOP_OR:
        case HOP_ASSIGN:
            return 2;
        case HOP_SQRT:
            return 1;
        default:
            return -1;
    }
}

/////////////////////////////////////////////////////////// ----- ///////////////////////////////////////////////////////////
const char DIR_NAME[]           = "build/dump";
const char DUMP_LOGG_REL_PATH[] = "../dump";
//const char DIR_NAME[] = {'d', 'u', 'm', 'p', __TIME__[0], __TIME__[1], __TIME__[3], __TIME__[4], __TIME__[6], __TIME__[7], '\0'};