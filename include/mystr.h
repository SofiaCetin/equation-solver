#ifndef MYSTR_H_
#define MYSTR_H_

#include <stdio.h>

#define ERROR(msg) do { \
    fprintf(stderr, "[ERROR] %s:%d (%s) : %s\n", \
        __FILE__, __LINE__, __func__, msg); \
    exit(EXIT_FAILURE); \
} while (0)

extern const char NUMBERS[];
extern const char ALPHABET[];
extern const char OPERANDS[];

char* new_empty_str(void);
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
char str_to_char(char* str);
int str_ends_with(const char* str, const char* input);
char* remove_end_of_str(char* str, const char* input);
char* get_end_of_str(char* str, const char* input);
int str_cmp(const char* a, const char* b);
int hasOneEqualSymbol(char* str);

#endif