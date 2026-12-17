#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "tree.h"
#include "dump.h"

#ifdef TREE_DEBUG

lang_error_t tree_dump(tree_t* tree, name_table_t* name_struct)
{
    printf("Hiiii, LOOK IN MAIN.LOG\n");

    FILE* file = fopen("main.log", "a+");
    fwrite_txt_dump(tree, file, name_struct);
    fclose(file);

    if (tree -> tree_root != NULL)
    {
        file = fopen("html_log.html", "a+");
        tree_html_dump(tree, file, name_struct);
        fclose(file);
    }

    return T_OK;
}

void fwrite_stars(size_t number, FILE* file)
{
    for (size_t i = 0; i < number; i++)
        fputc('*', file);
}

void fwrite_txt_dump(const tree_t* tree, FILE* file, name_table_t* name_struct)
{
    fprintf_beautiful(file, "\nMEET ERROR IN YOUR PROGRAMM READ ALL INFORMATION DOWN\n");

    fprintf_error_inf(tree, file);
    fprintf_tree_data(tree, file);
    name_dump(file, name_struct);

    fprintf_beautiful(file, "\nEND OF OUR MESSAGE\n");
    fputc('\n', file);
}

void tree_html_dump(const tree_t* tree, FILE* html_file, name_table_t* name_struct)
{
    fprintf(html_file, "<!DOCTYPE html>\n<html>\n<pre style = \"font-size: 20px;\">\n");

    fprintf_error_inf(tree, html_file);
    fprintf_tree_data(tree, html_file);

    fwrite_graph_dump(tree, name_struct);

    char dot_cmd[MAX_PATH_LEN] = {};
    snprintf(dot_cmd, sizeof(dot_cmd), "\"\"C:\\Program Files\\Graphviz\\bin\\dot.exe\" graphic_dump.txt -Tpng -o graphic_dump.png\"");
    system(dot_cmd);

    fputc('\n', html_file);
    fprintf(html_file, "Image:\n");
    fprintf(html_file, "<img src =\"graphic_dump.png\">");
    fprintf_beautiful(html_file, "\nEND OF OUR MESSAGE\n");
    fputc('\n', html_file);

    fprintf(html_file, "</pre>\n</html>");
}

void fprintf_beautiful(FILE* file, const char* string)
{
    fputc('\n', file);
    fwrite_stars(25, file);
    fprintf(file,"%s", string);
    fwrite_stars(25, file);
    fputc('\n', file);
}

void fprintf_error_inf(const tree_t* tree, FILE* file)
{
    const char* error_description_array[] =
    {
        "Everything is T_OK",
        "Calloc didn't work",
        "You gave NULL pointer on structure",
        "You gave not existing node to the function",
        "You gave NULL pointer on file to function",
        "Couldn't open file",
        "Root pointer equals NULL, but number of nodes in tree does not",
        "Tree has cycle",
        "Empty file code",
        "Wrong capacity of structure"
    };

    fprintf(file, "Error code: [%d] : %s called in: %s:%zu in function: %s : %s:%zu\n\n",
                   tree -> error_code, error_description_array[tree -> error_code], tree -> call_file,
                   tree -> call_line, tree -> function, tree -> file, tree -> line);

    fflush(file);
}

void fprintf_tree_data(const tree_t* tree, FILE* file)
{
    fprintf(file, "YOUR tree: tree_t %s = [%p] created by %s():\n"
                  "root_pointer = %p\n",
                   tree -> val_name, tree, tree -> birth_function,
                   tree -> tree_root);

    fflush(file);
}

lang_error_t fwrite_graph_dump(const tree_t* tree, name_table_t* name_struct)
{
    lang_error_t error_status = T_OK;

    if (tree == NULL)
        return T_NULL_POINT_ON_STRUCT;

    FILE* graph_file = fopen("graphic_dump.txt", "w");
    if (graph_file == NULL)
        return T_CANNOT_OPEN_FILE;

    fprintf(graph_file, "digraph tree\n{\n");

    size_t depth = 0;
    fprintf_invis_edges(graph_file, tree, tree -> tree_root, &depth);

    fprintf(graph_file, "node [shape = doubleoctagon, fontsize = 28, fontname = \"Helvetica-Bold\", style = \"bold\", style = filled, fontcolor = \"#FFFF00\", fillcolor = \"#ff0000\"]\n");

    size_t visited_nodes = 0;
    fprintf_nodes(graph_file, &visited_nodes, tree -> tree_root, tree, name_struct);

    fprintf(graph_file, "}\n");
    fclose(graph_file);

    return error_status;
}

void fprintf_node(FILE* file, tree_node_t* current_node, name_table_t* name_struct,
                  const char* label_color, const char* stroke_color, double penwidth)
{
    if (current_node -> type == NODE_VAR || current_node -> type == NODE_FUNC)
        fprintf(file,  "   \"%p\" [style = filled, fontsize = %lg, fontcolor = \"%s\", fillcolor = \"#b8a6e8\", color = \"%s\", shape = doublecircle, label = \" "
                            "%s\"];\n", current_node, penwidth, label_color, stroke_color, (name_struct -> name_array)[(current_node -> data).words].data);
    else if (current_node -> type == NODE_KEY)
        fprintf(file,  "   \"%p\" [style = filled, fontsize = %lg, fontcolor = \"%s\", fillcolor = \"#b1efd1\", color = \"%s\", shape = doublecircle, label = \" "
                            "%s\"];\n", current_node, penwidth, label_color, stroke_color, key_words_array[(current_node -> data).key_words].real_data);
    else
        fprintf(file,  "   \"%p\" [style = filled, fontsize = %lg, fontcolor = \"%s\", fillcolor = \"#f4f6bf\", color = \"%s\", shape = doublecircle, label = \" "
                                    "% " TREE_SPECIFICATOR "\"];\n", current_node, penwidth, label_color, stroke_color, (current_node -> data).digit);

}

void fprintf_edge(FILE* file, tree_node_t* current_node, tree_node_t* linked_node,
                  const char* line_status, const char* edge_color, double penwidth)
{
    fprintf(file,  "   \"%p\" -> \"%p\" [%s, color = \"%s\", penwidth = %lg];\n",
                    current_node, linked_node, line_status, edge_color, penwidth);
}

void fprintf_invis_edges(FILE* file, const tree_t* tree, tree_node_t* current_node, size_t* depth)
{
    (*depth)++;

    if (current_node -> left_node)
    {
        fprintf(file, "\"%p\" -> \"%p\"  [style = invis, weight = 1000, rank = %lld];\n", current_node, current_node -> left_node, *depth);
        fprintf_invis_edges(file, tree, current_node -> left_node, depth);
    }

    if (current_node -> right_node)
    {
        fprintf(file, "\"%p\" -> \"%p\"  [style = invis, weight = 1000, rank = %lld];\n", current_node, current_node -> right_node, *depth);
        fprintf_invis_edges(file, tree, current_node -> right_node, depth);
    }

}

void fprintf_nodes(FILE* file, size_t* visited_nodes, tree_node_t* current_node, const tree_t* tree, name_table_t* name_struct)
{
    (*visited_nodes)++;
    fprintf_node(file, current_node, name_struct, "#000000", "#000000", 16.0);

    if (current_node -> right_node)
    {
        fprintf_edge(file, current_node, current_node -> right_node, "dir = both", "#000000", 1.0);
        fprintf_nodes(file, visited_nodes, current_node -> right_node, tree, name_struct);
    }

    if (current_node -> left_node)
    {
        fprintf_edge(file, current_node, current_node -> left_node, "dir = both", "#000000", 1.0);
        fprintf_nodes(file, visited_nodes, current_node -> left_node, tree, name_struct);
    }

    fflush(file);
}

void token_dump(FILE* file, token_t* token_struct)
{
    fprintf(file, "TOKEN_ARRAY\n");
    for (size_t i = 0; i < token_struct -> size; i++)
    {
        tree_node_t* cur_token = &(token_struct -> token_array)[i];
        if (cur_token -> type == NODE_ID)
            fprintf(file, "%s ", cur_token -> data.token_id);
        else if (cur_token -> type == NODE_KEY)
            fprintf(file, "%s ", key_words_array[cur_token -> data.key_words].data);
        else if (cur_token -> type == NODE_CONST)
            fprintf(file, "%" TREE_SPECIFICATOR " ", cur_token -> data.digit);
    }
    putc('\n', file);
}

void name_dump(FILE* file, name_table_t* name_struct)
{
    fprintf(file, "NAME_ARRAY\n");
    for (size_t i = 0; i < name_struct -> size; i++)
    {
        if ((name_struct -> name_array)[i].type == NODE_FUNC)
            fprintf(file, "%10s     функция\n", (name_struct -> name_array)[i].data);
        else if ((name_struct -> name_array)[i].type == NODE_VAR)
            fprintf(file, "%10s     переменная\n", (name_struct -> name_array)[i].data);
    }
    putc('\n', file);
}


#endif
