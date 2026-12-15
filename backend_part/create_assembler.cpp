#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys\stat.h>
#include <math.h>

#include "create_assembler.h"

// int label_num = 0;
//
// lang_error_t create_assembler(const char* file_name, tree_t* tree, name_table_t* name_struct)
// {
//
//     lang_error_t error_status = T_OK;
//
//     FILE* file = fopen(file_name, "w");
//     if (file == NULL)
//         return T_CANNOT_OPEN_FILE;
//
//     size_t offset = 0;
//     error_status = fprintf_node(file, tree -> tree_root, name_struct, &offset);
//     if (error_status)
//     {
//         FILL_DBG(error_status);
//         return error_status;
//     }
//     fprintf(file, "HLT\n");
//     fclose(file);
//
//     return error_status;
// }
//
// lang_error_t fprintf_node(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset)
// {
//     printf("hi\n");
//     return T_OK;
// }

// lang_error_t fprintf_node(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset)
// {
//     lang_error_t error_status = T_OK;
//
//     if (current_node -> type == NODE_KEY)
//     {
//         key_words_e op = current_node -> data.key_words;
//         if (op == T_ADD || op == T_SUB || op == T_DIV || op == T_MUL)
//         {
//             if (current_node -> left_node)
//                 error_status = fprintf_node(file, current_node -> left_node, name_struct, offset);
//             if (current_node -> right_node)
//                 error_status = fprintf_node(file, current_node -> right_node, name_struct, offset);
//
//             if (op == T_ADD)      fprintf(file, "ADD\n");
//             else if (op == T_SUB) fprintf(file, "SUBT\n");
//             else if (op == T_MUL) fprintf(file, "MULT\n");
//             else if (op == T_DIV) fprintf(file, "DIV\n");
//         }
//         else if (op == T_ASS)
//         {
//             if (current_node -> right_node != NULL)
//                 error_status = fprintf_node(file, current_node -> right_node, name_struct, offset);
//
//             if (current_node -> left_node -> type == NODE_VAR)
//             {
//                 if ((name_struct -> name_array)[current_node -> left_node -> data.words].offset == -1)
//                 {
//                     (name_struct -> name_array)[current_node -> left_node -> data.words].offset = *offset;
//                     (*offset)++;
//                 }
//                 fprintf(file, "POP [BX + %d]", (name_struct -> name_array)[current_node -> left_node -> data.words].offset);
//             }
//         }
//         else if (op == T_IF)
//         {
//             int end_if = label_num++;
//             if (current_node -> left_node != NULL)
//                 error_status = fprintf_node(file, current_node -> left_node, name_struct, offset);
//
//             fprintf(file, "PUSH 0\n");
//             fprintf(file, "JE :end_if_%d \n", end_if);
//
//             if (current_node -> right_node != NULL)
//                 error_status = fprintf_node(file, current_node -> right_node, name_struct, offset);
//
//             fprintf(file, ":end_if_%d \n", end_if);
//         }
//         else if (op == T_WHILE)
//         {
//             int end_while = label_num++;
//             int start_while = label_num++;
//
//             fprintf(file, ":while_start%d \n", start_while);
//
//             if (current_node -> left_node != NULL)
//                 error_status = fprintf_node(file, current_node -> left_node, name_struct, offset);
//
//             fprintf(file, "PUSH 0\n");
//             fprintf(file, "JE :end_while_%d \n", end_while);
//
//             if (current_node -> right_node != NULL)
//                 error_status = fprintf_node(file, current_node -> right_node, name_struct, offset);
//
//             fprintf(file, "JMP :while_start%d \n", start_while);
//             fprintf(file, ":end_while_%d \n", end_while);
//         }
//         else if (op == T_FUNC)
//         {
//             *offset = 0;
//             for (size_t i = 0; i < name_struct -> size; i++)
//                 name_struct -> name_array[i].offset = -1;
//
//             if (current_node -> left_node != NULL)
//                 error_status = fprintf_node(file, current_node -> left_node, name_struct, offset);
//
//             if (current_node -> right_node != NULL)
//                 error_status = fprintf_node(file, current_node -> right_node, name_struct, offset);
//         }
//         else if (op == T_COMMA || op == T_SEP)
//         {
//             if (current_node -> left_node != NULL)
//                 error_status = fprintf_node(file, current_node -> left_node, name_struct, offset);
//
//             if (current_node -> right_node != NULL)
//                 error_status = fprintf_node(file, current_node -> right_node, name_struct, offset);
//         }
//         else if (op == T_CALL)
//         {
//             if (current_node -> right_node != NULL)
//                 error_status = fprintf_node(file, current_node -> right_node, name_struct, offset);
//
//             fprintf(file, "PUSH BX\n");
//             fprintf(file, "PUSH BX\n");
//             fprintf(file, "PUSH %lld\n", *offset);
//             fprintf(file, "ADD\n POP BX\n");
//             fprintf(file, "CALL :%s\n", (name_struct -> name_array)[current_node -> left_node -> data.words].data);
//             fprintf(file, "POP BX\n");
//             fprintf(file, "PUSH AX\n");
//         }
//         else if (op == T_RET)
//         {
//             if (current_node -> left_node != NULL)
//             {
//                 error_status = fprintf_node(file, current_node -> left_node, name_struct, offset);
//                 fprintf(file, "POP AX");
//             }
//             fprintf(file, "RET");
//         }
//     }
//     else if (current_node -> type == NODE_CONST)
//         fprintf(file, "PUSH %" TREE_SPECIFICATOR "\n", current_node -> data.digit);
//     else if (current_node -> type == NODE_VAR)
//         fprintf(file, "PUSH [BX + %d]\n", (name_struct -> name_array)[current_node -> data.words].offset);
//     else if (current_node -> type == NODE_FUNC)
//     {
//         fprintf(file, ":%s\n", (name_struct -> name_array)[current_node -> data.words].data);
//
//         tree_node_t* node = current_node -> left_node;
//         for (size_t i = 0; node != NULL; i++)
//         {
//             (name_struct -> name_array)[node -> data.words].offset = *offset;
//             (*offset)++;
//             node = node -> left_node;
//         }
//
//         for (int i = *offset - 1; i >= 0; i--)
//             fprintf(file, "POP [BX + %d]\n", i);
//
//         if (current_node -> right_node)
//             error_status = fprintf_node(file, current_node -> right_node, name_struct, offset);
//     }
//     return error_status;
// }

// int get_name(const char* data, name_table_t* name_table)
// {
//     for (int i = 0; i < name_table -> size; i++)
//     {
//         if (strcmp(data, (name_table -> name_array)[i].data) == 0)
//             return i;
//     }
//     return -1;
// }
