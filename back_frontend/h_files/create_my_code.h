#pragma once
#include "../../tree.h"
#include "../../dump.h"

lang_error_t create_my_code(const char* file_name, tree_t* tree, name_table_t* name_struct);
lang_error_t fprintf_node(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset);
lang_error_t my_code_functions(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset, key_words_e op);
lang_error_t my_code_assignment(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset);
lang_error_t my_code_if(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset);
lang_error_t my_code_while(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset);
lang_error_t my_code_def(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset);
lang_error_t skip_node(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset);
lang_error_t my_code_call(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset);
lang_error_t my_code_ret(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset);
lang_error_t my_code_func_body(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset);
