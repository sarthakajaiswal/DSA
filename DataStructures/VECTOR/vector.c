#include <string.h> 
#include "Vector.h" 

// helper functions 
static void* xmalloc(size_t size); 
static void* xrealloc(void* ptr, size_t size); 

// creation 
struct Vector* create_vector(size_t length) 
{
    struct Vector* p_new_vec = NULL; 

    if(length < 0 || length >= VECTOR_MAX_SIZE) 
    {
        printf("Size is too big to create vector\n"); 
        return (NULL); 
    } 

    p_new_vec = (struct Vector*)xmalloc(sizeof(struct Vector)); 
    p_new_vec->arr = (int*)xmalloc(sizeof(int) * length); 
    p_new_vec->size = length; 

    memset((void*)p_new_vec->arr, 0, sizeof(int)*p_new_vec->size); 

    return (p_new_vec); 
} 

// data addition 
status_t insert_start(struct Vector* p_vec, int new_data) 
{
    if(p_vec == NULL) 
        return (INVALID_VECTOR); 

    if(p_vec->size >= VECTOR_MAX_SIZE) 
        return (VECTOR_FULL); 

    p_vec->arr = (int*)xrealloc(p_vec->arr, sizeof(int)*(p_vec->size+1)); 
    p_vec->size += 1; 

    for(ssize_t i = p_vec->size-2; i >= 0; i -= 1) 
        p_vec->arr[i+1] = p_vec->arr[i]; 
        
    p_vec->arr[0] = new_data; 

    return (SUCCESS); 
} 

status_t insert_end(struct Vector* p_vec, int new_data) 
{
    if(p_vec == NULL) 
        return (INVALID_VECTOR); 

    if(p_vec->size >= VECTOR_MAX_SIZE) 
        return (VECTOR_FULL); 

    p_vec->arr = (int*)xrealloc(p_vec->arr, sizeof(int)*(p_vec->size+1)); 
    p_vec->size += 1; 

    p_vec->arr[p_vec->size - 1] = new_data; 

    return (SUCCESS); 
} 

status_t insert_at_index(struct Vector* p_vec, ssize_t index, int new_data) 
{
    if(p_vec == NULL) 
        return (INVALID_VECTOR); 

    if(index < 0 || index >= p_vec->size) 
        return (INDEX_OUT_OF_BOUND); 

    if(p_vec->size >= VECTOR_MAX_SIZE) 
        return (VECTOR_FULL); 

    p_vec->arr = (int*)xrealloc(p_vec->arr, sizeof(int)*(p_vec->size+1)); 
    p_vec->size += 1; 

    for(ssize_t i = p_vec->size-2; i >= index; i -= 1) 
        p_vec->arr[i+1] = p_vec->arr[i]; 
        
    p_vec->arr[index] = new_data; 

    return (SUCCESS); 
} 

// data deletion 
status_t remove_start(struct Vector* p_vec) 
{
    if(p_vec == NULL) 
        return (INVALID_VECTOR); 

    if(p_vec->size == 0) 
        return (VECTOR_EMPTY); 

    for(ssize_t i = 0; i <= p_vec->size-2; i += 1) 
        p_vec->arr[i] = p_vec->arr[i+1]; 

    p_vec->arr = (int*)xrealloc(p_vec->arr, sizeof(int)*(p_vec->size-1)); 
    p_vec->size -= 1; 

    return (SUCCESS); 
} 

status_t remove_end(struct Vector* p_vec) 
{
    if(p_vec == NULL) 
        return (INVALID_VECTOR); 

    if(p_vec->size == 0) 
        return (VECTOR_EMPTY);  

    p_vec->arr = (int*)xrealloc(p_vec->arr, sizeof(int)*(p_vec->size-1)); 
    p_vec->size -= 1; 

    return (SUCCESS); 
} 

status_t remove_index(struct Vector* p_vec, ssize_t r_index) 
{
    if(p_vec == NULL) 
        return (INVALID_VECTOR); 

    if(r_index >= p_vec->size || r_index < 0) 
        return (INDEX_OUT_OF_BOUND);

    for(ssize_t i = r_index; i <= p_vec->size-2; i += 1) 
        p_vec->arr[i] = p_vec->arr[i+1]; 

    p_vec->arr = (int*)xrealloc(p_vec->arr, sizeof(int)*(p_vec->size-1)); 
    p_vec->size -= 1; 

    return (SUCCESS); 
} 

// miscelleneous 
void sort_vector(struct Vector* p_vec) 
{ 
    if(p_vec == NULL || p_vec->size < 2)
        return; 
        
    ssize_t size; 
    data_t key; 

    for(size = 2; size <= p_vec->size; ++size) 
    {
        long i = (long)size-2; 
        key = p_vec->arr[size-1]; 
        while(i > -1 && p_vec->arr[i] > key)  
        {
            p_vec->arr[i+1] = p_vec->arr[i]; 
            i -= 1; 
        } 
        p_vec->arr[i+1] = key; 
    } 
} 

status_t is_vector_empty(const struct Vector* p_vec) 
{
    if(p_vec == NULL) 
        return (INVALID_VECTOR); 

    if(p_vec->size == 0) 
        return (TRUE); 
    return (FALSE); 
} 

ssize_t get_vector_size(const struct Vector* p_vec)  
{
    if(p_vec == NULL) 
        return (-1); 

    return (p_vec->size); 
} 

void show_vector(const struct Vector* p_vec, const char* msg) 
{
    if(p_vec == NULL) 
        return; 

    if(msg) 
        puts(msg); 

    ssize_t size = p_vec->size; 
    for(ssize_t i = 0; i < size; ++i) 
        printf("[%d] ", p_vec->arr[i]); 
    puts(""); 
} 

ssize_t find_data_in_vector(const struct Vector* p_vec, data_t f_data) 
{
    if(p_vec == NULL) 
        return (-1); 

    ssize_t size = p_vec->size; 
    for(ssize_t i = 0; i < size; ++i) 
    {
        if(p_vec->arr[i] == f_data) 
            return (i); 
    } 

    return (-1); 
} 

// destruction 
void destroy_vector(struct Vector** pp_vec) 
{
    struct Vector* p_vec = *pp_vec; 

    if(p_vec) 
    {
        if(p_vec->arr) 
            free(p_vec->arr); 

        free(p_vec); 
    } 

    *pp_vec = NULL; 
} 

// ========= HELPER FUNCTIONS =========== 
void* xmalloc(size_t size) 
{
    void* ptr = malloc(size); 
    if(ptr == NULL) 
    {   
        printf("malloc() failed to allocate memory\n"); 
        exit(EXIT_FAILURE); 
    } 

    return (ptr); 
} 

void* xrealloc(void* ptr, size_t size) 
{
    ptr = realloc(ptr, size); 
    if(ptr == NULL && size != 0) 
    {
        printf("realloc() failed to allocate memory\nExitting...\n"); 
        exit(EXIT_FAILURE); 
    } 

    return (ptr); 
} 

