#include <assert.h>
#include <stdio.h>
#include "" //put the filename of the source code (the .c file) you want to test using this unit test to import it 

void run_tests() {
    // Test Case 1: Create a list and check initial properties
    int64_t initial[] = {1, 2, 3};
    list *test_list = make(3, initial);

    assert(size(test_list) == 3);
    assert(peek_left(test_list) == 1);
    assert(peek_right(test_list) == 3);
    assert(get(test_list, 0) == 1);
    assert(get(test_list, 1) == 2);
    assert(get(test_list, 2) == 3);

    printf("\nTest Case 1 passed: Initialization works correctly.\n");

    // Test Case 2: Pop until empty (use pop_left and pop_right alternately) and check emptiness

    assert(!empty(test_list));
    assert(pop_left(test_list));
    assert(pop_right(test_list));
    assert(pop_left(test_list));
    assert(size(test_list) == 0);
    assert(empty(test_list));

    assert(!pop_left(test_list));
    assert(!pop_right(test_list));
    assert(size(test_list) == 0);
    assert(empty(test_list));

    printf("Test Case 2 passed: Pop_left and pop_right work correctly \n");

    // Test Case 3: From an empty list, push elements (use push_left and push_right alternately)

    push_left(test_list, 1);
    push_right(test_list, 2);
    push_left(test_list, 3);
    push_right(test_list, 4); // at this point, the list must be: test_list[] = {3,1,2,4} 
    assert(size(test_list) == 4);
    assert(!empty(test_list));
    assert(get(test_list,0) == 3);
    assert(get(test_list,1) == 1);
    assert(get(test_list,2) == 2);
    assert(get(test_list,3) == 4);
    assert(peek_left(test_list) == 3);
    assert(peek_right(test_list) == 4);
    
    printf("Test Case 3 passed: Push_left and push_right work correctly \n");

    // Test Case 4: Reverse
    reverse(test_list); // at this point, the list must be: test_list[] = {4,2,1,3}
    assert(size(test_list) == 4); // even length
    assert(!empty(test_list));
    assert(get(test_list,0) == 4);
    assert(get(test_list,1) == 2);
    assert(get(test_list,2) == 1);
    assert(get(test_list,3) == 3);
    assert(peek_left(test_list) == 4);
    assert(peek_right(test_list) == 3);

    // Reversing back to original
    reverse(test_list); // at this point, the list must be: test_list[] = {3,1,2,4} 
    assert(size(test_list) == 4); 
    assert(!empty(test_list));
    assert(get(test_list,0) == 3);
    assert(get(test_list,1) == 1);
    assert(get(test_list,2) == 2);
    assert(get(test_list,3) == 4);
    assert(peek_left(test_list) == 3);
    assert(peek_right(test_list) == 4);

    assert(pop_left(test_list));
    assert(pop_right(test_list));
    assert(pop_left(test_list));
    assert(pop_right(test_list)); // at this point, the list must be: test_list[] = {}
    assert(empty(test_list));
    assert(size(test_list)==0);

    // Here, we tests multiple reverse calls and odd and even lengths
    push_left(test_list,1);
    push_right(test_list,2);
    push_left(test_list,0); // at this point, the list must be: test_list[] = {0,1,2}
    assert(size(test_list) == 3); // odd length
    assert(!empty(test_list));
    assert(get(test_list,0) == 0);
    assert(get(test_list,1) == 1);
    assert(get(test_list,2) == 2);
    assert(peek_left(test_list) == 0);
    assert(peek_right(test_list) == 2);
    
    reverse(test_list); // at this point, the list must be: test_list[] = {2,1,0}
    assert(size(test_list) == 3);
    assert(!empty(test_list));
    assert(get(test_list,0) == 2);
    assert(get(test_list,1) == 1);
    assert(get(test_list,2) == 0);
    assert(peek_left(test_list) == 2);
    assert(peek_right(test_list) == 0);

    reverse(test_list); // at this point, the list must be: test_list[] = {0,1,2}
    assert(size(test_list) == 3);
    assert(!empty(test_list));
    assert(get(test_list,0) == 0);
    assert(get(test_list,1) == 1);
    assert(get(test_list,2) == 2);
    assert(peek_left(test_list) == 0);
    assert(peek_right(test_list) == 2);

    printf("Test Case 4 passed: Reverse works correctly \n");
    // Test Case 5: Set Function 

    set(test_list,0,20);
    set(test_list,1,21);
    set(test_list,2,22); // at this point, the list must be: test_list[] = {20,21,22}
    assert(size(test_list) == 3); 
    assert(!empty(test_list));
    assert(get(test_list,0) == 20);
    assert(get(test_list,1) == 21);
    assert(get(test_list,2) == 22);
    assert(peek_left(test_list) == 20);
    assert(peek_right(test_list) == 22);

    reverse(test_list); // at this point, the list must be: test_list[] = {20,21,22}
    set(test_list,0, 4);
    set(test_list,1, 5);
    set(test_list,2, 6); // at this point, the list must be: test_list[] = {4,5,6}

    assert(size(test_list) == 3);
    assert(!empty(test_list));
    assert(get(test_list,0) == 4);
    assert(get(test_list,1) == 5);
    assert(get(test_list,2) == 6);
    assert(peek_left(test_list) == 4);
    assert(peek_right(test_list) == 6);
 
    reverse(test_list);// at this point, the list must be: test_list[] = {6,5,4}
    assert(size(test_list) == 3);
    assert(!empty(test_list));
    assert(get(test_list,0) == 6);
    assert(get(test_list,1) == 5);
    assert(get(test_list,2) == 4);
    assert(peek_left(test_list) == 6);
    assert(peek_right(test_list) == 4);
    
    push_right(test_list, 3);
    push_right(test_list, 2);
    push_left(test_list, 7);
    push_left(test_list, 8);
    push_left(test_list, 9); 
    reverse(test_list); // at this point, the list must be: test_list[] = {2,3,4,5,6,7,8,9}

    assert(size(test_list) == 8);
    assert(!empty(test_list));
    assert(get(test_list,0) == 2);
    assert(get(test_list,1) == 3);
    assert(get(test_list,2) == 4);
    assert(get(test_list,3) == 5);
    assert(get(test_list,4) == 6);
    assert(get(test_list,5) == 7);
    assert(get(test_list,6) == 8);
    assert(get(test_list,7) == 9);
    assert(peek_left(test_list) == 2);
    assert(peek_right(test_list) == 9);

    printf("Test Case 5 passed: Set function works correctly \n");

    // Test Case 6: One Element 
    while(!empty(test_list)){
        pop_right(test_list);
    }

    assert(size(test_list) == 0);
    assert(empty(test_list));
    push_left(test_list, 42);
    assert(size(test_list) == 1);
    assert(peek_left(test_list) == 42);
    assert(peek_right(test_list) == 42);

    // if it reached this point, other functions are working correctly
    printf("Test Case 6 passed: Size, get, and peek work correctly\n");

    // Edge cases for empty list have also been satisfied at this point
    printf("Test Case 7 passed: Edge cases for empty list work correctly\n");


    // Test 9: Resizing
    for (int i = 0; i < 1000; i++) {
        push_right(test_list, i);
    }

    assert(size(test_list) == 1001);

    for (int i = 0; i < 1000; i++) {
        assert(get(test_list, i + 1) == i);
    }

    printf("Test Case 8 passed: Resizing works correctly\n\n");
    free(test_list);
    printf("All tests passed!\n\n");
}

void main(){
    run_tests();
}
