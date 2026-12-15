#include <stdio.h>
#include <stdlib.h>

#include "../../tree.h"
#include "../../dump.h"
#include "../h_files/print_tree.h"

lang_error_t save_tree(const char* file_name, tree_t* tree, name_table_t* name_struct)
{
    lang_error_t error_status = T_OK;

    FILE* file = fopen(file_name, "w");
    if (file == NULL)
    {
        FILL_DBG(T_CANNOT_OPEN_FILE);
        return T_CANNOT_OPEN_FILE;
    }

    error_status = fprintf_tree(file, tree -> tree_root, name_struct);
    if (error_status)
    {
        FILL_DBG(error_status);
        return error_status;
    }

    fclose(file);

    return error_status;
}

lang_error_t fprintf_tree(FILE* file, tree_node_t* current_node, name_table_t* name_struct)
{
    lang_error_t error_status = T_OK;

    if (file == NULL)
        return T_NULL_FILE_POINT;

    if (current_node == NULL)
        return T_NULL_NODE_GIVEN;

    fprintf(file, " (");
    fprintf_type_data(file, current_node, name_struct);
    if (current_node -> left_node)  fprintf_tree(file, current_node -> left_node, name_struct);
    else fprintf(file, " nil");
    if (current_node -> right_node) fprintf_tree(file, current_node -> right_node, name_struct);
    else fprintf(file, " nil");
    fprintf(file, ")");

    return error_status;
}

void fprintf_type_data(FILE* file, tree_node_t* current_node, name_table_t* name_struct)
{
    if (current_node -> type == NODE_CONST)
        fprintf(file, "CONST %d", current_node -> data.digit);
    else if (current_node -> type == NODE_KEY)
        fprintf(file, "KEY %d", current_node -> data.key_words);
    else if (current_node -> type == NODE_VAR)
        fprintf(file, "VAR %s", (name_struct -> name_array)[current_node -> data.words].data);
    else if (current_node -> type == NODE_FUNC)
        fprintf(file, "FUNC %s", (name_struct -> name_array)[current_node -> data.words].data);
}
