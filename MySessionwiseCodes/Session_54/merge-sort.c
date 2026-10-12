#define _CRT_RAND_S 
#include <stdio.h> 
#include <stdlib.h> 
#include <time.h> 

#define TRUE    1 
#define FALSE   0 

unsigned int* allocate_array(size_t N); 
void input_array(unsigned int* a, size_t N); 
void output_array(unsigned int* a, size_t N); 
void release_array(unsigned int** pp_a); 
void sort(unsigned int* a, size_t N); 
void merge_sort(unsigned int* a, size_t p, size_t r); 
void merge(unsigned int* size_t p, size_t q, size_t r); 

void main(int argc, char* argv[]) 
{
    unsigned int* a = NULL; 
    size_t N = 0; 

    if(argc != 2) 
    {
        fprintf(stderr, "usage error: %s number_of_elements\n", argv[0]); 
        exit(EXIT_FAILURE); 
    } 

    N = atoll(argv[1]); 
    if(N == 0) 
    {
        fprintf(stderr, "Bad input size:"); 
        exit(EXIT_FAILURE); 
    } 

    a = allocate_array(N); 
    input_array(a, N); 
    output_array(a, N, "Before sort:"); 
    sort(a, N); 
    output_array(a, N, "After sort: "); 
    release_array(&a); 
    assert(a == NULL); 

    return (0); 
} 

unsigned int* allocate_array(size_t N) 
{
    unsigned int* a = NULL; 

    a = (unsigned int*)malloc(N * sizeof(unsigned int)); 
    if(NULL == a) 
    {
        fprintf(stderr, "fatal:malloc():out of memory\n"); 
        exit(EXIT_FAILURE); 
    } 

    return (a); 
} 

void input_array(unsigned int* a, size_t N) 
{
    size_t i; 
    unsigned int u_num; 

    for(i = 0; i < N; ++i) 
    {
        rand_s(&u_num); 
        a[i] = u_num; 
    } 
} 

void release_array(unsigned int** pp_a) 
{
    unsigned int* a = *pp_a; 
    free(a); 
    a = NULL; 
    **pp_a = NULL; 
} 

void sort(unsigned int* a, size_t N) 
{
    merge_sort(a, 0, N-1); 
} 

void merge(unsigned int* a, size_t p, size_t q, size_t r) 
{
    unsigned int* a1 = NULL; 
    unsigned int* a2 = NULL; 
    size_t N1, N2; 
    size_t i, j, k; 
    size_t cnt; 

    N1 = q - p + 1; 
    N2 = r - q; 

    a1 = (unsigned int*)malloc(N1 * sizeof(unsigned int)); 
    a2 = (unsigned int*)malloc(N2 * sizeof(unsigned int));

    if(a1 == NULL || a2 == NULL) 
    {
        fprintf(stderr, "fatal:malloc():out of memory"); 
        exit(EXIT_FAILURE); 
    } 

    for(i=0; i < r-q; ++i) 
        a1[i] = a[p+k];  

    i = 0; 
    j = 0; 
    k = 0; 
    while(TRUE) 
    {
        if(a1
    } 
} 
