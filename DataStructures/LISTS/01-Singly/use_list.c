#include <stdio.h>
#include <assert.h>
#include "list.h"

// extern int frees; 
// extern int allocations; 

void test_list(void) 
{
    printf("==================================================\n");
    printf("    STARTING HARSH & COMPREHENSIVE TEST SUITE     \n");
    printf("==================================================\n");
    
    list_t* temp_list = create_list();
    
    list_t* dummy_l2 = create_list();
    assert(destroy_list(&dummy_l2) == SUCCESS);
    assert(destroy_list(&temp_list) == SUCCESS);

    // ==========================================
    // 1. EMPTY LIST OPERATIONS
    // ==========================================
    printf("[TEST] Running Empty List Abuse...\n");
    
    list_t* p_list = create_list();
    assert(p_list != NULL);
    assert(is_list_empty(p_list) == TRUE);
    
    len_t len = 0;
    len = get_list_length(p_list);
    assert(len == 0);

    assert(remove_start(p_list) == LIST_EMPTY);
    assert(remove_end(p_list) == LIST_EMPTY);
    assert(remove_data(p_list, 42) == LIST_DATA_NOT_FOUND);
    assert(insert_after(p_list, 10, 20) == LIST_DATA_NOT_FOUND);
    assert(insert_before(p_list, 10, 20) == LIST_DATA_NOT_FOUND);
    assert(reverse_list(p_list) == SUCCESS);
    show_list(p_list, "Empty List Display Check");

    // ==========================================
    // 3. SINGLE-ELEMENT LIST EDGE CASES
    // ==========================================
    printf("[TEST] Running Single-Element Edge Cases...\n");
    
    assert(insert_start(p_list, 42) == SUCCESS);
    assert(is_list_empty(p_list) == FALSE);
    len = get_list_length(p_list);
    assert(len == 1);
    
    // Reverse single element
    assert(reverse_list(p_list) == SUCCESS);
    len = get_list_length(p_list);
    assert(len == 1);
    
    // Remove single element via remove_data
    assert(remove_data(p_list, 42) == SUCCESS);
    assert(is_list_empty(p_list) == TRUE);

    // Re-insert and remove via remove_start
    assert(insert_end(p_list, 100) == SUCCESS);
    assert(remove_start(p_list) == SUCCESS);
    assert(is_list_empty(p_list) == TRUE);

    // Re-insert and remove via remove_end
    assert(insert_start(p_list, 200) == SUCCESS);
    assert(remove_end(p_list) == SUCCESS);
    assert(is_list_empty(p_list) == TRUE);

    destroy_list(&p_list); 

    // ==========================================
    // 4. COMPLEX INSERTIONS, REMOVALS & DUPLICATES
    // ==========================================
    printf("[TEST] Running Multi-Element & Duplicate Stress Tests...\n");
    
    p_list = create_list(); 

    for (int i = 1; i <= 5; ++i) {
        assert(insert_end(p_list, i * 10) == SUCCESS); // [10, 20, 30, 40, 50]
    }
    show_list(p_list, "after insert_end()"); 
    
    // Insert before head and after tail
    assert(insert_before(p_list, 10, 5) == SUCCESS);   // [5, 10, 20, 30, 40, 50]
    show_list(p_list, "After insert_before()"); 
    assert(insert_after(p_list, 50, 55) == SUCCESS);   // [5, 10, 20, 30, 40, 50, 55]
    show_list(p_list, "after insert_after()"); 
    assert(insert_after(p_list, 30, 35) == SUCCESS);   // Middle insertion
    show_list(p_list, "insert_after()"); 

    // Insert non-existent reference data (must fail)
    assert(insert_after(p_list, 999, 1000) == LIST_DATA_NOT_FOUND);
    show_list(p_list, "after insert_after() after non-existent data"); 
    assert(insert_before(p_list, 999, 1000) == LIST_DATA_NOT_FOUND);
    show_list(p_list, "after insert_before() before non-existent data"); 

    // Handle duplicates
    assert(insert_end(p_list, 30) == SUCCESS);    // Duplicate 30
    show_list(p_list, "after insert_end(30)"); 
    assert(remove_data(p_list, 30) == SUCCESS);   // Removes first occurrence of 30
    show_list(p_list, "after remove_data(30)"); 

    // Multiple reversals
    assert(reverse_list(p_list) == SUCCESS);
    show_list(p_list, "after reversal"); 
    assert(reverse_list(p_list) == SUCCESS); // Restored original order
    show_list(p_list, "after reversing again"); 

    show_list(p_list, "Complex State Before Cleanup");

    // Cleanup via sequential removals
    while (!is_list_empty(p_list))
        assert(remove_start(p_list) == SUCCESS);

    show_list(p_list, "after removing all elements using remove_start()"); 
    assert(is_list_empty(p_list) == TRUE);

    // ==========================================
    // 5. LARGE SCALE STRESS TEST (1000 NODES)
    // ==========================================
    printf("[TEST] Running Large Scale Stress Test (1000 Insertions)...\n");
    for (int i = 0; i < 1000; ++i)
        assert(insert_start(p_list, i) == SUCCESS);

    show_list(p_list, "After inserting 1000 elements"); 

    len = get_list_length(p_list);
    printf("length = %llu\n", len); 

    assert(destroy_list(&p_list) == SUCCESS);
    assert(p_list == NULL);

    // ==========================================
    // 6. INTERLIST ROUTINES (MERGE & CONCAT)
    // ==========================================
    printf("[TEST] Running Interlist Routines...\n");
    
    // Test merging empty lists
    list_t* l1 = create_list();
    list_t* l2 = create_list();
    list_t* merged_list = get_merged_list(l1, l2);

    show_list(l1, "l1:"); 
    show_list(l2, "l2:"); 
    show_list(merged_list, "merged_list:"); 
    destroy_list(&l1);
    destroy_list(&l2);
    destroy_list(&merged_list);

    // Test merging populated sorted lists
    l1 = create_list();
    insert_end(l1, 2);
    insert_end(l1, 4);
    insert_end(l1, 6);
    show_list(l1, "L1:"); 

    l2 = create_list();
    insert_end(l2, 1);
    insert_end(l2, 3);
    insert_end(l2, 5);
    insert_end(l2, 7);
    show_list(l2, "L2:"); 

    merged_list = get_merged_list(l1, l2);
    len = get_list_length(merged_list);
    assert(len == 7);
    show_list(merged_list, "Merged Sorted List Result");
    destroy_list(&merged_list); 

    // Test concatenation
    list_t* c1 = create_list();
    insert_end(c1, 100);
    insert_end(c1, 200);
    show_list(c1, "c1:"); 

    list_t* c2 = create_list();
    insert_end(c2, 300);
    insert_end(c2, 400);
    show_list(c2, "l2:"); 

    assert(concat_lists(c1, &c2) == SUCCESS);
    assert(c2 == NULL); // Second list pointer must be nullified
    len = get_list_length(c1);
    printf("after concatenation length(c1) = %llu\n", len); 
    show_list(c1, "Concatenated List Result");

    // // Final teardown
    assert(destroy_list(&l1) == SUCCESS);
    assert(destroy_list(&l2) == SUCCESS);
    assert(destroy_list(&c1) == SUCCESS);

    // =============================================================== 

    puts("========================================================"); 

    list_t* ll1 = NULL; 
    list_t* ll2 = NULL; 

    ll1 = create_list(); 
    ll2 = create_list(); 

    for(int i = 1; i < 10; ++i) 
        insert_end(ll1, i*10); 
    for(int i = 1; i < 10; ++i) 
        insert_start(ll2, i*20); 

    show_list(ll1, "After data insertion"); 
    show_list(ll2, "After data insertion"); 

    data_t start_data; 
    get_start(ll2, &start_data); 
    printf("start_data = %d\n", start_data); 

    data_t end_data; 
    get_end(ll1, &end_data); 
    printf("end data = %d\n", end_data); 

    remove_start(ll1); 
    remove_end(ll2); 

    show_list(ll1, "After data removal"); 
    show_list(ll2, "After data removal");

    pop_start(ll1, &start_data); 
    pop_end(ll2, &end_data); 
    printf("start_data = %d\n", start_data); 
    printf("end data = %d\n", end_data); 
    show_list(ll1, "After pop"); 
    show_list(ll2, "After pop");

    clear_list(ll1); 
    show_list(ll1, "l1 after clearing"); 

    list_t* concated_list = get_concated_list(ll1, ll2); 
    puts(""); 
    show_list(ll1, "l1:"); 
    show_list(ll2, "l2:"); 
    show_list(concated_list, "concated list:"); 

    concat_lists(ll1, &ll2); 
    show_list(ll1, "ll1 after concat_lists()"); 
    assert(ll2 == NULL); 

    list_t* reversed_list = get_reversed_list(ll1); 
    puts(""); 
    show_list(ll1, "l1:"); 
    show_list(reversed_list, "reversed list"); 

    reverse_list(reversed_list); 
    show_list(reversed_list, "after inplace reversal"); 

    clear_list(ll1);
    ll2 = create_list();  
    clear_list(ll2); 

    show_list(ll1, "after clering l1 : "); 
    show_list(ll2, "after clering l2 : "); 

    destroy_list(&ll1); 
    destroy_list(&ll2);    
    destroy_list(&concated_list);    
    destroy_list(&reversed_list);    

    printf("==================================================\n");
    printf("   ALL HARSH TEST CASES PASSED WITHOUT CRASHING   \n");
    printf("==================================================\n");

    // printf("allocations=%d\nfrees=%d\n", allocations, frees); 
}

int main(void) 
{
    test_list();
    return 0;
}

