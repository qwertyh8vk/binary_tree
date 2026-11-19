#include "tree.h"
#include "reader.h"

void write_preorder(tree_node* pointer_on_root, char* preorder_string, size_t preorder_string_size) {
    assert(pointer_on_root != THE_DESTROYED); 
    assert(preorder_string != NULL);

    static size_t i = 0;

    write_char('(', preorder_string, &i, preorder_string_size);

    if (pointer_on_root == NULL) {
        write_char('#', preorder_string, &i, preorder_string_size);
        write_char(')', preorder_string, &i, preorder_string_size);

        return;
    }   

    else { write_char((pointer_on_root->data)[0], preorder_string, &i, preorder_string_size); }

    write_preorder(pointer_on_root->left, preorder_string, preorder_string_size);
    write_preorder(pointer_on_root->right, preorder_string, preorder_string_size);

    write_char(')', preorder_string, &i, preorder_string_size);
}

void write_char(char ch, char* preorder_string, size_t* index, size_t preorder_string_size) {
    assert(preorder_string != NULL && index != NULL);
    assert(*index < preorder_string_size);

    preorder_string[*index] = ch;
    *index += 1;
}

potential_error preorder_into_txt(char* preorder_string, size_t preorder_string_size, const char* filename) {
    assert(preorder_string != NULL);
    assert(filename != NULL);

    FILE* file_pointer = fopen(filename, "w");

    if (file_pointer == NULL) { return FILE_NOT_OPENNED; }
    
    fwrite(preorder_string, sizeof(char), preorder_string_size, file_pointer);
    fclose(file_pointer);

    return OK;
}

tree* restore_tree_by_preorder(const char* preorder_string, size_t preorder_string_size) {
    tree* restored_tree = (tree *)calloc(1, sizeof(tree));

    if (restored_tree == NULL)                { return NULL; }
    if (initialize_tree(restored_tree) != OK) { return NULL; }

    size_t position = 0;
    restored_tree->root = restore_node(restored_tree, preorder_string, preorder_string_size, &position);
    return restored_tree;
}

tree_node* restore_node(tree* restored_tree, const char* preorder_string, size_t preorder_string_size, size_t* position) {
    assert(restored_tree   != NULL && restored_tree != POISON_TREE);
    assert(preorder_string != NULL && position      != NULL);

    assert(*position < (preorder_string_size - 1));

    if (preorder_string[*position] == '#') { // пустое поддерево
        (*position)++;
        return NULL;
    }
    
    assert(preorder_string[*position] == '(');
    (*position)++; // съели '('

 
    char buffer[2] = {preorder_string[*position], '\0'}; 
    (*position)++;
    // REVIEW -> костыль - пока что в preorder записи хранится лишь первая буква содержимого. урезанная запись)))

    tree_node* node = create_node(restored_tree, buffer);

    tree_node* node_left  = restore_node(restored_tree, preorder_string, preorder_string_size, position);
    tree_node* node_right = restore_node(restored_tree, preorder_string, preorder_string_size, position);

    if (node_left != NULL)  { 
        potential_error connect_node_left_st  = connect_node(node, node_left,  LEFT);
        if (connect_node_left_st != OK) { return NULL; }  
    }
    if (node_right != NULL) { 
        potential_error connect_node_right_st = connect_node(node, node_right, RIGHT); 
        if (connect_node_right_st != OK) { return NULL; }
    }

    assert(preorder_string[*position] == ')');
    (*position)++; // съели ')'
    return node;
}