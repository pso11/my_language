#pragma once

#include "../../error_codes.h"
#include "../../tree.h"

lang_error_t tree_init(tree_t* tree);
lang_error_t destroy_everything(tree_t* tree, name_table_t* name_struct);
lang_error_t tree_delete_all_nodes(tree_node_t* current_node);
int no_or_empty_file_created(const char* file_name);
void delete_name_struct(name_table_t* name_struct);
