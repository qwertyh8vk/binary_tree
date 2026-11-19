potential_error   preorder_into_txt(char* preorder_string, size_t preorder_string_size, const char* filename);

void              write_preorder(tree_node* pointer_on_root, char* preorder_string, size_t preorder_string_size);
void              write_char(char ch, char* preorder_string, size_t* index, size_t preorder_string_size);

tree*             restore_tree_by_preorder(const char* preorder_string, size_t preorder_string_size);
tree_node*        restore_node(tree* restored_tree, const char* preorder_string, size_t preorder_string_size, size_t* position);