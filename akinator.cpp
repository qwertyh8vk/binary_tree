// NOTE - это футбольный акинатор
#include "tree.h"
#include "reader.h"
#include "akinator.h"

int main() {
    size_t preorder_string_size = 0;

    const char* preorder_string = restore_preorder(PREORDER_FILENAME, &preorder_string_size);
    if (preorder_string == NULL) { return -1; }

    printf(RED "preorder_string: <%s>\n" RESET, preorder_string);

    tree* restored_fifa_tree = restore_tree_by_preorder(preorder_string, preorder_string_size);
    printf(GREEN "restored_tree: <%p>\n\n" RESET, restored_fifa_tree);

    potential_error dump_tree_status = dump_tree(restored_fifa_tree, DOT_FILENAME);
    printf(YELLOW "dump tree status: <%d>\n" RESET, dump_tree_status);

    char svg_name[MAX_SVG_NAMESIZE] = {};
    int build_svg_status = build_svg(DOT_FILENAME, svg_name);
    if (build_svg_status != 0) { return build_svg_status; }

    potential_error make_html_status = make_html(HTML_FILENAME, LOG_DIRNAME, svg_name);
    printf(YELLOW "dump html status: <%d>\n" RESET, make_html_status);

    akinator_work_cycle(restored_fifa_tree);

    tree_node* find_kane = find_node("Harry Kane", restored_fifa_tree->size, restored_fifa_tree->root);
    console_node_dump(find_kane);

    potential_error gd_status = get_description(restored_fifa_tree, "Harry Kane");
    printf(YELLOW "get_description status: <%d>\n" RESET, gd_status);

    potential_error cmp_status = compare(restored_fifa_tree, "Harry Kane", "Paolo Maldini");
    printf(YELLOW "cmp status: <%d>\n" RESET, cmp_status);

    return 0;
}

potential_error akinator_work_cycle(tree* akinator_tree) {
    assert(akinator_tree != NULL && akinator_tree != POISON_TREE);

    tree_node* curr_user_node = akinator_tree->root;

    while (curr_user_node->left != NULL || curr_user_node->right != NULL) {
        char user_answer[MAX_INPUT] = {};
        printf("So, Brotha, %s ", curr_user_node->data);
        fgets(user_answer, MAX_INPUT, stdin);

        user_answer[strcspn(user_answer, "\n")] = '\0'; // NOTE - заменяю \n на \0 

        curr_user_node->flag = DEFAULT;

        if (strnregcmp(user_answer, "yes", MAX_INPUT) == 0) {
            curr_user_node = curr_user_node->left;
        }

        else if (strnregcmp(user_answer, "no", MAX_INPUT) == 0) {
            curr_user_node = curr_user_node->right;
        }

        else {
            printf(ORANGE "string_1: <%s>\n" RESET, user_answer);
            printf(RED "При некорректном вводе скипаю итерацию." RESET GREEN " (Если я \"завис\", введите enter)\n" RESET);

            int symbol = 0;
            while ((symbol = getchar()) != '\n') { /* printf(GREEN "<%c>\n" RESET, symbol); */ } // чистим буфер

            continue;
        }

        curr_user_node->flag = USER_ON_IT;

        dump_tree(akinator_tree, DOT_FILENAME);
        char svg_name[MAX_SVG_NAMESIZE] = {};
        build_svg(DOT_FILENAME, svg_name);
        make_html(HTML_FILENAME, LOG_DIRNAME, svg_name);
    }

    printf("Callin extrasense wizards for that shit....\n");
    sleep(1);
    printf(BLUE "===============================================\n" RESET);
    printf(GREEN "\tI think that's %s\n" RESET, curr_user_node->data);
    printf(BLUE "===============================================\n\n" RESET);

    char user_answer[MAX_INPUT] = {};
    printf(ORANGE "Am i guessed your character?\n" RESET);
    fgets(user_answer, MAX_INPUT, stdin);

    user_answer[strcspn(user_answer, "\n")] = '\0'; 

    if (strnregcmp(user_answer, "yes", MAX_INPUT) == 0) {
        printf(GREEN"Here I am, the magician...\n" RESET);
        sleep(1);
    }

    else if (strnregcmp(user_answer, "no", MAX_INPUT) == 0) {
        // STUB - заглушка, нужно продумать как именно будет добавляться новый персонаж
        potential_error add_new_char_status = add_new_char(akinator_tree, curr_user_node);
        printf(PURPLE "\nОтладка тайм: add_new_char_status = %d\n" RESET, add_new_char_status);

        potential_error dump_tree_status = dump_tree(akinator_tree, DOT_FILENAME);
        printf(YELLOW "dump tree status: <%d>\n" RESET, dump_tree_status);

        char svg_name[MAX_SVG_NAMESIZE] = {};
        int build_svg_status = build_svg(DOT_FILENAME, svg_name);
        if (build_svg_status != 0) { return BUILD_SVG_ERR; }

        potential_error make_html_status = make_html(HTML_FILENAME, LOG_DIRNAME, svg_name);
        printf(YELLOW "dump html status: <%d>\n" RESET, make_html_status);

        return make_html_status;
    }

    else { printf(RED "I didn't recognize your answer, so what3ver\n" RESET); }

    return OK;
}

potential_error add_new_char(tree* akinator_tree, tree_node* node) {
    assert(akinator_tree != NULL && akinator_tree != POISON_TREE);

    char new_char[MAX_CARD_LENGTH] = {}; 
    printf(BLUE "\n===============================================\n" RESET);
    printf("So, WHO is your character? ");
    
    fgets(new_char, MAX_CARD_LENGTH, stdin);
    new_char[strcspn(new_char, "\n")] = '\0'; 

    printf("I recognized your character as: <%s>\n", new_char);
    sleep(2);

    char difference[MAX_CARD_LENGTH] = {};
    printf("Got it, what is the difference between %s and %s? (Enter in statement form): ", node->data, new_char);
    fgets(difference, MAX_CARD_LENGTH, stdin);
    difference[strcspn(difference, "\n")] = '?'; 

    side original_side = detect_side(node);
    if (original_side != LEFT && original_side != RIGHT) { return WHAT_THE_SIDE; }

    // STUB - создаем новый узел раналду
    // STUB - создаем новый узел дифференс
    // STUB - сохранить месси
    // STUB - отсоединить месси

    tree_node* ptr_on_node_parent = node->parent;
    tree_node* new_char_node = create_node(akinator_tree, new_char);
    tree_node* diff_node = create_node(akinator_tree, difference);

    node->parent = NULL;

    if (original_side == LEFT) { ptr_on_node_parent->left = NULL;  }
    else                       { ptr_on_node_parent->right = NULL; }

    potential_error connect_difference_status = connect_node(ptr_on_node_parent, diff_node, original_side); 
    if (connect_difference_status != OK) { return connect_difference_status; }

    potential_error connect_new_char_status = connect_node(diff_node, new_char_node, LEFT);
    if (connect_new_char_status != OK) { return connect_new_char_status; }
    
    potential_error connect_original_char_status = connect_node(diff_node, node, RIGHT);
    if (connect_original_char_status != OK) { return connect_original_char_status; }

    FILE* file_pointer = fopen(PREORDER_FILENAME, "w");
    if (file_pointer == NULL) { return FILE_NOT_OPENNED; }
    
    write_preorder(akinator_tree->root, file_pointer);

    fclose(file_pointer);

    printf(GREEN "Succesfully added! You won me this time...\n" RESET);
    sleep(2);
    return OK;

    // STUB - присоединить нового персонажа к стороне ДА у difference
    // STUB - присоединить месси к стороне НЕТ у difference 
}

side detect_side(tree_node* node) {
    assert(node != NULL && node != THE_DESTROYED);

    if ((node->parent)->left ==  node)      { return LEFT; } 
    else if ((node->parent)->right == node) { return RIGHT; }

    printf(RED "detect_side отработал некарректно!\n" RESET);
    return (side)-228;
}

tree_node* find_node(const char* data, size_t tree_size, tree_node* node) {
    assert(data != NULL && node != THE_DESTROYED);
 
    if ((node->left == NULL && node->right == NULL) || strnregcmp(node->data, data, MAX_CARD_LENGTH) == 0) {
        return node;
    }

    tree_node* left_node = find_node(data, tree_size, node->left);

    if (strnregcmp(left_node->data, data, MAX_CARD_LENGTH) == 0) {
        return left_node;
    }

    tree_node* right_node = find_node(data, tree_size, node->right);
    return right_node;
} 

equality strnregcmp(const char* string_1, const char* string_2, size_t num) {
    assert(string_1 != NULL && string_2 != NULL);

    size_t length_1 = strnlen(string_1, num);
    size_t length_2 = strnlen(string_2, num);

    if (length_1 != length_2) { return INEQUAL; }

    if (length_1 > num) { return CANT_TELL; }

    size_t match = 0;
    for (size_t i = 0; i < length_1; i++) {
        if (tolower(string_1[i]) == tolower(string_2[i])) { match++; }
    }

    if (match == length_1) { return EQUAL; }

    return INEQUAL;
}

potential_error get_description(tree* ptr_on_tree, const char* data) {
    //ANCHOR - Пока что кроме как пройтись два раза решения не придумал

    assert(ptr_on_tree != NULL && ptr_on_tree != POISON_TREE);
    assert(data != NULL);

    tree_node* requested_node = find_node(data, ptr_on_tree->size, ptr_on_tree->root);
    assert(requested_node != NULL);

    size_t depth = 0;
    for_comparison_struct* description_array = NULL;
    potential_error description_array_status = build_description_array(requested_node, &depth, &description_array);
    if (description_array_status != OK) { return description_array_status; }

    if (depth > 1) { print_description_array(description_array, depth, data); }

    else { printf(YELLOW "Searched node turned to be a tree root, so the description is [%s]\n" RESET, (ptr_on_tree->root)->data); return OK; } 

    return OK;
}

potential_error compare(tree* ptr_on_tree, const char* data_1, const char* data_2) {
    assert(ptr_on_tree != NULL && ptr_on_tree != POISON_TREE);
    assert(data_1 != NULL && data_2 != NULL);

    tree_node* first_char  = find_node(data_1, ptr_on_tree->size, ptr_on_tree->root);
    tree_node* second_char = find_node(data_2, ptr_on_tree->size, ptr_on_tree->root);

    size_t depth_1 = 0; 
    size_t depth_2 = 0;

    for_comparison_struct* first_description = NULL;
    for_comparison_struct* second_description = NULL;

    potential_error bd_array_1_status = build_description_array(first_char, &depth_1, &first_description);
    if (bd_array_1_status != OK) { return bd_array_1_status; }

    potential_error bd_array_2_status = build_description_array(second_char, &depth_2, &second_description);
    if (bd_array_1_status != OK) { return bd_array_2_status; }

    if (first_description == NULL || second_description == NULL) { return CALLOC_FAILED; }

    print_comparison(first_description, second_description, depth_1, depth_2);

    return OK;
}

potential_error build_description_array(tree_node* requested_node, size_t* depth, for_comparison_struct** description_struct) {
    tree_node* parent_node = requested_node;

    while (parent_node != THE_OLDEST) {
        parent_node = parent_node->parent;
        *depth += 1;
    }

    parent_node = requested_node;
    printf(ORANGE "depth насчитанная: [%zu]\n", *depth);

    if (*depth > 1) {
        for_comparison_struct* description_calloc = (for_comparison_struct *)calloc(*depth, sizeof(for_comparison_struct));
        if (description_calloc == NULL) { return CALLOC_FAILED; }
        *description_struct = description_calloc;
        
        for (size_t i = (*depth - 1); i >= 0 && i < *depth; i--) {
            printf(PURPLE "index: [%zu]\n" RESET, i);
            assert(i >= 0 && i < *depth);

            if (parent_node->parent != THE_OLDEST) { 
                assert((i - 1) >= 0 && (i - 1) < *depth);

                if      (parent_node->parent->left  == parent_node) { (description_calloc + i - 1)->pos_neg = "YES"; }
                else if (parent_node->parent->right == parent_node) { (description_calloc + i - 1)->pos_neg = "NO"; }  
                else    { printf(RED "impossible if/else if/else branch!\n" RESET); return NERAZBERIHA; }
            }

            (description_calloc + i)->data = parent_node->data;
            parent_node = parent_node->parent;
        }
    }

    return OK;
}

void print_description_array(for_comparison_struct* description_array, size_t depth, const char* data) {
    assert(description_array != NULL);
    assert(data != NULL);

    printf(BLUE "===============================================\n" RESET);
        printf(GREEN "\tDescription for %s\n\n" RESET, data);

        for (size_t i = 0; i < depth; i++) {
            assert(i >= 0 && i < depth);

            printf_single_string(description_array, i);
        }

    printf(BLUE "===============================================\n" RESET);
}

void printf_single_string(for_comparison_struct* description_array, size_t i) {
    if ((description_array + i)->pos_neg != NULL) {
        if (strncmp((description_array + i)->pos_neg, "YES", 4) == 0) {
            printf(BLUE "%s |" RESET GREEN " %s\n" RESET, (description_array + i)->data, (description_array + i)->pos_neg);
        }

        else {
            printf(BLUE "%s |" RESET RED " %s\n" RESET, (description_array + i)->data, (description_array + i)->pos_neg);
        }
    }

    else {
        printf(BLUE "%s\n" RESET, (description_array + i)->data); 
    }
}

void print_comparison(for_comparison_struct* first_description, for_comparison_struct* second_description, size_t first_depth, size_t second_depth) {
    printf(PURPLE "===============================================\n" RESET);
    printf(GREEN "\tMutual part\n" RESET);

    size_t i = 0;
    size_t j = 0;

    while (strncmp((first_description + i)->data,    (second_description + j)->data,    MAX_CARD_LENGTH) == 0 &&
           strncmp((first_description + i)->pos_neg, (second_description + j)->pos_neg, MAX_CARD_LENGTH) == 0) 
        {
            printf_single_string(first_description, i);
            i++;
            j++;
        }
        
    printf(DARK_PURPLE "===============================================\n" RESET);
    printf(GREEN "\t%s only part\n" RESET, (first_description + first_depth - 1)->data);
    while (i < first_depth)  { printf_single_string(first_description, i); i++; }

    printf(DARK_PURPLE "===============================================\n" RESET);
    printf(GREEN "\t%s only part\n" RESET, (second_description + second_depth - 1)->data);
    while (j < second_depth) { printf_single_string(second_description, j)  ; j++; }

    printf(PURPLE "===============================================\n" RESET);
}
