#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

#include "../h_files/main.h"
#include "../h_files/get_tree.h"
#include "../h_files/grammar_analysis.h"
#include "../../dump.h"

name_table_t* name_table = NULL;

lang_error_t grammar_analysis(token_t* token_struct, tree_t* tree, name_table_t* name_struct)
{
    lang_error_t error_status = T_OK;

    if (token_struct == NULL || tree == NULL)
        return T_NULL_POINT_ON_STRUCT;

    name_table = name_struct;

    int tok_pos = 0;
    tree -> tree_root = get_G(token_struct, &tok_pos);

    return error_status;
}

tree_node_t* get_G(token_t* token_struct, int* tok_pos)
{
    tree_node_t* tree_root = get_BODY(token_struct, tok_pos);

    if ((get_token(token_struct, *tok_pos) -> data).key_words != T_DOLLAR)
        return(T_SYNT_ERROR);

    (*tok_pos)++;

    return tree_root;
}

tree_node_t* get_BODY(token_t* token_struct, int* tok_pos)
{
    tree_node_t* node = get_token(token_struct, *tok_pos);
    if (node == NULL ||
        (node -> type == NODE_KEY &&
        (node -> data.key_words == T_RBRACE || node -> data.key_words == T_DOLLAR)))
        return NULL;

    if (node -> type == NODE_KEY && node -> data.key_words == T_FUNC)
        node -> left_node  = get_F(token_struct, tok_pos);
    else
        return(T_SYNT_ERROR);
    node -> right_node = get_BODY(token_struct, tok_pos);

    return node;
}

tree_node_t* get_ARG(token_t* token_struct, int* tok_pos)
{
    tree_node_t* node = get_token(token_struct, *tok_pos);
    if (node -> type == NODE_KEY && node -> data.key_words == T_RPAREN)
        return NULL;
    if (node -> type == NODE_KEY && node -> data.key_words == T_VOID)
    {
        (*tok_pos)++;
        return NULL;
    }

    tree_node_t* arg_node = _ARG_ST(NULL, NULL);
    arg_node -> left_node = get_E(token_struct, tok_pos);
    tree_node_t* temp_1 = arg_node;
    node = get_token(token_struct, *tok_pos);
    while (node -> type == NODE_KEY && node -> data.key_words == T_COMMA)
    {
        (*tok_pos)++;
        tree_node_t* temp = _ARG_ST(NULL, NULL);
        temp -> left_node = get_E(token_struct, tok_pos);

        temp_1 -> right_node = temp;
        temp_1 = temp;

        node = get_token(token_struct, *tok_pos);
    }

    return arg_node;
}

tree_node_t* get_ARG_call(token_t* token_struct, int* tok_pos)
{
    tree_node_t* node = get_token(token_struct, *tok_pos);
    if (node -> type == NODE_KEY && node -> data.key_words == T_RPAREN)
        return NULL;
    if (node -> type == NODE_KEY && node -> data.key_words == T_VOID)
    {
        (*tok_pos)++;
        return NULL;
    }

    tree_node_t* arg_node = _ARG(NULL, NULL);
    arg_node -> left_node = get_E(token_struct, tok_pos);
    tree_node_t* temp_1 = arg_node;
    node = get_token(token_struct, *tok_pos);
    while (node -> type == NODE_KEY && node -> data.key_words == T_COMMA)
    {
        (*tok_pos)++;

        tree_node_t* expr = get_E(token_struct, tok_pos); // Я просто сохранил аргумент и если вдруг вижу что запятая последняя я креплю её к ней справа
        node = get_token(token_struct, *tok_pos);

        if (node -> type == NODE_KEY && node -> data.key_words == T_COMMA)
        {
            tree_node_t* temp = _ARG(NULL, NULL);
            temp -> left_node = expr;

            temp_1 -> right_node = temp;
            temp_1 = temp;
        }
        else
        {
            temp_1 -> right_node = expr;
        }
    }

    return arg_node;
}

tree_node_t* get_CALL(token_t* token_struct, int* tok_pos)
{
    tree_node_t* call_node = get_token(token_struct, *tok_pos);
    (*tok_pos)++;

    call_node -> left_node  = get_V(token_struct, tok_pos);

    tree_node_t* expected_lparen = get_token(token_struct, *tok_pos);
    if ((expected_lparen -> type != NODE_KEY) || (expected_lparen -> data.key_words != T_LPAREN))
        return(T_SYNT_ERROR);
    (*tok_pos)++;

    call_node -> right_node = get_ARG_call(token_struct, tok_pos);

    tree_node_t* expected_rparen = get_token(token_struct, *tok_pos);
    if ((expected_rparen -> type != NODE_KEY) || (expected_rparen -> data.key_words != T_RPAREN))
        return(T_SYNT_ERROR);
    (*tok_pos)++;

    return call_node;
}

tree_node_t* get_RET(token_t* token_struct, int* tok_pos)
{
    tree_node_t* ret_node = get_token(token_struct, *tok_pos);
    (*tok_pos)++;

    if (get_token(token_struct, *tok_pos) -> type == NODE_KEY && get_token(token_struct, *tok_pos) -> data.key_words == T_SEP)
        return ret_node;
    ret_node -> left_node  = get_E(token_struct, tok_pos);

    return ret_node;
}

tree_node_t* get_F(token_t* token_struct, int* tok_pos)
{
    (*tok_pos)++;
    tree_node_t* new_node = get_V(token_struct, tok_pos);

    tree_node_t* expected_lparen = get_token(token_struct, *tok_pos);
    if ((expected_lparen -> type != NODE_KEY) || (expected_lparen -> data.key_words != T_LPAREN))
        return(T_SYNT_ERROR);
    (*tok_pos)++;

    new_node -> left_node = get_ARG(token_struct, tok_pos);

    tree_node_t* expected_rparen = get_token(token_struct, *tok_pos);
    if ((expected_rparen -> type != NODE_KEY) || (expected_rparen -> data.key_words != T_RPAREN))
        return(T_SYNT_ERROR);
    (*tok_pos)++;

    tree_node_t* expected_lbrace = get_token(token_struct, *tok_pos);
    if ((expected_lbrace -> type != NODE_KEY) || (expected_lbrace -> data.key_words != T_LBRACE))
        return(T_SYNT_ERROR);
    (*tok_pos)++;

    new_node -> right_node = get_BLK(token_struct, tok_pos);

   tree_node_t* expected_rbrace = get_token(token_struct, *tok_pos);
    if ((expected_rbrace -> type != NODE_KEY) || (expected_rbrace -> data.key_words != T_RBRACE))
        return(T_SYNT_ERROR);
    (*tok_pos)++;

    return new_node;
}

tree_node_t* get_BLK(token_t* token_struct, int* tok_pos)
{
    tree_node_t* node = get_token(token_struct, *tok_pos);
    if (node == NULL ||
        (node -> type == NODE_KEY &&
        (node -> data.key_words == T_RBRACE || node -> data.key_words == T_DOLLAR)))
        return NULL;

    tree_node_t* left_op = get_OP(token_struct, tok_pos);

    tree_node_t* sep_node = get_token(token_struct, *tok_pos);
    if (sep_node != NULL && sep_node -> type == NODE_KEY && sep_node -> data.key_words == T_SEP)
    {
        (*tok_pos)++;
        sep_node -> left_node  = left_op;
        sep_node -> right_node = get_BLK(token_struct, tok_pos);
        return sep_node;
    }

    tree_node_t* prev_tok = get_token(token_struct, *tok_pos - 1);
    if (prev_tok != NULL && prev_tok -> type == NODE_KEY && prev_tok -> data.key_words == T_RBRACE)
    {
        prev_tok -> data.key_words = T_SEP;
        prev_tok -> left_node      = left_op;
        prev_tok -> right_node     = get_BLK(token_struct, tok_pos);
        return prev_tok;
    }

    return NULL;
}

tree_node_t* get_OP(token_t* token_struct, int* tok_pos)
{
    tree_node_t* node = get_token(token_struct, *tok_pos);
    if (node -> type == NODE_KEY)
    {
        if (node -> data.key_words == T_IF)         return get_IF_WHILE(token_struct, tok_pos);
        else if (node -> data.key_words == T_WHILE) return get_IF_WHILE(token_struct, tok_pos);
        else if (node -> data.key_words == T_RET)   return get_RET(token_struct, tok_pos);
        else if (node -> data.key_words == T_CALL)  return get_CALL(token_struct, tok_pos);
        else if (node -> data.key_words == T_SEP)   return NULL;
    }
    else if (node -> type == NODE_ID) return get_A(token_struct, tok_pos);

    return NULL;
}

tree_node_t* get_IF_WHILE(token_t* token_struct, int* tok_pos)
{
    tree_node_t* node = get_token(token_struct, *tok_pos);
    (*tok_pos)++;

    tree_node_t* expected_lparen = get_token(token_struct, *tok_pos);
    if ((expected_lparen -> type != NODE_KEY) || (expected_lparen -> data.key_words != T_LPAREN))
        return(T_SYNT_ERROR);
    (*tok_pos)++;

    node -> left_node = get_E(token_struct, tok_pos);

    tree_node_t* expected_rparen = get_token(token_struct, *tok_pos);
    if ((expected_rparen -> type != NODE_KEY) || (expected_rparen -> data.key_words != T_RPAREN))
        return(T_SYNT_ERROR);
    (*tok_pos)++;

    tree_node_t* expected_lbrace = get_token(token_struct, *tok_pos);
    if ((expected_lbrace -> type != NODE_KEY) || (expected_lbrace -> data.key_words != T_LBRACE))
        return(T_SYNT_ERROR);
    (*tok_pos)++;

    node -> right_node = get_BLK(token_struct, tok_pos);

    tree_node_t* expected_rbrace = get_token(token_struct, *tok_pos);
    if ((expected_rbrace -> type != NODE_KEY) || (expected_rbrace -> data.key_words != T_RBRACE))
        return(T_SYNT_ERROR);
    (*tok_pos)++;

    return node;
}

tree_node_t* get_A(token_t* token_struct, int* tok_pos)
{

    tree_node_t* node = get_V(token_struct, tok_pos);

    tree_node_t* expected_assign = get_token(token_struct, *tok_pos);
    if ((expected_assign -> type != NODE_KEY) || (expected_assign -> data.key_words != T_ASS))
        return(T_SYNT_ERROR);
    (*tok_pos)++;

    expected_assign -> right_node = get_E(token_struct, tok_pos);
    expected_assign -> left_node = node;

    tree_node_t* node_st = new_node(NODE_KEY, {.key_words = T_ST_VAR}, NULL, NULL);
    node_st -> left_node = expected_assign;

    return node_st;
}

tree_node_t* get_E(token_t* token_struct, int* tok_pos)
{
    tree_node_t* val = get_T(token_struct, tok_pos);

    tree_node_t* node = get_token(token_struct, *tok_pos);
    while (node -> type == NODE_KEY &&
          (node -> data.key_words == T_ADD || node -> data.key_words == T_SUB))
    {
        tree_node_t* temp_var = node;
        (*tok_pos)++;

        tree_node_t* val2 = get_T(token_struct, tok_pos);

        temp_var -> left_node  = val;
        temp_var -> right_node = val2;

        val = temp_var;
        node = get_token(token_struct, *tok_pos);
    }

    return val;
}

tree_node_t* get_N(token_t* token_struct, int* tok_pos)
{
    tree_node_t* node = get_token(token_struct, *tok_pos);
    (*tok_pos)++;

    return node;
}

tree_node_t* get_T(token_t* token_struct, int* tok_pos)
{
    tree_node_t* val = get_P(token_struct, tok_pos);

    tree_node_t* node = get_token(token_struct, *tok_pos);
    while (node -> type == NODE_KEY &&
          (node -> data.key_words == T_MUL || node -> data.key_words == T_DIV))
    {
        tree_node_t* temp_var = node;
        (*tok_pos)++;

        tree_node_t* val2 = get_P(token_struct, tok_pos);

        temp_var -> left_node  = val;
        temp_var -> right_node = val2;

        val = temp_var;
        node = get_token(token_struct, *tok_pos);
    }

    return val;
}

tree_node_t* get_P(token_t* token_struct, int* tok_pos)
{
    tree_node_t* node = get_token(token_struct, *tok_pos);
    if (node -> type == NODE_KEY && node -> data.key_words == T_LPAREN)
    {
        (*tok_pos)++;
        tree_node_t* val = get_E(token_struct, tok_pos);
        node = get_token(token_struct, *tok_pos);
        assert(node -> type == NODE_KEY && node -> data.key_words == T_RPAREN);
        (*tok_pos)++;
        return val;
    }
    else if (node -> type == NODE_KEY && node -> data.key_words == T_CALL)
        return get_CALL(token_struct, tok_pos);
    else if (node -> type == NODE_CONST)
        return get_N(token_struct, tok_pos);
    else if (node -> type == NODE_ID)
        return get_V(token_struct, tok_pos);
    else return NULL;
}

tree_node_t* get_V(token_t* token_struct, int* tok_pos)
{
    tree_node_t* node = get_token(token_struct, *tok_pos);

    int table_pos = get_name(node -> data.token_id, name_table);
    if (table_pos == -1)
    {
        table_pos = (int)name_table -> size;
        (name_table -> name_array)[table_pos].data = node -> data.token_id;
        name_table -> size++;
    }
    else if (table_pos == -2) return NULL;

    node -> data.words = table_pos;

    tree_node_t* previous_node = get_token(token_struct, *tok_pos - 1);
    if (previous_node -> type == NODE_KEY &&
       (previous_node -> data.key_words == T_CALL || previous_node -> data.key_words == T_FUNC))
    {
        node -> type = NODE_FUNC;
        (name_table -> name_array)[table_pos].type = NODE_FUNC;
    }
    else
    {
        node -> type = NODE_VAR;
        (name_table -> name_array)[table_pos].type = NODE_VAR;
    }

    (*tok_pos)++;

    return node;
}

int get_name(const char* data, name_table_t* name_table)
{
    lang_error_t error_status = T_OK;

    error_status = check_name_size(name_table);
    if (error_status) return -2;

    for (int i = 0; i < name_table -> size; i++)
    {
        if (strcmp(data, (name_table -> name_array)[i].data) == 0)
            return i;
    }
    return -1;
}

tree_node_t* new_node(node_type_e type, node_data data, tree_node_t* left_node, tree_node_t* right_node)
{
    tree_node_t* new_node = (tree_node_t*)calloc(1, sizeof(tree_node_t));
    if (new_node == NULL)
        return NULL;

    new_node -> left_node = left_node;
    new_node -> right_node = right_node;
    new_node -> type = type;
    new_node -> data = data;

    return new_node;
}
