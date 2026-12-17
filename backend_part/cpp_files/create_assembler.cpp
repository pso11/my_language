// фу-ия

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys\stat.h>
#include <math.h>

#include "../h_files/create_assembler.h"
#include "../h_files/get_tree.h"

int label_num = 0;
int call_num = 0;

lang_error_t create_assembler(const char* file_name, const char* stdlib_file, tree_t* tree, name_table_t* name_struct)
{
    lang_error_t error_status = T_OK;

    FILE* file = fopen(file_name, "w");
    if (file == NULL)
        return T_CANNOT_OPEN_FILE;

    ASM_GEN("CALL :%s\nHLT\n", (name_struct -> name_array)[(tree -> tree_root -> left_node -> data).words].data);

    size_t offset = 0;
    error_status = fprintf_node(file, tree -> tree_root, name_struct, &offset);
    if (error_status)
    {
        FILL_DBG(error_status);
        return error_status;
    }

    error_status = fprintf_my_stdlib(file, stdlib_file);
    if (error_status)
    {
        FILL_DBG(error_status);
        return error_status;
    }

    fclose(file);

    return error_status;
}

lang_error_t fprintf_my_stdlib(FILE* ass_file, const char* stdlib_file)
{
    lang_error_t error_status = T_OK;

    FILE* file = fopen(stdlib_file, "r");
    if (file == NULL) return T_CANNOT_OPEN_FILE;

    char* file_buffer = create_file_buffer(stdlib_file, file);
    if (file_buffer == NULL) return T_NULL_POINT_FROM_CALLOC;
    fprintf(ass_file, "%s", file_buffer);

    fclose(file);
    free(file_buffer);

    return error_status;
}

lang_error_t fprintf_node(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset)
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
                case T_DIV:    case T_MUL:   error_status = assembler_functions(file, current_node, name_struct, offset, op);
                                         break;
                case T_ASS:   error_status = assembler_assignment(file, current_node, name_struct, offset);
                              break;
                case T_ST_VAR:   error_status = assembler_assignment(file, current_node -> left_node, name_struct, offset);
                              break;
                case T_IF:    error_status = assembler_if(file, current_node, name_struct, offset);
                              break;
                case T_WHILE: error_status = assembler_while(file, current_node, name_struct, offset);
                              break;
                case T_FUNC:  error_status = assembler_def(file, current_node, name_struct, offset);
                              break;
                case T_COMMA: case T_SEP:   error_status = skip_node(file, current_node, name_struct, offset);
                                            break;
                case T_CALL:  error_status = assembler_call(file, current_node, name_struct, offset);
                              break;
                case T_RET:   error_status = assembler_ret(file, current_node, name_struct, offset);
                              break;
            }

            if (error_status) return error_status;

            break;
        }
        case NODE_CONST: ASM_GEN("PUSH %" TREE_SPECIFICATOR "\n", current_node -> data.digit);
                         break;
        case NODE_VAR:   ASM_GEN("PUSH [BX + %d]\n", (name_struct -> name_array)[current_node -> data.words].offset);
                         break;
        case NODE_FUNC:  error_status = assembler_func_body(file, current_node, name_struct, offset);
                         break;
    }
    return error_status;
}

lang_error_t assembler_func_body(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset)
{
    lang_error_t error_status = T_OK;

    ASM_GEN(":%s\n", (name_struct -> name_array)[current_node -> data.words].data);

    tree_node_t* node = current_node -> left_node;
    while (node != NULL && node -> left_node != NULL)
    {
        (name_struct -> name_array)[(node -> left_node -> data).words].offset = *offset;
        (*offset)++;
        node = node -> right_node;
    }

    for (int i = *offset - 1; i >= 0; i--)
        ASM_GEN("POP [BX + %d]\n", i);

    if (current_node -> right_node)
        error_status = fprintf_node(file, current_node -> right_node, name_struct, offset);

    return error_status;
}

lang_error_t assembler_ret(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset)
{
    lang_error_t error_status = T_OK;

    if (current_node -> left_node != NULL)
    {
        error_status = fprintf_node(file, current_node -> left_node, name_struct, offset);
        ASM_GEN("POP AX\n");
    }
    ASM_GEN("RET\n");

    return error_status;
}

lang_error_t assembler_call(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset)
{
    lang_error_t error_status = T_OK;

    ASM_GEN("PUSH BX\n");

    if (current_node -> right_node != NULL)
        error_status = fprintf_node(file, current_node -> right_node, name_struct, offset);

    ASM_GEN("PUSH BX\n");
    ASM_GEN("PUSH %lld\n", *offset);
    ASM_GEN("ADD\nPOP BX\n");
    ASM_GEN("CALL :%s\n", (name_struct -> name_array)[(current_node -> left_node -> data).words].data);
    ASM_GEN("POP BX\n");
    ASM_GEN("PUSH AX\n");

    return error_status;
}

lang_error_t assembler_functions(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset, key_words_e op)
{
    lang_error_t error_status = T_OK;

    if (current_node -> left_node)
        error_status = fprintf_node(file, current_node -> left_node, name_struct, offset);
    if (current_node -> right_node)
        error_status = fprintf_node(file, current_node -> right_node, name_struct, offset);

    if (op == T_ADD)      ASM_GEN("ADD\n");
    else if (op == T_SUB) ASM_GEN("SUBT\n");
    else if (op == T_MUL) ASM_GEN("MULT\n");
    else if (op == T_DIV) ASM_GEN("DIV\n");

    return error_status;
}

lang_error_t assembler_assignment(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset)
{
    lang_error_t error_status = T_OK;

    if (current_node -> right_node != NULL)
    error_status = fprintf_node(file, current_node -> right_node, name_struct, offset);

    if (current_node -> left_node -> type == NODE_VAR)
    {
        if ((name_struct -> name_array)[(current_node -> left_node -> data).words].offset == -1)
        {
            (name_struct -> name_array)[(current_node -> left_node -> data).words].offset = *offset;
            (*offset)++;
        }
        ASM_GEN("POP [BX + %d]\n", (name_struct -> name_array)[(current_node -> left_node  -> data).words].offset);
    }

    return error_status;
}

lang_error_t assembler_if(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset)
{
    lang_error_t error_status = T_OK;

    int end_if = label_num++;
    if (current_node -> left_node != NULL)
        error_status = fprintf_node(file, current_node -> left_node, name_struct, offset);

    ASM_GEN("PUSH 0\n");
    ASM_GEN("JE :end_if_%d \n", end_if);

    if (current_node -> right_node != NULL)
        error_status = fprintf_node(file, current_node -> right_node, name_struct, offset);

    ASM_GEN(":end_if_%d \n", end_if);

    return error_status;
}

lang_error_t assembler_while(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset)
{
    lang_error_t error_status = T_OK;

    int end_while = label_num++;
    int start_while = label_num++;

    ASM_GEN(":while_start%d \n", start_while);

    if (current_node -> left_node != NULL)
        error_status = fprintf_node(file, current_node -> left_node, name_struct, offset);

    ASM_GEN("PUSH 0\n");
    ASM_GEN("JE :end_while_%d \n", end_while);

    if (current_node -> right_node != NULL)
        error_status = fprintf_node(file, current_node -> right_node, name_struct, offset);

    ASM_GEN("JMP :while_start%d \n", start_while);
    ASM_GEN(":end_while_%d \n", end_while);

    return error_status;
}

lang_error_t assembler_def(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset)
{
    lang_error_t error_status = T_OK;

    *offset = 0;
    for (size_t i = 0; i < name_struct -> size; i++)
        name_struct -> name_array[i].offset = -1;      //reset_offsets

    if (current_node -> left_node != NULL)
        error_status = fprintf_node(file, current_node -> left_node, name_struct, offset);

    if (current_node -> right_node != NULL)
        error_status = fprintf_node(file, current_node -> right_node, name_struct, offset);

    return error_status;
}

lang_error_t skip_node(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset)
{
    lang_error_t error_status = T_OK;

    if (current_node -> left_node != NULL)
    {
        error_status = fprintf_node(file, current_node -> left_node, name_struct, offset);

        if (current_node -> type == NODE_KEY && current_node -> data.key_words == T_SEP &&
            current_node -> left_node -> type == NODE_KEY && current_node -> left_node -> data.key_words == T_CALL)
            ASM_GEN("POP AX\n");
    }

    if (current_node -> right_node != NULL)
        error_status = fprintf_node(file, current_node -> right_node, name_struct, offset);

    return error_status;
}
