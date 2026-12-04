#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <cstring>

#define GRAPH_DUMP_FILE_NAME "dump.dot"
#define DEBUG_FILE_NAME "debug_dump_file.dot"
#define TEXT_DUMP_FILE_NAME "dump.txt"
#define verify(res, string) do { \
            if ((res) != TREE_SUCCESS) { \
                fprintf(stderr, (string)); \
            } \
} while (0)

struct tree_node_s{
    long int data;
    tree_node_s *left;
    tree_node_s *right;
    tree_node_s *parent;
};

typedef struct tree_node_s tree_node_s;

typedef enum {
    TREE_SUCCESS,
    TREE_MEMORY_ALLOCATION,
    TREE_POINTERS_TRUBBLE,
    TREE_LINKING_TROUBLE,
    TREE_DELETE_TROUBLE,
    TREE_OPEN_FILE_TROUBLE,
    TREE_DUMP_TROUBLE,
} tree_errors_e;

tree_node_s * tree_node_init(long int data, tree_node_s *parent);
tree_errors_e tree_node_delete(tree_node_s *node);
tree_errors_e link_right_node(long int data, tree_node_s *parent);
tree_errors_e link_left_node(long int data, tree_node_s *parent);
tree_errors_e delete_tree(tree_node_s *root);
tree_errors_e create_new_node(long int data_for_new_node, tree_node_s **root);
tree_errors_e node_dump(tree_node_s *current_node);//NOTE: use to dump only 1 node and nothing else
// tree_errors_e add_node(int data, tree_node_s *root);
tree_errors_e one_node_dump(tree_node_s *current_node, FILE *df_ptr, int line); 
tree_errors_e tree_graph_dump(tree_node_s *current_node, FILE *df_ptr, int line);
tree_errors_e wrap_graph_tree_dump(tree_node_s *current_node);
tree_errors_e tree_text_dump(tree_node_s *current_node, FILE *tdf_ptr);
tree_errors_e wrap_text_tree_dump(tree_node_s *current_node);
tree_errors_e line_print(tree_node_s *current_node);
tree_node_s *  read_tree_from_file(const char *fp_read_from);

static tree_node_s error_node_CONST = {
            .data = 2989,
            .left = NULL,
            .right = NULL,
            .parent = NULL,
        };