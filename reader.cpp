#include "tree.h"
#include "reader.h"

void write_preorder(tree_node* pointer_on_root, FILE* file_pointer) {
    // assert(pointer_on_root != THE_DESTROYED); 
    assert(file_pointer != NULL);

    fputc('(', file_pointer);

    if (pointer_on_root == NULL) {
        fputc('#', file_pointer);
        fputc(')', file_pointer);

        return;
    }   

    else { fprintf(file_pointer, "%s", pointer_on_root->data); }

    write_preorder(pointer_on_root->left, file_pointer);
    write_preorder(pointer_on_root->right, file_pointer);

    fputc(')', file_pointer);
}

tree* restore_tree_by_preorder(const char* preorder_string, size_t preorder_string_size) {
    tree* restored_tree = (tree *)calloc(1, sizeof(tree));

    if (restored_tree == NULL)                { return NULL; }
    if (initialize_tree(restored_tree) != OK) { return NULL; }

    restore_node(restored_tree, preorder_string, preorder_string_size, THE_OLDEST, LEFT);
    return restored_tree;
}

potential_error restore_node(tree*  restored_tree, const char* preorder_string, 
                             size_t preorder_string_size, tree_node* parent, side side) {
    static size_t position  = 0;
    static int    iteracion = 0;

    printf(PURPLE "\nIteracion numero: <%d>\n" RESET, iteracion);
    iteracion++;
    printf(BLUE "pos: <%zu>, symbol: <%c>, rest: <%s>\n" RESET, position, preorder_string[position], preorder_string + position);

    assert(restored_tree != NULL && restored_tree != POISON_TREE && preorder_string != NULL);
    assert(position < preorder_string_size);

    assert(preorder_string[position] == '(');
    position++; // съели (

    if (preorder_string[position] == '#') {       // пустое поддерево (#)
        position++;                               // съели #
        assert(preorder_string[position] == ')');
        position++;                               // съели )
        
        return OK;
    }
 
    char buffer[MAX_CARD_LENGTH] = {};
    int  symbols_read  = 0;
    int  sscanf_status = sscanf((preorder_string + position), "%63[^()]%n", buffer, &symbols_read);

    printf(ORANGE "buffer contains: <%s>\n" RESET, buffer);

    if (sscanf_status == 1) {
        position += (size_t)symbols_read;

        tree_node* node = create_node(restored_tree, buffer);

        if (node == NULL) { 
            printf(RED "create_node отработал с ошибкой и вернул Null!\n" RESET); 

            return CREATE_NODE_ERR; 
        }

        if (parent == THE_OLDEST) { 
            printf(GREEN "попали в ветку parent == THE_OLDEST\n" RESET);

            node->parent = THE_OLDEST;
            node->flag   = USER_ON_IT;
            restored_tree->root = node;
        }

        else if (parent != THE_OLDEST && parent != NULL) {
            printf(DARK_PURPLE "Попали в ветку подключения узла к родителю\n" RESET);

            potential_error connect_node_status = connect_node(parent, node, side); 
            if (connect_node_status != OK) { printf("connect node status: <%d>\n", connect_node_status); return connect_node_status; }
        }

        else { printf(YELLOW "parrent = NULL!\n" RESET); }

        potential_error restore_left_node = restore_node(restored_tree, preorder_string, preorder_string_size, node, LEFT);
        if (restore_left_node != OK) { printf("restore left node status: <%d>\n", restore_left_node); return restore_left_node; }

        potential_error restore_right_node = restore_node(restored_tree, preorder_string, preorder_string_size, node, RIGHT);
        if (restore_right_node != OK) { printf("restore right node status: <%d>\n", restore_right_node); return restore_right_node; }
        
        assert(preorder_string[position] == ')');
        position++; // съели ')'

        return OK;
    }

    else { printf(RED "SSCANF отработал с кодом != -1, код: <%d>!\n" RESET, sscanf_status);  return SCANF_ERR; }
}

char* restore_preorder(const char* filename, size_t* preorder_string_size) {
    struct stat file_info = {};
    int stat_status = stat(filename, &file_info);
    if (stat_status != 0) { return NULL; }

    assert(filename != NULL);
    int file_descr = open(filename, O_RDONLY);
    if (file_descr < 0) { return NULL; }

    *preorder_string_size = (size_t)file_info.st_size;
    char* preorder_string = (char *)calloc(*preorder_string_size + 1, sizeof(char));
    printf(GREEN "st_size что вернул? = <%zu>\n" RESET, *preorder_string_size);

    ssize_t read_bytes = read(file_descr, preorder_string, *preorder_string_size);

    preorder_string[*preorder_string_size] = '\0';
    
    if (read_bytes == -1) { perror("read"); }
    printf(BLUE "read_bytes = <%zd>\n" RESET, read_bytes);

    return preorder_string;
}