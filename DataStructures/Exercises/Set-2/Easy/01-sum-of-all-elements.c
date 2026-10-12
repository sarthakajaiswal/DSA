#include "..\sll.h"  

void test_1(void); 
void test_2(void); 
void test_3(void); 

int main(void) 
{
    test_1(); 
    test_2(); 
    test_3();
    
    return (0); 
}

void test_1(void) // normal case 
{
    list_t* p_list = NULL; 

    p_list = create_list(); 
    insert_end(p_list, 4); 
    insert_end(p_list, 7); 
    insert_end(p_list, 2); 
    insert_end(p_list, 9); 

    int sum = get_sum(p_list); 
    printf("test1(): sum = %d\n", sum); 

    destroy_list(&p_list); 
} 

void test_2(void) // empty list 
{
    list_t* p_list = NULL; 
    p_list = create_list(); 

    int sum = get_sum(p_list); 
    printf("test2(): sum = %d\n", sum); 

    destroy_list(&p_list); 
} 

void test_3(void) // list with all zero elements 
{
    list_t* p_list = NULL; 

    p_list = create_list(); 
    insert_end(p_list, 0); 
    insert_end(p_list, 0); 
    insert_end(p_list, 0); 
    insert_end(p_list, 0); 

    int sum = get_sum(p_list); 
    printf("test3(): sum = %d\n", sum); 

    destroy_list(&p_list); 
} 

data_t get_sum(list_t* p_list) 
{
    node_t* run = NULL; 
    data_t sum = 0; 

    run = p_list->next; 
    while(run != NULL) 
    {
        sum = sum + run->data; 
        run = run->next; 
    } 

    return (sum); 
} 
