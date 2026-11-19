// REVIEW - естественно начинаем именно с дерева.
#include <stdio.h>
#include <assert.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdint.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SVG_NAMESIZE            128

#define THE_OLDEST (tree_node *)    0x91D01BAEB
#define THE_DESTROYED (tree_node *) 0xDEDDEDAEBA1
#define POISON_TREE (tree *)        0x04E101337
#define VALUE_INITIAL               "INITALIZED"
#define VALUE_DESTROYED             "DESTROYED"

#define PREORDER_FILENAME "preorder.txt"
#define HTML_FILENAME     "tree_dump.html"
#define CSS_FILENAME      "tree_dump.css"
#define DOT_FILENAME      "tree_dump.dot"
#define LOG_DIRNAME       "tree_logs"

#define RED               "\033[1;31m"
#define GREEN             "\033[1;32m"
#define YELLOW            "\033[1;33m"
#define BLUE              "\033[1;34m"
#define PURPLE            "\033[1;35m"
#define DARK_PURPLE       "\033[38;2;85;26;139m"
#define ORANGE            "\033[38;5;208m"
#define RESET             "\033[0m"

enum potential_error  {
    OK                     = 0,
    REALLOC_FAILED         = 1,
    CALLOC_FAILED          = 2,
    UNCONNECTED_NODE       = 3,
    SPOILED_NODE           = 4,
    LEFT_EQ_RIGHT          = 5,
    LEFT_BUSY              = 6,
    RIGHT_BUSY             = 7,
    RING_DETECTED          = 8,
    ITS_A_ROOT             = 9,
    ALREADY_HAS_PARENT     = 10,
    CONNECT_FIRST_THEN_ADD = 11,
    WHAT_THE_SIDE          = 12,
    NERAZBERIHA            = 13,
    ITS_NOT_A_LEAF         = 14,
    FILE_NOT_OPENNED       = 15,
}; 

enum side {
    LEFT  = -1,
    RIGHT =  1,
};

/* 
    какие функции должны быть у дерева
    1) создание дерева
    2) дестрой дерева
    3) добавление нового узла дерева (ни в коем случае не привязываем)
    4) подвязка новоиспечённого к уже существующему узлу 
    // ANCHOR - тут сразу ремарка. к кому мы можем добавлять? только если у желаемого родителя 1 или 2 ребёнка NULL, в противном случае добавлять мы не имеем права.
    5) удаление уже существующего узла с перераспределением указателей
    6) верификатор всего происходящего с деревом
    7) распечатка значения конкретного узла дерева
    8) графический дамп дерева в ХТМЛ
    9) функция найти общий путь между двумя деревьями
    10) функция найти различный путь (в качестве аргумента резонно передавать адрес корня, с которого начались различия)
    -------------------------------------
    какие функции должны быть у читалки
    1) из дерева в строковую константу
    2) из строковой константы в дерево
    -------------------------------------
    акинатор точно в понедельник
*/

typedef const char* TREE_DATA_TYPE;

struct tree_node {
    tree_node*      parent;      // THE_OLDEST у корня
    tree_node*      left;       
    tree_node*      right;

    TREE_DATA_TYPE  data;
};

struct tree{
    tree_node*      root;        // NULL если пустое дерево

    size_t          size;        
};

potential_error initialize_tree(tree* ptr_on_tree);
potential_error destroy_tree(tree** ptr_on_tree);

tree_node*      create_node(tree* ptr_on_tree, TREE_DATA_TYPE data);
potential_error connect_node(tree_node* ptr_on_parent, tree_node* node_to_connect, side side);

potential_error check_parent(tree_node* ptr_on_parrent, side side);
potential_error check_tobelinked_node(tree_node* node_to_connect);

potential_error destroy_node(tree_node* node_to_destroy);
potential_error dump_node(tree_node* ptr_on_node, FILE* file_pointer);
potential_error dump_tree(tree* ptr_on_tree, const char* filename);

int             build_svg(const char* dot_file, char* svg_name);
potential_error make_html(const char* filename, const char* svg_path, const char* svg_name);

// REVIEW зелёным - листья, розовым - корень, каррент узел - фиолетовым (акинатор)

potential_error find_mutual_path(tree_node* first_node, tree_node* second_node, size_t tree_size);
potential_error find_diff_path();

void            console_node_dump(tree_node* node);
void            align_nodes(tree_node** first_node,   tree_node** second_node, 
                            size_t*     first_depth,  size_t*     second_depth);

size_t          find_node_depth(tree_node* node, size_t tree_size);
size_t          min(size_t value_1, size_t value_2);
