#include <stdio.h> 
#include <stdlib.h> 
#include <assert.h> 
#include "set.h" 

set_t* create_set(int r_element) 
{
    set_t* p_set = (set_t*)xcalloc(1, sizeof(set_t)); 
    p_set->p_vec = NULL; 
    s = push_back(p_set, r_element); 
    assert(s == SUCCESS); 
    p_set->representative_element = r_element; 
    return (p_set); 
} 

status_t push_back(set_t* p_set, data_t element) 
{
    p_set->nr_elements += 1; 
    p_set->p_vec = (data_t*)realloc(p_set
} 

