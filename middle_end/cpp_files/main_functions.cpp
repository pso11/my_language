#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <direct.h>
#include <io.h>
#include <sys/stat.h>

#include "../h_files/main.h"
#include "../../dump.h"
#include "../h_files/get_tree.h"

lang_error_t tree_init(tree_t* tree)
{
    lang_error_t error_status = T_OK;

    if (tree == NULL)
    {
        FILL_DBG(T_NULL_POINT_ON_STRUCT);
        return T_NULL_POINT_ON_STRUCT;
    }

    tree -> tree_root = NULL;

    return error_status;
}

lang_error_t destroy_everything(tree_t* tree, name_table_t* name_struct)
{
    lang_error_t error_status = T_OK;

    if (tree == NULL)
    {
        FILL_DBG(T_NULL_POINT_ON_STRUCT);
        return T_NULL_POINT_ON_STRUCT;
    }

    if (tree -> tree_root != NULL)
    {
        error_status = tree_delete_all_nodes(tree -> tree_root);
        if (error_status)
        {
            FILL_DBG(error_status);
            return error_status;
        }
    }

    tree -> tree_root = NULL;
    delete_name_struct(name_struct);

    return error_status;
}

lang_error_t tree_delete_all_nodes(tree_node_t* current_node)
{
    lang_error_t error_status = T_OK;

    if (current_node -> left_node != NULL)
    {
        error_status = tree_delete_all_nodes(current_node -> left_node);
        if (error_status)
            return error_status;
    }

    if (current_node -> right_node != NULL)
    {
        error_status = tree_delete_all_nodes(current_node -> right_node);
        if (error_status)
            return error_status;
    }

    free(current_node);
    current_node = NULL;

    return error_status;
}

#ifdef TREE_USE_DOUBLE
int compare_doubles(double var1, double var2)
{
    return (fabs(var1 - var2) < 10e-3);
}
#endif

void delete_name_struct(name_table_t* name_struct)
{
    for (size_t i = 0; i < name_struct -> size; i++)
        free((char*)(name_struct -> name_array)[i].data);
    free(name_struct);
}

lang_error_t name_struct_init(name_table_t* name_struct, size_t name_array_capacity)
{
    lang_error_t error_status = T_OK;

    if (name_struct == NULL)
        return T_NULL_POINT_ON_STRUCT;
    if (name_array_capacity <= 0)
        return T_WRONG_CAPACITY;

    name_struct -> name_array = (name_t*)calloc(name_array_capacity, sizeof(name_t));
    if (name_struct -> name_array == NULL)
        return T_NULL_POINT_FROM_CALLOC;

    name_struct -> capacity = name_array_capacity;
    name_struct -> size = 0;

    return error_status;
}
