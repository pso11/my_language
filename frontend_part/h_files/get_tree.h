#pragma once

#include "../../tree.h"
#include "../../error_codes.h"

lang_error_t get_tree(const char* file_name, tree_t* tree, name_table_t* name_struct, token_t* token_struct);
lang_error_t token_struct_init(token_t* token_struct, size_t token_array_capacity);
lang_error_t name_struct_init(name_table_t* name_struct, size_t name_array_capacity);
char* create_file_buffer(const char* file_name, FILE* file);
size_t define_file_size(const char* file_name);
tree_node_t* get_token(token_t* name_struct, size_t idx);
