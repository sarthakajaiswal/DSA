#ifndef _SET_H 
#define _SET_H 

#include <stdio.h> 
#include <stdlib.h> 
#include "list.h" 

#define SET_DATA_NOT_FOUND  LIST_DATA_NOT_FOUND 
#define SET_DATA_EXISTS     -3 

typedef list_t set_t; 

set_t* create_set(set_t* p_set); 
status_t add(set_t* p_set, data_t new_element); 
status_t drop(set_t* p_set, data_t existing_data); 
status_t destroy_set(set_t** pp_set); 

#endif 
