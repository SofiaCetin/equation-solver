#include "mystr.h"
#include "error.h"
#include <stdlib.h>

const char NUMBERS[] = ".0123456789";
const char ALPHABET[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char OPERANDS[] = "+-*/=";

int count_char(const char* s, char c){
    if (s == NULL){
        ERROR("NULL value");
    }
    int res = 0;
    while(*s != '\0'){
        if (*s == c){
            res++;
        }
        s++;
    }
    return res;
}

int any_c_in(const char* str, const char* input){
    if (str == NULL || input == NULL){
        ERROR("NULL value");
    }
    size_t i;
    size_t len = str_len(str);
    while(*input != '\0'){
        for(i = 0; i < len; i++){
            if (str[i] == *input){
                return 1;
            }
        }
        input++;
    }
    return 0;
}


size_t str_len(const char* s){
    if (s == NULL){
        ERROR("NULL value");
    }
    size_t i;
    for (i = 0; s[i] != '\0'; i++)
        ;
    return i;
}

char* cons_c(char* dest, const char c){
    // Adds c at the start of dest
    if (dest == NULL){
        ERROR("NULL value");
    }

    size_t len = str_len(dest);
    char* res = realloc(dest, len + 2);
    if (res == NULL){
        ERROR("malloc: Failed to create a new string.");
    }

    for (size_t i = len + 1; i > 0; i--){
        res[i] = res[i - 1];
    }

    res[0] = c;
    return res;
}

char* cons_str(char* dest, const char* input){
    // Condition: dest != input
    // Adds input at the start of dest
    if (dest == NULL || input == NULL){
        ERROR("NULL value");
    }

    size_t len_dest = str_len(dest);
    size_t len_input = str_len(input);

    char* res = realloc(dest, len_dest + len_input + 1);
    if (res == NULL){
        ERROR("realloc: New value is NULL.");
    }
    for (size_t j = len_dest + len_input + 1; j > len_input; j--) {
        res[j - 1] = res[j - len_input - 1];
    }
    for (size_t i = 0; i < len_input; i++){
        res[i] = input[i];
    }
    return res;
}

char* append_c(char* dest, const char c){
    // Adds c at the end of dest
    if (dest == NULL){
        ERROR("NULL value");
    }
    size_t len = str_len(dest);

    char* res = realloc(dest, len + 2);
    if (res == NULL){
        ERROR("realloc: New value is NULL.");
    }
    res[len] = c;
    res[len + 1] = '\0';

    return res;
}

char* append_str(char* dest, const char* input){
    // Adds input at the end of dest
    if (dest == NULL || input == NULL){
        ERROR("NULL value");
    }

    size_t len = str_len(dest);
    size_t final_len = len + str_len(input);
    size_t i = len;

    char* res = realloc(dest, len + str_len(input) + 1);
    if (res == NULL){
        ERROR("realloc: New value is NULL");
    }
    for (; i <= final_len; i++, input++){
        res[i] = *input;
    }
    return res;
}

char* str_remove(char* dest, size_t pos){
    // Remove the char at the pos
    if (dest == NULL || pos >= str_len(dest)){
        ERROR("NULL value");
    }
    for (; pos < str_len(dest); pos++){
        dest[pos] = dest[pos + 1];
    }
    char* res = realloc(dest, str_len(dest) + 1);
    if (res == NULL){
        ERROR("realloc: New value is NULL");
    }

    return res;
}

char* strip(const char* str){
    // Removes every space
    if (str == NULL)
        ERROR("NULL value");

    int len = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] != ' ')
            len++;
    }

    char* res = malloc(len + 1);
    if (res == NULL)
        ERROR("malloc: Failed to create a new string.");

    int j = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] != ' '){
            res[j] = str[i];
            j++;
        }
    }

    res[j] = '\0';
    return res;
}

char* char_to_str(char c){
    char* res = malloc(2 * sizeof(char));
    if (res == NULL){
        ERROR("malloc: Failed to create a new string.");
    }

    res[0] = c;
    res[1] = '\0';

    return res;
}

int str_ends_with(const char* str, const char* input){
    // Checks if str ends with input
    if (str == NULL || input == NULL || str_len(str) < str_len(input)){
        ERROR("INPUT is greater than STR.");
    }

    size_t string_len = str_len(str);
    size_t input_len = str_len(input);
    size_t i = string_len - input_len;
    size_t j = 0;
    for (; i < string_len; i++, j++){
        if (*(str + i) != *(input + j)){
            return 0;
        }
    }

    return 1;
}

char* remove_end_of_str(char* str, const char* input){
    // Condition: input is at the end of str
    // Remove input from str
    if (str == NULL || input == NULL){
        ERROR("NULL value");
    }

    if (str_ends_with(str, input) != 1){
        ERROR("STR does not end with INPUT");
    }
        
    size_t i = str_len(str) - str_len(input);
    str[i] = '\0';
    char* res = realloc(str, str_len(str) + 1);
    if (res == NULL){
        ERROR("realloc: New value is NULL");
    }

    return res;
}


char* get_end_of_str(const char* str, const char* input){
    // Get end of str
    if (str == NULL || input == NULL){
        ERROR("NULL value");
    }

    if (!str_ends_with(str, input)){
        ERROR("STR does not end with INPUT.");
    }

    char* res = malloc((str_len(input) + 1) * sizeof(char));
    if (res == NULL){
        ERROR("malloc: Failed to create a new string.");
    }

    size_t j = 0;
    size_t i = str_len(str) - str_len(input);
    for (; i <= str_len(str); i++){
        res[j] = str[i];
        j++;
    }

    return res;
}

int str_cmp(const char* a, const char* b){
    // a == b ?
    if (a == NULL || b == NULL){
        ERROR("NULL value");
    }

    if (str_len(a) != str_len(b)){
        return 0;
    }
    for (size_t i = 0; i <= str_len(a); i++){
        if (*(a + i) != *(b + i)){
            return 0;
        }
    }
    return 1;
}

int hasOneEqualSymbol(char* str){
    if (str == NULL){
        ERROR("NULL value");
    }
    return count_char(str, '=') == 1;
}

char* str_dup(const char* str){
    size_t len_str = str_len(str);

    char* res = malloc((len_str + 1) * sizeof(char));
    if (res == NULL){
        ERROR("malloc: Failed to create string.");
    }

    for (size_t i = 0; i < len_str + 1; i++){
        *(res + i) = *(str + i);
    }

    return res;
}

double string_to_double(char* str){
    if (str == NULL){
        ERROR("NULL string.");
    }

    double sign = 1.0;
    int i = 0;

    if (str[i] == '-') {
        sign = -1.0;
        i++;
    }
    else if (str[i] == '+') {
        i++;
    }

    int start = i;
    double result = 0.0;

    while (str[i] >= '0' && str[i] <= '9') {
        result = result * 10 + (str[i] - '0');
        i++;
    }

    if (str[i] == '.') {
        i++;
        double factor = 0.1;

        while (str[i] >= '0' && str[i] <= '9') {
            result += (str[i] - '0') * factor;
            factor *= 0.1;
            i++;
        }
    }

    if (i == start || str[i] != '\0'){
        ERROR("Invalid number.");
    }
    return sign * result;
}

char* double_to_string(double value){
    char* value_str = malloc(64 * sizeof(char));
    if (value_str == NULL){
        ERROR("NULL string.");
    }
    snprintf(value_str, 64, "%.15g", value);
    return value_str;
}
