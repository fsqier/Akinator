#include "stdio.h"
#include "stdlib.h"
#include "tree.h"

tree_error_t tree_verify(tree_t* tree) {
    if (tree == NULL) {
        return NULL_TREE_PTR;
    }

    if (tree->root == NULL) {
        return NULL_NODE;
    }

    tree_error_t error = node_verify(tree->root);
    return error;
}

tree_error_t node_verify(tree_node_t* node) {
    if ((node->left == NULL) != (node->right == NULL)) {
        return DAMAGED_LEAF_NODE;
    }

    if (node->value == NULL) {
        return NULL_NODE_VALUE;
    }

    tree_error_t error = TREE_OK;

    if (node->right != NULL) {
        if ((node->right)->parent != node) {
            return WRONG_RIGHT_PARENTNESS;
        }
        error = node_verify(node->right);
    }

    if (error) return error;

    if (node->left != NULL) {
        if ((node->left)->parent != node) {
            return WRONG_LEFT_PARENTNESS;
        }
        error = node_verify(node->left);
    }
    return error;
}

#ifdef TREE_DEBUG

void tree_dump(tree_t* tree) {
    dump_in_log(tree);
    if (tree == NULL || tree->root == NULL) {
        dump_in_html(tree);
        return;
    }

    dump_graph(tree);
    dump_in_html(tree);
}

void dump_in_log(tree_t* tree) {
    FILE* log = fopen("main.log", "a");

    if (log == NULL) {
        return;
    }
    fprintf(log, "\n\n");
    fprintf(log, "========================================\n");
    fprintf(log, "               TREE DUMP\n");
    fprintf(log, "========================================\n");

    dump_error_info(tree, log);

    if (tree == NULL) {
        return;
    }

    dump_tree_info(tree, log);

    fprintf(log, "\n");
    fprintf(log, "========================================\n");

    fclose(log);
}

void dump_in_html(tree_t* tree) {
    FILE* html = fopen("tree_dump.html", "w");

    if (html == NULL) {
        return;
    }

    fprintf(html, "<!DOCTYPE html>\n<html>\n<pre style = \"font-size: 20px;\">");

    dump_error_info(tree, html);
    dump_tree_info(tree, html);

    fprintf(html,
            "List graph:\n"
            "<img src=\"grapic_dump.png\" alt=\"List graph\">\n");

    fprintf(html, "</pre>\n</html>");

    fclose(html);
}

void dump_error_info(tree_t* tree, FILE* fp) {
    fprintf(fp, "\nERROR INFORMATION:\n");

    fprintf(fp, "Error code: %d: %s in %s %s: %d\n", tree->error, error_message[tree->error],
            tree->error_file, tree->error_func, tree->error_line);
}

void dump_tree_info(tree_t* tree, FILE* fp) {
    fprintf(fp, "\nTREE INFORMATION:\n");
    fprintf(fp, "List: list_t %s = [%p] created by %s in %s: %d\n",
            tree->name, tree, tree->birth_func, tree->birth_file, tree->birth_line);
    fprintf(fp, "root pointer = [%p]\n", tree->root);
}

#endif