#pragma once

#ifdef TREE_DEBUG
    #include "error_codes.h"
    #define FILL_DBG(error)                \
        tree -> line       = __LINE__ ;    \
        tree -> file       = __FILE__;     \
        tree -> function   = __FUNCTION__;

    #define TREE_VERYFICATION(tree)            \
        error_status = tree_veryficator(tree); \
        if (error_status)                      \
        {                                      \
            FILL_DBG(error_status);            \
            return error_status;               \
        }

    #define ASSERT(tree, error_status)                         \
            if (error_status)                                  \
            {                                                  \
                tree.error_code = error_status;                \
                tree.call_file = __FILE__ ;                    \
                tree.call_line = __LINE__;                     \
                tree_dump(&tree, &name_struct);                \
                destroy_everything(&tree, &name_struct);       \
                return -1;                                     \
            }
    #define DUMP_INIT(tree)                     \
            tree.val_name = #tree;              \
            tree.birth_function = __FUNCTION__; \

    #define DEFINE_LOG_FILE(argument) define_log_file(argument)
#else
    #define FILL_DBG(error)             ;
    #define tree_VERYFICATION(tree)     ;
    #define ASSERT(tree, error_status)  ;
    #define DEFINE_LOG_FILE()           ;
    #define DUMP_INIT(tree)             ;
#endif

lang_error_t tree_dump(tree_t* tree, name_table_t* name_struct);
void fwrite_txt_dump(const tree_t* tree, FILE* file, name_table_t* name_struct);
void tree_html_dump(const tree_t* tree, FILE* html_file, name_table_t* name_struct);
void fwrite_stars(size_t number, FILE* file);
void fprintf_beautiful(FILE* file_name, const char* string);
void fprintf_error_inf(const tree_t* tree, FILE* file);
void fprintf_tree_data(const tree_t* tree, FILE* file);
lang_error_t fwrite_graph_dump(const tree_t* tree, name_table_t* name_struct);
void fprintf_nodes(FILE* file, size_t* visited_nodes, tree_node_t* current_node, const tree_t* tree, name_table_t* name_struct);
void fprintf_edge(FILE* file, tree_node_t* current_node, tree_node_t* linked_node,
                      const char* line_status, const char* edge_color, double penwidth);
void fprintf_node(FILE* file, tree_node_t* current_node, name_table_t* name_struct,
                  const char* label_color, const char* stroke_color, double penwidth);
void fprintf_invis_edges(FILE* file, const tree_t* tree, tree_node_t* current_node, size_t* depth);
char* define_file(size_t log_number, const char* main_folder_name, const char* folder_name);
void token_dump(FILE* file, token_t* token_struct);
void name_dump(FILE* file, name_table_t* name_struct);

constexpr int MAX_PATH_LEN = 100;
