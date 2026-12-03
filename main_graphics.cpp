#include "akinator_graphics.h"

int main() {    
    InitWindow(900, 600, "Akinator");
    SetTargetFPS(60);

    window* windows_10    = initialize_window();
    object* objects_array = initialize_objects(windows_10);

    Rectangle output_invisible = { 0, 0, 900, 300 };
    centered_text main_text = create_centered_text("Football Akinator", BIG_FONT_SIZE, ORANGE, output_invisible);

    game_screen cur_screen = MENU_SCREEN;
    size_t preorder_string_size = 0;

    const char* preorder_string = restore_preorder(PREORDER_FILENAME, &preorder_string_size);
    if (preorder_string == NULL) { return -1; }

    tree* restored_fifa_tree = restore_tree_by_preorder(preorder_string, preorder_string_size);
    if (restored_fifa_tree == NULL) { return -1; }

    tree_node* curr_node = restored_fifa_tree->root;
    centered_text curr_node_text = create_centered_text(curr_node->data, DEFAULT_FONT_SIZE, PURPLE, output_invisible);

    add_char_struct add_ch_struct = {};
    add_ch_struct.curr_node = curr_node;
    add_ch_struct.curr_node_text = &curr_node_text;

    while (!WindowShouldClose()) {
        pre_drawing_checks(restored_fifa_tree, objects_array, windows_10, &cur_screen, &add_ch_struct);

        BeginDrawing();
        ClearBackground(RAYWHITE);

            switch (cur_screen) {
                case MENU_SCREEN:      
                    menu_screen_cycle(main_text, windows_10, objects_array);
                
                    break;

                case GAME_SCREEN:
                    game_screen_cycle(objects_array, &cur_screen, &add_ch_struct);

                    break;

                case RES_SCREEN: 
                    result_screen_cycle(objects_array, &cur_screen, &add_ch_struct);

                    break;

                case ADD_NEW_CHAR:
                    add_new_char_screen_cycle(&add_ch_struct, restored_fifa_tree, &cur_screen, objects_array, output_invisible);

                    break;

                case CHAR_ADDED:
                    char_added_well_screen_cycle(objects_array, output_invisible);

                    break;

                default:
                    break;
            }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}