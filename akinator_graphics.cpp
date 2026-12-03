#include "akinator_graphics.h"

void draw_button(object our_object) {
    DrawRectangleRec(our_object.rect, our_object.hover ? our_object.button.on_hover : our_object.button.off_hover);
    DrawRectangleLinesEx(our_object.rect, (float)our_object.button.border_width, our_object.button.border);
    draw_centered_text(our_object.cent_text);
}

centered_text create_centered_text(const char *text, int font_size, Color color, Rectangle container) {
    assert(text != NULL);

    centered_text ct = {};
    
    ct.text          = text;
    ct.font_size     = font_size;
    ct.color         = color;
    ct.container     = container;
    
    return ct;
}

button_struct create_button_struct(Rectangle button, int border_width, Color border, Color on_hover, Color off_hover) {
    button_struct bs = {};

    bs.x             = button.x;
    bs.y             = button.y;
    bs.width         = button.width;
    bs.height        = button.height;
    bs.border_width  = border_width;
    bs.border        = border;
    bs.on_hover      = on_hover;
    bs.off_hover     = off_hover;

    return bs;
}

void draw_centered_text(centered_text struct_ct) {
    int text_width = MeasureText(struct_ct.text, struct_ct.font_size);
    DrawText(struct_ct.text,
             (int)(struct_ct.container.x + (struct_ct.container.width  - (float)text_width) / 2.0f),
             (int)(struct_ct.container.y + (struct_ct.container.height - (float)struct_ct.font_size) / 2.0f),
             struct_ct.font_size, struct_ct.color);
}

void draw_enter_box(Rectangle box, const char* text) {
    DrawRectangleRec(box, WHITE);
    DrawRectangleLinesEx(box, 2, DARKGRAY);

    int font_size = 28;
    int text_y = (int)(box.y + (box.height - (float)font_size) / 2.0f);
    DrawText(text, (int)box.x + 10, text_y, font_size, RED);

    if (((int)(GetTime() * 2)) % 2 == 0) {
        int text_width = MeasureText(text, font_size);
        DrawText("_", (int)box.x + 10 + text_width, text_y, font_size, BLACK);
    }
}

window* initialize_window() {
    window* windows_10 = (window* )calloc(1, sizeof(window));

    Rectangle*     rect_arr          = (Rectangle *)calloc(BUTTON_COUNT, sizeof(Rectangle));
    button_struct* button_struct_arr = (button_struct *)calloc(BUTTON_COUNT, sizeof(button_struct));
    centered_text* centered_text_arr = (centered_text *)calloc(BUTTON_COUNT, sizeof(centered_text));

    Rectangle rects[BUTTON_COUNT] = {
        { 350, 250, 200, 60 }, // x, y, ширина, высота
        { 20,  525, 225, 60 },
        { 200, 400, 225, 60 },
        { 445, 400, 225, 60 },
        { 660, 525, 225, 60 },
        { 215, 275, 460, 80 },
        { 250, 220, 400, 80 },
    };

    button_struct button_structs[BUTTON_COUNT] = {
        create_button_struct(rects[START_BUTTON],        BORDER_WIDTH, BLACK, SKYBLUE, LIGHTGRAY),
        create_button_struct(rects[BACK_IN_MENU_BUTTON], BORDER_WIDTH, BLACK, SKYBLUE, LIGHTGRAY),
        create_button_struct(rects[YES_BUTTON],          BORDER_WIDTH, BLACK, SKYBLUE, LIGHTGRAY),
        create_button_struct(rects[NO_BUTTON],           BORDER_WIDTH, BLACK, SKYBLUE, LIGHTGRAY),
        create_button_struct(rects[TO_PREV_QUESTION],    BORDER_WIDTH, BLACK, SKYBLUE, LIGHTGRAY),
        create_button_struct(rects[CONTINUE_BUTTON],     BORDER_WIDTH, BLACK, SKYBLUE, LIGHTGRAY),
        create_button_struct(rects[ENTER_BUTTON],        BORDER_WIDTH, BLACK, SKYBLUE, LIGHTGRAY),
    };

    centered_text centered_texts[BUTTON_COUNT] = {
        create_centered_text("Start game",            DEFAULT_FONT_SIZE, BLACK, rects[START_BUTTON]),
        create_centered_text("Back in menu",          DEFAULT_FONT_SIZE, BLACK, rects[BACK_IN_MENU_BUTTON]),
        create_centered_text("Yes",                   DEFAULT_FONT_SIZE, BLACK, rects[YES_BUTTON]),
        create_centered_text("No",                    DEFAULT_FONT_SIZE, BLACK, rects[NO_BUTTON]),
        create_centered_text("Prev question",         DEFAULT_FONT_SIZE, BLACK, rects[TO_PREV_QUESTION]),
        create_centered_text("You guessed it wrong!", DEFAULT_FONT_SIZE, BLACK, rects[CONTINUE_BUTTON]),
        create_centered_text("Enter",                 DEFAULT_FONT_SIZE, BLACK, rects[ENTER_BUTTON]),
    };

    memcpy(rect_arr, rects, sizeof(rects));
    memcpy(button_struct_arr, button_structs, sizeof(button_structs));
    memcpy(centered_text_arr, centered_texts, sizeof(centered_texts));

    windows_10->rect_arr          = rect_arr;
    windows_10->button_struct_arr = button_struct_arr;
    windows_10->centered_text_arr = centered_text_arr; // NOTE - долбаебмомент - я просто делал мемкпи в локальные переменные и удивлялся, почему у меня нулл структуры в windows

    return windows_10;
}

object* initialize_objects(window* ptr_on_window) {
    assert(ptr_on_window != NULL);

    object* objects_array = (object *)calloc(BUTTON_COUNT, sizeof(object));

    for (int i = 0; i < BUTTON_COUNT; i++) {
        objects_array[i].button    = ptr_on_window->button_struct_arr[i];
        objects_array[i].rect      = ptr_on_window->rect_arr[i];
        objects_array[i].cent_text = ptr_on_window->centered_text_arr[i];
    }

    set_bools_hovers(objects_array, ptr_on_window);

    return objects_array;
}

void set_bools_hovers(object* objects_array, window* ptr_on_window) {
    bool bools_array[BUTTON_COUNT] = {
        CheckCollisionPointRec(GetMousePosition(), (ptr_on_window->rect_arr)[START_BUTTON]),
        CheckCollisionPointRec(GetMousePosition(), (ptr_on_window->rect_arr)[BACK_IN_MENU_BUTTON]),
        CheckCollisionPointRec(GetMousePosition(), (ptr_on_window->rect_arr)[YES_BUTTON]),
        CheckCollisionPointRec(GetMousePosition(), (ptr_on_window->rect_arr)[NO_BUTTON]),
        CheckCollisionPointRec(GetMousePosition(), (ptr_on_window->rect_arr)[TO_PREV_QUESTION]),
        CheckCollisionPointRec(GetMousePosition(), (ptr_on_window->rect_arr)[CONTINUE_BUTTON]),
        CheckCollisionPointRec(GetMousePosition(), (ptr_on_window->rect_arr)[ENTER_BUTTON]),
    };

    for (int i = 0; i < BUTTON_COUNT; i++) {
        objects_array[i].hover = bools_array[i];
    }
}

potential_error add_new_char_graphics(tree* akinator_tree, tree_node* node, char* new_char, char* difference) {
    assert(akinator_tree != NULL && akinator_tree != POISON_TREE);

    side original_side = detect_side(node);
    if (original_side != LEFT && original_side != RIGHT) { return WHAT_THE_SIDE; }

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

    return OK;
}

void pre_drawing_checks(tree* ptr_on_tree, object* objects_array, window* ptr_on_window, game_screen* cur_screen, add_char_struct* ads) {
    set_bools_hovers(objects_array, ptr_on_window);

    if (*cur_screen == MENU_SCREEN && objects_array[START_BUTTON].hover && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) { 
        *cur_screen = GAME_SCREEN; 
        ads->curr_node = ptr_on_tree->root;
        ads->curr_node_text->text = (ads->curr_node)->data;
    } // NOTE - фикс того что ховер кнопки старт гейм отслеживался везде, а нам нужно только чтобы в меню

    if (objects_array[BACK_IN_MENU_BUTTON].hover && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
        for (int i = 0; i < MAX_CARD_LENGTH; i++) { (ads->input)[i] = '\0'; }
        ads->confirmed = 0; 
        ads->input_len = 0; 
        ads->form_step = 0;

        *cur_screen = MENU_SCREEN; 
    }

    if (*cur_screen == ADD_NEW_CHAR) { //NOTE - фикс того, что ввод происходил в любом участке игры, не только в добавлении нового перса
        int key = GetCharPressed();
        while (key > 0) {                                  
            if ((key == 32 || (key >= 65 && key <= 90) || (key >= 97 && key <= 122)) && ads->input_len < MAX_CARD_LENGTH - 1) { 
                // NOTE - 32 = пробел, от 65 до 90 большие английские буквы, от 97 до 122 маленькие английские буквы
                ads->input[ads->input_len] = (char)key;
                ads->input_len += 1;
                ads->input[ads->input_len] = '\0';
            }
            key = GetCharPressed();
        }

        if ((IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE)) && ads->input_len > 0) { ads->input_len -= 1; ads->input[ads->input_len] = '\0'; }
    }

    ads->confirmed = IsKeyPressed(KEY_ENTER) && ads->input_len > 0;
}

void menu_screen_cycle(centered_text main_text, window* ptr_on_window, object* objects_array) {
    assert(ptr_on_window != NULL && objects_array != NULL);

    draw_centered_text(main_text);     
    draw_centered_text((ptr_on_window->centered_text_arr)[START_BUTTON]);      
    draw_button(objects_array[START_BUTTON]);
}

void game_screen_cycle(object* objects_array, game_screen* cur_screen, add_char_struct* ads) {
    assert(objects_array != NULL && ads != NULL);
    assert(cur_screen != NULL);
    assert(ads->curr_node != NULL && ads->curr_node != POISON_NODE);

    draw_button(objects_array[BACK_IN_MENU_BUTTON]);
    draw_button(objects_array[YES_BUTTON]);
    draw_button(objects_array[NO_BUTTON]);
    draw_button(objects_array[TO_PREV_QUESTION]);

    if ((ads->curr_node)->left != NULL && (ads->curr_node)->right != NULL) { 
        draw_centered_text(*(ads->curr_node_text));

        if (objects_array[YES_BUTTON].hover && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            ads->curr_node = (ads->curr_node)->left;
            ads->curr_node_text->text = (ads->curr_node)->data;
        }

        if (objects_array[NO_BUTTON].hover  && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            ads->curr_node = (ads->curr_node)->right;
            ads->curr_node_text->text = (ads->curr_node)->data;
        }

        if (objects_array[TO_PREV_QUESTION].hover && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            if ((ads->curr_node)->parent == THE_OLDEST) { ; }

            else { 
                ads->curr_node = (ads->curr_node)->parent; 
                ads->curr_node_text->text = (ads->curr_node)->data;
            }
        }
    }

    else { *cur_screen = RES_SCREEN; }
}

void result_screen_cycle(object* objects_array, game_screen* cur_screen, add_char_struct* ads) {
    assert(ads->curr_node != NULL && ads->curr_node != POISON_NODE);
    assert(cur_screen != NULL);

    ads->curr_node_text->text = TextFormat("I guess that's a %s", (ads->curr_node)->data);
    draw_centered_text(*(ads->curr_node_text));

    draw_button(objects_array[BACK_IN_MENU_BUTTON]);
    draw_button(objects_array[CONTINUE_BUTTON]);
    
    if (objects_array[CONTINUE_BUTTON].hover && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) { *cur_screen = ADD_NEW_CHAR; }
}

void add_new_char_screen_cycle(add_char_struct* ads, tree* ptr_on_tree, game_screen* cur_screen, object* objects_array, Rectangle rect) {
    assert(ads != NULL && cur_screen != NULL && objects_array != NULL);
    assert(ptr_on_tree != NULL);

    if (ads->confirmed == 1) { 
        ads->form_step += 1;       

        if (ads->form_step == 1)      { strncpy(ads->char_name, ads->input, MAX_CARD_LENGTH);   }
        else if (ads->form_step == 2) { strncpy(ads->description, ads->input, MAX_CARD_LENGTH); }

        for (int i = 0; i < MAX_CARD_LENGTH; i++) { (ads->input)[i] = '\0'; }

        ads->input_len = 0;
        ads->confirmed = 0;
    }

    const char* title = NULL;

    if (ads->form_step == 0)      { title = "Who was your character?"; }
    else if (ads->form_step == 1) { title = TextFormat("Write the description\nTrue for %s, false for the %s", ads->char_name, (ads->curr_node)->data); }

    else if (ads->form_step == 2) { 
        potential_error add_new_char_st = add_new_char_graphics(ptr_on_tree, ads->curr_node, ads->char_name, ads->description);
        assert(add_new_char_st == OK); 

        ads->form_step  = 0;
        *cur_screen = CHAR_ADDED;     
        return;     
    }

    assert(title != NULL);
    centered_text add_nc_title = create_centered_text(title, DEFAULT_FONT_SIZE, BLUE, rect); // output_invisible
    draw_centered_text(add_nc_title);

    draw_enter_box(objects_array[ENTER_BUTTON].rect, ads->input);

    DrawText("Press Enter to confirm", 
            (int)(objects_array[ENTER_BUTTON].button.x + PADDING_X), 
            (int)(objects_array[ENTER_BUTTON].button.y + objects_array[ENTER_BUTTON].button.height + PADDING_Y), 
            SMALL_FONT_SIZE, GRAY);

    draw_button(objects_array[BACK_IN_MENU_BUTTON]);
}

void char_added_well_screen_cycle(object* objects_array, Rectangle rect) {
    assert(objects_array != NULL);

    centered_text add_char_text = create_centered_text("Succesfully added new char!", BIG_FONT_SIZE, GREEN, rect); // output invisible
    draw_centered_text(add_char_text);
    draw_button(objects_array[BACK_IN_MENU_BUTTON]);
}
