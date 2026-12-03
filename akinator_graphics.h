#include "tree.h"
#include "reader.h"
#include "akinator.h"

#undef RED
#undef GREEN 
#undef YELLOW 
#undef BLUE 
#undef PURPLE 
#undef DARK_PURPLE      
#undef ORANGE         
#undef RESET            

#include "raylib.h"

#define BORDER_WIDTH       2

#define BIG_FONT_SIZE     48
#define DEFAULT_FONT_SIZE 28
#define SMALL_FONT_SIZE   22

#define PADDING_X         15
#define PADDING_Y         10

#define BUTTON_COUNT       7

enum rect_id {
    START_BUTTON,
    BACK_IN_MENU_BUTTON,
    YES_BUTTON,
    NO_BUTTON,
    TO_PREV_QUESTION,
    CONTINUE_BUTTON,
    ENTER_BUTTON,
};

enum game_screen {
    MENU_SCREEN    = 0,
    GAME_SCREEN    = 1,
    RES_SCREEN     = 2,
    ADD_NEW_CHAR   = 3,
    CHAR_ADDED     = 4,
};

typedef struct {
    float   x;
    float   y;
    float   width;
    float   height;
    int     border_width;
    Color   border;
    Color   on_hover;
    Color   off_hover;
} button_struct;

typedef struct {
    const char* text;
    int         font_size;
    Color       color;
    Rectangle   container;
} centered_text;

typedef struct {
    Rectangle*     rect_arr;
    button_struct* button_struct_arr;
    centered_text* centered_text_arr;
} window;

typedef struct {
    Rectangle     rect;
    button_struct button;
    centered_text cent_text;

    bool          hover;
} object;

typedef struct {
    bool confirmed;

    int  form_step; 
    int  input_len; 

    char input[MAX_CARD_LENGTH]; 
    char char_name[MAX_CARD_LENGTH]; 
    char description[MAX_CARD_LENGTH];

    tree_node*     curr_node;
    centered_text* curr_node_text;
} add_char_struct;

// ANCHOR функции ->

centered_text create_centered_text(const char *text, int font_size, Color color, Rectangle container);

void draw_centered_text(centered_text text_params);
void draw_button(object our_object);
void draw_enter_box(Rectangle box, const char* text);

window* initialize_window();
object* initialize_objects(window* ptr_on_window);
void set_bools_hovers(object* objects_array, window* ptr_on_window);

potential_error add_new_char_graphics(tree* akinator_tree, tree_node* node, char* new_char, char* difference);

void pre_drawing_checks(tree* ptr_on_tree, object* objects_array, window* ptr_on_window, game_screen* cur_screen, add_char_struct* ads);
void menu_screen_cycle(centered_text main_text, window* ptr_on_window, object* objects_array);
void game_screen_cycle(object* objects_array, game_screen* cur_screen, add_char_struct* ads);
void result_screen_cycle(object* objects_array, game_screen* cur_screen, add_char_struct* ads);
void add_new_char_screen_cycle(add_char_struct* ads, tree* ptr_on_tree, game_screen* cur_screen, object* objects_array, Rectangle rect);
void char_added_well_screen_cycle(object* objects_array, Rectangle rect);