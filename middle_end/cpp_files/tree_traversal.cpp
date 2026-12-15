#include <stdio.h>
#include <stdlib.h>

#include "..\h_files\tree_traversal.h"
#include "..\h_files\main.h"

lang_error_t tree_traversal(tree_node_t* current_node)
{
    lang_error_t error_status = T_OK;

    size_t changes = 1;
    while (changes > 0)
    {
        changes = 0;
        error_status = const_folding(current_node, &changes);
        if (error_status)
            return error_status;

        error_status = remove_unnecessary(current_node, &changes);
        if (error_status)
            return error_status;
    }

    return error_status;
}

lang_error_t const_folding(tree_node_t* current_node, size_t* changes)
{
    lang_error_t error_status = T_OK;

    if (current_node == NULL)
        return T_NULL_NODE_GIVEN;

    if (_R != NULL)
    {
        error_status = const_folding(_R, changes);
        if (error_status)
            return error_status;
    }

    if (_L != NULL)
    {
        error_status = const_folding(_L, changes);
        if (error_status)
            return error_status;
    }

    if (_TYPE(current_node) == NODE_KEY &&
        _L != NULL && _R != NULL &&
        _TYPE(_L) == NODE_CONST && _TYPE(_R) == NODE_CONST)
    {
        error_status = calc_current_node(current_node);
        if (error_status)
            return error_status;
        if (changes != NULL)
            (*changes)++;
    }

    return error_status;
}

lang_error_t remove_unnecessary(tree_node_t* current_node, size_t* changes)
{
    lang_error_t error_status = T_OK;

    if (current_node == NULL)
        return T_NULL_NODE_GIVEN;

    if (_R != NULL)
    {
        error_status = remove_unnecessary(_R, changes);
        if (error_status)
            return error_status;
    }

    if (_L != NULL)
    {
        error_status = remove_unnecessary(_L, changes);
        if (error_status)
            return error_status;
    }

    if (_TYPE(current_node) == NODE_KEY)
    {
        if (_L != NULL && _R != NULL && (_TYPE(_L) == NODE_CONST || _TYPE(_R) == NODE_CONST))
        {
            if (_CHECK(T_MUL, 1, _C_N))      _REMOVE(_C_N, _O_N);
            else if (_CHECK(T_MUL, 0, _C_N)) _REMOVE(_O_N, _C_N);
            else if (_CHECK(T_ADD, 0, _C_N)) _REMOVE(_C_N, _O_N);
            else if (_CHECK(T_DIV, 1, _C_N) && _C_N == _R) _REMOVE(_C_N, _O_N);
            else if (_CHECK(T_DIV, 0, _C_N) && _C_N == _L) _REMOVE(_O_N, _C_N);
            else if (_CHECK(T_SUB, 0, _C_N) && _C_N == _R) _REMOVE(_C_N, _O_N);
        }
    }

    return error_status;

}

lang_error_t calc_current_node(tree_node_t* current_node)
{
    lang_error_t error_status = T_OK;

    if (current_node == NULL)
        return T_NULL_NODE_GIVEN;

    if ((_L != NULL) && (_TYPE(_L) == NODE_KEY))
    {
        error_status = calc_current_node(_L);
        if (error_status)
            return error_status;
    }

    if ((_R != NULL) && (_TYPE(_R) == NODE_KEY))
    {
        error_status = calc_current_node(_R);
        if (error_status)
            return error_status;
    }

    tree_elem_t operand_1 = POISON;
    tree_elem_t operand_2 = POISON;
    tree_elem_t result = POISON;

    error_status = get_operands(current_node, &operand_1, &operand_2);
    if (error_status)
        return error_status;

    if ((current_node -> data).key_words == T_ADD)
        result = tree_add(operand_1, operand_2);
    else if ((current_node -> data).key_words == T_SUB)
        result = tree_subt(operand_1, operand_2);
    else if ((current_node -> data).key_words == T_MUL)
        result = tree_mult(operand_1, operand_2);
    else if ((current_node -> data).key_words == T_DIV)
        result = tree_div(operand_1, operand_2);

    error_status = change_cur_node(current_node, result);
    if (error_status)
        return error_status;

    return error_status;
}

lang_error_t get_operands(tree_node_t* current_node, tree_elem_t* operand_1, tree_elem_t* operand_2)
{
    lang_error_t error_status = T_OK;

    if (current_node == NULL)
        return T_NULL_NODE_GIVEN;

    *operand_1 = ((_L) -> data).digit;
    *operand_2 = ((_R) -> data).digit;

    return error_status;
}

lang_error_t change_cur_node(tree_node_t* current_node, tree_elem_t result)
{
    lang_error_t error_status = T_OK;

    if (_L)
    {
        free(_L);
        _L = NULL;
    }

    if (_R)
    {
        free(_R);
        _R = NULL;
    }

    _TYPE(current_node) = NODE_CONST;
    (current_node -> data).digit = result;

    return error_status;
}

tree_elem_t tree_add(tree_elem_t operand_1, tree_elem_t operand_2)
{
    return operand_1 + operand_2;
}

tree_elem_t tree_subt(tree_elem_t operand_1, tree_elem_t operand_2)
{
    return operand_1 - operand_2;
}

tree_elem_t tree_div(tree_elem_t operand_1, tree_elem_t operand_2)
{
    return operand_1 / operand_2;
}

tree_elem_t tree_mult(tree_elem_t operand_1, tree_elem_t operand_2)
{
    return operand_1 * operand_2;
}

lang_error_t fold_node(tree_node_t* current_node, tree_node_t* removable, tree_node_t* tight_up, size_t* changes)
{
    lang_error_t error_status = T_OK;

    if (current_node == NULL || removable == NULL || tight_up == NULL)
        return T_NULL_NODE_GIVEN;

    if (changes != NULL)
        (*changes)++;

    if (removable != NULL)
    {
        error_status = tree_delete_all_nodes(removable);
        if (error_status)
            return error_status;
    }

    current_node -> type = tight_up -> type;
    current_node -> data = tight_up -> data;


    current_node -> left_node = tight_up -> left_node;
    current_node -> right_node = tight_up -> right_node;

    free(tight_up);

    return error_status;
}

