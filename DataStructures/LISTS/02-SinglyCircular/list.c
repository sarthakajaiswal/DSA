#include "list.h" 

int nr_frees = 0; 
int nr_mallocs = 0; 

// helpers 
static node_t* get_node(data_t new_data); 
static void generic_insert(node_t* beg, node_t* mid, node_t* end); 
static void generic_delete(node_t* p_prev_node); 
static void* xmalloc(size_t size); 
void xfree(void* ptr); 

// ========================== 
//          CREATION 
// ========================== 
list_t* 
create_list(void) 
{
    list_t* p_new_list = NULL; 

    p_new_list = (list_t*)xmalloc(sizeof(list_t)); 
    p_new_list->data = 0; 
    p_new_list->next = p_new_list; 

    return (p_new_list); 
} 

// ========================== 
//      DATA INSERTION 
// ========================== 
status_t 
insert_start(list_t* p_list, data_t new_data) 
{
    generic_insert(p_list, get_node(new_data), p_list->next); 
    return (SUCCESS); 
} 

status_t 
insert_end(list_t* p_list, data_t new_data) 
{
    node_t* p_run = NULL; 

    for(p_run = p_list; p_run->next != p_list; p_run=p_run->next); 
    generic_insert(p_run, get_node(new_data), p_list); 

    return (SUCCESS); 
} 

status_t 
insert_after(list_t* p_list, data_t existing_data, data_t new_data) 
{
    node_t* p_run = NULL;

    for(p_run = p_list->next; p_run != p_list; p_run=p_run->next) 
        if(p_run->data == existing_data) 
            break; 

    if(p_run == p_list) 
        return (LIST_DATA_NOT_FOUND); 

    generic_insert(p_run, get_node(new_data), p_run->next); 

    return (SUCCESS); 
} 

status_t 
insert_before(list_t* p_list, data_t existing_data, data_t new_data) 
{
    node_t* p_prev_node = NULL; 
    node_t* p_run = NULL; 

    p_prev_node = p_list; 
    for(p_run = p_list->next; p_run != p_list; p_run = p_run->next) 
    {
        if(p_run->data == existing_data) 
            break; 

        p_prev_node = p_run; 
    } 

    if(p_run == p_list) 
        return (LIST_DATA_NOT_FOUND); 

    generic_insert(p_prev_node, get_node(new_data), p_run); 

    return (SUCCESS); 
} 

// ========================== 
//          GETTERS 
// ========================== 
status_t 
get_start(list_t* p_list, data_t* p_start_data) 
{
    if(is_list_empty(p_list)) 
        return (LIST_EMPTY); 
    
    *p_start_data = p_list->next->data; 

    return (SUCCESS); 
} 

status_t 
get_end(list_t* p_list, data_t* p_end_data) 
{
    if(is_list_empty(p_list)) 
        return (LIST_EMPTY); 
    
    node_t* p_end_node = NULL; 
    for(p_end_node = p_list->next; p_end_node->next != p_list; p_end_node = p_end_node->next); 

    *p_end_data = p_end_node->data; 
    
    return (SUCCESS); 
} 

// ========================== 
//      DATA REMOVAL 
// ========================== 
status_t 
remove_start(list_t* p_list) 
{
    if(is_list_empty(p_list)) 
        return (LIST_EMPTY); 

    generic_delete(p_list); 
    return (SUCCESS); 
} 

status_t 
remove_end(list_t* p_list) 
{
    node_t* p_prev_node = NULL; 

    if(is_list_empty(p_list)) 
        return (LIST_EMPTY); 

    p_prev_node = p_list; 
    for(node_t* p_run = p_list->next; p_run->next != p_list; p_run = p_run->next) 
        p_prev_node = p_run; 

    generic_delete(p_prev_node);

    return (SUCCESS); 
} 

status_t 
remove_data(list_t* p_list, data_t r_data) 
{
    node_t* p_prev_node = NULL; 
    node_t* p_delete_node = NULL; 
    node_t* p_run = NULL; 

    p_prev_node = p_list; 
    for(p_run = p_list->next; p_run != p_list; p_run = p_run->next) 
    {
        if(p_run->data == r_data) 
            break; 

        p_prev_node = p_run; 
    } 

    if(p_run == p_list) 
        return (LIST_DATA_NOT_FOUND); 
    
    generic_delete(p_prev_node); 

    return (SUCCESS); 
} 

// ========================== 
//      POP FUNCTIONS 
// ========================== 
status_t 
pop_start(list_t* p_list, data_t* p_popped_data) 
{
    node_t* p_start_node = NULL; 

    if(is_list_empty(p_list)) 
        return (LIST_EMPTY); 

    p_start_node = p_list->next; 
    *p_popped_data = p_start_node->data; 

    generic_delete(p_list);
    
    return (SUCCESS); 
} 

status_t 
pop_end(list_t* p_list, data_t* p_popped_data) 
{
    node_t* p_end_node = NULL; 
    node_t* p_end_prev = NULL; 

    if(is_list_empty(p_list)) 
        return (LIST_EMPTY); 

    p_end_prev = p_list; 
    p_end_node = p_list->next; 
    while(p_end_node->next != p_list) 
    {
        p_end_prev = p_end_node; 
        p_end_node = p_end_node->next; 
    } 

    *p_popped_data = p_end_node->data; 

    generic_delete(p_end_prev); 

    return (SUCCESS); 
} 

// ========================== 
//      MISCALLENEOUS 
// ========================== 
bool 
is_list_empty(list_t* p_list) 
{
    if(p_list->next == p_list) 
        return (TRUE); 
    return (FALSE); 
} 

len_t 
get_list_length(list_t* p_list) 
{
    len_t length = 0; 

    for(node_t* p_run = p_list->next; p_run != p_list; p_run = p_run->next) 
        length += 1; 

    return (length); 
} 

list_t* 
array_to_list(data_t* p_array, len_t N) 
{
    list_t* p_new_list = NULL; 

    p_new_list = create_list(); 
    for(len_t i = 0; i < N; ++i) 
        insert_end(p_new_list, p_array[i]); 
        
    return (p_new_list); 
} 

data_t* 
list_to_array(list_t* p_list, len_t* pN) 
{
    data_t* p_array = NULL; 
    len_t length = 0; 

    length = get_list_length(p_list); 
    if(length <= 0) 
    {
        *pN = 0; 
        return (NULL); 
    } 

    p_array = (data_t*)xmalloc(length * sizeof(data_t)); 

    len_t index = 0; 
    for(node_t* p_run = p_list->next; p_run != p_list; p_run = p_run->next) 
    {
        p_array[index] = p_run->data; 
        index = index + 1; 
    } 

    return (p_array); 
} 

bool 
find(list_t* p_list, data_t f_data)  
{
    node_t* p_run = NULL; 

    for(p_run = p_list->next; p_run != p_list; p_run = p_run->next) 
        if(p_run->data == f_data) 
            return (TRUE); 

    return (FALSE); 
} 

status_t 
clear_list(list_t* p_list) 
{
    node_t* p_run = p_list->next; 
    while(p_run != p_list) 
    {
        node_t* p_run_next = p_run->next; 
        xfree(p_run); 
        p_run = p_run_next; 
    } 

    p_list->next = p_list; 

    return (SUCCESS); 
} 

status_t 
reverse_list(list_t* p_list) 
{
    node_t* p_original_start = NULL; 
    node_t* p_run = NULL; 

    if(p_list->next == p_list || p_list->next->next == p_list) 
        return (SUCCESS); 

    p_original_start = p_list->next; 
    p_run = p_original_start->next; 
    while(p_run != p_list) 
    {
        node_t* p_run_next = p_run->next; 

        // replace p_run between p_list(head_node) and first node  
        p_run->next = p_list->next; 
        p_list->next = p_run; 

        p_run = p_run_next; 
    } 

    p_original_start->next = p_list; 

    return (SUCCESS); 
} 

void 
show_list(list_t* p_list, const char* msg) 
{
    node_t* p_run = NULL; 

    if(msg) 
        puts(msg); 

    printf("[START]->"); 
    for(p_run = p_list->next; p_run != p_list; p_run = p_run->next) 
        printf("[%d]->", p_run->data); 
    puts("[END]"); 
} 

// ================================ 
//      INTERLIST ROUTINES 
// ================================ 

list_t* 
get_reversed_list(list_t* p_list) 
{
    list_t* p_reversed_list = NULL; 

    p_reversed_list = create_list(); 
    
    node_t* p_run = p_list->next; 
    while(p_run != p_list) 
    {
        insert_start(p_reversed_list, p_run->data); 
        p_run = p_run->next; 
    } 

    return (p_reversed_list); 
} 

list_t* 
get_merged_list(list_t* p_list_1, list_t* p_list_2) 
{
    list_t* p_new_list = NULL; 
    node_t* p_run_1 = NULL; 
    node_t* p_run_2 = NULL; 

    p_new_list = create_list(); 

    p_run_1 = p_list_1->next; 
    p_run_2 = p_list_2->next; 

    while(1) 
    {
        if(p_run_1 == p_list_1) 
        {
            while(p_run_2 != p_list_2) 
            {
                insert_end(p_new_list, p_run_2->data); 
                p_run_2 = p_run_2->next; 
            } 
            break; 
        } 
        else if(p_run_2 == p_list_2) 
        {
            while(p_run_1 != p_list_1) 
            {
                insert_end(p_new_list, p_run_1->data); 
                p_run_1 = p_run_1->next; 
            } 
            break; 
        } 

        if(p_run_1->data < p_run_2->data) 
        {
            insert_end(p_new_list, p_run_1->data); 
            p_run_1 = p_run_1->next; 
        }  
        else 
        {
            insert_end(p_new_list, p_run_2->data); 
            p_run_2 = p_run_2->next; 
        }  
    } 

    return (p_new_list); 
} 

status_t 
concat_lists(list_t* p_list_1, list_t** pp_list_2) 
{
    list_t* p_list_2 = *pp_list_2; 

    // get last node of list 1 
    node_t* p_run = p_list_1; 
    while(p_run->next != p_list_1) 
        p_run = p_run->next; 

    node_t* p_last_node = p_run; 
    p_last_node->next = p_list_2->next; 

    // find last node of list2 and assign its next to p_list_1 
    p_run = p_list_2; 
    while(p_run->next != p_list_2) 
        p_run = p_run->next; 
    p_run->next = p_list_1; 

    xfree(p_list_2); // xfree head node of second list 
    *pp_list_2 = NULL; 

    return (SUCCESS); 
} 

list_t* 
get_concated_list(list_t* p_list_1, list_t* p_list_2) 
{
    list_t* p_concated_list = NULL; 
    node_t* p_run = NULL; 

    p_concated_list = create_list(); 

    p_run = p_list_1->next; 
    while(p_run != p_list_1) 
    {
        insert_end(p_concated_list, p_run->data); 
        p_run = p_run->next; 
    } 

    p_run = p_list_2->next; 
    while(p_run != p_list_2) 
    {
        insert_end(p_concated_list, p_run->data); 
        p_run = p_run->next; 
    } 

    return (p_concated_list); 
} 

// ========================== 
//      DESTRUCTION
// ========================== 
status_t 
destroy_list(list_t** pp_list) 
{
    list_t* p_list = NULL; 
    p_list = *pp_list; 
    
    node_t* p_run = p_list->next; 
    while(p_run != p_list) 
    {
        node_t* p_run_next = p_run->next; 
        xfree(p_run); 
        p_run = p_run_next; 
    } 

    xfree(p_list); 

    *pp_list = NULL; 

    return (SUCCESS); 
} 

// ========================== 
//      HELPER ROUTINES 
// ========================== 

node_t* 
get_node(data_t new_data) 
{
    node_t* new_node = NULL; 
    
    new_node = (node_t*)xmalloc(sizeof(node_t)); 
    new_node->data = new_data; 
    new_node->next = NULL; 

    return (new_node); 
} 

void 
generic_insert(node_t* beg, node_t* mid, node_t* end) 
{
    beg->next = mid; 
    mid->next = end; 
} 

void 
generic_delete(node_t* p_prev_node)  
{
    node_t* p_delete_node = p_prev_node->next; 

    p_prev_node->next = p_delete_node->next; 
    xfree(p_delete_node); 
} 

void* 
xmalloc(size_t size) 
{
    void* ptr = NULL; 
    ptr = malloc(size); 
    if(ptr == NULL) 
    {
        fprintf(stderr, "malloc() failed to allocate memory.\nExitting...\n"); 
        exit(EXIT_FAILURE); 
    } 

    nr_mallocs += 1; 

    return (ptr); 
} 

void xfree(void* ptr) 
{
    free(ptr); 
    nr_frees += 1; 
} 
