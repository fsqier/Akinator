#ifndef AKINATOR_H
#define AKINATOR_H

#include "stdio.h"

typedef char* tree_node_elem;

enum tree_error_t {
    TREE_OK = 0,
    NULL_LIST_PTR = 1,
    BAD_CALLOC = 2,
    BAD_REALLOC = 3,
    ALREADY_DESTROY = 4,
    ALREADY_INIT = 5,
    WRONG_IND = 6,
    IND_BIGGER_SIZE = 7,
    SIZE_LESS_0 = 8,
    WRONG_HEAD = 9,
    WRONG_TAIL = 10,
    WRONG_NODE = 11,
    WRONG_FREE = 12,
    OPER_WITH_FREE_NODE = 13,
    DELETE_ZERO_NODE = 14,
    WRONG_VALUE = 15,
    BAD_PREV = 16,
    BAD_NEXT = 17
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

#endif
