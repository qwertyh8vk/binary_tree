#include <unistd.h>
#include <errno.h>
#include <stdio.h>

#define MAX_CARD_LENGTH 64 

char*           restore_preorder(const char* filename, size_t* preorder_string_size);
void            write_preorder(tree_node* pointer_on_root, FILE* file_pointer);
tree*           restore_tree_by_preorder(const char* preorder_string, size_t preorder_string_size);

potential_error restore_node(tree*  restored_tree, const char* preorder_string, 
                             size_t preorder_string_size, tree_node* parent, side side);
