#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <direct.h>
#include <io.h>
#include <sys/stat.h>

#include "../h_files/main.h"
#include "../../dump.h"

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

int no_or_empty_file_created(const char* file_name)
{
    struct stat buff = {};
    if (stat(file_name, &buff) == -1)
        return 1;
    else if (buff.st_size == 0)
        return 1;
    else return 0;
}

void delete_name_struct(name_table_t* name_struct)
{
    for (size_t i = 0; i < name_struct -> size; i++)
        free((char*)(name_struct -> name_array)[i].data);
    free(name_struct -> name_array);
}

