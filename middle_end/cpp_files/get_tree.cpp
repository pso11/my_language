#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys\stat.h>
#include <math.h>

#include "../h_files/get_tree.h"
#include "../h_files/main.h"
#include "../../tree.h"
#include "../../dump.h"

name_table_t* name_table = NULL;

lang_error_t get_tree(const char* file_name, tree_t* tree, name_table_t* name_struct)
{
    lang_error_t error_status = T_OK;

    if (tree == NULL)
    {
        FILL_DBG(T_NULL_POINT_ON_STRUCT);
        return T_NULL_POINT_ON_STRUCT;
    }

    if (no_or_empty_file_created(file_name))
    {
        printf("Вы не ввели выражение\n");
        return error_status;
    }

    name_table = name_struct;

    FILE* file = fopen(file_name, "r");
    char* tree_buffer = create_file_buffer(file_name, file);
    if (tree_buffer == NULL)
    {
        FILL_DBG(T_NULL_POINT_FROM_CALLOC);
        return T_NULL_POINT_FROM_CALLOC;
    }
    fclose(file);

    size_t buffer_position = 0;
    error_status = fill_tree_structure(tree -> tree_root, tree, tree_buffer, &buffer_position);
    if (error_status)
    {
        FILL_DBG(error_status);
        return error_status;
    }

    free(tree_buffer);

    return error_status;
}

char* create_file_buffer(const char* file_name, FILE* file)
{
    size_t file_size = define_file_size(file_name);
    char* text_buffer = (char*)calloc(file_size * 10 + 1, sizeof(char));
    if (text_buffer == NULL)
        return text_buffer;

    size_t file_elem_number = fread(text_buffer, sizeof(char), file_size, file);
    text_buffer[file_elem_number] = '\0';

    return text_buffer;
}

size_t define_file_size(const char* file_name)
{
    struct stat buff = {};
    stat(file_name, &buff);
    return buff.st_size;
}

lang_error_t fill_tree_structure(tree_node_t* current_node, tree_t* tree, const char* tree_buffer, size_t* buffer_position)
{
    lang_error_t error_status = T_OK;

    while (tree_buffer[*buffer_position] == ' ')
        (*buffer_position)++;

    int temp_increment = 0;
    if (tree_buffer[*buffer_position] == '(')
    {
        char type_buffer[MAX_DATA_LEN] = {};
        char* data_buffer = (char*)calloc(MAX_DATA_LEN, sizeof(char));
        sscanf(tree_buffer + *buffer_position + 1, "%s %s%n", type_buffer, data_buffer, &temp_increment);
        (*buffer_position) += temp_increment + 2;

        tree_node_t* node_pointer = 0;
        error_status = create_one_node(&node_pointer, type_buffer, data_buffer, tree, current_node);
        if (error_status)
        {
            FILL_DBG(error_status);
            return error_status;
        }

        error_status = fill_tree_structure(node_pointer, tree, tree_buffer, buffer_position);
        if (error_status)
        {
            FILL_DBG(error_status);
            return error_status;
        }

        error_status = fill_tree_structure(node_pointer, tree, tree_buffer, buffer_position);
        if (error_status)
        {
            FILL_DBG(error_status);
            return error_status;
        }

        if (tree_buffer[*buffer_position] == ')')
            *buffer_position += 1;
    }
    else if (tree_buffer[*buffer_position] == 'n')
        *buffer_position += 3;

    return error_status;
}

lang_error_t create_one_node(tree_node_t** node_to_create, const char* type_buffer, const char* data_buffer, tree_t* tree, tree_node_t* current_node)
{
    lang_error_t error_status = T_OK;

    *node_to_create = (tree_node_t*)calloc(1, sizeof(tree_node_t));
    if (*node_to_create == NULL)
        return T_NULL_POINT_FROM_CALLOC;

    error_status = link_nodes(tree, *node_to_create, current_node);
    if (error_status)
        return error_status;

    error_status = fill_node(*node_to_create, data_buffer, type_buffer);
    if (error_status)
        return error_status;

    return error_status;
}

lang_error_t link_nodes(tree_t* tree, tree_node_t* node_pointer, tree_node_t* current_node)
{
    if (tree == NULL)
        return T_NULL_POINT_ON_STRUCT;

    if (tree -> tree_root == NULL)
        tree -> tree_root = node_pointer;
    else
    {
        if (current_node -> left_node == NULL)
            current_node -> left_node = node_pointer;
        else
            current_node -> right_node = node_pointer;
    }

    return T_OK;
}

lang_error_t fill_node(tree_node_t* node_pointer, const char* data_buffer, const char* type_buffer)
{
    if (node_pointer == NULL || data_buffer == NULL)
        return T_NULL_NODE_GIVEN;

    if (strcmp(type_buffer, "CONST") == 0)
    {
        node_pointer -> type = NODE_CONST;
        node_pointer -> data.digit = strtol(data_buffer, NULL, 10);
        free((char*)data_buffer);
    }
    else if (strcmp(type_buffer, "KEY") == 0)
    {
        node_pointer -> type = NODE_KEY;
        node_pointer -> data.key_words = (key_words_e)strtol(data_buffer, NULL, 10);
        free((char*)data_buffer);
    }
    else if (strcmp(type_buffer, "VAR") == 0)
    {
        node_pointer -> type = NODE_VAR;
        int table_pos = get_name(data_buffer, name_table);
        if (table_pos == -1)
        {
            table_pos = (int)name_table -> size;
            (name_table -> name_array)[table_pos].data = data_buffer;
            (name_table -> name_array)[table_pos].type = NODE_VAR;
            name_table -> size++;
        }

        node_pointer -> data.words = table_pos;
    }
    else if (strcmp(type_buffer, "FUNC") == 0)
    {
         node_pointer -> type = NODE_FUNC;
        int table_pos = get_name(data_buffer, name_table);
        if (table_pos == -1)
        {
            table_pos = (int)name_table -> size;
            (name_table -> name_array)[table_pos].data = data_buffer;
            (name_table -> name_array)[table_pos].type = NODE_FUNC;
            name_table -> size++;
        }

        node_pointer -> data.words = table_pos;
    }
    return T_OK;
}

int get_name(const char* data, name_table_t* name_table)
{
    for (int i = 0; i < name_table -> size; i++)
    {
        if (strcmp(data, (name_table -> name_array)[i].data) == 0)
            return i;
    }
    return -1;
}

int no_or_empty_file_created(const char* file_name)
{
    struct stat buff = {};
    if (stat(file_name, &buff) == -1)
        return 1;
    else if (buff.st_size == 0)
        return 1;
    else return 0;
}
