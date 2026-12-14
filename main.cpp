#include "akinator.cpp"
#include "akinator.h"

void print_tree(tree_node_t* node);

int main() {
    tree_t akinator;

    tree_init(&akinator);
    printf("good_init\n");
    get_tree("tree.txt", &akinator);
    printf("good get\n");

    write_in_file(&akinator, "tree.txt");

    define_mode(&akinator);

    compare_mode(&akinator);

    tree_destroy(&akinator);
    return 0;
}

void print_tree(tree_node_t* node) {
    if (node == NULL) {
        return;
    }
    printf("%s\n", node->value);
    print_tree(node->left);
    print_tree(node->right);
}