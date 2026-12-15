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

void dump_graph(tree_t* tree) {
    FILE* graph_file = fopen("graphic_dump.txt", "w");

    fprintf(graph_file, "digraph tree\n{\n");

    size_t depth = 0;
    fprintf_invis_edges(graph_file, tree, tree->root, &depth);
    fprintf(graph_file, "node [shape = doubleoctagon, fontsize = 28, fontname = \"Helvetica-Bold\", style = \"bold\", style = filled, fontcolor = \"#FFFF00\", fillcolor = \"#ff0000\"]\n");
    size_t visited_nodes = 0;
    fprintf_nodes(graph_file, &visited_nodes, tree->root, "#c890f6");

    fprintf(graph_file, "}\n");
    fclose(graph_file);

    system("iconv -f CP1251 -t UTF-8 graphic_dump.txt > graphic_dump_8.txt");

    char dot_cmd[TEXT_MAX_LEN] = {};
    snprintf(dot_cmd, sizeof(dot_cmd), "dot \"graphic_dump_8.txt\" -Tpng -o grapic_dump.png");
    system(dot_cmd);
}

void fprintf_invis_edges(FILE* fp, tree_t* tree, tree_node_t* node, size_t* depth) {
    (*depth)++;

    if (node->left) {
        fprintf(fp, "\"%p\" -> \"%p\"  [style = invis, weight = 1000, rank = %lld];\n", node, node->left, *depth);
        fprintf_invis_edges(fp, tree, node->left, depth);
    }

    if (node->right) {
        fprintf(fp, "\"%p\" -> \"%p\"  [style = invis, weight = 1000, rank = %lld];\n", node, node->right, *depth);
        fprintf_invis_edges(fp, tree, node->right, depth);
    }
}

void fprintf_nodes(FILE* fp, size_t* visited_nodes, tree_node_t* node, const char* fill_color) {
    fprintf_node(fp, node, "#000000", "#000000", fill_color);
    (*visited_nodes)++;

    if (node->right) {
        fprintf_edge(fp, node, node->right, "dir = both", "#55c3dc", 1.0, "yes");
        fprintf_nodes(fp, visited_nodes, node->right, "#93d7e6");
    }

    if (node->left) {
        fprintf_edge(fp, node, node->left, "dir = both", "#93c63a", 1.0, "no");
        fprintf_nodes(fp, visited_nodes, node->left, "#ccee91");
    }

    fflush(fp);
}

void fprintf_node(FILE* fp, tree_node_t* node, const char* label_color,
                  const char* stroke_color, const char* fill_color) {
    fprintf(fp,
            "   \"%p\" [style = filled, fontcolor = \"%s\", fillcolor = \"%s\", color = \"%s\", shape = Mrecord, label = \" "
            "{data = %s | {left_node = %p | right_node = %p} | {node = %p | parent_node =  %p}} \"];\n",
            node, label_color, fill_color, stroke_color, node->value, node->left,
            node->right, node, node->parent);
}

void fprintf_edge(FILE* fp, tree_node_t* node, tree_node_t* linked_node,
                  const char* line_status, const char* edge_color, double penwidth, const char* label) {
    fprintf(fp, "   \"%p\" -> \"%p\" [%s, color = \"%s\", penwidth = %lg, label = \"%s\"];\n",
            node, linked_node, line_status, edge_color, penwidth, label);
}

void dump_error_info(tree_t* tree, FILE* fp) {
    fprintf(fp, "\nERROR INFORMATION:\n");

    printf("%d\n", tree->error);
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