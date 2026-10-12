#ifndef _VECTOR_HPP 
#define _VECTOR_HPP 

#include <stdio.h> 
#include <stdlib.h> 
#include <stdint.h> 

typedef long long           ssize_t; 
typedef int                 data_t; 
typedef enum ReturnValue    status_t;

#define VECTOR_MAX_SIZE ((size_t)PTRDIFF_MAX / sizeof(data_t)) 

enum ReturnValue 
{
    VECTOR_DATA_NOT_FOUND = -1, 
    INDEX_OUT_OF_BOUND = -2, 
    VECTOR_EMPTY = -3,
    INVALID_VECTOR = -4, 
    VECTOR_FULL = -5, 

    SUCCESS = 0, 
    
    TRUE = 1, 
    FALSE = 0, 
}; 

struct Vector 
{
    int* arr; 
    ssize_t size; 
}; 

// creation 
struct Vector* create_vector(size_t length); 

// data addition 
status_t insert_start(struct Vector* p_vec, int new_data); 
status_t insert_end(struct Vector* p_vec, int new_data); 
status_t insert_at_index(struct Vector* p_vec, ssize_t index, int new_data); 

// data deletion 
status_t remove_start(struct Vector* p_vec); 
status_t remove_end(struct Vector* p_vec); 
status_t remove_index(struct Vector* p_vec, ssize_t r_index); 

// miscelleneous 
void sort_vector(struct Vector* p_vec); 
status_t is_vector_empty(const struct Vector* p_vec); 
ssize_t get_vector_size(const struct Vector* p_vec); 
ssize_t find_data_in_vector(const struct Vector* p_vec, data_t f_data); 
void show_vector(const struct Vector* p_vec, const char* msg); 

// destruction 
void destroy_vector(struct Vector** pp_vec); 

#endif /* _VECTOR_HPP */


