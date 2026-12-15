#include "../../error_codes.h"
#include "../../tree.h"

lang_error_t tree_traversal(tree_node_t* current_node);
lang_error_t const_folding(tree_node_t* current_node, size_t* changes);
lang_error_t fold_node(tree_node_t* current_node, tree_node_t* removable, tree_node_t* tight_up, size_t* changes);
lang_error_t remove_unnecessary(tree_node_t* current_node, size_t* changes);
lang_error_t calc_current_node(tree_node_t* current_node);
lang_error_t change_cur_node(tree_node_t* current_node, tree_elem_t result);
lang_error_t get_operands(tree_node_t* current_node, tree_elem_t* operand_1, tree_elem_t* operand_2);
tree_elem_t tree_add(tree_elem_t operand_1, tree_elem_t operand_2);
tree_elem_t tree_subt(tree_elem_t operand_1, tree_elem_t operand_2);
tree_elem_t tree_div(tree_elem_t operand_1, tree_elem_t operand_2);
tree_elem_t tree_mult(tree_elem_t operand_1, tree_elem_t operand_2);

#define _R current_node -> right_node
#define _L current_node -> left_node
#define _REMOVE(arg_1, arg_2) fold_node(current_node, arg_1, arg_2, changes)
#define _CHECK(arg_1, arg_2, arg_3) (current_node -> data).key_words == arg_1 && CHECK_EQUAL((arg_3 -> data).digit, arg_2)
#define _TYPE(arg_1) arg_1 -> type
#define _C_N ((_TYPE(_L) == NODE_CONST) ? _L  : _R)
#define _O_N ((_TYPE(_L) == NODE_CONST) ? _R : _L)
#define _CHANGE_DATA(arg_1, arg_2) (arg_1 -> data).digit = arg_2

inline tree_elem_t (*function_array[])(tree_elem_t operand_1, tree_elem_t operand_2) =
{
    &tree_add,
    &tree_subt,
    &tree_div,
    &tree_mult
};
