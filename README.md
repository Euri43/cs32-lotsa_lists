[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/Z6J1qvod)
# CS32-241-MP1

# User Manual

**Group Name**: NiftyShades_WESt  
**Group Members**: Almazan, Wyndell C.; Barbon, Alfonzo Euri P.; Reforma, Syrelle Joy P.

In the repository, it contains the following files:
- `README.md`
- `Reverse_O(1)` Folder
  - `Doubly_linked_list.c`
  - `Dynamic_array.c`
  - `Skip_list.c`
  - `Sequence_of_trees.c`
  - `Unit_Test.c`
- `Reverse_O(n)` Folder
  - `Doubly_linked_list_n.c`
  - `Dynamic_array_n.c`
  - `Skip_list_n.c`
  - `Sequence_of_trees_nc`
  - `Unit_Test_n.c`
- `DETAILS.md`
- `PROOFS.md`

To check the implementation of the dynamic list using the four categories with O(1) reverse, click the `Reverse_O(1)` Folder and open all the files inside that folder. If you want to check the implementations with O(n) reverse, then click the `Reverse_O(n)` Folder and open all the files inside that folder.

The proof sketches of time complexities of every implementation can be found in `PROOFS.md`. If you want a more detailed explanation for the implementation of every function, these details can be found in `DETAILS.md`.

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

## 1. Structure Definitions

### skip_node
This structure represents a single node in the skip list. Each node stores:
- `value`: The integer value held by the node.
- `next`: Pointer to the next node in the same layer.
- `below`: Pointer to the node directly below in the layer beneath (if it exists).
- `prev`: Pointer to the previous node in the same layer.

The inclusion of `prev` allows efficient backward traversal, which is important for operations like `reverse`.

### list
This structure represents the skip list itself:
- `layers[MAX_NUM_OF_LAYERS]`: Array of pointers to sentinel nodes for each layer. Sentinel nodes simplify operations by acting as "dummy heads."
- `rightmost`: Pointer to the rightmost node in the bottom layer, allowing efficient access to the last element.
- `size`: Tracks the total number of elements in the skip list.
- `max_level`: Tracks the current maximum level of the skip list. This reduces unnecessary traversal of empty layers.

## 2. Helper Functions

### coin_flip()
Simulates a coin toss to determine whether a node should be promoted to a higher layer. This is essential for skip lists, as it maintains the probabilistic balancing of layers.

### create_node(value)
Allocates memory for a new `skip_node` and initializes its fields. Used throughout the implementation to dynamically create new nodes.

## 3. Core Functionality

### make(int n, int64_t *seq)
Creates a skip list and initializes it with an array of integers.

#### Algorithm:
- Sentinel nodes for each layer are created first to serve as "dummy heads."
- The base layer is populated by inserting nodes sequentially from the input array.
- Each node is considered for promotion to higher layers based on `coin_flip`.
- If promoted, a copy of the node is added to the higher layer and linked to the lower-level node using `below`.

#### Reasoning:
This ensures that nodes are evenly distributed across layers, making searches faster. The topmost layers contain fewer nodes, while the base layer contains all elements, maintaining the structure's efficiency.

### push_left(list *l, int64_t v)
Inserts a new value at the beginning of the skip list.

#### Algorithm:
- The new node is inserted at the beginning of the base layer.
- The node is considered for promotion, and if promoted, it is inserted at the beginning of the corresponding higher layers.

#### Why this algorithm?
Insertion at the leftmost position is direct and efficient due to the sentinel node. Promotion ensures probabilistic balancing.

### push_right(list *l, int64_t v)
Inserts a new value at the end of the skip list.

#### Algorithm:
- The new node is added after the rightmost node in the base layer.
- The node is considered for promotion, and promoted nodes are added at the end of higher layers.

#### Why this algorithm?
Maintaining the rightmost pointer allows quick access to the end of the list. Promotion ensures the skip list remains balanced.

### pop_left(list *l)
Removes the first element from the skip list.

#### Algorithm:
- The node at the start of the base layer is removed.
- Nodes corresponding to the same value in higher layers are also removed.

#### Why this algorithm?
By traversing each layer, the integrity of the skip list structure is preserved.

### pop_right(list *l)
Removes the last element from the skip list.

#### Algorithm:
- The rightmost node in the base layer is removed.
- Nodes corresponding to the same value in higher layers are also removed.

#### Why this algorithm?
The rightmost pointer allows quick access to the last element. Traversing higher layers ensures the structure remains consistent.

### peek_left(list *l) and peek_right(list *l)
Return the value of the first or last element, respectively, without modifying the list. Efficient because the list maintains pointers to both ends.

### size(list *l) and empty(list *l)
Return the size of the list and whether it is empty, respectively. Both operations are constant-time (O(1)).

### get(list *l, int i)
Retrieves the value at the i-th position in the list.

#### Algorithm:
- Traverses the base layer until the i-th node is reached.

#### Why this algorithm?
Access in the base layer is direct and doesn't require searching through higher layers.

### set(list *l, int i, int64_t v)
Updates the value at the i-th position.

#### Algorithm:
- Traverses the base layer to locate the i-th node.
- Updates the node's value and propagates the change to higher layers.

#### Why this algorithm?
Ensures consistency across all layers.

### reverse(list *l)
Reverses the order of the elements in the skip list.

#### Algorithm:
- Reverses the `next` and `prev` pointers in the base layer.
- Updates higher layers to maintain the `below` links.

#### Why this algorithm?
Reversing the base layer first simplifies the process. Higher layers are adjusted to ensure integrity.

## 4. Key Design Choices

### Probabilistic Balancing:
The use of `coin_flip` ensures the skip list remains balanced without requiring explicit rebalancing. This provides logarithmic complexity for most operations.

### Sentinel Nodes:
Sentinel nodes simplify edge cases (e.g., inserting at the beginning or end of a layer).

### Memory Efficiency:
By dynamically allocating nodes and limiting promotions to `MAX_NUM_OF_LAYERS`, memory usage is controlled.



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
