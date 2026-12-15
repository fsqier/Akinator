#include "tree.h"

#include "stdlib.h"
#include "string.h"
#include "sys/stat.h"

tree_error_t tree_init(tree_t* tree ON_DEBUG(, const char* file, const char* func, const char* name, int line)) {
    if (tree == NULL) {
        return NULL_TREE_PTR;
    }

    tree->root = (tree_node_t*)calloc(1, sizeof(tree_node_t));

    if (tree->root == NULL) {
        return BAD_CALLOC;
    }
#ifdef TREE_DEBUG
    tree->birth_file = file;
    tree->birth_func = func;
    tree->name = name;
    tree->birth_line = line;
    tree->error = TREE_OK;
    tree->error_file = NULL;
    tree->error_func = NULL;
    tree->error_line = 0;
#endif

    return TREE_OK;
}

tree_error_t tree_destroy(tree_t* tree) {
    tree_error_t error = TREE_OK;

    if (tree == NULL) {
        return NULL_TREE_PTR;
    }

    if (tree->root == NULL) {
        return ALREADY_DESTROY;
    }

    CHECK_TREE(tree);

    destroy_all_nodes(tree->root);
    tree->root = NULL;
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

tree_error_t read_from_file(const char* file, char** buffer) {
    FILE* fp = fopen(file, "r");

    if (fp == NULL) {
        return NULL_FILE_POINT;
    }

    size_t file_size = get_file_size(file);
    *buffer = (char*)calloc(file_size + 1, sizeof(char));
    if (*buffer == NULL) {
        fclose(fp);
        return BAD_CALLOC;
    }

    size_t read_elems = fread(*buffer, sizeof(char), file_size, fp);
    (*buffer)[read_elems] = '\0';
    fclose(fp);
    return TREE_OK;
}

tree_error_t get_tree(const char* file, tree_t* tree) {
    tree_error_t error = TREE_OK;

    char* text = NULL;

    error = read_from_file(file, &text);
    if (error) {
        VERIFY_ERROR(tree, error);
        DUMP_CALL(tree, error);
        return error;
    }

    int cur_pos = 0;
    char buffer[TEXT_MAX_LEN];

    sscanf(text, "%s%n", buffer, &cur_pos);
    if (cur_pos > 0) {
        error = parse_node(text, tree->root, &cur_pos);
    }

    if (error) return error;

    CHECK_TREE(tree);

    free(text);
    return TREE_OK;
}

tree_error_t parse_node(char* text, tree_node_t* node, int* cur_pos) {
    tree_error_t error = TREE_OK;

    char buffer[TEXT_MAX_LEN];
    int read_elems = 0;

    skip_space(text, cur_pos);

    sscanf(text + *cur_pos + 1, "%[^\"]%n", buffer, &read_elems);
    *cur_pos += read_elems + 2;

    node->value = strdup(buffer);
    if (node->value == NULL) {
        return BAD_CALLOC;
    }

    sscanf(text + *cur_pos, "%s%n", buffer, &read_elems);
    *cur_pos += read_elems;

    if (strcmp(buffer, "(") == 0) {
        node->left = (tree_node_t*)calloc(1, sizeof(tree_node_t));
        if (node->left == NULL) {
            return BAD_CALLOC;
        }

        (node->left)->parent = node;
        error = parse_node(text, node->left, cur_pos);
        sscanf(text + *cur_pos, "%s%n", buffer, &read_elems);
        *cur_pos += read_elems;
    }

    if (error) return error;

    sscanf(text + *cur_pos, "%s%n", buffer, &read_elems);
    *cur_pos += read_elems;

    if (strcmp(buffer, "(") == 0) {
        node->right = (tree_node_t*)calloc(1, sizeof(tree_node_t));
        if (node->right == NULL) {
            return BAD_CALLOC;
        }

        (node->right)->parent = node;
        error = parse_node(text, node->right, cur_pos);
        sscanf(text + *cur_pos, "%s%n", buffer, &read_elems);
        *cur_pos += read_elems;
    }

    return error;
}

void skip_space(char* text, int* cur_pos) {
    while (text[*cur_pos] == ' ') {
        (*cur_pos)++;
    }
}

tree_error_t guess_mode(tree_t* tree) {
    tree_error_t error = TREE_OK;
    CHECK_TREE(tree);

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
    if (right_ans == NULL) {
        return;
    }
    scanf("%[^\n]", right_ans);
    getchar();

    printf("what is the difference?\n");
    char* difference = (char*)calloc(TEXT_MAX_LEN, sizeof(char));
    if (difference == NULL) {
        return;
    }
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
    tree_error_t error = TREE_OK;
    CHECK_TREE(tree);

    FILE* fp = fopen(file, "w");
    if (fp == NULL) {
        return NULL_FILE_POINT;
    }
    write_node(tree->root, fp);

    fclose(fp);

    return error;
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
    tree_error_t error = TREE_OK;
    CHECK_TREE(tree);

    printf("Enter name: ");
    char buffer[TEXT_MAX_LEN];
    scanf("%[^\n]", buffer);
    getchar();

    tree_node_t* elem = search_elem(tree->root, buffer);
    if (elem == NULL) {
        printf("Object %s not found\n", buffer);
        return TREE_OK;
    }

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
    tree_error_t error = TREE_OK;
    CHECK_TREE(tree);

    printf("Enter first name: ");

    char buffer[TEXT_MAX_LEN];
    scanf("%[^\n]", buffer);
    getchar();

    tree_node_t* first_elem = search_elem(tree->root, buffer);
    if (first_elem == NULL) {
        printf("Object %s not found\n", buffer);
        return TREE_OK;
    }

    printf("Enter second name: ");
    scanf("%[^\n]", buffer);
    getchar();

    tree_node_t* second_elem = search_elem(tree->root, buffer);

    if (second_elem == NULL) {
        printf("Object %s not found\n", buffer);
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

tree_error_t start_game(tree_t* tree) {
    int mode = 0;
    tree_error_t error = TREE_OK;
    CHECK_TREE(tree);

    while (mode != 5) {
        printf("Hi! Choose game Mode:\n");
        printf("Guess mode(1)\tCompare mode(2)\nDefine mode(3)\tShow tree(4)\nExit(5)\n");
        scanf("%d", &mode);
        getchar();
        if (mode < 1 || mode > 5) {
            printf("Please, write correct num");
            continue;
        }
        if (mode == 1) {
            error = guess_mode(tree);
        } else if (mode == 2) {
            error = compare_mode(tree);
        } else if (mode == 3) {
            error = define_mode(tree);
        } else if (mode == 4) {
            error = show_tree(tree);
        }
        if (error) {
            return error;
        }
    }
}