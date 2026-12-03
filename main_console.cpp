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

    // potential_error gd_status = get_description(restored_fifa_tree, "Harry Kane");
    // printf(YELLOW "get_description status: <%d>\n" RESET, gd_status);

    potential_error cmp_status = compare(restored_fifa_tree, "Harry Kane", "Paolo Maldini");
    printf(YELLOW "cmp status: <%d>\n" RESET, cmp_status);

    return 0;
}