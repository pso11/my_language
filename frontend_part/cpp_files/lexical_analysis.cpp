//доп проход для двух слов в языке

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>

#include "../../tree.h"
#include "../h_files/get_tree.h"
#include "../h_files/lexical_analysis.h"

lang_error_t lexical_analysis(token_t* token_struct, char* code_buffer)
{
    lang_error_t error_status = T_OK;

    for (size_t buf_pos = 0; code_buffer[buf_pos] != '\0';)
    {
        unsigned char c = (unsigned char)code_buffer[buf_pos];

        if (c == ' ' || c == '\n') buf_pos++;
        else if (c == ';')   skip_comment(code_buffer, &buf_pos);
        else if (isdigit(c)) t_const(token_struct, code_buffer, &buf_pos);
        else if (c == ')')   t_term(T_RPAREN, &buf_pos, token_struct);
        else if (c == '(')   t_term(T_LPAREN, &buf_pos, token_struct);
        else if (c == '}')   t_term(T_RBRACE, &buf_pos, token_struct);
        else if (c == '{')   t_term(T_LBRACE, &buf_pos, token_struct);
        else if (c == ',')   t_term(T_COMMA,  &buf_pos, token_struct);
        else if (c == '$')   t_term(T_DOLLAR, &buf_pos, token_struct);
        else if (strchr(allowed, c)) t_name(token_struct, code_buffer, &buf_pos);
    }

    return error_status;
}

void t_term(key_words_e code, size_t* buf_pos, token_t* token_struct)
{
    tree_node_t* last_token = get_token(token_struct, token_struct -> size);
    last_token -> type       = NODE_KEY;
    last_token -> data.key_words = code;
    token_struct -> size++;
    (*buf_pos)++;
}

void t_const(token_t* token_struct, char* code_buffer, size_t* buf_pos)
{
    tree_elem_t var = 0; int temp = 0;
    sscanf(code_buffer + *buf_pos, "%" TREE_SPECIFICATOR "%n", &var, &temp);
    *buf_pos += temp;

    tree_node_t* last_token = get_token(token_struct, token_struct -> size);
    last_token -> type       = NODE_CONST;
    last_token -> data.digit = var;

    token_struct -> size++;
}

void skip_comment(char* code_buffer, size_t* buf_pos) //комментарии не переносятся, начинаются с ; и заканчиваются \n
{
    while (code_buffer[*buf_pos] != '\0' && code_buffer[*buf_pos] != '\n')
        (*buf_pos)++;

    if (code_buffer[*buf_pos] == '\n')
        (*buf_pos)++;
}

void t_name(token_t* token_struct, char* code_buffer, size_t* buf_pos)
{
    size_t word_len = strspn(code_buffer + *buf_pos, allowed);
    char* buffer = (char*)calloc(word_len + 1, sizeof(char));
    memcpy(buffer, code_buffer + *buf_pos, word_len);
    buffer[word_len] = '\0';
    *buf_pos += word_len;

    tree_node_t* last_token = get_token(token_struct, token_struct -> size);
    for (size_t i = 0; i < sizeof(key_words_array) / sizeof(key_words_array[0]); i++)
    {
        if (strcmp(buffer, key_words_array[i].data) == 0)
        {
            last_token -> type = NODE_KEY;
            last_token -> data.key_words = key_words_array[i].type;
            token_struct -> size++;
            free(buffer);
            return;
        }
    }

    last_token -> type = NODE_ID;
    last_token -> data.token_id = buffer;
    token_struct -> size++;
}


