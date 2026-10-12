#include "set.h" 

set_t* create_set(set_t* p_set) 
{
    return create_list(); 
} 

status_t add(set_t* p_set, data_t new_element) 
{
    node_t* e_node = search_node(p_set, new_element); 
    if(e_node) 
        return (SET_DATA_EXISTS); 
    return insert_end(p_set, new_element); 
} 

status_t drop(set_t* p_set, data_t existing_data) 
{
    return remove_data(p_set, existing_data); 
} 

status_t destroy_set(set_t** pp_set) 
{
    return destroy_list(pp_set); 
} 
