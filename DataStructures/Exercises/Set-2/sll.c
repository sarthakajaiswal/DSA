#include "sll.h" 

/* Server of linked list */
/* Interface functions declarations */
/* List creation function */
struct node* create_list(void)
{
    struct node* head_node = NULL; 

    head_node = (struct node*)malloc(sizeof(struct node)); 
    if(NULL == head_node)
    {
        puts("out of memory"); 
        exit(EXIT_FAILURE); 
    }

    head_node->data = 0; 
    head_node->next = NULL; 

    return (head_node); 
}

/* Data addition functions */
int insert_start(struct node* p_list, int new_data)
{
    struct node* new_node = NULL; 

    new_node = (struct node*)malloc(sizeof(struct node)); 
    if(NULL == new_node)
    {
        puts("out of memory"); 
        exit(EXIT_FAILURE); 
    }

    new_node->data = new_data;
    new_node->next = p_list->next; 
    p_list->next = new_node; 

    return (SUCCESS);
}

int insert_end(struct node* p_list, int new_data)
{
    struct node* run = NULL; 
    struct node* new_node = NULL; 

    // Step 1: Allocate and initialize new node
    new_node = (struct node*)malloc(sizeof(struct node)); 
    if(NULL == new_node)
    {
        puts("out of memory"); 
        exit(EXIT_FAILURE); 
    }

    new_node->data = new_data; 
    new_node->next = NULL; 

    // Step 2: Locate the last node 
    run = p_list; 
    while(run->next != NULL)
    {
        run = run->next; 
    }

    // Step 3: Append the new node at the last position 
    run->next = new_node; 

    return (SUCCESS); 
}

int insert_after(struct node* p_list, int existing_data, int new_data)
{
    struct node* existing_node = NULL; 
    struct node* new_node = NULL;
    struct node* run = NULL; 

    // Step 1: Search for the node containing the first occurrence of the existing data 
    run = p_list->next; 
    while(run != NULL)
    {
        if(run->data == existing_data)
        {
            break; 
        }
        run = run->next; 
    }

    // If existing data is not found then return error as such 
    if(NULL == run)
        return (LIST_DATA_NOT_FOUND); 

    
    // Step 2: Allocate and initialize new node 
    existing_node = run; 
    new_node = (struct node*)malloc(sizeof(struct node)); 
    if(NULL == new_node)
    {
        puts("out of memory"); 
        exit(EXIT_FAILURE); 
    }

    new_node->data = new_data; 
    
    // Step 3: Insert the new node at its appropriate position 
    new_node->next = existing_node->next; 
    existing_node->next = new_node; 
    
    return (SUCCESS); 
}

int insert_before(struct node* p_list, int existing_data, int new_data)
{
    struct node* run = NULL; 
    struct node* run_previous = NULL; 
    struct node* new_node = NULL; 

    // Step 1:  Search for the first occurrence of the existing data 
    //          maintaining the back pointer 
    run_previous = p_list; 
    run = p_list->next; 
    while(run != NULL)
    {
        if(run->data == existing_data)
        {
            break; 
        }

        run_previous = run; 
        run = run->next; 
    }

    //  if the existing data is not found throughout the list then return an error 
    //  saying as such 
    if(run == NULL)
        return (LIST_DATA_NOT_FOUND); 

    //  Step 2: Allocate and initialize the new node 
    new_node = (struct node*)malloc(sizeof(struct node)); 
    if(NULL == new_node)
    {
        puts("out of memory"); 
        exit(EXIT_FAILURE); 
    }

    new_node->data = new_data; 
    //  Step 3: Insert the new node at the appropriate position 
    new_node->next = run; 
    run_previous->next = new_node; 

    return (SUCCESS); 
}

/* Get functions */
int get_start(struct node* p_list, int* p_start_data)
{
    if(p_list->next == NULL)
        return (LIST_EMPTY); 

    *p_start_data = p_list->next->data; 
    
    return (SUCCESS); 
}

int get_end(struct node* p_list, int* p_end_data)
{
    struct node* run = NULL; 

    if(p_list->next == NULL)
        return (LIST_EMPTY); 

    run = p_list->next; 
    while(run->next != NULL)
    {
        run = run->next; 
    }

    *p_end_data = run->data; 

    return (SUCCESS); 
}

/* Pop Functions */
int pop_start(struct node* p_list, int* p_start_data)
{
    struct node* delete_previous = NULL; 
    struct node* delete_node = NULL; 
    struct node* delete_next = NULL; 

    if(p_list->next == NULL)
        return (LIST_EMPTY); 

    *p_start_data = p_list->next->data; 

    delete_previous = p_list; 
    delete_node = p_list->next; 
    delete_next = p_list->next->next; 

    delete_previous->next = delete_next; 
    
    free(delete_node); 
    delete_node = NULL; 

    return (SUCCESS); 
}

int pop_end(struct node* p_list, int* p_end_data)
{
    struct node* run = NULL; 
    struct node* run_previous = NULL; 

    if(p_list->next == NULL)
        return (LIST_EMPTY); 

    run_previous = p_list; 
    run = p_list->next; 
    while(run->next != NULL)
    {
        run_previous = run; 
        run = run->next; 
    }

    *p_end_data = run->data; 

    free(run); 
    run = NULL; 
    run_previous->next = NULL; 

    return (SUCCESS); 
}

/* Remove functions */
int remove_start(struct node* p_list)
{
    struct node* delete_previous = NULL; 
    struct node* delete_node = NULL; 
    struct node* delete_next = NULL; 

    if(p_list->next == NULL)
        return (LIST_EMPTY); 

    delete_previous = p_list; 
    delete_node = p_list->next; 
    delete_next = p_list->next->next; 

    delete_previous->next = delete_next; 
    
    free(delete_node); 
    delete_node = NULL; 

    return (SUCCESS); 
}

int remove_end(struct node* p_list)
{
    struct node* run = NULL; 
    struct node* run_previous = NULL; 

    if(p_list->next == NULL)
        return (LIST_EMPTY); 

    run_previous = p_list; 
    run = p_list->next; 
    while(run->next != NULL)
    {
        run_previous = run; 
        run = run->next; 
    }

    free(run); 
    run = NULL; 
    run_previous->next = NULL; 

    return (SUCCESS); 
}

int remove_data(struct node* p_list, int r_data)
{
    struct node* run = NULL; 
    struct node* run_previous = NULL; 

    run_previous = p_list; 
    run = p_list->next; 
    while(run != NULL)
    {
        if(run->data == r_data)
            break; 
        
        run_previous = run; 
        run = run->next; 
    }

    if(run == NULL)
        return (LIST_DATA_NOT_FOUND); 

    run_previous->next = run->next; 
    free(run); 
    run = NULL; 

    return (SUCCESS); 
}

/* Miscallaneous functions */
int find(struct node* p_list, int f_data)
{
    struct node* run = NULL; 

    run = p_list->next; 
    while(run != NULL)
    {
        if(run->data == f_data)
            return (TRUE); 
        run = run->next; 
    }

    return (FALSE); 
}

int get_list_length(struct node* p_list)
{
    int len = 0; 
    struct node* run = NULL; 

    run = p_list->next; 
    while(run != NULL)
    {
        len = len + 1; 
        run = run->next; 
    }

    return (len); 
}

int is_list_empty(struct node* p_list)
{
    if (p_list->next == NULL) 
        return (TRUE); 
    return (FALSE); 
}

void show_list(struct node* p_list, const char* msg)
{
    struct node* run = NULL; 

    if(msg != NULL)
        puts(msg); 

    printf("[START]->"); 
    run = p_list->next; 
    while(run != NULL)
    {
        printf("[%d]->", run->data); 
        run = run->next; 
    }
    printf("[END]\n"); 
}

status_t get_min(list_t* p_list, data_t* p_min_data) 
{
    node_t* p_run = NULL; 
    data_t min; 

    if(is_list_empty(p_list) == TRUE) 
        return (LIST_EMPTY); 

    min = p_list->next->data; 
    p_run = p_list->next->next; 
    while(p_run != NULL) 
    {
        if(p_run->data < min) 
            min = p_run->data; 
        p_run = p_run->next; 
    } 

    *p_min_data = min; 

    return (SUCCESS); 
} 

len_t count_even(list_t* p_list)
{
    node_t* p_run = NULL; 
    len_t count = 0; 

    p_run = p_list->next; 
    while(p_run != NULL) 
    {
        if(p_run->data%2 == 0) 
            count += 1; 
        p_run = p_run->next; 
    } 

    return (count); 
}

len_t count_odd(list_t* p_list)
{
    node_t* p_run = NULL; 
    len_t count = 0; 

    p_run = p_list->next; 
    while(p_run != NULL) 
    {
        if(p_run->data%2 != 0) 
            count += 1; 
        p_run = p_run->next; 
    } 

    return (count); 
}

status_t get_data_at_index(list_t* p_list, len_t index, data_t* p_data)
{
    node_t* p_run = NULL; 

    p_run = p_list->next; 
    while(p_run != NULL) 
    {
        if(index == 0)
        { 
            *p_data = p_run->data; 
            return (SUCCESS); 
        } 
        
        index -= 1; 
        p_run = p_run->next; 
    } 

    return (LIST_DATA_NOT_FOUND); 
} 

/* List destruction function */
int destroy_list(struct node** pp_list)
{
    struct node* run = NULL; 
    struct node* run_next = NULL; 
    struct node* p_list = NULL; 

    p_list = *pp_list; 
    run = p_list;  
    while(run != NULL)
    {
        run_next = run->next;
        free(run); 
        run = run_next; 
    }
    *pp_list = NULL; 
    
    return (SUCCESS); 
}
