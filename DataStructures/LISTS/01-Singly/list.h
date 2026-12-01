#ifndef _LIST_H 
#define _LIST_H 

#include <stdio.h> 
#include <stdlib.h> 

typedef int                 data_t; 
typedef struct Node         node_t; 
typedef node_t              list_t; 
typedef enum retVal         status_t; 
typedef enum BOOL           bool; 
typedef unsigned long long  len_t; 

enum retVal 
{
    INVALID_LIST    = -1, 
    LIST_EMPTY      = -2, 
    LIST_DATA_NOT_FOUND = -3, 

    SUCCESS         = 0, 
}; 

enum BOOL 
{
    TRUE    = 1, 
    FALSE   = 0 
}; 

struct Node 
{
    int data; 
    struct Node* next; 
}; 

// creation 
list_t* create_list(void); 

// data insertion 
status_t insert_start(list_t* p_list, data_t new_data); 
status_t insert_end(list_t* p_list, data_t new_data); 
status_t insert_after(list_t* p_list, data_t existing_data, data_t new_data); 
status_t insert_before(list_t* p_list, data_t existing_data, data_t new_data); 

// getter functions 
status_t get_start(list_t* p_list, data_t* p_start_data); 
status_t get_end(list_t* p_list, data_t* p_end_data); 

// data removal 
status_t remove_start(list_t* p_list); 
status_t remove_end(list_t* p_list); 
status_t remove_data(list_t* p_list, data_t r_data); 

// pop functions 
status_t pop_start(list_t* p_list, data_t* p_popped_data); 
status_t pop_end(list_t* p_list, data_t* p_popped_data); 

// miscalleneous 
bool is_list_empty(list_t* p_list); 
len_t get_list_length(list_t* p_list); 
list_t* array_to_list(data_t* p_array, len_t N); 
data_t* list_to_array(list_t* p_list, len_t* pN); 
bool find(list_t* p_list, data_t f_data);  
status_t clear_list(list_t* p_list); 
status_t reverse_list(list_t* p_list); 
void show_list(list_t* p_list, const char* msg); 

// interlist routines 
list_t* get_reversed_list(list_t* p_list); 
list_t* get_merged_list(list_t* p_list_1, list_t* p_list_2); 
status_t concat_lists(list_t* p_list_1, list_t** pp_list_2); 
list_t* get_concated_list(list_t* p_list_1, list_t* p_list_2); 

// destroy 
status_t 
destroy_list(list_t** pp_list); 

#endif 
