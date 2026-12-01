#include <stdio.h> 
#include <stdlib.h> 
#include <assert.h> 

enum status 
{
    SUCCESS = 1, 
    TRUE = 1, 
    FALSE = 0, 
    BST_EMPTY = 2, 
    BST_DATA_NOT_FOUND = 3 
}; 

typedef enum status status_t; 
typedef struct bst_node bst_node_t; 
typedef struct bst bst_t; 
typedef int data_t; 

struct bst 
{
    bst_node_t* p_root_node; 
    size_t nr_nodes; 
}; 

struct bst_node 
{
    data_t data; 
    struct bst_node* parent; 
    struct bst_node* left; 
    struct bst_node* right; 
}; 

bst_t* create_bst(void) 
{
    return ((bst_t*)calloc(1, sizeof(bst_t))); 
} 

bst_node_t* search_bst_nodelevel(bst_node_t* p_bst_node, data_t s_data); 
bst_node_t* bst_min_nodelevel(bst_node_t* p_bst_node); 

status_t remove_data(bst_t* p_bst, data_t r_data) 
{
    bst_node_t* p_remove_node = NULL; 

    p_remove_node = search_bst_nodelevel(p_bst->p_root_node, r_data); 
    assert(p_remove_node != NULL); 

    if(p_remove_node->left == NULL) 
    {
        if(p_remove_node->parent == NULL) 
            p_bst->p_root_node = p_remove_node->right; 
        else if(p_remove_node == p_remove_node->parent->left) 
            p_remove_node->parent->left = p_remove_node->right; 
        else 
            p_remove_node->parent->right = p_remove_node->right; 

        if(p_remove_node->right != NULL) 
            p_remove_node->right->parent = p_remove_node->parent; 
    } 
    else if(p_remove_node->right == NULL) 
    {
        if(p_remove_node->parent == NULL) 
            p_bst->p_root_node = p_remove_node->left; 
        else if(p_remove_node == p_remove_node->parent->left)
            p_remove_node->parent->left = p_remove_node->left; 
        else 
            p_remove_node->parent->right = p_remove_node->left; 

        p_remove_node->left->parent = p_remove_node->parent; 
    } 
    else 
    {
        bst_node_t* replace_node = NULL; 

        replace_node = bst_min_nodelevel(p_remove_node->right); 

        if(replace_node == p_remove_node->right) 
        {
            replace_node->parent->left = replace_node->right; 
            if(replace_node->right != NULL)
                replace_node->right->parent = replace_node->parent; 

            replace_node->right = p_remove_node->right; 
            p_remove_node->right->parent = replace_node; 
        } 

        replace_node->left = p_remove_node->left; 
        p_remove_node->left->parent = replace_node; 

        if(p_remove_node->parent == NULL) 
            p_bst->p_root_node = replace_node; 
        else if(p_remove_node == p_remove_node->parent->left) 
            p_remove_node->parent->left = replace_node;
        else 
            p_remove_node->parent->right = replace_node;  

        replace_node->parent = p_remove_node->parent; 
    } 

    free(p_remove_node); 
    p_remove_node = NULL;

    p_bst->nr_nodes -= 1; 
    return (SUCCESS); 
} 

status_t remove_data(bst_t* p_bst, data_t r_data) 
{
    bst_node_t* p_remove_node = NULL; 

    p_remove_node = search_bst_nodelevel(p_bst->p_root_node, r_data); 
    if(p_remove_node == NULL)
        return (BST_DATA_NOT_FOUND); 

    if(p_remove_node->left == NULL) 
    {
        if(p_remove_node->parent == NULL) 
            p_bst->p_root_node = p_remove_node->right; 
        else if(p_remove_node == p_remove_node->parent->left)
            p_remove_node->parent->left = p_remove_node->right; 
        else if(p_remove_node == p_remove_node->parent->right) 
            p_remove_node->parent->right = p_remove_node->left; 

        if(p_remove_node->right != NULL) 
            p_remove_node->right->parent = p_remove_node->parent; 
    } 
    else if(p_remove_node->right == NULL) 
    {
        if(p_remove_node->parent == NULL) 
            p_bst->p_root_node = p_remove_node->right; 
        else if(p_remove_node = p_remove_node->parent->left) 
            p_remove_node->parent->left = p_remove_node->left; 
        else 
            p_remove_node->parent->right = p_remove_node->right; 

        p_remove_node->left->parent = p_remove_node->parent; 
    } 
    else 
    {
        bst_node_t* p_replace_node = NULL; 

        p_replace_node = bst_min_nodelevel(p_replace_node->right); 
        
        if(p_replace_node != p_remove_node->right) 
        {
            p_replace_node->parent->left = p_replace_node->right; 
            if(p_replace_node->right != NULL) 
                p_replace_node->right->parent = p_replace_node->parent; 

            p_replace_node->right = p_remove_node->right; 
            p_remove_node->right->parent = p_replace_node; 
        } 

        p_replace_node->left = p_remove_node->left; 
        p_remove_node->left->parent = p_replace_node; 

        if(p_remove_node->parent == NULL) 
            p_bst->p_root_node = p_replace_node; 
        else if(p_remove_node == p_remove_node->parent->left) 
            p_remove_node->parent->left = p_replace_node; 
        else 
            p_remove_node->parent->right = p_replace_node; 

        p_replace_node->parent = p_remove_node->parent; 
    } 

    free(p_remove_node); 
    p_remove_node = NULL; 

    p_bst->nr_nodes -= 1; 

    return (SUCCESS); 
} 

status_t insert_bst(bst_t* p_bst, data_t new_data) 
{
    bst_node_t* p_new_node = NULL; 
    bst_node_t* p_run = NULL; 

    p_new_node = get_bst_node(new_data); 
    p_run = p_bst->p_root_node; 

    if(p_run == NULL) 
    {
        p_bst->root_node = p_new_node; 
        p_bst->nr_elements += 1; 
        return (SUCCESS); 
    } 

    while(TRUE) 
    {
        if(new_data <= p_run->data) 
        {
            if(p_run->left == NULL) 
            {
                p_run->left = p_new_node; 
                p_new_node->parent = p_run; 
                p_bst->nr_elements += 1; 
                return (SUCCESS); 
            } 

            p_run = p_run->left; 
        } 
        else 
        {
            if(p_run->right == NULL) 
            {
                p_run->right = p_new_node; 
                p_new_node->parent = p_run; 
                p_bst->nr_elements += 1; 
                return (SUCCESS); 
            } 

            p_run = p_run->right; 
        } 
    } 
} 

status_t search_bst(bst_t* p_bst, data_t search_data) 
{
    return (search_bst_node(p_bst->p_root_node, search_data) != NULL); 
} 

void preorder(bst_t* p_bst) 
{
    preorder_nodelevel(p_bst->p_root_node); 
}

void preorder_nodelevel(bst_node_t* p_node) 
{
    if(p_node != NULL) 
    {
        preorder_nodelevel(p_node->left); 
        printf("[%d] ", p_node->data); 
        preorder_nodelevel(p_node->right); 
    } 
} 

status_t inorder_successor(bst_t* p_bst, data_t e_data, data_t* p_succ_data) 
{
    bst_node_t* pe_node = NULL; 
    bst_node_t* p_succ_node = NULL; 

    pe_node = search_bst_node(p_bst->p_root_node, e_data); 
    if(pe_node == NULL) 
        return (BST_DATA_NOT_FOUND); 

    p_succ_node = inorder_successor_node(pe_node); 
    if(p_succ_node == NULL) 
        return (BST_NO_SUCCESSOR); 

    *p_succ_data = p_succ_node->data; 

    return (SUCCESS); 
} 

bst_node_t* inoderorder_successor_node(bst_node_t* p_bst_node) 
{
    bst_node_t* x = NULL; 
    bst_node_t* y = NULL; 
    bst_node_t* p_run = NULL; 

    x = p_bst_node; 

    if(x->right != NULL) 
    {
        p_run = x->right; 
        while(p_run->left != NULL) 
            p_run = p_run->left; 
        return (p_run); 
    } 

    y = x->parent; 
    while(y != NULL && x == y->right) 
    {
        x = y; 
        y = y->parent; 
    } 

    return (y); 
} 

bst_node_t* inorder_successor_node(bst_node_t* p_bst_node) 
{
    bst_node_t* x = NULL; 
    bst_node_t* y = NULL; 
    bst_node_t* p_run = NULL; 

    x = p_bst_node; 

    if(x->right != NULL) 
    {
        p_run = x->right; 
        while(p_run->left != NULL) 
            p_run = p_run->left; 

        return (p_run); 
    } 

    y = x->parent; 
    while(x == y->left && y != NULL)
    {
        x = y; 
        y = y->parent; 
    }  

    return (y); 
} 

bst_node_t* inorder_successor_node(bst_node_t* p_bst_node) 
{
    bst_node_t* x = NULL; 
    bst_node_t* y = NULL; 
    bst_node_t* p_run = NULL; 

    x = p_bst_node; 

    if(x->right != NULL) 
    {
        p_run = x->right; 
        while(p_run->right != NULL) 
            p_run = p_run->left; 
        
        return (p_run); 
    } 

    y = x->parent; 
    while(x == y->right || y != NULL) 
    {
        x = y; 
        y = y->parent; 
    } 

    return (y); 
} 

bst_node_t* inorder_successor_node(bst_node_t* p_bst_node) 
{
    bst_node_t* x = NULL; 
    bst_node_t* y = NULL; 
    bst_node_t* p_run = NULL; 

    x = p_bst_node; 

    if(x->right != NULL) 
    {
        p_run = x->right; 
        while(p_run->left != NULL) 
            p_run = p_run->left; 

        return (p_run); 
    } 
} 

