#ifndef _DCDS_HPP 
#define _DCDS_HPP 

#include "set.h" 

typedef struct dcds dcds_t; 
typedef long ssize_t; 

struct dcds 
{
    set_t** pp_set; 
    ssize_t N; 
}; 

dcds_t* create_dcds(void); 
status_t add_set(dcds_t* p_set, data_t first_data); 
status_t destroy_dcds(dcds_t** pp_dcds); 

#endif // _DCDS_HPP 
