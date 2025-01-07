[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/Z6J1qvod)
# CS32-241-MP1

User Manual

In the repository, it contains the following files:
README.md
Reverse_O(1) Folder
Doubly_linked_list.c
Dynamic_array.c
Skip_list.c
Sequence_of_trees.c
Unit_Test.c
Reverse_O(n) Folder
Doubly_linked_list_n.c
Dynamic_array_n.c
Skip_list_n.c
Sequence_of_trees_nc
Unit_Test_n.c
DETAILS.md
PROOFS.md

To check the implementation of the dynamic list using the four categories with O(1) reverse, click the Reverse_O(1) Folder and open all the files inside that folder. If you want to check the implementations with O(n) reverse, then click the Reverse_O(n) Folder and open all the files inside that folder.

To know how to use the Unit_test.c to test the different implementations, click this link.

To know how the 4 categories were implemented, click this link.

Resources can be found at the end of this document. To check them, you can click this link.

The proof sketches of time complexities of every implementation can be found in PROOFS.md. If you want a more detailed explanation for the implementation of every function, these details can be found in DETAILS.md.







How are They Implemented?

Doubly Linked List
The doubly linked list is implemented using the following:
a struct node containing:
Pointers to struct node left and right of an another node
A struct list containing:
Pointers to struct node containing the leftmost and rightmost node
The size of the list (in int)
The state is_reversed (in bool) ← only applicable if the reverse is O(1)

Double linked list contains nodes (carries data) that are interlinked with each other using the left and right pointers to another node. To make a doubly linked list, it loops and access every element in the given sequence, allocates memory to every node, and copies elements from the sequence in the allocated memory, running in O(n) where n is the number of elements in the sequence.

In push_left and push_right, a memory is allocated to every element that is inserted in the array. Then for every insertion, the connections of pointers are updated, and the size is incremented by 1. If the list is empty or the size is less than 0, then it will not push anything to the list. Since it utilizes pointers at the left and right, these functions run in O(1) for every insertion at the left and right. 

Similarly, pop_left and push_right is implemented by updating the connection of pointers at the leftmost and rightmost nodes and the nodes next to them. Once the leftmost and rightmost nodes are removed with the list having the updated pointers, the memory allocated in these nodes will be freed. Then, the size will decrease by 1. At the end, it should either return true if the popping was successful. If the list is empty or the size is less than or equal to 0, then it will return false. Since there are pointers to the leftmost and rightmost node, these functions can run in O(1).

Peek_right and peek_left are implemented by accessing the data stored in the rightmost and leftmost node, respectively. If the list is empty or the size is less than or equal to 0 (invalid inputs), then code will print the name of the error in the terminal and will stop running.

As for the size, it runs in O(1) by accessing the attribute size in the struct list. If there is no allocated memory for the list or the list does not exist, then the code will print the name of the error in the terminal and will stop running.

As for the get and set functions, they are almost identical in implementation, wherein it loops through the nodes until it is in the right index or position. The only difference is that get will return the data stored in the desired node while set will change data stored in the node. If the index is not within the range of the current number of elements in the array, then it will do nothing for the set function and will print the name of the error in the terminal and will stop running.

As for the reverse, we implemented it in two different ways. For the O(n) reverse, whenever the reverse is called, it tries to copy the entire array but in reverse order. However, for the O(1) reverse, the attribute is_reversed (false by default) is used to achieve O(1). When reverse function is called, it will flip it into !(is_reversed). If is_reversed is true, functions in the array (push, pop, peek, get, and set functions) will work in reverse. For instance, if push_left is called with is_reversed being true, then it will do push_right logic. 


Dynamic Array
The doubly linked list is implemented using the following:
A struct list containing:
start (int) ← the first element in the array
end (int) ← the last element in the array
Size (int) ← the current number of elements in the array
Capacity (int) ← the capacity of the array
Array (int64_t) 

Dynamic array is basically a resizable array. To make a dynamic array, it loops and access every element in the given sequence, allocates array memory (n*sizeof(int64_t)), and copies elements from the sequence in the allocated memory, running in O(n) where n is the number of elements in the sequence.

In our implementation, we made use of a circular dynamic array to achieve O(1) amortized for the push and pop functions.  In push_left and push_right, a memory is only allocated if the capacity of the array is already full. If the array is full, the capacity is doubled. And if the list is empty or the size is less than 0, then it will not push anything to the list. 

Pushing an element either on the left or right will only take O(1). Since it only doubles the capacity and copies the array into a new array (and free the old array) only when the array capacity is full, then it is running O(1) amortized. This is because copying and resizing does not happen that frequently.

Meanwhile, pop_left and push_right is implemented by decrementing the size attribute of the list. If the current number of elements of the array is less than half of the capacity of the array, then a copy of the array will be created with a capacity that is half of the capacity of the original array. Similar explanation with push, popping an element takes O(1). But when the number of elements is below the half of the capacity, copying and resizing runs in O(n). If popping an element is successful, it will return true. If the array is empty or the size of the array is less than or equal to 0, then it will return false.

Peek_right and peek_left are implemented by accessing the data stored in the rightmost and leftmost node, respectively. If the list is empty or the size is less than or equal to 0 (invalid inputs), then code will print the name of the error in the terminal and will stop running.

As for the size, it runs in O(1) by accessing the attribute size in the struct list. If there is no allocated memory for the list or the list does not exist, then the code will print the name of the error in the terminal and will stop running.

As for the get and set functions, they are almost identical in implementation, wherein they access the elements using the index without the use of any loops, achieving O(1). The only difference is that get will return the data stored in the desired index while set will change data. If the index is not within the range of the current number of elements in the array, then it will do nothing for the set function and will print the name of the error in the terminal and will stop running.

As for the reverse, we implemented it in two different ways similar to the way we implemented it in the doubly linked list.  For the O(n) reverse, whenever the reverse is called, it tries to copy the entire array but in reverse order. However, for the O(1) reverse, the attribute is_reversed (false by default) is used to achieve O(1). When the reverse function is called, it will flip it into !(is_reversed). If is_reversed is true, functions in the array (push, pop, peek, get, and set functions) will work in reverse. For instance, if push_left is called with is_reversed being true, then it will do push_right logic. 
