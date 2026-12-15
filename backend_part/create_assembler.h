#pragma once
#include "../tree.h"
#include "../dump.h"

lang_error_t create_assembler(const char* file_name, tree_t* tree, name_table_t* name_struct);
lang_error_t fprintf_node(FILE* file, tree_node_t* current_node, name_table_t* name_struct, size_t* offset);
