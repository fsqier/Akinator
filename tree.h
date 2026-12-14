#ifndef AKINATOR_H
#define AKINATOR_H

#include "stdio.h"

typedef char* tree_node_elem;

enum tree_error_t {
    TREE_OK = 0,
    NULL_TREE_PTR = 1,
    BAD_CALLOC = 2,
    ALREADY_DESTROY = 3,
    ALREADY_INIT = 4,
    NULL_NODE = 5,
    NULL_FILE_POINT = 6,
    CANNOT_OPEN_FILE = 7,
    WRONG_RIGHT_PARENTNESS = 8,
    WRONG_LEFT_PARENTNESS = 9,
    DAMAGED_LEAF_NODE = 10,
    TREE_WITH_CYCLE = 11,
    WRONG_ROOT_PARENT = 12,
};

struct tree_node_t {
    tree_node_t* left;
    tree_node_t* right;
    tree_node_t* parent;
    tree_node_elem value;
};

#define TEXT_MAX_LEN 100

struct tree_t {
    const char* birth_file;
    const char* name;
    const char* birth_func;
    int birth_line;

    const char* error_file;
    const char* error_func;
    int error_line;

    tree_error_t error;
    tree_node_t* root;
};

const char* error_message[]{
    "TREE OK"};

tree_error_t tree_init(tree_t* tree);
tree_error_t tree_destroy(tree_t* tree);
tree_error_t destroy_all_nodes(tree_node_t* node);
int get_file_size(const char* file);
char* read_from_file(const char* file);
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

tree_error_t tree_verificator(tree_t* tree);
void tree_dump(tree_t* tree);
void dump_in_log(tree_t* tree);
void dump_in_html(tree_t* tree);
void dump_graph(tree_t* tree);
void fprintf_invis_edges(FILE* fp, tree_t* tree, tree_node_t* node, size_t* depth);
void fprintf_nodes(FILE* fp, size_t* visited_nodes, tree_node_t* node, const char* fill_color);
void fprintf_node(FILE* fp, tree_node_t* node, const char* label_color,
                  const char* stroke_color, const char* fill_color);
void fprintf_edge(FILE* fp, tree_node_t* node, tree_node_t* linked_node,
                  const char* line_status, const char* edge_color, double penwidth, const char* label);
void dump_error_info(tree_t* tree, FILE* fp);
void dump_tree_info(tree_t* tree, FILE* fp);
#endif
