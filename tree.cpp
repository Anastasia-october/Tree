#include "tree.h"

int main() {
    // tree_node_s *root = (tree_node_s *) calloc(1, sizeof(tree_node_s)); 
    // root->data = 50;
    // root->left = NULL;
    // root->parent = NULL;
    // root->right = NULL;
    
    tree_node_s *root = read_tree_from_file("data_tree.txt");
    if (root->data == 2989) {
        fprintf(stderr, "End with error, read_tree_from_file\n");
        return 0;
    }
    
    tree_errors_e res_tree_graph_dump = wrap_graph_tree_dump(root);
    if (res_tree_graph_dump != TREE_SUCCESS) {
        fprintf(stderr, "ERROR trouble with tree dump");
    }

    int res_system = system("dot -Tsvg dump.dot -o dump_comp.svg");
    printf("res system %d\n", res_system);

    int res_text_dump = wrap_text_tree_dump(root);
    printf("Result of text dump %d.\n", res_text_dump);

    tree_errors_e result = delete_tree(root);
    if (result != TREE_SUCCESS) {
        fprintf(stderr, "ERROR troublle with deleting tree\n\tin main\n");
    }

    return 0;
}

tree_node_s   *tree_node_init(long int data, tree_node_s *parent) {

    tree_node_s *node = (tree_node_s *) calloc(1, sizeof(tree_node_s));
    if (node == NULL) {
        fprintf(stderr, "ERROR wrong memory allocation\n\tin tree_node_init\n");
        return &error_node_CONST;
    }

    if (parent == NULL) {
        fprintf(stderr, "WARNING: node with data %ld has NULL pointer to parent, check that it is root node\n", data);
        node->data = data;
    }
    else {
        node->data = data;
        node->parent = parent;
    }

    fprintf(stderr, "Done init %ld\n", data);
    return node;
}

tree_errors_e   tree_node_delete(tree_node_s *node) {
    assert(node);

    node->data = 2989; //NOTE: 0xBAD
    if (node->left != NULL || node->right != NULL) {
        fprintf(stderr, "Warning: you want delete node, which has not NULL pointers to left or right node\n");
    }
    node->right = NULL;
    node->left = NULL;

    if (node->parent != NULL) {
        if (node->parent->left == node) {
            node->parent->left = NULL;
        }
        else {
            node->parent->right = NULL;
        }
    }

    free(node);
    return TREE_SUCCESS;
}

tree_errors_e   link_right_node(long int data, tree_node_s *current_node) {
    assert(current_node && "In link right node\n");
    //assert(current_node->parent && "wrong parent pointer");

    tree_node_s *created_node = tree_node_init(data, current_node);
    if (created_node->data == 2989) {
        fprintf(stderr, "ERROR null data in created_node\n\tin link_right_node\n");
        return TREE_POINTERS_TRUBBLE;
    }

    current_node->right = created_node;
    // fprintf(stderr, "Done para\n");

    return TREE_SUCCESS;
}

tree_errors_e   link_left_node(long int data, tree_node_s *current_node) {
    assert(current_node && "In link left node\n");
    //assert(current_node->parent && "wrong parent pointer");

    tree_node_s *created_node = tree_node_init(data, current_node);
    if (created_node->data == 2989) {
        fprintf(stderr, "ERROR null data in created_node\n\tin link_left_node\n");
        return TREE_POINTERS_TRUBBLE;
    }

    current_node->left = created_node;

    return TREE_SUCCESS;
}

tree_errors_e   delete_tree(tree_node_s *current) {
    assert(current);

    while (current->left != NULL || current->right != NULL) {
        if (current->left != NULL) {
            delete_tree(current->left);
        }
        if (current->right != NULL) {
            delete_tree(current->right);
        }
    }
    tree_errors_e res_delete = tree_node_delete(current);

    if (res_delete != TREE_SUCCESS) {
        fprintf(stderr, "Error: trubble with deleting node\n\tin delete_tree");
        return TREE_DELETE_TROUBLE;
    }

    return TREE_SUCCESS;
}

tree_errors_e   create_new_node(long int data_for_new_node, tree_node_s **current_d) {
    int f = 0;
    tree_errors_e res_link = TREE_SUCCESS;

    if (*current_d == NULL) {
        *current_d = tree_node_init(data_for_new_node, *current_d);
        if ((*current_d)->data == 2989) {
            fprintf(stderr, "ERROR: trouble in creating new node %ld\n|\tIn create new node\n", data_for_new_node);
            return TREE_MEMORY_ALLOCATION;
        }
    }
    else {
        tree_node_s *current = *current_d;
        while (f == 0) {
            if (data_for_new_node <= current->data) {
                if (current->left != NULL) {
                    current = current->left;
                }
                else {
                    res_link = link_left_node(data_for_new_node, current);
                    f = 1;
                }
            }
            else {
                if (current->right != NULL) {
                    current = current->right;
                }
                else {
                    res_link = link_right_node(data_for_new_node, current);
                    f = 1;
                }
            }
        }
    

    }
    if (res_link != TREE_SUCCESS) {
        fprintf(stderr, "ERROR truble with linking\n\tin main\n");
        return TREE_LINKING_TROUBLE;
    }

    return TREE_SUCCESS;
}

tree_errors_e   node_dump(tree_node_s *current_node) {
    assert(current_node && "zero pointer to current_node\n");

    FILE *dump_file_pointer = fopen(DEBUG_FILE_NAME, "a");
    if (dump_file_pointer == NULL) {
        fprintf(stderr, "ERROR truble with openning dump file\n\tin node_dump\n");
        return TREE_POINTERS_TRUBBLE;
    }

    int i = 1;

    long int left;
    long int right;

    if (current_node->left != NULL) {
        left = current_node->left->data;
    }
    else {
        left = 0;
    }
    if (current_node->right != NULL) {
        right = current_node->right->data;
        // fprintf(stderr, "current_node->data = <%d>\n");
    }
    else {
        right = 0;
    }
    fprintf(dump_file_pointer, "NODE_DUMP\n");
    fprintf(dump_file_pointer, "digraph{\n\trankdir=TB;\n\tnode [shape=Mrecord];\n\n");
    fprintf(dump_file_pointer, "\tknot_%d [ style=filled, fillcolor=\"#FFC0C0\",  label=\"{ <data> data %ld | { <left> left %ld | <right> right %ld }} \"];\n", i, current_node->data, left, right);
    fprintf(dump_file_pointer, "}");
    fprintf(dump_file_pointer, "\nEND_OF_NODE_DUMP\n\n\n\n");

    system("dot -Tsvg dump.dot -o dump_comp.svg");
    fclose(dump_file_pointer);
    return TREE_SUCCESS;
}

tree_errors_e   one_node_dump(tree_node_s *current_node, FILE *df_ptr, int level) {
    assert(df_ptr && "ERROR: wrong pointer to dump file in one_node_dump\n");
    assert(current_node && "ERROR wrong pointer to current_node(root node expected\n)");

    long int left;
    long int right;
    static long unsigned int color = 0xFF5050 + 0xF0000;
    color -= 0xF0000;

    if (current_node->left != NULL) {
        left = current_node->left->data;
    }
    else {
        left = 0;
    }

    if (current_node->right != NULL) {
        right = current_node->right->data;
    }
    else {
        right = 0;
    }

    if (current_node->parent != NULL) {
        if (current_node->parent->left == current_node) {
          fprintf(df_ptr, "\tknot_%ld [ style=filled, fillcolor=\"#C0FFC0\",  label=\"{ <data> data %ld | { <left> left %ld | <right> right %ld }} \"];\n", current_node->data, current_node->data, left, right);
          fprintf(df_ptr, "\tknot_%ld -> knot_%ld:left [color = \"#%lX\"];\n\n", current_node->data, current_node->parent->data, color);
        }
        else {
          fprintf(df_ptr, "\tknot_%ld [ style=filled, fillcolor=\"#C0FFC0\",  label=\"{ <data> data %ld | { <left> left %ld | <right> right %ld }} \"];\n", current_node->data, current_node->data, left, right);
          fprintf(df_ptr, "\tknot_%ld -> knot_%ld:right [color = \"#%lX\"];\n\n", current_node->data, current_node->parent->data, color);
        }
    }
    else {
        // long int zero = 0;
        fprintf(df_ptr, "\tknot_%ld [ style=filled, fillcolor=\"#C0FFFF\",  label=\"{ <data> data %ld | { <left> left %ld | <right> right %ld }} \"];\n", current_node->data, current_node->data, left, right);
        // fprintf(df_ptr, "\tknot_%ld -> knot_%ld [color = \"#%lX\"];\n\n", current_node->data, zero, color);
    }

    return TREE_SUCCESS;
}

tree_errors_e   tree_graph_dump(tree_node_s *current_node, FILE *df_ptr, int level) {
    assert(current_node && "Error in tree dump - zero pointer input\n");
    assert(df_ptr && "Wrong pointer to file for dump\n");

    fprintf(stderr, "went into tree_graph_dump with node %ld\n", current_node->data);

    tree_errors_e res_dump = one_node_dump(current_node, df_ptr, level++);
    
    if (current_node->right != NULL) {
        tree_errors_e inside_result = tree_graph_dump(current_node->right, df_ptr, level++);
        if (inside_result != TREE_SUCCESS) {
            fprintf(stderr, "ERROR: troubles in reqursion tree_graph_dump left undertree\n\ttXlib соболезнует...\n");
            return TREE_DUMP_TROUBLE;
        }
    }

    if (current_node->left != NULL) {
        tree_errors_e inside_result = tree_graph_dump(current_node->left, df_ptr, level++);
        if (inside_result != TREE_SUCCESS) {
            fprintf(stderr, "ERROR: troubles in reqursion tree_graph_dump\n\ttXlib соболезнует...\n");
            return TREE_DUMP_TROUBLE;
        } 
    }

    return res_dump;
}

tree_errors_e   wrap_graph_tree_dump(tree_node_s *current_node) {
    assert(current_node && "Error in tree dump - zero pointer input");

    // FILE *clear_pointer = fopen(GRAPH_DUMP_FILE_NAME, "w");//NOTE: clear file
    // fclose(clear_pointer);
    truncate(GRAPH_DUMP_FILE_NAME, 0);
    // TODO: remove(), ...? 

    FILE *df_ptr = fopen(GRAPH_DUMP_FILE_NAME, "a");
    if (df_ptr == NULL) {
        // TODO: perror
        fprintf(stderr, "ERROR: did not open file for graph dump\n");
        return TREE_OPEN_FILE_TROUBLE;
    }

    int level = 1;
    fprintf(df_ptr, "digraph{\n\tbgcolor=\"#1A0331\"\n\trankdir=BT;\n\tnode [shape=Mrecord];\n\n");

    tree_errors_e inside_result = tree_graph_dump(current_node, df_ptr, level);
    if (inside_result != TREE_SUCCESS) {
        fprintf(stderr, "ERROR: troubles in reqursion tree_graph_dump left undertree\n\ttXlib соболезнует...\n\tIn wrap_graph_tree_dump\n");
        return TREE_DUMP_TROUBLE;
    }

    fprintf(df_ptr, "}");

    int res_system = system("dot -Tsvg dump.dot -o dump_comp.svg");
    printf("res system %d\n", res_system);
    fclose(df_ptr);
    return TREE_SUCCESS;
}

tree_errors_e   tree_text_dump(tree_node_s *current_node, FILE *tdf_ptr) {
    assert(current_node && "Error: zero pointer to current node\n\tIn tree_text_dump\n");

    fprintf(tdf_ptr, "( %ld ", current_node->data);

    if (current_node->left == NULL && current_node->right == NULL) {
        fprintf(tdf_ptr, ") ");
        return TREE_SUCCESS;
    }

    if (current_node->left != NULL) {
        tree_errors_e res__text_dump_inside = tree_text_dump(current_node->left, tdf_ptr);
        if (res__text_dump_inside != TREE_SUCCESS) {
            fprintf(stderr, "ERROR: not succes result\n\tIn tree_text_dump left undertree. Current value %ld\n", current_node->data);
            return TREE_DUMP_TROUBLE;
        }
        if (current_node->right == NULL) {
            fprintf(tdf_ptr, ") ");
        }
    }

     if (current_node->right != NULL) {
        tree_errors_e res__text_dump_inside = tree_text_dump(current_node->right, tdf_ptr);
        if (res__text_dump_inside != TREE_SUCCESS) {
            fprintf(stderr, "ERROR: not succes result\n\tIn tree_text_dump right undertree\n");
            return TREE_DUMP_TROUBLE;
        }
        fprintf(tdf_ptr, ") ");
    }

    return TREE_SUCCESS;
}

tree_errors_e   wrap_text_tree_dump(tree_node_s *current_node) {
    assert(current_node && "Error: zero pointer to current node\n\tIn wrap_text_tree_dump\n");

    FILE *clear_pointer = fopen(TEXT_DUMP_FILE_NAME, "w");//NOTE: clear file
    fclose(clear_pointer);

    FILE *tdf_ptr = fopen(TEXT_DUMP_FILE_NAME, "a");
    setvbuf(tdf_ptr, NULL, _IONBF, 0);
    if (tdf_ptr == NULL) {
        fprintf(stderr, "ERROR: zero poiner to file for text dump\n\tIn tree_text_dump\n");
        return TREE_OPEN_FILE_TROUBLE;
    }

    fprintf(tdf_ptr, "Dump tree\n"); //TODO: add time file etc.

    tree_text_dump(current_node, tdf_ptr);

    fclose(tdf_ptr);
    return TREE_SUCCESS;
}

tree_node_s   *read_tree_from_file(const char *name_file_read_from) {
    FILE *fp_read_from = fopen(name_file_read_from, "r");
    if (fp_read_from == NULL) {
        fprintf(stderr, "ERROR: trouble with openning file with tree\n|\tIn read_tree_from_file\n");
        return &error_node_CONST;
    }

    long int data_size = file_info.st_size;
    size_t left_hook = 0, right_hook = 0;
    struct stat file_info;
    int res_fill_stat_info = fstat(fileno(fp_read_from), &file_info);
    assert(res_fill_stat_info == 0);

    int elem = 0;
    long int data = 0;
    tree_node_s *root = NULL;

    for (int i = 0; i < data_size; i++) {
        elem = getc(fp_read_from);
        assert(ferror(fp_read_from) == 0);

        if (elem == ' ') {
            continue;
        }
        else if (elem == '(') {
            left_hook++;
            data = 0;//NOTE: left or delete?
        }
        else if (elem == ')') {
            right_hook++;
        }
        else if (elem <= '9' && elem >= '0') {
            data = elem - '0';
            while ((elem = getc(fp_read_from)) != ' ' && i < data_size-1) {
                data = data*10 + (elem - '0');
                i++;
            }
            i++;
            if (create_new_node(data, &root) != TREE_SUCCESS) {
                fprintf(stderr, "ERROR: trouble with creating new node\n|\tIn read_tree_from_file\n");
            }
            data = 0;
        }
        else {
            printf("Error, unexpected symbol in data for tree\n|\tleft hook %zu right hook %zu last data %ld, elem %c\n", left_hook, right_hook, data, elem);
            return &error_node_CONST;
        }
    }
    //NOTE: 9153029001

    fclose(fp_read_from);
    return root;
}