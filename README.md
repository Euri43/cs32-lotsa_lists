[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/Z6J1qvod)
# CS32-241-MP1

# User Manual

**Group Name**: NiftyShades_WESt  
**Group Members**: Almazan, Wyndell C.; Barbon, Alfonzo Euri P.; Reforma, Syrelle Joy P.

In the repository, it contains the following files:
- `README.md`
- `source_codes_O(1)` folder
  - `doubly_linked_list.c`
  - `dynamic_array.c`
  - `seq_of_trees.c`
  - `unit_tests.c`
- `source_codes_O(n)` folder
  - `dynamic_array_n.c`
  - `skip_list_n.c`
  - `unit_tests_n.c`
- `DETAILS.md`
- `PROOFS.md`

All source codes in the `source_codes_O(1)` folder contain implementations with O(1) reverse, while those in the `source_codes_O(n)` folder contain implementations with O(n) reverse. These folders also contain their respective source codes for unit testing. 

The proof sketches of every implementation can be found in `PROOFS.md`. If you want a more detailed explanation on the implementations of each of the 4 strategies, these details can be found in `DETAILS.md`.


# How are They Implemented?

## Doubly Linked List
The doubly linked list is implemented using the following:

- A `struct node` containing:
  - Pointers to struct node left and right of another node
- A `struct list` containing:
  - Pointers to struct node containing the leftmost and rightmost node
  - The size of the list (in int)
  - The state `is_reversed` (in bool) ← only applicable if the reverse is O(1)

Doubly linked list contains nodes (carries data) that are interlinked with each other using the left and right pointers to another node. To make a doubly linked list, it loops and accesses every element in the given sequence, allocates memory to every node, and copies elements from the sequence in the allocated memory, running in O(n) where n is the number of elements in the sequence.

In `push_left` and `push_right`, memory is allocated to every element that is inserted in the array. Then for every insertion, the connections of pointers are updated, and the size is incremented by 1. If the list is empty or the size is less than 0, then it will not push anything to the list. Since it utilizes pointers at the left and right, these functions run in O(1) for every insertion at the left and right. 

Similarly, `pop_left` and `push_right` are implemented by updating the connection of pointers at the leftmost and rightmost nodes and the nodes next to them. Once the leftmost and rightmost nodes are removed with the list having the updated pointers, the memory allocated in these nodes will be freed. Then, the size will decrease by 1. At the end, it should either return true if the popping was successful. If the list is empty or the size is less than or equal to 0, then it will return false. Since there are pointers to the leftmost and rightmost node, these functions can run in O(1).

`peek_right` and `peek_left` are implemented by accessing the data stored in the rightmost and leftmost node, respectively. If the list is empty or the size is less than or equal to 0 (invalid inputs), then the code will print

As for the size, it runs in O(1) by accessing the attribute size in the struct list. If there is no allocated memory for the list or the list does not exist, then the code will print the name of the error in the terminal and will stop running.

As for the get and set functions, they are almost identical in implementation, wherein they access the elements using the index without the use of any loops, achieving O(1). The only difference is that get will return the data stored in the desired index while set will change data. If the index is not within the range of the current number of elements in the array, then it will do nothing for the set function and will print the name of the error in the terminal and will stop running.

As for the reverse, we implemented it in two different ways similar to the way we implemented it in the doubly linked list.  For the O(n) reverse, whenever the reverse is called, it tries to copy the entire array but in reverse order. However, for the O(1) reverse, the attribute is_reversed (false by default) is used to achieve O(1). When the reverse function is called, it will flip it into !(is_reversed). If is_reversed is true, functions in the array (push, pop, peek, get, and set functions) will work in reverse. For instance, if push_left is called with is_reversed being true, then it will do push_right logic. 


## Dynamic Array

### Structure Definition
The dynamic array is implemented using the following:
- A `struct list` containing:
  - `start` (int): the first element in the array
  - `end` (int): the last element in the array
  - `size` (int): the current number of elements in the array
  - `capacity` (int): the capacity of the array
  - `array` (int64_t)

### Implementation
Dynamic array is basically a resizable array. To make a dynamic array, it loops and accesses every element in the given sequence, allocates array memory (`n*sizeof(int64_t)`), and copies elements from the sequence in the allocated memory, running in O(n) where n is the number of elements in the sequence.

In our implementation, we made use of a circular dynamic array to achieve O(1) amortized for the push and pop functions. In `push_left` and `push_right`, memory is only allocated if the capacity of the array is already full. If the array is full, the capacity is doubled. And if the list is empty or the size is less than 0, then it will not push anything to the list.

Pushing an element either on the left or right will only take O(1). Since it only doubles the capacity and copies the array into a new array (and frees the old array) only when the array capacity is full, then it is running O(1) amortized. This is because copying and resizing does not happen that frequently.

Meanwhile, `pop_left` and `pop_right` are implemented by decrementing the size attribute of the list. If the current number of elements in the array is less than half of the capacity of the array, then a copy of the array will be created with a capacity that is half of the capacity of the original array. Similar explanation with push, popping an element takes O(1). But when the number of elements is below half of the capacity, copying and resizing runs in O(n). If popping an element is successful, it will return true. If the array is empty or the size of the array is less than or equal to 0, then it will return false.

### Operations
- **peek_right** and **peek_left** are implemented by accessing the data stored in the rightmost and leftmost node, respectively. If the list is empty or the size is less than or equal to 0 (invalid inputs), then the code will print the name of the error in the terminal and will stop running.

- **size** runs in O(1) by accessing the attribute size in the `struct list`. If there is no allocated memory for the list or the list does not exist, then the code will print the name of the error in the terminal and will stop running.

- **get** and **set** functions are almost identical in implementation, wherein they access the elements using the index without the use of any loops, achieving O(1). The only difference is that `get` will return the data stored in the desired index while `set` will change data. If the index is not within the range of the current number of elements in the array, then it will do nothing for the `set` function and will print the name of the error in the terminal and will stop running.

- **reverse** is implemented in two different ways similar to the way we implemented it in the doubly linked list. For the O(n) reverse, whenever the reverse is called, it tries to copy the entire array but in reverse order. However, for the O(1) reverse, the attribute `is_reversed` (false by default) is used to achieve O(1). When the reverse function is called, it will flip it into `!is_reversed`. If `is_reversed` is true, functions in the array (push, pop, peek, get, and set functions) will work in reverse. For instance, if `push_left` is called with `is_reversed` being true, then it will do `push_right` logic.


## Skip List

### Structure Definition
### struct skip_node
The skip list is implemented using the following:

- `data`: An integer to store the value of the node.
- `next`: A pointer to the next node at the same level.
- `down`: A pointer to the node at the level below, if one exists.

### struct skip_list
- `head`: A pointer to the top-leftmost node in the skip list.
- `max_level`: An integer representing the maximum number of levels in the skip list.
- `probability`: A floating-point probability for determining whether a node gets promoted to a higher level.
- `size`: An integer representing the number of elements in the skip list.

## Implementation

The skip list is a probabilistic data structure designed for efficient search, insertion, and deletion operations. Nodes are stored in multiple levels, where each level is a sorted linked list. Higher levels allow for faster traversal through the skip list, achieving logarithmic complexity for most operations.

To create a skip list, memory is allocated for the `struct skip_list`, and an initial level is constructed with a head node pointing to `NULL`. The maximum level and promotion probability are configurable parameters. Constructing an empty skip list runs in O(1).

## Operations

### push
During insertion, the value is added to the appropriate position in the lowest level, ensuring the level remains sorted. Then, based on the promotion probability, the node may be promoted to higher levels. New levels are created as needed, up to the maximum level. Each promotion step involves updating pointers for the new node and its neighbors. Insertion runs in O(log n) on average due to the probabilistic balancing of levels.

### pop
During deletion, the value is located across all levels, and all references to the node are removed. Once the node is deleted from all levels, its memory is deallocated. If the value does not exist in the skip list, the operation is aborted. Deletion also runs in O(log n) on average.

### peek
The peek operation allows retrieval of the smallest or largest value in the skip list, depending on the requested position. Accessing these boundary nodes runs in O(1) since they are directly reachable via the head or the last node in the lowest level.

### size
The size operation runs in O(1), simply returning the current size attribute of the skip list.

### get and set
The `get` function retrieves the value stored at a specific index in the skip list, while `set` updates the value at that index. Both functions traverse the skip list levels to locate the desired index, running in O(log n). If the index is invalid, the operation is aborted.

### reverse
The reverse operation involves restructuring the skip list so that all elements are arranged in reverse order. In the O(n) implementation, nodes are reordered explicitly, adjusting all `next` and `down` pointers. 


## Sequence of Trees

### Structure Definitions
#### tree_node
Represents a single node in a tree. Each node contains:
- `val`: The integer value stored at the node (used at the leaf nodes).
- `left`, `right`: Pointers to the left and right children of the node.
- `leftmost_child`, `rightmost_child`: Pointers to the leftmost and rightmost leaf nodes in the subtree rooted at this node.

#### trees
Represents a tree in the sequence of trees. Each tree contains:
- `type`: The type of the tree, corresponding to the number of leaves (2^type).
- `root`: A pointer to the root of the tree.
- `leftmost`, `rightmost`: Pointers to the leftmost and rightmost nodes in the tree.
- `prev`, `next`: Pointers to the previous and next trees in the sequence.

#### list
Represents the sequence of trees, which contains:
- `size`: The total number of elements in the sequence.
- `head`, `tail`: Pointers to the first and last trees in the sequence.
- `is_reversed`: A boolean flag indicating whether the list is reversed.

### Operations

#### Construction
#### list *make(int n, int64_t *seq)
Constructs a sequence of trees from an array of integers. The sequence is divided into subtrees, which are inserted into the list while ensuring the tree types form a valid increasing-then-decreasing sequence.

#### Insertion

#### void push_left(list *l, int64_t v)
Inserts a new value at the left end of the sequence. If necessary, merges trees to maintain the tree type ordering.

#### void push_right(list *l, int64_t v)
Inserts a new value at the right end of the sequence. If necessary, merges trees to maintain the tree type ordering.

### Deletion

#### bool pop_left(list *l)
Removes the leftmost element from the sequence. The tree is unmerged if necessary, and nodes are freed.

#### bool pop_right(list *l)
Removes the rightmost element from the sequence. The tree is unmerged if necessary, and nodes are freed.

### Access

#### int64_t peek_left(list *l)
Returns the value of the leftmost element in the sequence.

#### int64_t peek_right(list *l)
Returns the value of the rightmost element in the sequence.

#### int size(list *l)
Returns the total number of elements in the sequence.

#### bool empty(list *l)
Checks if the sequence is empty.

#### int64_t get(list *l, int i)
Returns the value at index `i` in the sequence. The index is accessed by descending into the correct tree in the list.

#### void set(list *l, int i, int64_t v)
Sets the value at index `i` in the sequence to `v`. The index is accessed by descending into the correct tree in the list.

### Reversal

#### void reverse(list *l)
Reverses the order of the sequence by toggling the `is_reversed` flag. Operations are adjusted to handle reversed sequences.

### Merging and Unmerging

#### trees *merge(trees *x, trees *y)
Merges two trees of the same type into a new tree of a higher type.

#### trees *unmerge(trees *del_tree)
Splits a tree into two smaller trees of lower types, provided the tree type is greater than 0.

#### void merge_left(list *l)
Merges adjacent trees from the left side of the list to maintain a valid sequence of tree types.

#### void merge_right(list *l)
Merges adjacent trees from the right side of the list to maintain


# Unit Testing

## How to Compile and Run Tests

### Prerequisites
- Ensure you have gcc (GNU Compiler Collection) installed on your system.
- Open a terminal or command prompt (cmd on Windows).

### Steps

1. Navigate to the directory containing the source code files using the `cd` command in your terminal. For example:
    ```bash
    cd path\to\your\source\code
    ```

2. To compile the test cases with the implementation, use the following command:
    ```bash
    gcc -o test test.c unit_tests.c
    ```
    Replace `unit_tests.c` with the specific test file you want to use (e.g., `unit_tests_n.c` for alternative test cases).

3. Once compilation is successful, run the compiled program by entering:
    ```bash
    test
    ```

4. If all tests pass, you should see the following output in your command prompt:
    ```
    Test Case 1 passed: Initialization works correctly.
    Test Case 2 passed: Pop_left and pop_right work correctly.
    Test Case 3 passed: Push_left and push_right work correctly.
    Test Case 4 passed: Reverse works correctly.
    Test Case 5 passed: Set function works correctly.
    Test Case 6 passed: Size, get, and peek work correctly.
    Test Case 7 passed: Edge cases for empty list work correctly.
    Test Case 8 passed: Resizing works correctly.
    
    All tests passed!
    ```

## Adding Additional Unit Tests

If you wish to add more unit tests to verify additional scenarios or edge cases, follow these steps:

### 1. Create a New Test File
Create a new `.c` file (e.g., `unit_tests_extra.c`) in the same directory as your source code.

In this file:

- Include the necessary headers:
    ```c
    #include <stdio.h>
    #include "test.c" // Or the header where your list functions are defined
    ```

- Define your new test functions. Each test should validate specific functionality or edge cases. Example:
    ```c
    void test_push_pop_combination() {
        list_t* list = make();
        push_left(list, 10);
        push_right(list, 20);
        int val1 = pop_left(list);
        int val2 = pop_right(list);
        
        if (val1 == 10 && val2 == 20) {
            printf("Test Case X passed: Push and Pop combination works correctly.\n");
        } else {
            printf("Test Case X failed.\n");
        }
        destroy(list);
    }
    ```

- Write a `main()` function in the same file to call the test functions:
    ```c
    int main() {
        test_push_pop_combination();
        // Add calls to other test functions here.
        return 0;
    }
    ```

### 2. Compile the Test File
Use the same process as before to compile the new test file. For example:
    ```bash
    gcc -o test_extra test.c unit_tests_extra.c
    ```
    Replace `test_extra` with your desired output file name.

### 3. Run the Test File
Execute the compiled program in the terminal:
    ```bash
    test_extra
    ```
Verify that your new tests pass. Successful tests will print the corresponding "Test Case passed" messages.


## References

### For Dynamic Array:
- Falconer, D. (2024, January 21). Dynamic Arrays in C. YouTube. [https://www.youtube.com/watch?v=_KSKH8C9Gf0&t=568s](https://www.youtube.com/watch?v=_KSKH8C9Gf0&t=568s)
- Portfolio Courses. (2021b, July 11). Dynamic Memory Allocation | C Programming Tutorial. YouTube. [https://www.youtube.com/watch?v=R0qIYWo8igs](https://www.youtube.com/watch?v=R0qIYWo8igs)
- Quiwa, E. (2007). Data Structures, PH: Electronics Hobbyists Publishing House.
- Reducible. (2019, December 4). The Simple and Elegant Idea behind Efficient Dynamic Arrays. YouTube. [https://www.youtube.com/watch?v=Ij7NQ-0mIVA](https://www.youtube.com/watch?v=Ij7NQ-0mIVA)
- Stambaugh, N. (2024, May 5). Dynamic arrays in C. Medium. [https://medium.com/@nick-stambaugh/dynamic-arrays-in-c-fdc8a2f66b53](https://medium.com/@nick-stambaugh/dynamic-arrays-in-c-fdc8a2f66b53)

### For Skip List:
- Algorithms Lab. (2021, April 26). Skip Lists. YouTube. [https://www.youtube.com/watch?v=NDGpsfwAaqo&t=473s](https://www.youtube.com/watch?v=NDGpsfwAaqo&t=473s)
- Antonov, D. (2024, April 18). Skip list from scratch: A guide. HackerNoon. [https://hackernoon.com/skip-list-from-scratch-a-guide](https://hackernoon.com/skip-list-from-scratch-a-guide)
- MIT OpenCourseWare. (2016, March 5). 7. Randomization: Skip Lists. YouTube. [https://youtu.be/2g9OSRKJuzM?si=NdQ2JjMk2VMeqLOJ](https://youtu.be/2g9OSRKJuzM?si=NdQ2JjMk2VMeqLOJ)
- Wang, S. (2020, August 20). 2-3: Skip List. YouTube. [https://www.youtube.com/watch?v=UGaOXaXAM5M&t=562s](https://www.youtube.com/watch?v=UGaOXaXAM5M&t=562s)
- Wikimedia Foundation. (n.d.). Skip list. Wikipedia. [https://en.wikipedia.org/wiki/Skip_list](https://en.wikipedia.org/wiki/Skip_list)

### For Sequence of Trees:
- Akhtar, U. J. (2022, January 14). 6.2 Binomial Heap | Properties | Introduction | Structure Of Node | Advanced Data Structures. YouTube. [https://youtu.be/FtMzl6cmjkc?si=GFszk-z3uhNV1Iew](https://youtu.be/FtMzl6cmjkc?si=GFszk-z3uhNV1Iew)
- Akhtar, U. J. (2022, January 24). 6.3 Merge Operation in Binomial Heaps | Advanced Data Structures. YouTube. [https://www.youtube.com/watch?v=-82Wd64fxtw](https://www.youtube.com/watch?v=-82Wd64fxtw)
- Akhtar, U. J. (2022, January 31). 6.4 All Operations in Binomial Heaps | Advanced Data Structures. YouTube. [https://www.youtube.com/watch?v=ZN2Z2EITFC4](https://www.youtube.com/watch?v=ZN2Z2EITFC4)
- Codearchery. (2020, August 7). Problems on Asymptotic Analysis #4. YouTube. [https://www.youtube.com/watch?v=8K4CKGMjoS4](https://www.youtube.com/watch?v=8K4CKGMjoS4)
- GeeksforGeeks. (2024, December 16). Merge Two Binary Trees by doing Node Sum. [https://www.geeksforgeeks.org/merge-two-binary-trees-node-sum/](https://www.geeksforgeeks.org/merge-two-binary-trees-node-sum/)
- NeetCode. (2021c, February 4). Merge Two Binary Trees - Leetcode 617. YouTube. [https://www.youtube.com/watch?v=QHH6rIK3dDQ](https://www.youtube.com/watch?v=QHH6rIK3dDQ)
- Yang, E. (2020, February 9). Explaining the Binary Indexed Tree. Medium. [https://medium.com/@edison.cy.yang/explaining-the-binary-indexed-tree-34f27ad0a513](https://medium.com/@edison.cy.yang/explaining-the-binary-indexed-tree-34f27ad0a513)
