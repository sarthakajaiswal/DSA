#include <stdio.h> 
#include <stdlib.h> 
#include <math.h> 
#include <assert.h>
#include <time.h> 

#include "avl.h"

#define CAP 10000
#define NR_NODES 5000

data_t arr[NR_NODES]; 

int main(void)
{
    avl_tree_t* p_avl_tree = NULL; 
    int i; 
    status_t status; 

    for(i = 0; i < NR_NODES; ++i)
        arr[i] = rand() % CAP;

    p_avl_tree = create_avl_tree(); 
    for(i = 0; i < NR_NODES; ++i)
    {
        status = insert_into_avl_tree(p_avl_tree, arr[i]); 
        assert(status == SUCCESS); 
    } 

    inorder_walk(p_avl_tree); 
    printf("NR_NODES=%d\tH=%lu\n", NR_NODES, get_height_of_avl_tree(p_avl_tree)); 

    for(i = 0; i < NR_NODES; ++i)
    {
        int remaining; 
        status = remove_data_from_avl_tree(p_avl_tree, arr[i]); 
        assert(status == SUCCESS); 
        remaining = NR_NODES - i - 1; 
        printf("%d:deleted node=%d:Remaining Nodes:%d:Max Height:%d:Current Height=%lu\n", 
                i, 
                arr[i], 
                remaining, 
                (remaining > 0) ? (int)floor(1.44 * log2(remaining)) : 0, 
                get_height_of_avl_tree(p_avl_tree)
            ); 
        puts("-----------------------------------------------------------------------------"); 
    }

    assert(destroy_avl_tree(&p_avl_tree) == SUCCESS && !p_avl_tree); 

    exit(0); 
}