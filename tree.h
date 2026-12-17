#pragma once

#ifdef TREE_USE_INT
    typedef int tree_elem_t;
    #define TREE_SPECIFICATOR "d"
    const tree_elem_t POISON = 10928;
    #define CHECK_POISON(argument) argument == POISON
    #define CHECK_EQUAL(var_1, var_2) var_1 == var_2

#elif defined(TREE_USE_DOUBLE)
    typedef double tree_elem_t;
    #define TREE_SPECIFICATOR "lg"
    #include <math.h>
    const tree_elem_t POISON = NAN;
    int compare_doubles(double var1, double var2);
    #define CHECK_POISON(argument) isnan(argument)
    #define CHECK_EQUAL(var_1, var_2)compare_doubles(var_1, var_2)
#else
    #error "Error: Neither TREE_USE_INT nor TREE_USE_DOUBLE is defined!"
#endif

#include "error_codes.h"

enum key_words_e
{
    T_IF    = 0,
    T_WHILE = 1,
    T_INT   = 2,
    T_ASS   = 3,
    T_SEP   = 4,
    T_FUNC  = 5,
    T_VOID  = 6,
    T_RET   = 7,
    T_CALL  = 8,
    T_ADD   = 9,
    T_SUB   = 10,
    T_MUL   = 11,
    T_DIV   = 12,
    T_LPAREN = 13,
    T_LBRACE = 14,
    T_RPAREN = 15,
    T_RBRACE = 16,
    T_COMMA  = 17,
    T_DOLLAR = 18,
    T_ST_VAR = 19,
};

enum node_type_e
{
    NODE_CONST = 1,
    NODE_VAR   = 2,
    NODE_FUNC  = 3,
    NODE_KEY   = 4,
    NODE_ID    = 5
};

union node_data
{
    tree_elem_t digit;
    key_words_e key_words;
    int words;
    char* token_id;
};

struct tree_node_t
{
    node_data data;
    tree_node_t* left_node;
    tree_node_t* right_node;
    node_type_e type;
};

struct tree_t
{
    #ifdef TREE_DEBUG
        size_t line;
        const char* file;
        const char* call_file;
        size_t call_line;
        const char* function;
        const char* birth_function;
        const char* val_name;
        lang_error_t error_code;
        char* log_dir_path;
        size_t dump_num;
    #endif

    tree_node_t* tree_root;
};

struct name_t
{
    const char* data;
    node_type_e type;
    int offset;
};

struct name_table_t
{
    size_t size;
    size_t capacity;
    name_t* name_array;
};

struct token_t
{
    size_t size;
    size_t capacity;
    tree_node_t* token_array;
};

struct key_words_t
{
    const char* data;
    const char* real_data;
    key_words_e type;
};

const key_words_t key_words_array[] =
{
    {"сделать_элемент_если", "if",    T_IF},
    {"вращаться_пока",       "while", T_WHILE},
    {"фигуристка",           "int",   T_INT},
    {"делает_элемент",       "=",     T_ASS},
    {"на_10_из_10",          ";",     T_SEP},
    {"прыжок",               "def",   T_FUNC},
    {"упала",                "void",  T_VOID},
    {"приземлила",           "ret",   T_RET},
    {"заезжает_на",          "call",  T_CALL},
    {"добавить_гое",         "+",     T_ADD},
    {"отнять_гое",           "-",     T_SUB},
    {"умножить_призовые",    "*",     T_MUL},
    {"разделить_призовые",   "/",     T_DIV},
    {"(",                    "(",     T_LPAREN},
    {"{",                    "{",     T_LBRACE},
    {")",                    ")",     T_RPAREN},
    {"}",                    "}",     T_RBRACE},
    {",",                    ",",     T_COMMA},
    {"$",                    "$",     T_DOLLAR},
    {"var",                  "var",   T_ST_VAR},
};
