#include <TXLib.h>
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <windows.h>

#include "../h_files/get_tree.h"
#include "../h_files/main.h"
#include "../../tree.h"
#include "../h_files/lexical_analysis.h"
#include "../h_files/grammar_analysis.h"
#include "../../dump.h"
#include "../h_files/print_tree.h"

int main(const int argc, const char* argv[])
{
    SetConsoleCP(650001);
    SetConsoleOutputCP(65001);
    setlocale(LC_NUMERIC, "C");

    lang_error_t error_status = T_OK;
    tree_t tree = {};
    DUMP_INIT(tree);

    name_table_t name_struct = {};
    error_status = name_struct_init(&name_struct, 10);

    token_t token_struct = {};
    error_status = token_struct_init(&token_struct, 1);

    error_status = tree_init(&tree);
    ASSERT(tree, error_status);

    error_status = get_tree(argv[1], &tree, &name_struct, &token_struct);
    ASSERT(tree, error_status);

    error_status = save_tree("tree.txt", &tree, &name_struct);
    ASSERT(tree, error_status);

    tree_dump(&tree, &name_struct);

    error_status = destroy_everything(&tree, &name_struct);
    ASSERT(tree, error_status);

    free(token_struct.token_array);

    return 0;
}

