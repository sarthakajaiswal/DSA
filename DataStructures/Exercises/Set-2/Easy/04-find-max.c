#include "..\sll.h"

void test_1(void); 
void test_2(void); 
void test_3(void); 
void test_4(void); 

int main(void) 
{
    test_1(); 
    test_2(); 
    test_3(); 
    test_4(); 

    return (0); 
}

void test_1(void) // normal case 
{
    // function declarations 
    status_t get_max(list_t* p_list, data_t* p_max); 

    // code 
    list_t* p_list = NULL; 

    p_list = create_list(); 
    insert_end(p_list, 45); 
    insert_end(p_list, 12); 
    insert_end(p_list, 78); 
    insert_end(p_list, 34); 

    int count = get_max(p_list, 8); 
    printf("test1(): count = %d\n", count); 

    destroy_list(&p_list); 
} 

void test_2(void) // empty list 
{
    // function declarations 
    status_t get_max(list_t* p_list, data_t* p_max); 

    // code 
    list_t* p_list = NULL; 
    p_list = create_list(); 

    int count = get_max(p_list, 10); 
    printf("test2(): count = %d\n", count); 

    destroy_list(&p_list); 
} 

void test_3(void) // list with no element greater than x 
{
    // function declarations 
    status_t get_max(list_t* p_list, data_t* p_max); 

    // code 
    list_t* p_list = NULL; 

    p_list = create_list(); 
    insert_end(p_list, -10); 
    insert_end(p_list, 0); 
    insert_end(p_list, 1); 
    insert_end(p_list, -3); 

    int count = get_max(p_list, 1); 
    printf("test3(): count = %d\n", count); 

    destroy_list(&p_list); 
} 

void test_4(void) // with all elements greater than x 
{
    // function declarations 
    status_t get_max(list_t* p_list, data_t* p_max); 

    // code 
    list_t* p_list = NULL; 

    p_list = create_list(); 
    insert_end(p_list, 10); 
    insert_end(p_list, 20); 
    insert_end(p_list, 30); 
    insert_end(p_list, 40); 

    int count = get_max(p_list, 9); 
    printf("test4(): count = %d\n", count); 

    destroy_list(&p_list); 
} 

status_t get_max(list_t* p_list, data_t* p_max) 
{
    node_t* run = NULL; 
    data_t max = 0; 

    if(is_list_empty(p_list) == TRUE) 
        return (LIST_EMPTY); 

    max = p_list->next->data; 
    run = p_list->next; 
    while(run != NULL) 
    {
        if(run->data > max) 
            max = run->data; 
        run = run->next; 
    } 

    return (max); 
} 
