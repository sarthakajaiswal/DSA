#ifndef _LIST_H 
#define _LIST_H 

#include<stdio.h> 
#include<stdlib.h> 

#define SUCCESS 1 
#define LIST_DATA_NOT_FOUND -1 
#define LIST_EMPTY          -2 

typedef struct node node_t; 
typedef node_t list_t; 
typedef int data_t; 
typedef int status_t; 

struct node 
{
    data_t data; 
    struct node* prev; 
    struct node* next; 
}; 

list_t* create_list(void); 
status_t insert_start(list_t* p_list, data_t data); 
status_t insert_end(list_t* p_list, data_t data); 
status_t insert_before(list_t* p_list, data_t existing_data, data_t new_data); 
status_t insert_after(list_t* p_list, data_t existing_data, data_t new_data); 
status_t destroy_list(list_t** pp_list); 

status_t remove_data(list_t* p_list, data_t r_data); 

// list auxialliary functions 
void generic_insert(node_t* beg, node_t* mid, node_t* end); 
void generic_delete(node_t* p_delete_node); 
node_t* search_node(node_t* p_list, data_t data); 
node_t* get_node(data_t data); 

// auxilliary functions 
void* xcalloc(size_t number_of_elements, size_t size_per_element); 

#endif // _LIST_H 
