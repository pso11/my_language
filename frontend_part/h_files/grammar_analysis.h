#include "../../tree.h"
#include "../../error_codes.h"

lang_error_t grammar_analysis(token_t* token_struct, tree_t* tree, name_table_t* name_struct);
tree_node_t* get_G(token_t* token_struct, int* tok_pos);
tree_node_t* get_BLK(token_t* token_struct, int* tok_pos);
tree_node_t* get_OP(token_t* token_struct, int* tok_pos);
tree_node_t* get_IF_WHILE(token_t* token_struct, int* tok_pos);
tree_node_t* get_A(token_t* token_struct, int* tok_pos);
tree_node_t* get_E(token_t* token_struct, int* tok_pos);
tree_node_t* get_N(token_t* token_struct, int* tok_pos);
tree_node_t* get_T(token_t* token_struct, int* tok_pos);
tree_node_t* get_P(token_t* token_struct, int* tok_pos);
tree_node_t* get_V(token_t* token_struct, int* tok_pos);
tree_node_t* get_BODY(token_t* token_struct, int* tok_pos);
tree_node_t* get_ARG(token_t* token_struct, int* tok_pos);
tree_node_t* get_F(token_t* token_struct, int* tok_pos);
tree_node_t* get_CALL(token_t* token_struct, int* tok_pos);
tree_node_t* get_RET(token_t* token_struct, int* tok_pos);
tree_node_t* get_ARG_call(token_t* token_struct, int* tok_pos);

int get_name(const char* data, name_table_t* name_table);
tree_node_t* new_node(node_type_e type, node_data data, tree_node_t* left_node, tree_node_t* right_node);

#define _ADD(arg_1, arg_2)  new_node(NODE_KEY, (node_data){.key_words = T_ADD}, arg_1, arg_2)
#define _MUL(arg_1, arg_2)  new_node(NODE_KEY, (node_data){.key_words = T_MUL}, arg_1, arg_2)
#define _DIV(arg_1, arg_2)  new_node(NODE_KEY, (node_data){.key_words = T_DIV}, arg_1, arg_2)
#define _SUB(arg_1, arg_2)  new_node(NODE_KEY, (node_data){.key_words = T_SUB}, arg_1, arg_2)
#define _SEP(arg_1, arg_2)  new_node(NODE_KEY, (node_data){.key_words = T_SEP}, arg_1, arg_2)
#define _FUNC(arg_1, arg_2) new_node(NODE_KEY, (node_data){.key_words = T_FUNC}, arg_1, arg_2)
#define _ARG(arg_1, arg_2)  new_node(NODE_KEY, (node_data){.key_words = T_COMMA}, arg_1, arg_2)
#define _CALL(arg_1, arg_2) new_node(NODE_KEY, (node_data){.key_words = T_CALL}, arg_1, arg_2)
#define _RET(arg_1, arg_2)  new_node(NODE_KEY, (node_data){.key_words = T_RET}, arg_1, arg_2)

#define _ARG_ST(arg_1, arg_2)  new_node(NODE_KEY, (node_data){.key_words = T_ST_VAR}, arg_1, arg_2)