#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys\stat.h>
#include <math.h>

#include "../h_files/create_my_code.h"
#include "../h_files/get_tree.h"

lang_error_t create_my_code(const char* file_name, tree_t* tree, name_table_t* name_struct)
{
    lang_error_t error_status = T_OK;

    FILE* file = fopen(file_name, "w");
    if (file == NULL)
        return T_CANNOT_OPEN_FILE;

    error_status = fprintf_node(file, tree -> tree_root, name_struct);
    if (error_status)
    {
        FILL_DBG(error_status);
        return error_status;
    }
    fprintf(file, "$\n");

    fclose(file);

    return error_status;
}

lang_error_t fprintf_node(FILE* file, tree_node_t* current_node, name_table_t* name_struct)
{
    lang_error_t error_status = T_OK;

    node_type_e type = current_node -> type;

    switch (type)
    {
        case NODE_KEY:
        {
            key_words_e op = (current_node -> data).key_words;
            switch(op)
            {
                case T_ADD:    case T_SUB:
                case T_DIV:    case T_MUL:   error_status = my_code_functions(file, current_node, name_struct, op);
                                             break;

                case T_ASS:   error_status = my_code_assignment(file, current_node, name_struct);
                              break;
                case T_IF:    error_status = my_code_if(file, current_node, name_struct);
                              break;
                case T_WHILE: error_status = my_code_while(file, current_node, name_struct);
                              break;
                case T_FUNC:  error_status = my_code_def(file, current_node, name_struct);
                              break;
                case T_COMMA: error_status = my_code_sep(file, current_node, name_struct, T_COMMA);
                              break;
                case T_SEP:   error_status = my_code_sep(file, current_node, name_struct, T_SEP);
                              break;
                case T_CALL:  error_status = my_code_call(file, current_node, name_struct);
                              break;
                case T_RET:   error_status = my_code_ret(file, current_node, name_struct);
                              break;
            }

            if (error_status) return error_status;

            break;
        }
        case NODE_CONST: fprintf(file, "%" TREE_SPECIFICATOR, current_node -> data.digit);
                         break;
        case NODE_VAR:   fprintf(file, "%s", (name_struct -> name_array)[current_node -> data.words].data);
                         break;
        case NODE_FUNC:  error_status = my_code_func_body(file, current_node, name_struct);
                         break;
    }
    return error_status;
}

lang_error_t my_code_func_body(FILE* file, tree_node_t* current_node, name_table_t* name_struct)
{
    lang_error_t error_status = T_OK;

    fprintf(file, "%s (", (name_struct -> name_array)[current_node -> data.words].data);

    if (current_node -> left_node != NULL)
        error_status = fprintf_node(file, current_node -> left_node, name_struct);
    else
        fprintf(file, "%s", key_words_array[T_VOID].data);

    fprintf(file, ")\n{\n");

    if (current_node -> right_node != NULL)
        error_status = fprintf_node(file, current_node -> right_node, name_struct);

    fprintf(file, "}\n\n");

    return error_status;
}

lang_error_t my_code_ret(FILE* file, tree_node_t* current_node, name_table_t* name_struct)
{
    lang_error_t error_status = T_OK;

    fprintf(file, "%s ", key_words_array[T_RET].data);

    if (current_node -> right_node != NULL)
    {
        error_status = fprintf_node(file, current_node -> right_node, name_struct);
    }

    if (current_node -> left_node != NULL)
    {
        error_status = fprintf_node(file, current_node -> left_node, name_struct);
    }

    return error_status;
}

lang_error_t my_code_call(FILE* file, tree_node_t* current_node, name_table_t* name_struct)
{
    lang_error_t error_status = T_OK;

    fprintf(file, "%s ", key_words_array[T_CALL].data);

    if (current_node -> left_node != NULL)
        fprintf(file, "%s", (name_struct -> name_array)[(current_node -> left_node -> data).words].data);

    fprintf(file, "(");
    if (current_node -> right_node != NULL)
        error_status = fprintf_node(file, current_node -> right_node, name_struct);
    else
        fprintf(file, "%s", key_words_array[T_VOID].data);
    fprintf(file, ")");

    return error_status;
}

lang_error_t my_code_functions(FILE* file, tree_node_t* current_node, name_table_t* name_struct, key_words_e op)
{
    lang_error_t error_status = T_OK;

    fprintf(file, "(");

    if (current_node -> left_node)
        error_status = fprintf_node(file, current_node -> left_node, name_struct);

    fprintf(file, " %s ", key_words_array[op].data);

    if (current_node -> right_node)
        error_status = fprintf_node(file, current_node -> right_node, name_struct);

    fprintf(file, ")");

    return error_status;
}

lang_error_t my_code_assignment(FILE* file, tree_node_t* current_node, name_table_t* name_struct)
{
    lang_error_t error_status = T_OK;

    if (current_node -> left_node != NULL)
        error_status = fprintf_node(file, current_node -> left_node, name_struct);

    fprintf(file, " %s ", key_words_array[T_ASS].data);

    if (current_node -> right_node != NULL)
        error_status = fprintf_node(file, current_node -> right_node, name_struct);

    return error_status;
}

lang_error_t my_code_if(FILE* file, tree_node_t* current_node, name_table_t* name_struct)
{
    lang_error_t error_status = T_OK;

    fprintf(file, "%s ", key_words_array[T_IF].data);

    fputc('(', file);

    if (current_node -> left_node != NULL)
        error_status = fprintf_node(file, current_node -> left_node, name_struct);

    fprintf(file, ")\n{\n");

    if (current_node -> right_node != NULL)
        error_status = fprintf_node(file, current_node -> right_node, name_struct);

    fprintf(file, "}\n");

    return error_status;
}

lang_error_t my_code_while(FILE* file, tree_node_t* current_node, name_table_t* name_struct)
{
    lang_error_t error_status = T_OK;

    fprintf(file, "%s ", key_words_array[T_WHILE].data);

    fputc('(', file);

    if (current_node -> left_node != NULL)
        error_status = fprintf_node(file, current_node -> left_node, name_struct);

    fprintf(file, ")\n{\n");

    if (current_node -> right_node != NULL)
        error_status = fprintf_node(file, current_node -> right_node, name_struct);

    fprintf(file, "}\n");

    return error_status;
}

lang_error_t my_code_def(FILE* file, tree_node_t* current_node, name_table_t* name_struct)
{
    lang_error_t error_status = T_OK;

    fprintf(file, "%s ", key_words_array[T_FUNC].data);

    if (current_node -> left_node != NULL)
        error_status = fprintf_node(file, current_node -> left_node, name_struct);

    if (current_node -> right_node != NULL)
        error_status = fprintf_node(file, current_node -> right_node, name_struct);

    return error_status;
}

lang_error_t my_code_sep(FILE* file, tree_node_t* current_node, name_table_t* name_struct, key_words_e op)
{
    lang_error_t error_status = T_OK;

    if (current_node -> left_node != NULL)
        error_status = fprintf_node(file, current_node -> left_node, name_struct);

    if (op == T_SEP)
    {
        tree_node_t* left = current_node -> left_node;
        if (left != NULL && left -> type == NODE_KEY &&
           ((left -> data).key_words == T_IF || (left -> data).key_words == T_WHILE)) {;}
        else
            fprintf(file, " %s\n", key_words_array[T_SEP].data);
    }
    else if (op == T_COMMA && current_node -> right_node != NULL)
        fprintf(file, ", ");

    if (current_node -> right_node != NULL)
        error_status = fprintf_node(file, current_node -> right_node, name_struct);

    return error_status;
}



