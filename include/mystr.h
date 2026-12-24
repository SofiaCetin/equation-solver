#ifndef MYSTR_H_
#define MYSTR_H_

#include <stdio.h>

extern const char NUMBERS[];
extern const char ALPHABET[];
extern const char OPERANDS[];

int count_char(const char* s, char c);
int any_c_in(const char* str, const char* input);
size_t str_len(const char* s);
char* cons_c(char* dest, const char c);
char* cons_str(char* dest, const char* input);
char* append_c(char* dest, const char c);
char* append_str(char* dest, const char* input);
char* str_remove(char* dest, size_t pos);
char* strip(const char* str);
char* char_to_str(char c);
int str_ends_with(const char* str, const char* input);
char* remove_end_of_str(char* str, const char* input);
char* get_end_of_str(const char* str, const char* input);
int str_cmp(const char* a, const char* b);
int hasOneEqualSymbol(char* str);
char* str_dup(const char* str);
double string_to_double(char* value);
char* double_to_string(double value);

#endif
