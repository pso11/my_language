#pragma once
#include "../../tree.h"
#include "../../dump.h"

#define ASM_GEN(...) fprintf(file, __VA_ARGS__)

lang_error_t create_assembler(const char* file_name, const char* stdlib_file, tree_t* tree, name_table_t* name_struct);
lang_error_t fprintf_node(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset);
lang_error_t assembler_functions(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset, key_words_e op);
lang_error_t assembler_assignment(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset);
lang_error_t assembler_if(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset);
lang_error_t assembler_while(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset);
lang_error_t assembler_def(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset);
lang_error_t skip_node(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset);
lang_error_t assembler_call(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset);
lang_error_t assembler_ret(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset);
lang_error_t assembler_func_body(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset);
lang_error_t fprintf_my_stdlib(FILE* ass_file, const char* stdlib_file);
