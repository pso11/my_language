#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <sys\stat.h>

#include "../../tree.h"
#include "../h_files/get_tree.h"
#include "../../dump.h"
#include "../h_files/grammar_analysis.h"
#include "../h_files/lexical_analysis.h"
#include "../h_files/main.h"

lang_error_t get_tree(const char* file_name, tree_t* tree, name_table_t* name_struct, token_t* token_struct)
{
    lang_error_t error_status = T_OK;

    if (tree == NULL)
    {
        FILL_DBG(T_NULL_POINT_ON_STRUCT);
        return T_NULL_POINT_ON_STRUCT;
    }

    if (no_or_empty_file_created(file_name))
    {
        printf("Вы не ввели код\n");
        return T_EMPTY_FILE;
    }

    FILE* file = fopen(file_name, "r");
    char* code_buffer = create_file_buffer(file_name, file);
    if (code_buffer == NULL)
    {
        FILL_DBG(T_NULL_POINT_FROM_CALLOC);
        return T_NULL_POINT_FROM_CALLOC;
    }
    fclose(file);

    error_status = lexical_analysis(token_struct, code_buffer);
    if (error_status)
    {
        FILL_DBG(error_status);
        return error_status;
    }

    error_status = grammar_analysis(token_struct, tree, name_struct);
    if (error_status)
    {
        FILL_DBG(error_status);
        return error_status;
    }

    free(code_buffer);

    return error_status;
}

lang_error_t token_struct_init(token_t* token_struct, size_t token_array_capacity)
{
    lang_error_t error_status = T_OK;

    if (token_struct == NULL)
        return T_NULL_POINT_ON_STRUCT;
    if (token_array_capacity <= 0)
        return T_WRONG_CAPACITY;

    token_struct -> token_array = (tree_node_t*)calloc(token_array_capacity, sizeof(tree_node_t));
    if (token_struct -> token_array == NULL)
        return T_NULL_POINT_FROM_CALLOC;

    token_struct -> capacity = token_array_capacity;
    token_struct -> size = 0;

    return error_status;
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

char* create_file_buffer(const char* file_name, FILE* file)
{
    size_t file_size = define_file_size(file_name);
    char* text_buffer = (char*)calloc(file_size + 1, sizeof(char));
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

tree_node_t* get_token(token_t* token_struct, size_t idx)
{
    if (idx >= token_struct -> capacity)
    {
        tree_node_t* temp = (tree_node_t*)realloc(token_struct -> token_array,  (token_struct -> capacity * 2) * sizeof(tree_node_t));
        if (temp == NULL)
            return NULL;

        token_struct -> token_array = temp;
        token_struct -> capacity = token_struct -> capacity * 2;

        for (size_t i = 0; i < token_struct -> capacity; i++)
        {
            (token_struct -> token_array)[i].left_node = NULL;
            (token_struct -> token_array)[i].right_node = NULL;
        }
    }

    return &(token_struct -> token_array)[idx];
}
