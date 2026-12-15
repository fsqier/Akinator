#ifndef TREE_H
#define TREE_H

#include "stdio.h"

#ifdef TREE_DEBUG
#define DUMP_CALL(tree, error) \
    if (tree != NULL) {        \
        tree->error = error;   \
    }                          \
    tree_dump(tree);
#define ON_DEBUG(...) __VA_ARGS__
#define TREE_INIT(tree) \
    tree_init(tree, __FILE__, __FUNCTION__, #tree, __LINE__);
#define CHECK_TREE(tree)           \
    error = tree_verify(tree);     \
    if (error != TREE_OK) {        \
        VERIFY_ERROR(tree, error); \
        DUMP_CALL(tree, error);    \
        return error;              \
    }
#define VERIFY_ERROR(tree, error)    \
    tree->error_file = __FILE__;     \
    tree->error_func = __FUNCTION__; \
    tree->error_line = __LINE__;
#else
#define ON_DEBUG(...)
#define CHECK_TREE(tree)       \
    error = tree_verify(tree); \
    if (error != TREE_OK) {    \
        return error;          \
    }
#define TREE_INIT(tree) \
    tree_init(tree);
#define VERIFY_ERROR(tree, error)
#define DUMP_CALL(tree, error)
#endif

typedef char* tree_node_elem;

enum tree_error_t {
    TREE_OK = 0,
    NULL_TREE_PTR = 1,
    BAD_CALLOC = 2,
    ALREADY_DESTROY = 3,
    ALREADY_INIT = 4,
    NULL_NODE = 5,
    NULL_FILE_POINT = 6,
    WRONG_RIGHT_PARENTNESS = 7,
    WRONG_LEFT_PARENTNESS = 8,
    DAMAGED_LEAF_NODE = 9,
    NULL_NODE_VALUE = 10
};

struct tree_node_t {
    tree_node_t* left;
    tree_node_t* right;
    tree_node_t* parent;
    tree_node_elem value;
};

#define TEXT_MAX_LEN 100

struct tree_t {
#ifdef TREE_DEBUG
    const char* birth_file;
    const char* name;
    const char* birth_func;
    int birth_line;

    const char* error_file;
    const char* error_func;
    int error_line;

    tree_error_t error;
#endif
    tree_node_t* root;
};

#ifdef TREE_DEBUG
const char* error_message[] = {
    "No errors",
    "Tree pointer is NULL",
    "Memory allocation failed",
    "Tree is already destroyed",
    "Tree is already initialized",
    "Node pointer is NULL",
    "File pointer is NULL",
    "Wrong parent pointer in right child",
    "Wrong parent pointer in left child",
    "Damaged leaf node",
    "Node value is null",
};
#endif

tree_error_t tree_init(tree_t* tree ON_DEBUG(, const char* file, const char* func, const char* name, int line));
tree_error_t tree_destroy(tree_t* tree);
tree_error_t destroy_all_nodes(tree_node_t* node);
int get_file_size(const char* file);
tree_error_t read_from_file(const char* file, char** buffer);
tree_error_t get_tree(const char* file, tree_t* tree);
tree_error_t parse_node(char* text, tree_node_t* node, int* cur_pos);
void skip_space(char* text, int* cur_pos);
tree_error_t guess_mode(tree_t* tree);
int ask_question(char* question);
void get_answer(tree_node_t* current);
tree_error_t write_in_file(tree_t* tree, const char* file);
tree_error_t write_node(tree_node_t* node, FILE* fp);
tree_error_t define_mode(tree_t* tree);
tree_error_t compare_mode(tree_t* tree);
void print_features(tree_node_t* node, tree_node_t* stop, int* first);
tree_node_t* find_common_parent(tree_node_t* first, tree_node_t* second);
tree_node_t* search_elem(tree_node_t* node, const char* value);
tree_error_t tree_verify(tree_t* tree);
tree_error_t node_verify(tree_node_t* node);
tree_error_t show_tree(tree_t* tree);
tree_error_t start_game(tree_t* tree);
void dump_graph(tree_t* tree);
void fprintf_invis_edges(FILE* fp, tree_t* tree, tree_node_t* node, size_t* depth);
void fprintf_nodes(FILE* fp, size_t* visited_nodes, tree_node_t* node, const char* fill_color);
void fprintf_node(FILE* fp, tree_node_t* node, const char* label_color,
                  const char* stroke_color, const char* fill_color);
void fprintf_edge(FILE* fp, tree_node_t* node, tree_node_t* linked_node,
                  const char* line_status, const char* edge_color, double penwidth, const char* label);

#ifdef TREE_DEBUG
void tree_dump(tree_t* tree);
void dump_in_log(tree_t* tree);
void dump_in_html(tree_t* tree);
void dump_error_info(tree_t* tree, FILE* fp);
void dump_tree_info(tree_t* tree, FILE* fp);
#endif

#endif
