
#include "tree.h"
#include "reader.h"

int main() {
    tree tree = {};

    potential_error init_tree_status = initialize_tree(&tree);
    if (init_tree_status != OK) { return init_tree_status; }

    
    tree_node* node_1 = create_node(&tree, "Cory Chase");
    tree_node* node_2 = create_node(&tree, "Lexi Luna");
    tree_node* node_3 = create_node(&tree, "Mary Jane");

    potential_error connect_node_1_status = connect_node(tree.root, node_1, LEFT);
    potential_error connect_node_2_status = connect_node(tree.root, node_2, RIGHT);
    potential_error connect_node_3_status = connect_node(node_1,    node_3, LEFT);

    char svg_name[MAX_SVG_NAMESIZE] = {};

    potential_error dump_tree_status = dump_tree(&tree, DOT_FILENAME);
    printf("dump tree status: %d\n", dump_tree_status);

    int  build_svg_status = build_svg(DOT_FILENAME, svg_name);
    printf("svg build status: %d\n", build_svg_status);

    potential_error make_html_status = make_html(HTML_FILENAME, LOG_DIRNAME, svg_name);
    printf("make html status: %d\n", make_html_status);

    size_t tree_size = tree.size;
    size_t preorder_string_size = 6 * tree_size + 4;
    char*  preorder_string = (char *)calloc(preorder_string_size, sizeof(char));
    preorder_string[preorder_string_size - 1] = '\0';

    write_preorder(tree.root, preorder_string, preorder_string_size);
    potential_error preorder_txt_status = preorder_into_txt(preorder_string, preorder_string_size, PREORDER_FILENAME);
    printf("preorder into txt status: %d\n", preorder_txt_status);

    return 0;
}

potential_error initialize_tree(tree* ptr_on_tree) {
    assert(ptr_on_tree != NULL && ptr_on_tree != POISON_TREE);

    ptr_on_tree->size = 1; // устанавливаем размер в единичку потому что создаём корень дерева

    tree_node* ptr_on_root_safety = (tree_node *)calloc(1, sizeof(tree_node));
    if (ptr_on_root_safety == NULL) { return CALLOC_FAILED; } // безапасность превыше всего

    ptr_on_tree->root = ptr_on_root_safety; // мы меняем не копию указателя на корень, а прям сам корень

    (ptr_on_root_safety)->parent = THE_OLDEST;
    (ptr_on_root_safety)->left   = NULL;
    (ptr_on_root_safety)->right  = NULL;    
    (ptr_on_root_safety)->data   = VALUE_INITIAL;

    return OK;
}

potential_error destroy_tree(tree** ptr_on_tree) {
    assert(ptr_on_tree != NULL && (*ptr_on_tree) != NULL && (*ptr_on_tree) != POISON_TREE);

    // TODO - рекурсивный обход дерева и зачистка всех узлов и дат!!! рематьегокурсия

    (*ptr_on_tree)->size = 0;
    (*ptr_on_tree)->root = THE_DESTROYED;
    free(*ptr_on_tree);

    *ptr_on_tree = POISON_TREE;

    return OK;
}

tree_node* create_node(tree* ptr_on_tree, TREE_DATA_TYPE data) {
    assert(ptr_on_tree != NULL && ptr_on_tree != POISON_TREE);

    tree_node* ptr_on_new_node = (tree_node *)calloc(1, sizeof(tree_node));
    if (ptr_on_new_node == NULL) { printf("Calloc failed.\n Unlucky brotha\n"); return NULL; }

    ptr_on_new_node->data   = data;
    ptr_on_new_node->parent = NULL;
    ptr_on_new_node->left   = NULL;
    ptr_on_new_node->right  = NULL; // ласт три строчки выполняет каллок, но чтоб наверняка

    ptr_on_tree->size += 1; // увеличили размер нашего дерева

    // ANCHOR - в этой функции мы не привязываем узел дерева к уже существующим браткам

    return ptr_on_new_node;
}

potential_error connect_node(tree_node* ptr_on_parent, tree_node* node_to_connect, side side) {
    assert(ptr_on_parent != NULL          && node_to_connect != NULL &&
           ptr_on_parent != THE_DESTROYED && node_to_connect != THE_DESTROYED);

    potential_error check_parent_status = check_parent(ptr_on_parent, side);
    if (check_parent_status != OK ) { return check_parent_status; }

    potential_error check_tobelinked_node_status = check_tobelinked_node(node_to_connect);
    if (check_tobelinked_node_status != OK) { return check_tobelinked_node_status; }
    
    if (ptr_on_parent == node_to_connect)   { return RING_DETECTED; } // попытка подключить узел к самому себе (кольцо)

    node_to_connect->parent = ptr_on_parent;

    if (side == LEFT)  { ptr_on_parent->left  = node_to_connect; }
    if (side == RIGHT) { ptr_on_parent->right = node_to_connect; }

    return OK;
}

potential_error check_parent(tree_node* ptr_on_parrent, side side) {
    assert(ptr_on_parrent != NULL && ptr_on_parrent != THE_DESTROYED);                  // сам указатель не нуль и не разрушен

    if (side != LEFT && side != RIGHT)                     { return WHAT_THE_SIDE; }    // неизвестная сторона

    if (ptr_on_parrent->parent == NULL)                    { return UNCONNECTED_NODE; } // узел должен быть подсоединен

    if (ptr_on_parrent->parent == ptr_on_parrent->left 
     || ptr_on_parrent->parent == ptr_on_parrent->right)   { return SPOILED_NODE; }     // парент должен быть не равен ни одному из детей

    if (ptr_on_parrent == ptr_on_parrent->parent 
     || ptr_on_parrent == ptr_on_parrent->right 
     || ptr_on_parrent == ptr_on_parrent->left)            { return RING_DETECTED; }    //  сам узел не может являться для себя родителем и любым из детей

    if (ptr_on_parrent->left  != NULL 
    && (ptr_on_parrent->left  == ptr_on_parrent->right))   { return LEFT_EQ_RIGHT; }    //  левый и правый ребенок быть равны не могут

    if (side == LEFT  && ptr_on_parrent->left  != NULL)    { return LEFT_BUSY; }        //  левый ребенок занят
    if (side == RIGHT && ptr_on_parrent->right != NULL)    { return RIGHT_BUSY; }       //  правый ребенок занят

    return OK;
}

potential_error check_tobelinked_node(tree_node* node_to_connect) {
    assert(node_to_connect != NULL && node_to_connect != THE_DESTROYED);

    if (node_to_connect->parent  == THE_OLDEST)                            { return ITS_A_ROOT; } // это корень

    if (node_to_connect->parent  != NULL)                                  { return ALREADY_HAS_PARENT; } // уже есть родитель

    if (node_to_connect->left    != NULL 
     || node_to_connect->right   != NULL)                                  { return CONNECT_FIRST_THEN_ADD; } // сначала подключи узел, потом уже добавляй детей


    // короче говоря - узел должен быть абсолютно нулёвым

    return OK;
}

potential_error destroy_node(tree_node* node_to_destroy) {
    assert(node_to_destroy != NULL && node_to_destroy != THE_DESTROYED);

    if (node_to_destroy->left != NULL 
     || node_to_destroy->right != NULL) { return ITS_NOT_A_LEAF; } // удалять можно только листья

    tree_node* node_parent = node_to_destroy->parent;

    if (node_parent->left == node_to_destroy) {
        node_parent->left = NULL;
    }
    
    else if (node_parent->right == node_to_destroy) {
        node_parent->right = NULL;
    }

    else {
        printf("необработанный случай. такого я вообще никак не предполагал, сиди разбирайся\n");

        return NERAZBERIHA;
    }

    node_to_destroy->parent = THE_DESTROYED;
    node_to_destroy->left   = THE_DESTROYED;
    node_to_destroy->right  = THE_DESTROYED; // это несёт исключительно дамповский смысл. пометить узел полностью как задестроенный
    node_to_destroy->data   = VALUE_DESTROYED;

    return OK;
}

potential_error dump_node(tree_node* ptr_on_node, FILE* file_pointer) {
    assert(ptr_on_node != NULL && ptr_on_node && THE_DESTROYED && file_pointer != NULL);


    if (ptr_on_node->parent == THE_OLDEST) {
        fprintf(file_pointer, "\tnode_%p [label=\"{ <parent> parent = %p | <self_ptr> self_ptr = %p | <data> data = %s | { <left> left_child = %p | <right> right_child = %p } }\", color = \"#a37140\", fillcolor = \"#cc8e50\"];\n",
                ptr_on_node, ptr_on_node->parent, ptr_on_node, ptr_on_node->data, ptr_on_node->left, ptr_on_node->right);
    }

    if (ptr_on_node->left == NULL && ptr_on_node->right == NULL) {
        fprintf(file_pointer, "\tnode_%p [label=\"{ <parent> parent = %p | <self_ptr> self_ptr = %p | <data> data = %s | { <left> left_child = %p | <right> right_child = %p } }\", color = \"#6d576d\", fillcolor = \"#937593\"];\n",
                ptr_on_node, ptr_on_node->parent, ptr_on_node, ptr_on_node->data, ptr_on_node->left, ptr_on_node->right);
    }

    else {
        fprintf(file_pointer, "\tnode_%p [label=\"{ <parent> parent = %p | <self_ptr> self_ptr = %p | <data> data = %s | { <left> left_child = %p | <right> right_child = %p } }\"];\n",
                ptr_on_node, ptr_on_node->parent, ptr_on_node, ptr_on_node->data, ptr_on_node->left, ptr_on_node->right);
    }

    if (ptr_on_node->left != NULL) {
        fprintf(file_pointer, "\tnode_%p:left -> node_%p:parent [color = \"#620b0b\"];\n", ptr_on_node, ptr_on_node->left);
        dump_node(ptr_on_node->left, file_pointer);
    }

    if (ptr_on_node->right != NULL) {
        fprintf(file_pointer, "\tnode_%p:right -> node_%p:parent [color = \"#085338\"];\n", ptr_on_node, ptr_on_node->right);
        dump_node(ptr_on_node->right, file_pointer);
    }

    return OK;
}

potential_error dump_tree(tree* ptr_on_tree, const char* filename) {
    assert(ptr_on_tree != NULL && ptr_on_tree != POISON_TREE);
    assert(filename != NULL);

    FILE* file_pointer = fopen(filename, "w");

    if (file_pointer != NULL) {
        fprintf(file_pointer, "digraph binary_tree { rankdir=TB; splines=polyline; bgcolor=\"#D3D3D3\"\n\tnode [shape=record, style=\"rounded, filled\",\n\tfillcolor=\"#497f4c\",\n\tcolor=\"#355E3B\",\n\tfontcolor=\"#D3D3D3\"];\n");

        tree_node* ptr_on_root = ptr_on_tree->root;
        potential_error dump_node_status = dump_node(ptr_on_root, file_pointer);

        fprintf(file_pointer, "}\n");
        fclose(file_pointer);

        return dump_node_status;
    }

    else { return FILE_NOT_OPENNED; }
}

int build_svg(const char* dot_file, char* svg_name) {
    assert(dot_file != NULL && svg_name != NULL);

    static int counter = 0;

    mkdir(LOG_DIRNAME, 0777);

    time_t now             = time(NULL);
    struct tm* time_struct = localtime(&now);

    char time_buffer[32];
    strftime(time_buffer, sizeof(time_buffer), "%Y%m%d_%H%M%S", time_struct);

    snprintf(svg_name, MAX_SVG_NAMESIZE, "tree_dump_%s_%d.svg", time_buffer, counter++);

    char terminal_line[512];
    snprintf(terminal_line, sizeof(terminal_line), "dot -Tsvg \"%s\" -o \"%s/%s\"", 
             dot_file, LOG_DIRNAME, svg_name);

    return system(terminal_line);
}

potential_error make_html(const char* filename, const char* svg_path, const char* svg_name) {
    static int dump_counter = 0;

    FILE* file_pointer = NULL;
    if (dump_counter == 0) { file_pointer = fopen(filename, "w"); }
    else                   { file_pointer = fopen(filename, "a"); }
    
    if (file_pointer == NULL) { return FILE_NOT_OPENNED; }

    if (dump_counter == 0) {
        fprintf(file_pointer,
            "<!DOCTYPE html>\n<html lang=\"en\">\n<head>\n\t<meta charset=\"UTF-8\">\n"
            "\t<title>List of tree dumps</title>\n"
            "\t<link rel=\"stylesheet\" href=\"%s\">\n"
            "</head>\n\n<body>\n", CSS_FILENAME);
    }

    fprintf(file_pointer, "\t<div class=\"dump\">\n\t\t<h3 class=\"dump_h3\">Dump number %d</h3>\n", dump_counter);
    fprintf(file_pointer, "\t\t<img src=\"%s/%s\" alt=\"Dump %d\" width=\"1440\" height=\"480\">\n", svg_path, svg_name, dump_counter);
    fprintf(file_pointer, "\t</div>\n");

    fclose(file_pointer);
    dump_counter++;

    return OK;
}

potential_error find_mutual_path(tree_node* first_node, tree_node* second_node, size_t tree_size) {
    assert(first_node != NULL && second_node != NULL);

    size_t first_depth = find_node_depth(first_node, tree_size);

    printf("Дошли до корня дерева\n");
    printf("Первая глубина: <%zu>\n", first_depth);
    printf("===========================================\n");

    size_t second_depth = find_node_depth(second_node, tree_size);

    printf("Дошли до корня дерева\n");
    printf("Вторая глубина: <%zu>\n", second_depth);
    printf("===========================================\n");

    align_nodes(&(first_node), &(second_node), &first_depth, &second_depth);

    while (second_node->parent != first_node->parent) {
        second_node = second_node->parent;
        first_node  = first_node->parent;
    }

    assert(first_depth >= 0 && second_depth >= 0);

    while (first_node->parent != second_node->parent) {
        first_node  = first_node->parent;
        second_node = second_node->parent;
    }

    console_node_dump(first_node->parent);
}

size_t find_node_depth(tree_node* node, size_t tree_size) {
    tree_node* curr_node = node;
    size_t first_depth = 0;

    // STUB хочу узнать глубину до верха

    while (curr_node->parent != THE_OLDEST) {
        assert(curr_node != NULL); // базовый ассерт
        assert(first_depth <= tree_size); // проверка на потенциальные циклы

        curr_node = curr_node->parent;
        first_depth += 1;
    }

    return first_depth;
}

void align_nodes(tree_node** first_node,    tree_node** second_node, 
                 size_t*      first_depth,  size_t*     second_depth) {
    assert(first_node  != NULL && second_node  != NULL);
    assert(*first_node != NULL && *second_node != NULL);

    if (first_depth > second_depth) {
        while (first_depth > second_depth) {
            *first_node = (*first_node)->parent;
            *first_depth -= 1;
        }
    }
    
    else if (first_depth == second_depth) { return; }

    else {
        while (second_depth > first_depth) {
            *second_node = (*second_node)->parent;
            *second_depth -= 1;
        }
    }
}

void console_node_dump(tree_node* node) {
    assert(node != NULL);
    printf("==============================================================\n");
    printf("==============================================================\n");
    printf("Адрес узла: <%p>",           node);
    printf("Родитель узла: <%p>",        node->parent);
    printf("Дата, лежащая в узле: <%s>", node->data);
    printf("Левый ребенок узла: <%p>",   node->left);
    printf("Правый ребенок узла: <%p>",  node->right);
    printf("==============================================================\n");
    printf("==============================================================\n");
} 

size_t min(size_t value_1, size_t value_2) {
    if (value_1 < value_2) { return value_1;  }
    
    return value_2;
}

