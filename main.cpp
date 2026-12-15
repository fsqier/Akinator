#include "dump_tree.cpp"
#include "show_tree.cpp"
#include "tree.cpp"
#include "tree.h"

void print_tree(tree_node_t* node);

int main() {
    tree_error_t error = TREE_OK;
    tree_t tree;

    error = TREE_INIT(&tree);
    if (error != TREE_OK) {
        return 1;
    }

    error = get_tree("tree.txt", &tree);
    if (error != TREE_OK) {
        tree_destroy(&tree);
        return 1;
    }

    error = start_game(&tree);
    if (error != TREE_OK) {
        tree_destroy(&tree);
        return 1;
    }

    error = write_in_file(&tree, "tree.txt");
    if (error != TREE_OK) {
        tree_destroy(&tree);
        return 1;
    }

    tree_destroy(&tree);

    return 0;
}