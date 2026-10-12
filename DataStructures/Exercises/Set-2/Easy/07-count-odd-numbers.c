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

    p_list = create_list(); 
    insert_end(p_list, 45); 
    insert_end(p_list, 12); 
    insert_end(p_list, 78); 
    insert_end(p_list, 34); 
    
    show_list(p_list, "test1():"); 
    printf("test1(): odd number count = %d\n", count_odd(p_list)); 

    destroy_list(&p_list); 
} 

void test_2(void) // empty list 
{
    // code 
    list_t* p_list = NULL; 
    data_t minimum; 
    
    p_list = create_list(); 
    
    show_list(p_list, "test2():"); 
    printf("test3(): odd number count = %d\n", count_odd(p_list)); 

    destroy_list(&p_list); 
} 

void test_3(void) // list with 1 element 
{
    // code 
    list_t* p_list = NULL; 
    data_t minimum; 

    p_list = create_list(); 
    insert_start(p_list, -11); 

    show_list(p_list, "test3():"); 
    printf("test3(): odd number count = %d\n", count_odd(p_list)); 

    destroy_list(&p_list); 
} 