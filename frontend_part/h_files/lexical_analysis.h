#pragma once
#include "../../error_codes.h"

lang_error_t lexical_analysis(token_t* token_struct, char* code_buffer);
void t_const(token_t* token_struct, char* code_buffer, size_t* buf_pos);
void skip_comment(char* code_buffer, size_t* buf_pos);
void t_name(token_t* token_struct, char* code_buffer, size_t* buf_pos);
void t_term(key_words_e code, size_t* buf_pos, token_t* token_struct);

inline const char allowed[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_"
                              "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯабвгдеёжзийклмнопрстуфхцчшщъыьэюя";

const int INCREMENT = 2;
