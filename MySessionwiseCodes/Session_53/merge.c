#include <stdio.h> 
#include <stdlib.h> 

#define TRUE    1 

void merge(int* a, int p, int q, int r);
void show(int* a, int N, const char* msg); 

int main(void) 
{
    int a[] = { -3, -1, -2, 
                10, 20, 30, 40, 50, 
                11, 15, 28, 35, 78, 80, 
                -100, -5, 2 }; 
    int N = 17; 
    int p = 3; 
    int q = 7; 
    int r = 14; 

    show(a, N, "Before merge:"); 

    merge(a, p, q, r); 

    show(a, N, "After merge:"); 

    return (0); 
} 

void merge(int* a, int p, int q, int r) 
{
    int* a1 = NULL; 
    int* a2 = NULL; 
    int N1, N2; 
    int i, j, k; 
    int cnt; 

    N1 = q - p + 1; 
    N2 = r - q; 

    a1 = (int*)malloc(N1 * sizeof(int)); 
    a2 = (int*)malloc(N2 * sizeof(int)); 

    if(!(a1 && a2)) 
    {
        fprintf(stderr, "fatal:malloc():out of memory\n"); 
        exit(EXIT_FAILURE); 
    } 

    for(cnt = 0; cnt < N1; ++cnt) 
        a1[cnt] = a[p+cnt]; 

    for(cnt = 0; cnt < N2; ++cnt) 
        a2[cnt] = a[q+1+cnt]; 

    i = 0; 
    j = 0; 
    k = 0; 

    while(TRUE) 
    {
        if(a1[i] < a2[j]) 
        {
            a[p+k] = a1[i]; 
            i = i + 1; 
            k = k + 1; 

            if(i == N1) 
            {
                while(j < N2) 
                {
                    a[p+k] = a2[j]; 
                    j = j + 1; 
                    k = k + 1; 
                } 
                break; 
            } 
        } 
        else 
        {
            a[p+k] = a2[j]; 
            k = k + 1; 
            j = j + 1; 
            if(j == N2) 
            {
                while(i < N1) 
                {
                    a[p+k] = a1[i]; 
                    i = i + 1; 
                    k = k + 1; 
                } 
                break; 
            } 
        } 
    } 

    free(a1); 
    a1 = NULL; 
    free(a2); 
    a2 = NULL; 
} 

void show(int* a, int N, const char* msg) 
{
    if(msg) 
        puts(msg); 

    for(int i = 0; i < N; ++i) 
        printf("%d ", a[i]);  
    printf("\n"); 
} 
