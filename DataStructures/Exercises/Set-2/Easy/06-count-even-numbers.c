#include "..\sll.h"

void test_1(void); 
void test_2(void); 
void test_3(void); 

int main(void) 
{
    test_1(); 
    test_2(); 
    test_3(); 
    printf("Testing completed successfully\n"); 

    return (0); 
}

void test_1(void) // normal case 
{
    // code 
    list_t* p_list = NULL; 
    data_t minimum; 

    p_list = create_list(); 
    insert_end(p_list, 45); 
    insert_end(p_list, 12); 
    insert_end(p_list, 78); 
    insert_end(p_list, 34); 
    
    show_list(p_list, "test1():"); 
    assert(get_min(p_list, &minimum) == SUCCESS);  
    printf("test1(): minimum = %d\n", minimum); 

    destroy_list(&p_list); 
} 

void test_2(void) // empty list 
{
    // code 
    list_t* p_list = NULL; 
    data_t minimum; 
    
    p_list = create_list(); 
    
    show_list(p_list, "test2():"); 
    assert(get_min(p_list, &minimum) == LIST_EMPTY);
    // printf("test2(): minimum = %d\n", minimum); 

    destroy_list(&p_list); 
} 

void test_3(void) // list with 1 element 
{
    // code 
    list_t* p_list = NULL; 
    data_t minimum; 

    p_list = create_list(); 
    insert_start(p_list, 10); 

    show_list(p_list, "test3():"); 
    assert(get_min(p_list, &minimum) == SUCCESS);
    printf("test3(): minimum = %d\n", minimum); 

    destroy_list(&p_list); 
} 

