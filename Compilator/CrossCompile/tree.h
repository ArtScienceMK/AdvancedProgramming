#pragma once

#include "base.h"
#include "atom.h"

typedef long long HNode_elem_t;
#define PRHNode        "%lld"
#define PRHNode_FOR_GR "%lld"
#define SCHNode        "%lld"

#define HAVE_ERROR 1
#define NO_VIEW 0
#define YES_VIEW 1
#define BASE_STR_LEN 400

#define SAVE_FILENAME "treesave.txt"
#define GRAPHVIZ_DOT_PATH "\"C:\\Program Files\\Graphviz\\bin\\dot.exe\""

/////////////////////////////////////////////////////////// ENUM ///////////////////////////////////////////////////////////

enum HNode_type {
    TYPE_UNKNOWN = 0,

    TYPE_VAL,       // atom: ATOM_NUM
    TYPE_VAR,       // atom: ATOM_VAR

    TYPE_OP,        // atom: ATOM_OP  (ADD/SUB/MUL/DIV/LT/GT/LE/GE/EQ/NE/AND/OR)
    TYPE_ASSIGN,    // left = lhs (TYPE_VAR), right = rhs

    TYPE_IF,        // left = cond, right = then; then->next = else (или NULL)
    TYPE_WHILE,     // left = cond, right = body
    TYPE_DECL,      // atom: ATOM_VAR (имя), left = init (или NULL)
    TYPE_BLOCK,     // left = первый stmt; цепочка через ->next
    TYPE_PRINT,     // left = выражение для печати
    TYPE_INPUT,     // atom = ATOM_VAR (имя), дети не используются
    TYPE_FUNC,      // atom = ATOM_VAR (имя); left = params (TYPE_DECL chain); right = body (TYPE_BLOCK)
    TYPE_CALL,      // atom = ATOM_VAR (имя); left = args (expr chain via next)
    TYPE_RETURN,    // left = expr | NULL
};

//================================= Узел =================================//
typedef struct HNode {
    enum HNode_type type;
    Atom atom;
    struct HNode* left;
    struct HNode* right;
    struct HNode* next;
    struct HNode* parent;
} HNode;

struct bin_tree {
    HNode* root;
};

struct parameter {
    char* name;
    HNode_elem_t val;
};

/////////////////////////////////////////////////////////// CONST ///////////////////////////////////////////////////////////
extern const char DIR_NAME[];
extern const char DUMP_LOGG_REL_PATH[];

/////////////////////////////////////////////////////////// ПРОТОТИПЫ ФУНКЦИЙ ///////////////////////////////////////////////////////////
void InitTree(struct bin_tree* tree);
void DefaultTree(struct bin_tree* tree);
void DestroyTree(struct bin_tree* tree);
void _DestroySubTree(HNode* HNode);


HNode* _calloc_HNode();
HNode* MakeValHNode(HNode_elem_t val);
HNode* MakeVarHNode(const char* name);
HNode* MakeOpHNode(int op, HNode* left, HNode* right);
HNode* MakeAssignHNode(HNode* lhs, HNode* rhs);
HNode* MakeIfHNode(HNode* cond, HNode* then_branch);
HNode* MakeWhileHNode(HNode* cond, HNode* body);
HNode* MakeDeclHNode(const char* name, HNode* init);
HNode* MakeBlockHNode(HNode* first_stmt);
HNode* MakePrintHNode(HNode* expr);
HNode* MakeInputHNode(const char* name);
HNode* MakeFuncHNode(const char* name, HNode* params, HNode* body);
HNode* MakeCallHNode(const char* name, HNode* args);
HNode* MakeReturnHNode(HNode* expr);

HNode* CopySubTree(const HNode* HNode);

//================================= PRINT =================================//
void PrintTreePreorder(const struct bin_tree* tree, FILE* fileout);
void PrintTreeInorder(const struct bin_tree* tree, FILE* fileout);
void PrintTreePostorder(const struct bin_tree* tree, FILE* fileout);

void _PrintSubTreePreorder(const HNode* HNode, FILE* fileout);
void _PrintSubTreeInorder(const HNode* HNode, FILE* fileout);
void _PrintSubTreePostorder(const HNode* HNode, FILE* fileout);

void PrintHNodeValue(const HNode* HNode, FILE* fileout);
void SaveTree(const struct bin_tree* tree);


//================================= Dump =================================//
void TreeDump(const struct bin_tree* tree, const char* message, const int view_flag);
int  TreeGraphicDump(const struct bin_tree* tree, const char* file_name);
void SetDumpHNode(FILE* dump_out, const HNode* HNode, const char* color, const char* fillcolor);
void _TreeBasePart(const struct bin_tree* tree, FILE* dump_out, int* have_err);
void _HNodeColors(const HNode* HNode, const char** color, const char** fill);
void _DumpSubTree(const HNode* HNode, FILE* dump_out);


int IsVarName(char ch);
int IsVal(HNode* HNode);
int GetCntOpOperands(int op);