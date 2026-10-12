#include "..\sll.h"

void test_1(void); 
void test_2(void); 

int main(void) 
{
    test_1(); 
    test_2(); 
    printf("Testing completed successfully\n"); 

    return (0); 
}

void test_1(void) // normal case 
{
    // code 
    list_t* p_list = NULL; 
    data_t data; 
    len_t index; 

    p_list = create_list(); 
    insert_end(p_list, 45); 
    insert_end(p_list, 12); 
    insert_end(p_list, 78); 
    insert_end(p_list, 34); 
    
    show_list(p_list, "test1():"); 
    index = 2; 
    assert(get_data_at_index(p_list, index, &data) == SUCCESS);  
    printf("test1(): data at index %d is %d\n", index, data); 

    destroy_list(&p_list); 
} 

void test_2(void) // empty list 
{
    // code 
    list_t* p_list = NULL; 
    data_t data; 
    len_t index; 
    
    p_list = create_list(); 
    
    show_list(p_list, "test2():"); 
    index = 0; 
    assert(get_data_at_index(p_list, index, &data) == LIST_DATA_NOT_FOUND);
    printf("data not found at index = %d\n", index); 

    destroy_list(&p_list); 
} 


