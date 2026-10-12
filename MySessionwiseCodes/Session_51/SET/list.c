#include "list.h" 

list_t* create_list(void) 
{
    list_t* p_list = NULL; 
    p_list = get_node(-1); 
    p_list->next = p_list; 
    p_list->prev = p_list; 
    return (p_list); 
} 

status_t insert_start(list_t* p_list, data_t new_data) 
{
    generic_insert(p_list, get_node(new_data), p_list->next); 
    return (SUCCESS); 
} 

status_t insert_end(list_t* p_list, data_t new_data) 
{
    generic_insert(p_list->prev, get_node(new_data), p_list); 
    return (SUCCESS); 
} 

status_t insert_after(list_t* p_list, data_t existing_data, data_t new_data) 
{
    node_t* e_node = search_node(p_list, existing_data); 
    if(!e_node) 
        return (LIST_DATA_NOT_FOUND); 
    generic_insert(e_node, get_node(new_data), e_node->next); 
    return (SUCCESS); 
} 

status_t insert_before(list_t* p_list, data_t existing_data, data_t new_data) 
{
    node_t* e_node = search_node(p_list, existing_data); 
    if(e_node == NULL) 
        return (LIST_DATA_NOT_FOUND); 
    generic_insert(e_node->prev, get_node(new_data), e_node); 
    return (SUCCESS); 
} 

status_t remove_data(list_t* p_list, data_t r_data) 
{
    node_t* r_node = search_node(p_list, r_data); 
    if(!r_node) 
        return (LIST_DATA_NOT_FOUND); 
    generic_delete(r_node); 
    return (SUCCESS); 
} 

status_t destroy_list(list_t** pp_list) 
{
    list_t* p_list = *pp_list; 
    node_t* p_run = NULL; 
    node_t* p_run_next = NULL; 

    for(p_run = p_list->next; p_run != p_list; p_run = p_run_next) 
    {
        p_run_next = p_run->next; 
        free(p_run); 
    } 
    free(p_list); 
    *pp_list = NULL; 

    return (SUCCESS); 
} 

// list auxialliary functions 
void generic_insert(node_t* beg, node_t* mid, node_t* end) 
{
    mid->prev = beg; 
    mid->next = end; 
    mid->prev = beg; 
    mid->next = end; 
} 

void generic_delete(node_t* delete_node) 
{
    delete_node->prev->next = delete_node->next; 
    delete_node->next->prev = delete_node->prev; 
    free(delete_node); 
    delete_node = NULL; 
} 

node_t* search_node(list_t* p_list, data_t data) 
{
    node_t* run = p_list->next; 
    while(run != p_list) 
    {
        if(run->data == data) 
            return (run); 
        run = run->next; 
    } 
    return (NULL); 
} 

node_t* get_node(data_t new_data) 
{
    node_t* p_new_node = (node_t*)xmalloc(sizeof(node_t)); 
    p_new_node->data = new_data;    
    return (p_new_node); 
} 

// auxilliary functions 
void* xcalloc(size_t number_of_elements, size_t size_per_element) 
{
    void* ptr = NULL; 

    ptr = calloc(number_of_elements, size_per_element); 
    if(NULL == ptr) 
    {
        fprintf(stderr, "calloc():fatal:error\n"); 
        exit(EXIT_FAILURE); 
    } 
    return (ptr); 
} 

