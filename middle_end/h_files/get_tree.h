#pragma once

#include "../../error_codes.h"
#include "../../tree.h"

lang_error_t get_tree(const char* file_name, tree_t* tree, name_table_t* name_struct);
char* create_file_buffer(const char* file_name, FILE* file);
size_t define_file_size(const char* file_name);
lang_error_t fill_tree_structure(tree_node_t* current_node, tree_t* tree, const char* tree_buffer, size_t* buffer_position);
lang_error_t create_one_node(tree_node_t** node_to_create, const char* type_buffer, const char* data_buffer, tree_t* tree, tree_node_t* current_node);
lang_error_t link_nodes(tree_t* tree, tree_node_t* node_pointer, tree_node_t* current_node);
lang_error_t fill_node(tree_node_t* node_pointer, const char* data_buffer, const char* type_buffer);
int get_name(const char* data, name_table_t* name_table);
int no_or_empty_file_created(const char* file_name);

const int MAX_DATA_LEN = 100;
