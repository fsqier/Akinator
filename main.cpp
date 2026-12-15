#include "dump_tree.cpp"
#include "tree.cpp"
#include "tree.h"

void print_tree(tree_node_t* node);

int main() {
    tree_t tree;

    tree_error_t error = TREE_INIT(&tree);

    if (error != TREE_OK) {
        printf("Tree init error: %d\n", error);
        return 1;
    }

    error = get_tree("tree.txt", &tree);

    tree_dump(&tree);
    printf("ddd\n");
    tree_destroy(&tree);

    return 0;
}