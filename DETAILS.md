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

# Detailed Explanation of Skip List Implementation

This document provides an in-depth explanation of the implementation details of the skip list data structure. Each function and aspect of the code is discussed to offer clarity and context for its purpose and mechanics.

##Skip List
### Structure Definitions
#### skip_node
This structure represents an individual node in the skip list. Each node contains:
- A value (`int64_t`)
- Pointers to the next node in the same layer (`next`)
- The node in the layer below (`below`)
- The previous node in the same layer (`prev`)

#### list
This structure defines the skip list itself, including:
- An array of sentinel nodes for each layer (`layers`)
- A pointer to the rightmost node in the base layer (`rightmost`)
- The current number of elements (`size`)
- The maximum level of the skip list (`max_level`)

### Helper Functions
### coin_flip
This function simulates a coin toss to determine whether a node is promoted to the next layer. It returns true with a 50% probability, ensuring a balanced skip list structure.

### create_node
Located in the helper section, this function dynamically allocates memory for a new `skip_node`, initializes its fields, and returns a pointer to the node. This is a crucial utility for constructing the skip list.

### Key Operations
#### make
This function initializes a new skip list. It takes an integer `n` (number of elements) and an array of integers `seq` as input. It:
- Creates sentinel nodes for each layer.
- Inserts elements into the base layer in sequence.
- Uses the `coin_flip` function to determine promotions for newly added nodes.
- Updates the maximum level of the skip list (`max_level`).

#### push_left
This function inserts a value at the start of the skip list:
- The new node is added at the beginning of the base layer.
- If the list was previously empty, the rightmost pointer is updated.
- The node may be promoted to higher layers based on the `coin_flip` function, and links are adjusted accordingly.

#### push_right
This function adds a value to the end of the skip list:
- Inserts the new node at the end of the base layer.
- Updates the rightmost pointer.
- Promotes the node to higher layers using the `coin_flip` function, similar to `push_left`.

#### pop_left
This function removes the first element from the skip list:
- Traverses all layers to locate and remove corresponding nodes.
- Frees memory for the removed nodes.
- Updates the size of the list and adjusts the rightmost pointer if the list becomes empty.

#### pop_right
This function removes the last element from the skip list:
- Traverses each layer to find and remove the last node.
- Adjusts pointers and frees memory for removed nodes.
- Updates the rightmost pointer.

#### peek_left
Retrieves the value of the first element in the base layer. Returns -1 if the list is empty.

#### peek_right
Retrieves the value of the last element in the base layer. Returns -1 if the list is empty.

#### size
Returns the current number of elements in the skip list.

#### empty
Checks whether the skip list is empty. Returns true if the size is 0.

#### get
Fetches the value of the element at a specified index `i` in the base layer:
- Validates the index.
- Traverses the base layer to find the corresponding node.
- Returns the value of the node, or -1 for invalid indices.

#### set
Updates the value of the element at a specified index `i`:
- Locates the node in the base layer.
- Updates the value in the node and propagates changes to nodes in higher layers linked to it.

#### reverse
Reverses the order of elements in the skip list:
- Traverses and reverses the `next` and `prev` pointers in the base layer.
- Updates the rightmost pointer.
- Reverses the links in higher layers to maintain consistency.

### Implementation Details
#### Layer Management
- Each layer is managed independently, and links between layers ensure efficient traversal.
- The `coin_flip` function balances the skip list by probabilistically promoting nodes.

#### Memory Management
- Nodes are dynamically allocated and freed during insertion and deletion to optimize memory usage.
- Care is taken to avoid memory leaks by ensuring all nodes are properly freed when removed.

#### Edge Cases
- Operations handle edge cases such as empty lists, invalid indices, and boundary conditions gracefully.
- Functions like `pop_left` and `pop_right` adjust pointers to maintain list integrity even when the list becomes empty.


## Sequence of Trees 

The dynamic list is implemented using the Sequence of Trees (SOT) strategy. This approach combines data structures—linked lists and trees—by representing and implementing a doubly linked list of perfect binary trees. The list is initialized using a struct with the following attributes:

- `int size`: The current number of elements in the list.
- `trees head`: A pointer to the head (starting element) of the list in the SOT.
- `trees tail`: A pointer to the tail (ending element) of the list in the SOT.
- `bool is_reversed`: An indicator of whether the list is reversed or not.

This initialization is supported by two additional structures, `tree_node` and `trees`. The struct `tree_node` defines the structure of a single node in the tree and its key connections, while the struct `trees` defines the structure of the tree itself. Their attributes are listed below:

### Struct Definitions

#### tree_node
- `int64_t val`: Stores the value of each element in the list.
- `tree_node* left`: Pointer to the left child of the node.
- `tree_node* right`: Pointer to the right child of the node.
- `tree_node* leftmost_child`: Pointer to the leftmost node/child in the binary tree.
- `tree_node* rightmost_child`: Pointer to the rightmost node/child in the binary tree.

#### trees
- `int type`: Indicates the tree type `k`, where `k` is the height of the tree (`k ≥ 0`). This determines the number of leaves in the tree.
- `tree_node* root`: Pointer to the root of the binary tree.
- `tree_node* leftmost`: Pointer to the leftmost node/child in the perfect binary tree.
- `tree_node* rightmost`: Pointer to the rightmost node/child in the perfect binary tree.
- `trees* prev`: Pointer to the previous tree in the doubly linked list.
- `trees* next`: Pointer to the next tree in the doubly linked list.

### Core Operations

#### Make Function
- Creates a single tree for each element in a list of size `n`.
- Finds the middle element in the sequence and inserts it as a tree into the doubly linked list of trees.
- Traverses from `i = 1` (the midpoint is already inserted) up to the middle element, creating and inserting trees on both sides.
- Performs merging (if possible) using the concept of a binomial heap to create larger trees.
- This process ensures that the list follows a rule of concatenating increasing and decreasing sequences.

#### Push_left Function
- Checks if the list is reversed.
- Calls `make_tree` to create a single-node tree for insertion.
- If the list is in its original order, inserts the tree at the head. If reversed, inserts the tree at the tail.
- Performs merging (if possible) to maintain the SOT structure of perfect binary trees.

#### Push_right Function
- Similar to `push_left` but handles insertion at the tail in the original order (or at the head if reversed).

#### Pop_left Function
- Checks if the list is reversed.
- Deletes the single-node tree at the head (or at the tail if reversed).
- Calls a helper function `pop` to handle node deletion.

#### Pop_right Function
- Similar to `pop_left` but handles deletion at the tail (or the head if reversed).

#### Peek_left Function
- Uses the leftmost pointer to access the leftmost node of each tree.
- Retrieves the single-node tree at the head (or tail if reversed).

### Peek_right Function
- Uses the rightmost pointer to access the rightmost node of each tree.
- Retrieves the single-node tree at the tail (or head if reversed).

#### Size Function
- Returns the size of the list.
- Runs in `O(1)`.

#### Empty Function
- Returns true if the list is empty or invalid, otherwise false.
- Runs in `O(1)`.

#### Get Function
- Traverses the linked trees to find the tree containing the `i`-th element.
- Calls `go_down` to traverse the tree and retrieve the value.
- Runs in `O(log n)`.

#### Set Function
- Similar to `get` but replaces the `i`-th element with a new value.
- Also calls `go_down`.

#### Reverse Function
- Toggles the `is_reversed` flag to reverse the list or restore its original order.

### Helper Functions

#### Set_node_val
- Creates a type-0 tree (single node) with the specified value.
- Initializes the node's left and right child pointers to NULL.
- Sets itself as its own `leftmost_child` and `rightmost_child`.

#### Make_tree_0
- Creates a type-0 tree and connects it to the list.
- Calls `set_node_val` to initialize the root, leftmost, and rightmost nodes.

#### Merge
- Combines two trees of the same type into a larger tree.
- Creates a new root and increments the tree type.
- Frees the memory of the original trees and returns the merged tree.
- Runs in `O(1)`.

#### Merge_left and Merge_right
- Check for possible merges at the head or tail of the list.
- Restore connections and maintain SOT structure.
- Run in `O(log n)`.

#### Unmerge
- Splits a tree into two smaller trees.
- Decrements the tree type by 1.
- Updates connections and returns the resulting trees.
- Runs in `O(1)`.

#### Unmerge_left and Unmerge_right
- Handle unmerging at the head or tail of the list.
- Insert the resulting trees back into the list and check for further merging.

#### Pop
- Handles node deletion at the head or tail by calling `unmerge_left` or `unmerge_right`.
- Runs in `O(log n)`.

#### Go_down
- Traverses down a tree to the targeted leaf.
- Uses bitmasking to determine the traversal direction (left or right).
- Runs in `O(log n)`.
