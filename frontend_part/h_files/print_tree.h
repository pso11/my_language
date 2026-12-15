#include "../../error_codes.h"

lang_error_t save_tree(const char* file_name, tree_t* tree, name_table_t* name_struct);
lang_error_t fprintf_tree(FILE* file, tree_node_t* current_node, name_table_t* name_struct);
void fprintf_type_data(FILE* file, tree_node_t* current_node, name_table_t* name_struct);
