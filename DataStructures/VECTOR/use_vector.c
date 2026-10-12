#undef NDEBUG   /* keep assert() active even in release builds */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <assert.h>
#include "vector.h" 

/* compare a vector against an expected list of values */
#define EXPECT_VEC(p, ...) \
    do { \
        int e_[] = { __VA_ARGS__ }; \
        long long n_ = (long long)(sizeof(e_) / sizeof(e_[0])); \
        assert((p)->size == n_); \
        for(long long k_ = 0; k_ < n_; ++k_) \
            assert((p)->arr[k_] == e_[k_]); \
    } while(0)

#define EXPECT_EMPTY(p)  assert((p) != NULL && (p)->size == 0)

void test_vector(void); 

int main(void) 
{
    test_vector();
    return 0;
}

void test_vector(void) 
{
    printf("=== STARTING RIGOROUS VECTOR TESTS ===\n");

    struct Vector* p_vec = NULL;
    struct Vector* p_vec2 = NULL;

    /* ---------------------------------------------------------- */
    printf("\nTesting Creation...\n");

    p_vec = create_vector(0);
    assert(p_vec != NULL);
    assert(get_vector_size(p_vec) == 0);
    assert(is_vector_empty(p_vec) == TRUE);
    show_vector(p_vec, "Empty vector:");
    destroy_vector(&p_vec);
    assert(p_vec == NULL);

    p_vec = create_vector(5);
    assert(p_vec != NULL);
    assert(get_vector_size(p_vec) == 5);
    assert(is_vector_empty(p_vec) == FALSE);
    EXPECT_VEC(p_vec, 0, 0, 0, 0, 0);          /* zero initialised */
    destroy_vector(&p_vec);

    p_vec = create_vector(100000);
    assert(get_vector_size(p_vec) == 100000);
    for(long long i = 0; i < 100000; ++i)
        assert(p_vec->arr[i] == 0);
    destroy_vector(&p_vec);

    /* two vectors are independent */
    p_vec  = create_vector(3);
    p_vec2 = create_vector(3);
    assert(p_vec != p_vec2 && p_vec->arr != p_vec2->arr);
    p_vec->arr[0] = 111;
    insert_end(p_vec, 5);
    assert(p_vec2->arr[0] == 0);
    assert(get_vector_size(p_vec) == 4 && get_vector_size(p_vec2) == 3);
    destroy_vector(&p_vec);
    destroy_vector(&p_vec2);

    /* ---------------------------------------------------------- */
    printf("\nTesting NULL handling...\n");

    assert(insert_start(NULL, 1) == INVALID_VECTOR);
    assert(insert_end(NULL, 1) == INVALID_VECTOR);
    assert(insert_at_index(NULL, 0, 1) == INVALID_VECTOR);
    assert(insert_at_index(NULL, -1, 1) == INVALID_VECTOR);
    assert(remove_start(NULL) == INVALID_VECTOR);
    assert(remove_end(NULL) == INVALID_VECTOR);
    assert(remove_index(NULL, 0) == INVALID_VECTOR);
    assert(remove_index(NULL, 1000) == INVALID_VECTOR);
    assert(is_vector_empty(NULL) == INVALID_VECTOR);
    assert(get_vector_size(NULL) == -1);
    assert(find_data_in_vector(NULL, 10) == -1);
    sort_vector(NULL);                          /* must not crash */
    show_vector(NULL, "This must not be printed");
    show_vector(NULL, NULL);

    p_vec = NULL;
    destroy_vector(&p_vec);                     /* pointer to NULL is fine */
    assert(p_vec == NULL);

    /* ---------------------------------------------------------- */
    printf("\nTesting insert_start / insert_end...\n");

    p_vec = create_vector(0);
    assert(insert_start(p_vec, 7) == SUCCESS);          EXPECT_VEC(p_vec, 7);
    assert(insert_start(p_vec, 8) == SUCCESS);          EXPECT_VEC(p_vec, 8, 7);
    assert(insert_end(p_vec, 9) == SUCCESS);            EXPECT_VEC(p_vec, 8, 7, 9);
    assert(insert_start(p_vec, INT_MIN) == SUCCESS);
    assert(insert_end(p_vec, INT_MAX) == SUCCESS);
    EXPECT_VEC(p_vec, INT_MIN, 8, 7, 9, INT_MAX);
    show_vector(p_vec, "After start/end inserts [INT_MIN 8 7 9 INT_MAX]:");
    destroy_vector(&p_vec);

    p_vec = create_vector(3);                           /* pre-sized vector */
    insert_start(p_vec, 1);
    insert_end(p_vec, 2);
    EXPECT_VEC(p_vec, 1, 0, 0, 0, 2);
    destroy_vector(&p_vec);

    p_vec = create_vector(0);
    for(int i = 0; i < 1000; ++i) assert(insert_start(p_vec, i) == SUCCESS);
    assert(get_vector_size(p_vec) == 1000);
    for(int i = 0; i < 1000; ++i) assert(p_vec->arr[i] == 999 - i);
    destroy_vector(&p_vec);

    p_vec = create_vector(0);
    for(int i = 0; i < 1000; ++i) assert(insert_end(p_vec, i * 3 - 500) == SUCCESS);
    assert(get_vector_size(p_vec) == 1000);
    for(int i = 0; i < 1000; ++i) assert(p_vec->arr[i] == i * 3 - 500);
    destroy_vector(&p_vec);

    /* ---------------------------------------------------------- */
    printf("\nTesting insert_at_index...\n");

    /* every valid position of an 8 element vector, against a plain-array model */
    for(long long idx = 0; idx < 8; ++idx)
    {
        int m[16]; int n = 8;
        p_vec = create_vector(0);
        for(int i = 0; i < n; ++i) { m[i] = (i + 1) * 10; insert_end(p_vec, m[i]); }

        assert(insert_at_index(p_vec, idx, 99) == SUCCESS);

        memmove(&m[idx + 1], &m[idx], (size_t)(n - idx) * sizeof(int));
        m[idx] = 99; n += 1;

        assert(p_vec->size == n);
        for(int i = 0; i < n; ++i) assert(p_vec->arr[i] == m[i]);
        destroy_vector(&p_vec);
    }

    /* single element, index 0 (old infinite-loop case) */
    p_vec = create_vector(0);
    insert_end(p_vec, 42);
    assert(insert_at_index(p_vec, 0, 1) == SUCCESS);
    EXPECT_VEC(p_vec, 1, 42);
    assert(insert_at_index(p_vec, 0, 2) == SUCCESS);
    assert(insert_at_index(p_vec, 1, 3) == SUCCESS);
    EXPECT_VEC(p_vec, 2, 3, 1, 42);
    show_vector(p_vec, "After insert_at_index [2 3 1 42]:");

    /* invalid indices: must fail and leave the vector unchanged */
    assert(insert_at_index(p_vec, -1, 500) == INDEX_OUT_OF_BOUND);
    assert(insert_at_index(p_vec, -1000, 500) == INDEX_OUT_OF_BOUND);
    assert(insert_at_index(p_vec, 4, 500) == INDEX_OUT_OF_BOUND);     /* == size */
    assert(insert_at_index(p_vec, 5, 500) == INDEX_OUT_OF_BOUND);
    assert(insert_at_index(p_vec, 100, 500) == INDEX_OUT_OF_BOUND);
    assert(insert_at_index(p_vec, LLONG_MAX, 500) == INDEX_OUT_OF_BOUND);
    EXPECT_VEC(p_vec, 2, 3, 1, 42);
    assert(get_vector_size(p_vec) == 4);
    destroy_vector(&p_vec);

    p_vec = create_vector(0);                   /* empty: nothing is a valid index */
    assert(insert_at_index(p_vec, 0, 5) == INDEX_OUT_OF_BOUND);
    assert(insert_at_index(p_vec, -1, 5) == INDEX_OUT_OF_BOUND);
    EXPECT_EMPTY(p_vec);
    destroy_vector(&p_vec);

    /* ---------------------------------------------------------- */
    printf("\nTesting Searching...\n");

    p_vec = create_vector(0);
    assert(find_data_in_vector(p_vec, 0) == -1);        /* empty */

    int src[] = { 4, 8, 15, 16, 23, 42, 8, 4, INT_MIN, INT_MAX };
    for(int i = 0; i < 10; ++i) insert_end(p_vec, src[i]);

    assert(find_data_in_vector(p_vec, 4) == 0);         /* first element, dup later */
    assert(find_data_in_vector(p_vec, 8) == 1);         /* first occurrence */
    assert(find_data_in_vector(p_vec, 15) == 2);
    assert(find_data_in_vector(p_vec, 42) == 5);
    assert(find_data_in_vector(p_vec, INT_MIN) == 8);
    assert(find_data_in_vector(p_vec, INT_MAX) == 9);   /* last element */
    assert(find_data_in_vector(p_vec, 999) == -1);
    assert(find_data_in_vector(p_vec, 0) == -1);
    assert(find_data_in_vector(p_vec, -4) == -1);

    remove_start(p_vec);                                /* index shifts after mutation */
    assert(find_data_in_vector(p_vec, 4) == 6);
    insert_start(p_vec, 4);
    assert(find_data_in_vector(p_vec, 4) == 0);
    destroy_vector(&p_vec);

    p_vec = create_vector(5);
    assert(find_data_in_vector(p_vec, 0) == 0);
    assert(find_data_in_vector(p_vec, 1) == -1);
    destroy_vector(&p_vec);
    printf("Search successful...\n");

    /* ---------------------------------------------------------- */
    printf("\nTesting Sort...\n");

    /* fixed cases: first column = length, rest = data */
    int cases[][9] = {
        { 1, 5 },
        { 2, 1, 2 },
        { 2, 2, 1 },
        { 3, 2, 3, 1 },                         /* last element must go to front */
        { 5, 10, 20, 30, 40, 5 },               /* smallest is last */
        { 6, 1, 2, 3, 4, 5, 6 },                /* already sorted */
        { 6, 6, 5, 4, 3, 2, 1 },                /* reverse sorted */
        { 4, 3, 3, 3, 3 },                      /* all equal */
        { 6, 5, 1, 5, 1, 5, 1 },                /* duplicates */
        { 6, -5, 3, -1, 0, 7, -9 },             /* negatives */
        { 5, INT_MAX, INT_MIN, 0, -1, 1 },      /* extremes */
        { 6, 0, 5, 4, 3, 2, 1 },
        { 8, 8, 7, 6, 5, 4, 3, 2, 1 }
    };
    for(size_t c = 0; c < sizeof(cases) / sizeof(cases[0]); ++c)
    {
        int n = cases[c][0];
        int m[9];
        memcpy(m, &cases[c][1], (size_t)n * sizeof(int));
        for(int a = 0; a < n; ++a)                      /* model: bubble sort */
            for(int b = 0; b + 1 < n - a; ++b)
                if(m[b] > m[b + 1]) { int t = m[b]; m[b] = m[b + 1]; m[b + 1] = t; }

        p_vec = create_vector(0);
        for(int i = 0; i < n; ++i) insert_end(p_vec, cases[c][1 + i]);
        sort_vector(p_vec);
        assert(p_vec->size == n);
        for(int i = 0; i < n; ++i) assert(p_vec->arr[i] == m[i]);
        destroy_vector(&p_vec);
    }

    p_vec = create_vector(0);                   /* empty vector */
    sort_vector(p_vec);
    EXPECT_EMPTY(p_vec);
    destroy_vector(&p_vec);

    /* random vectors: result must be sorted, and be a permutation of the input */
    unsigned long long seed = 88172645463325252ULL;
    for(int round = 0; round < 500; ++round)
    {
        seed ^= seed << 13; seed ^= seed >> 7; seed ^= seed << 17;
        int n = (int)((seed >> 11) % 80);
        int range = (round % 2) ? 5 : 100000;
        long long sum = 0, sumsq = 0;

        p_vec = create_vector(0);
        for(int i = 0; i < n; ++i)
        {
            seed ^= seed << 13; seed ^= seed >> 7; seed ^= seed << 17;
            int v = (int)((seed >> 11) % (unsigned)(2 * range + 1)) - range;
            insert_end(p_vec, v);
            sum += v; sumsq += (long long)v * v;
        }

        sort_vector(p_vec);

        long long s2 = 0, sq2 = 0;
        assert(p_vec->size == n);
        for(int i = 0; i < n; ++i)
        {
            if(i > 0) assert(p_vec->arr[i - 1] <= p_vec->arr[i]);
            s2 += p_vec->arr[i]; sq2 += (long long)p_vec->arr[i] * p_vec->arr[i];
        }
        assert(s2 == sum && sq2 == sumsq);
        destroy_vector(&p_vec);
    }
    printf("Sort tests passed...\n");

    /* ---------------------------------------------------------- */
    printf("\nTesting Deletions...\n");

    /* remove_start down to empty */
    p_vec = create_vector(0);
    for(int i = 1; i <= 5; ++i) insert_end(p_vec, i);
    assert(remove_start(p_vec) == SUCCESS);     EXPECT_VEC(p_vec, 2, 3, 4, 5);
    assert(remove_start(p_vec) == SUCCESS);     EXPECT_VEC(p_vec, 3, 4, 5);
    assert(remove_start(p_vec) == SUCCESS);     EXPECT_VEC(p_vec, 4, 5);
    assert(remove_start(p_vec) == SUCCESS);     EXPECT_VEC(p_vec, 5);
    assert(remove_start(p_vec) == SUCCESS);     EXPECT_EMPTY(p_vec);
    assert(is_vector_empty(p_vec) == TRUE);
    assert(remove_start(p_vec) == VECTOR_EMPTY);
    assert(remove_end(p_vec) == VECTOR_EMPTY);
    assert(get_vector_size(p_vec) == 0);

    /* remove_end down to empty */
    for(int i = 1; i <= 5; ++i) insert_end(p_vec, i);
    assert(remove_end(p_vec) == SUCCESS);       EXPECT_VEC(p_vec, 1, 2, 3, 4);
    assert(remove_end(p_vec) == SUCCESS);       EXPECT_VEC(p_vec, 1, 2, 3);
    assert(remove_end(p_vec) == SUCCESS);       EXPECT_VEC(p_vec, 1, 2);
    assert(remove_end(p_vec) == SUCCESS);       EXPECT_VEC(p_vec, 1);
    assert(remove_end(p_vec) == SUCCESS);       EXPECT_EMPTY(p_vec);
    assert(remove_end(p_vec) == VECTOR_EMPTY);
    assert(remove_start(p_vec) == VECTOR_EMPTY);
    destroy_vector(&p_vec);

    /* remove_index: every valid position of an 8 element vector, against a model */
    for(long long idx = 0; idx < 8; ++idx)
    {
        int m[16]; int n = 8;
        p_vec = create_vector(0);
        for(int i = 0; i < n; ++i) { m[i] = (i + 1) * 10; insert_end(p_vec, m[i]); }

        assert(remove_index(p_vec, idx) == SUCCESS);

        memmove(&m[idx], &m[idx + 1], (size_t)(n - idx - 1) * sizeof(int));
        n -= 1;

        assert(p_vec->size == n);
        for(int i = 0; i < n; ++i) assert(p_vec->arr[i] == m[i]);
        destroy_vector(&p_vec);
    }

    /* remove_index: always first / always last until empty */
    p_vec = create_vector(0);
    for(int i = 1; i <= 4; ++i) insert_end(p_vec, i);
    assert(remove_index(p_vec, 0) == SUCCESS);  EXPECT_VEC(p_vec, 2, 3, 4);
    assert(remove_index(p_vec, 0) == SUCCESS);  EXPECT_VEC(p_vec, 3, 4);
    assert(remove_index(p_vec, 1) == SUCCESS);  EXPECT_VEC(p_vec, 3);
    assert(remove_index(p_vec, 0) == SUCCESS);  EXPECT_EMPTY(p_vec);
    destroy_vector(&p_vec);

    /* remove_index: invalid indices must fail and leave the vector unchanged */
    p_vec = create_vector(0);
    insert_end(p_vec, 1); insert_end(p_vec, 2); insert_end(p_vec, 3);
    assert(remove_index(p_vec, -1) == INDEX_OUT_OF_BOUND);
    assert(remove_index(p_vec, -1000) == INDEX_OUT_OF_BOUND);
    assert(remove_index(p_vec, 3) == INDEX_OUT_OF_BOUND);             /* == size */
    assert(remove_index(p_vec, 4) == INDEX_OUT_OF_BOUND);
    assert(remove_index(p_vec, 1000000) == INDEX_OUT_OF_BOUND);
    EXPECT_VEC(p_vec, 1, 2, 3);
    destroy_vector(&p_vec);

    /* remove_index on an empty vector: current code reports INDEX_OUT_OF_BOUND */
    p_vec = create_vector(0);
    assert(remove_index(p_vec, 0) == INDEX_OUT_OF_BOUND);
    assert(remove_index(p_vec, -1) == INDEX_OUT_OF_BOUND);
    EXPECT_EMPTY(p_vec);
    destroy_vector(&p_vec);

    /* pre-sized vector */
    p_vec = create_vector(4);
    assert(remove_end(p_vec) == SUCCESS);
    assert(remove_start(p_vec) == SUCCESS);
    assert(remove_index(p_vec, 1) == SUCCESS);
    EXPECT_VEC(p_vec, 0);
    destroy_vector(&p_vec);

    /* ---------------------------------------------------------- */
    printf("\nTesting vector reuse after becoming empty...\n");

    p_vec = create_vector(0);
    for(int round = 0; round < 5; ++round)
    {
        for(int i = 0; i < 10; ++i) insert_end(p_vec, i + round);
        assert(get_vector_size(p_vec) == 10);
        while(is_vector_empty(p_vec) == FALSE) remove_start(p_vec);
        assert(get_vector_size(p_vec) == 0);

        assert(insert_start(p_vec, 1) == SUCCESS);
        assert(insert_end(p_vec, 2) == SUCCESS);
        assert(insert_at_index(p_vec, 0, 0) == SUCCESS);
        EXPECT_VEC(p_vec, 0, 1, 2);
        while(is_vector_empty(p_vec) == FALSE) remove_end(p_vec);
    }
    destroy_vector(&p_vec);

    /* failed operations must not change the size */
    p_vec = create_vector(0);
    remove_end(p_vec); remove_start(p_vec); remove_index(p_vec, 0);
    insert_at_index(p_vec, 5, 1);
    assert(get_vector_size(p_vec) == 0);
    destroy_vector(&p_vec);

    /* ---------------------------------------------------------- */
    printf("\nStress test...\n");

    p_vec = create_vector(0);
    for(int i = 0; i < 20000; ++i) insert_end(p_vec, i);
    assert(get_vector_size(p_vec) == 20000);
    for(int i = 0; i < 20000; ++i) assert(p_vec->arr[i] == i);
    for(int i = 0; i < 20000; ++i) assert(remove_end(p_vec) == SUCCESS);
    assert(is_vector_empty(p_vec) == TRUE);

    for(int i = 0; i < 5000; ++i) insert_start(p_vec, i);   /* reverse order */
    sort_vector(p_vec);                                       /* worst case */
    for(int i = 0; i < 5000; ++i) assert(p_vec->arr[i] == i);
    for(int i = 0; i < 5000; ++i) assert(remove_start(p_vec) == SUCCESS);
    assert(get_vector_size(p_vec) == 0);
    destroy_vector(&p_vec);

    for(int i = 0; i < 2000; ++i)                             /* create/destroy churn */
    {
        p_vec = create_vector(i % 50);
        insert_end(p_vec, i);
        insert_start(p_vec, i);
        remove_end(p_vec);
        destroy_vector(&p_vec);
    }

    /* ---------------------------------------------------------- */
    printf("\nRandomized test against a plain-array model (100000 ops)...\n");

    {
        int m[2048]; int n = 0;
        p_vec = create_vector(0);

        for(int step = 0; step < 100000; ++step)
        {
            seed ^= seed << 13; seed ^= seed >> 7; seed ^= seed << 17;
            int op  = (int)((seed >> 11) % 10);
            int val = (int)((seed >> 21) % 2001) - 1000;
            int pos = (n > 0) ? (int)((seed >> 33) % (unsigned)n) : 0;

            if(n >= 400 && op < 3) op = 3 + (op % 3);        /* keep size bounded */

            switch(op)
            {
            case 0:
                assert(insert_start(p_vec, val) == SUCCESS);
                memmove(&m[1], &m[0], (size_t)n * sizeof(int));
                m[0] = val; n += 1;
                break;
            case 1:
                assert(insert_end(p_vec, val) == SUCCESS);
                m[n] = val; n += 1;
                break;
            case 2:
                if(n == 0) assert(insert_at_index(p_vec, 0, val) == INDEX_OUT_OF_BOUND);
                else
                {
                    assert(insert_at_index(p_vec, pos, val) == SUCCESS);
                    memmove(&m[pos + 1], &m[pos], (size_t)(n - pos) * sizeof(int));
                    m[pos] = val; n += 1;
                }
                break;
            case 3:
                if(n == 0) assert(remove_start(p_vec) == VECTOR_EMPTY);
                else
                {
                    assert(remove_start(p_vec) == SUCCESS);
                    memmove(&m[0], &m[1], (size_t)(n - 1) * sizeof(int)); n -= 1;
                }
                break;
            case 4:
                if(n == 0) assert(remove_end(p_vec) == VECTOR_EMPTY);
                else { assert(remove_end(p_vec) == SUCCESS); n -= 1; }
                break;
            case 5:
                if(n == 0) assert(remove_index(p_vec, 0) == INDEX_OUT_OF_BOUND);
                else
                {
                    assert(remove_index(p_vec, pos) == SUCCESS);
                    memmove(&m[pos], &m[pos + 1], (size_t)(n - pos - 1) * sizeof(int)); n -= 1;
                }
                break;
            case 6:
                sort_vector(p_vec);
                for(int a = 0; a < n; ++a)                   /* insertion sort model */
                {
                    int key = m[a], b = a - 1;
                    while(b >= 0 && m[b] > key) { m[b + 1] = m[b]; b -= 1; }
                    m[b + 1] = key;
                }
                break;
            case 7:
            case 8:
            {
                int target = (n > 0 && (op == 7)) ? m[pos] : val;
                long long expect = -1;
                for(int i = 0; i < n; ++i) if(m[i] == target) { expect = i; break; }
                assert(find_data_in_vector(p_vec, target) == expect);
                break;
            }
            case 9:
                assert(get_vector_size(p_vec) == n);
                assert(is_vector_empty(p_vec) == (n == 0 ? TRUE : FALSE));
                break;
            }

            assert(p_vec->size == n);                        /* full comparison every step */
            for(int i = 0; i < n; ++i) assert(p_vec->arr[i] == m[i]);
        }
        destroy_vector(&p_vec);
    }
    printf("Randomized test passed...\n");

    /* ---------------------------------------------------------- */
    printf("\nTesting destroy...\n");

    p_vec = create_vector(10);
    destroy_vector(&p_vec);
    assert(p_vec == NULL);

    p_vec = create_vector(0);                   /* emptied vector (arr may be NULL) */
    insert_end(p_vec, 1);
    remove_end(p_vec);
    destroy_vector(&p_vec);
    assert(p_vec == NULL);

    destroy_vector(&p_vec);                     /* second destroy is harmless */
    assert(p_vec == NULL);

    printf("=== ALL VECTOR TESTS PASSED SUCCESSFULLY! ===\n");
}

