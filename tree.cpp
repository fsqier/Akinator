#include "tree.h"

#include "stdlib.h"
#include "string.h"
#include "sys/stat.h"

tree_error_t tree_init(tree_t* tree) {
    tree->root = (tree_node_t*)calloc(1, sizeof(tree_node_t));
}

tree_error_t tree_destroy(tree_t* tree) {
    destroy_all_nodes(tree->root);
    return TREE_OK;
}

tree_error_t destroy_all_nodes(tree_node_t* node) {
    if (node == NULL) {
        return TREE_OK;
    }

    destroy_all_nodes(node->left);
    destroy_all_nodes(node->right);

    free(node->value);
    free(node);
    return TREE_OK;
}

int get_file_size(const char* file) {
    struct stat statistic;
    stat(file, &statistic);
    size_t size_file = statistic.st_size;
    return size_file;
}

char* read_from_file(const char* file) {
    FILE* fp = fopen(file, "r");
    size_t file_size = get_file_size(file);
    char* buffer = (char*)calloc(file_size, sizeof(char));
    size_t read_elems = fread(buffer, sizeof(char), file_size, fp);
    buffer[read_elems] = '\0';
    fclose(fp);
    return buffer;
}

tree_error_t get_tree(const char* file, tree_t* tree) {
    char* text = read_from_file(file);
    int cur_pos = 0;

    char buffer[TEXT_MAX_LEN];

    sscanf(text, "%s%n", buffer, &cur_pos);
    if (cur_pos > 0) {
        parse_node(text, tree->root, &cur_pos);
    }

    free(text);
}

tree_error_t parse_node(char* text, tree_node_t* node, int* cur_pos) {
    char buffer[TEXT_MAX_LEN];
    int read_elems = 0;

    skip_space(text, cur_pos);

    sscanf(text + *cur_pos + 1, "%[^\"]%n", buffer, &read_elems);
    *cur_pos += read_elems + 2;

    node->value = strdup(buffer);

    sscanf(text + *cur_pos, "%s%n", buffer, &read_elems);
    *cur_pos += read_elems;

    if (strcmp(buffer, "(") == 0) {
        node->left = (tree_node_t*)calloc(1, sizeof(tree_node_t));
        (node->left)->parent = node;
        parse_node(text, node->left, cur_pos);
        sscanf(text + *cur_pos, "%s%n", buffer, &read_elems);
        *cur_pos += read_elems;
    }

    sscanf(text + *cur_pos, "%s%n", buffer, &read_elems);
    *cur_pos += read_elems;

    if (strcmp(buffer, "(") == 0) {
        node->right = (tree_node_t*)calloc(1, sizeof(tree_node_t));
        (node->right)->parent = node;
        parse_node(text, node->right, cur_pos);
        sscanf(text + *cur_pos, "%s%n", buffer, &read_elems);
        *cur_pos += read_elems;
    }

    return TREE_OK;
}

void skip_space(char* text, int* cur_pos) {
    while (text[*cur_pos] == ' ') {
        (*cur_pos)++;
    }
}

tree_error_t guess_mode(tree_t* tree) {
    tree_node_t* current = tree->root;

    while (current->left != NULL && current->right != NULL) {
        if (ask_question(current->value)) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    get_answer(current);
    return TREE_OK;
}

int ask_question(char* question) {
    printf("%s? 1 - yes, 0 - no\n", question);
    int answer = 0;
    scanf("%d", &answer);
    return answer;
}

void get_answer(tree_node_t* current) {
    printf("I know you think about %s! 1 - yes, 0 - no\n", current->value);
    int num = 0;
    scanf("%d", &num);
    getchar();

    if (num) {
        printf("fine\n");
        return;
    }

    printf("Who is it?\n");
    char* right_ans = (char*)calloc(TEXT_MAX_LEN, sizeof(char));
    scanf("%[^\n]", right_ans);
    getchar();

    printf("what is the difference?\n");
    char* difference = (char*)calloc(TEXT_MAX_LEN, sizeof(char));
    scanf("%[^\n]", difference);
    getchar();

    current->left = (tree_node_t*)calloc(1, sizeof(tree_node_t));
    current->left->parent = current;
    current->left->value = right_ans;

    current->right = (tree_node_t*)calloc(1, sizeof(tree_node_t));
    current->right->value = current->value;
    current->right->parent = current;

    current->value = difference;
    return;
}

tree_error_t write_in_file(tree_t* tree, const char* file) {
    FILE* fp = fopen(file, "w");
    write_node(tree->root, fp);

    fclose(fp);

    return TREE_OK;
}

tree_error_t write_node(tree_node_t* node, FILE* fp) {
    if (node == NULL) {
        fprintf(fp, "\"nill\" ");
        return TREE_OK;
    }

    fprintf(fp, "( \"%s\" ", node->value);

    write_node(node->left, fp);
    write_node(node->right, fp);

    fprintf(fp, ") ");
    return TREE_OK;
}

tree_error_t define_mode(tree_t* tree) {
    printf("Enter name: ");
    char buffer[TEXT_MAX_LEN];
    scanf("%[^\n]", buffer);
    getchar();

    tree_node_t* elem = search_elem(tree->root, buffer);

    printf("%s: \n", elem->value);

    while (elem != tree->root) {
        if (elem == elem->parent->left) {
            printf("\t%s\n", elem->parent->value);
        } else {
            printf("\tNOT %s\n", elem->parent->value);
        }
        elem = elem->parent;
    }

    return TREE_OK;
}

tree_error_t compare_mode(tree_t* tree) {
    printf("Enter first name: ");

    char buffer[TEXT_MAX_LEN];
    scanf("%[^\n]", buffer);
    getchar();

    tree_node_t* first_elem = search_elem(tree->root, buffer);

    printf("Enter second name: ");
    scanf("%[^\n]", buffer);
    getchar();

    tree_node_t* second_elem = search_elem(tree->root, buffer);

    if (first_elem == NULL || second_elem == NULL) {
        printf("Object not found\n");
        return TREE_OK;
    }

    if (first_elem == second_elem) {
        printf("These are the same objects\n");
        return TREE_OK;
    }

    tree_node_t* common = find_common_parent(first_elem, second_elem);

    if (common == NULL) {
        return TREE_OK;
    }

    int first = 1;

    printf("\nCommon:\n");
    print_features(common, tree->root, &first);

    printf("Differences:\n");

    printf("%s:\n", first_elem->value);
    first = 1;
    print_features(first_elem, common, &first);

    printf("%s:\n", second_elem->value);
    first = 1;
    print_features(second_elem, common, &first);

    return TREE_OK;
}

void print_features(tree_node_t* node, tree_node_t* stop, int* first) {
    if (node == stop) {
        return;
    }

    print_features(node->parent, stop, first);

    if (node == node->parent->left) {
        printf("\t%s\n", node->parent->value);
    } else {
        printf("\tNOT %s\n", node->parent->value);
    }

    *first = 0;
}

tree_node_t* find_common_parent(tree_node_t* first, tree_node_t* second) {
    for (tree_node_t* ptr = first->parent;
         ptr != NULL;
         ptr = ptr->parent) {
        for (tree_node_t* other = second->parent;
             other != NULL;
             other = other->parent) {
            if (ptr == other) {
                return ptr;
            }
        }
    }
    return NULL;
}

tree_node_t* search_elem(tree_node_t* node, const char* value) {
    if (node == NULL) {
        return NULL;
    }

    if (strcmp(node->value, value) == 0) {
        return node;
    }

    tree_node_t* ptr = search_elem(node->left, value);
    if (ptr != NULL) {
        return ptr;
    }

    return search_elem(node->right, value);
}