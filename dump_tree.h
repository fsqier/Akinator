#include "tree.h"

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