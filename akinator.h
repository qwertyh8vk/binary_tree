#define MAX_INPUT 5

enum equality {
    EQUAL     = 0,
    INEQUAL   = 1,
    CANT_TELL = -1,
};

typedef struct {
    const char* data;
    const char* pos_neg;
} for_comparison_struct;

potential_error akinator_work_cycle(tree* akinator_tree);
potential_error add_new_char(tree* akinator_tree, tree_node* node);

tree_node*      find_node(const char* data, size_t tree_size, tree_node* node);

// ANCHOR - первая функция даёт полное описание персонажа, вторая функция показыает 1 - общий путь, 2 - различный путь.

potential_error get_description(tree* ptr_on_tree, const char* data);
potential_error build_description_array(tree_node* requested_node, size_t* depth, for_comparison_struct** description_struct);

void            print_description_array(for_comparison_struct* description_array, size_t depth, const char* data);
void            printf_single_string(for_comparison_struct* description_array, size_t i);
void            print_comparison(for_comparison_struct* first_description, for_comparison_struct* second_description, size_t first_depth, size_t second_depth);

potential_error compare(tree* ptr_on_tree, const char* data_1, const char* data_2);

equality        strnregcmp(const char* string_1, const char* string_2, size_t num);
side            detect_side(tree_node* node);