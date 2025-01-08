# DETAILS

## Doubly Linked List

The doubly linked list is implemented using the following:

### Structure Definitions
- A `struct node` containing:
  - Pointers to `struct node` left and right of another node
- A `struct list` containing:
  - Pointers to `struct node` containing the leftmost and rightmost node
  - The size of the list (in `int`)
  - The state `is_reversed` (in `bool`) ← only applicable if the reverse is O(1)

### Implementation
Doubly linked list contains nodes (carries data) that are interlinked with each other using the left and right pointers to another node. To make a doubly linked list, it loops and accesses every element in the given sequence, allocates memory to every node, and copies elements from the sequence in the allocated memory, running in O(n) where n is the number of elements in the sequence.

In `push_left` and `push_right`, memory is allocated to every element that is inserted in the array. Then for every insertion, the connections of pointers are updated, and the size is incremented by 1. If the list is empty or the size is less than 0, then it will not push anything to the list. Since it utilizes pointers at the left and right, these functions run in O(1) for every insertion at the left and right.

Similarly, `pop_left` and `push_right` are implemented by updating the connection of pointers at the leftmost and rightmost nodes and the nodes next to them. Once the leftmost and rightmost nodes are removed with the list having the updated pointers, the memory allocated to these nodes will be freed. Then, the size will decrease by 1. At the end, it should either return true if the popping was successful. If the list is empty or the size is less than or equal to 0, then it will return false. Since there are pointers to the leftmost and rightmost node, these functions can run in O(1).

`Peek_right` and `peek_left` are implemented by accessing the data stored in the rightmost and leftmost node, respectively. If the list is empty or the size is less than or equal to 0 (invalid inputs), then the code will print the name of the error in the terminal and will stop running.

As for the `size`, it runs in O(1) by accessing the attribute size in the `struct list`. If there is no allocated memory for the list or the list does not exist, then the code will print the name of the error in the terminal and will stop running.

As for the `get` and `set` functions, they are almost identical in implementation, wherein it loops through the nodes until it is in the right index or position. The only difference is that `get` will return the data stored in the desired node while `set` will change data stored in the node. If the index is not within the range of the current number of elements in the array, then it will do nothing for the `set` function and will print the name of the error in the terminal and will stop running.

As for the `reverse`, we implemented it with O(1) Reverse. For the O(1) reverse, the attribute `is_reversed` (false by default) is used to achieve O(1). When the reverse function is called, it will flip it into `!is_reversed`. If `is_reversed` is true, functions in the array (push, pop, peek, get, and set functions) will work in reverse. For instance, if `push_left` is called with `is_reversed` being true, then it will do `push_right` logic.

## Dynamic Array

### Structure Definition
The dynamic array is implemented using the following:
- A `struct list` containing:
  - `start` (int) ← the first element in the array
  - `end` (int) ← the last element in the array
  - `size` (int) ← the current number of elements in the array
  - `capacity` (int) ← the capacity of the array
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

- **reverse** is implemented in two different ways similar to the way we implemented it in the doubly linked list. For the O(n) reverse, whenever the reverse is called, it tries to copy the entire array but in reverse order. However, for the O(1) reverse, the attribute `is_reversed` (false by default) is used to achieve O(1). When the reverse  function is called, it will flip it into !(is_reversed). If is_reversed is true, functions in the array (push, pop, peek, get, and set functions) will work in reverse. For instance, if push_left is called with is_reversed being true, then it will do push_right logic.
