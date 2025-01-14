# PROOF SKETCHES

## Dynamic Array
## 1. make function - O(1)
Let l be the length of the list and l = n.
In the make function,
- it takes O(1) to allocate memory to a list
- it takes O(l) to allocate memoery to an array with size n (or l)
- since it runs through the loop from i=0 to n, it takes O(l) to assign and copy every element from the given input sequence to the newly allocated memory of the array
- it takes O(1) to set the default values of the fields of a list

So,
O(l) + O(l) + O(1) + O(1) &rarr; 0(l)
Hence, makes function runs o(l).

## 2. Push Left and Push Right - O(1) Amortized
Let n be the current number of elements in the array.

Since we are using a circular array, we can fill up the capacity of the array before doubling the current capacity of the array. This allows us to avoid shifiting of elements every time we push or insert an element, helping the push achieve O(1) most of the time.

- **Over n operations,**
    - **Cost of Doubling the Capacity:**
        Starting from 1 element:
        (1 + 2 + 4 + ... + n)
        = (n + n/2 + n/4 + ... + 4 + 2 + 1)
        = [(1 - 2 * log2(n) + 1) / (1 - 2)] = 2n - 1 ∈ O(n)

- **Cost of Inserting n Elements:**
    - Since per insert takes O(1), inserting elements n times takes O(n).
    Total Cost / number of operations = [O(n) + O(n)] / n = O(n) / n = O(1)
    Thus, it takes O(1) amortized for push functions.


## Pop Right and Pop Left - O(1) Amortized
Since we are using a circular dynamic array, we do not need to shift elements when we pop, especially from the left. We simply need to reduce the size of the list. Once the current number of elements in the array is less than half of the current capacity of the array (when it gets too "sparse"), we decrease the memory or capacity by half.

Since it takes O(1) to remove an element, popping n elements takes O(n).
When decreasing the capacity by half, starting at n elements:
n + n/2 + n/4 + ... + 4 + 2 + 1 = 2n - 1 &rarr; O(n)

**Total cost:**
  Total cost / number of operations = [O(n) + O(n)] / n = O(n) / n = O(1)

Thus, it takes O(1) amortized for pop functions.

## Size, Empty, Get, Peek, and Set Functions - O(1)
Since these functions only require a constant number of steps regardless of the size of the array or the input, they all run in O(1).

## Reverse - O(1)
Since we simply flip the static is_reverse to reverse all operations on the dynamic array, it takes O(1) to reverse a dynamic array.

## Memory Complexity - O(n)
By default, it uses n memory (where n is the number of elements in the list) with fixed number of field values with make function. During resizing, the worst-case memory usage is 2n due to copying of the old array and doubling its capacity. However, it becomes O(n) as it frees the old array. Hence, the space complexity is O(n).


## Skip List
## 1. make – O(l) expected
###  
The `make` function creates a skip list with `n` elements and assigns them to the base layer. For each element, we flip a coin to determine whether it gets promoted to higher layers. Each coin flip has a 50% chance, meaning the number of nodes promoted to each layer decreases geometrically as we move up. In expectation, the number of levels created is `O(log n)`, but since we're capping it at `l = 16` layers, the complexity for inserting into all layers is expected to be constant at each level.

### Reasoning:
- For each element in the input array, the expected number of coin flips (i.e., promotions to higher layers) is constant because the promotion probability is 50%.
- Hence, the total time spent adding an element across all layers is `O(1)`.
- Creating the list with `n` elements will take `O(n)` total time across `n` insertions. But since this proof focuses on operations at each level, the expected time per insertion across layers is constant, leading to an expected time complexity of `O(l)`.

## 2. push_left, push_right, pop_left, pop_right – O(1) expected
###  
**Push:**
- Adding an element (`push_left` or `push_right`) involves inserting it either at the beginning (left) or end (right) of the base layer. Then, based on coin flips, the element may be promoted to higher layers. However, as with the `make` function, the expected number of promotions is constant (due to the 50% probability).
- Therefore, the total number of operations performed when pushing an element is expected to be constant.

**Pop:**
- Removing an element (`pop_left` or `pop_right`) only affects the first or last node in the base layer. Since the base layer's traversal is direct, and there is no promotion mechanism for removing nodes, this takes `O(1)`. Any corresponding nodes in higher layers are also removed, but only a constant number of layers will contain this node.

### Reasoning:
- The coin flip process ensures that the expected number of levels a node exists in is constant. Hence, inserting or removing a node (whether promoted or not) affects only a small number of layers in expectation.
- Therefore, the time complexity for both push and pop operations is expected to be `O(1)`.

## 3. peek_left, peek_right, size, empty – O(1) worst-case
###  
**Peek:**
- `peek_left` and `peek_right` simply retrieve the first or last element from the base layer, respectively, without modifying the list. Both operations are `O(1)` because the base layer is always directly accessible.

**Size and Empty:**
- These operations query the skip list’s internal variables (`l->size` for size and an empty check) and thus take `O(1)` time.

### Reasoning:
- All these operations only access the first/last node or internal state variables, so their complexity is `O(1)` in the worst case.

## 4. get, set – O(log n) expected
###  
The `get` and `set` operations involve searching for the node at a specific index in the skip list. Skip lists provide logarithmic search times by allowing us to "jump" over large portions of the list using higher layers (much like binary search).
For both `get` and `set`, we traverse from the top-most layer down to the base layer, following pointers that let us skip over irrelevant sections of the list. On average, the number of jumps needed to find a node is logarithmic in the list size.

### Reasoning:
- With `O(log n)` layers in expectation, each operation takes a logarithmic number of steps to locate the desired node by following next pointers at each level.
- Hence, the expected time complexity for `get` and `set` is `O(log n)`.

## 5. reverse – O(n) expected
###  
The `reverse` function needs to invert the order of all elements in the base layer. After that, it also needs to reverse each higher layer. The number of elements in the higher layers decreases geometrically with each level (because of the coin flip probability), but the dominant cost comes from reversing the base layer, which contains all `n` elements.

### Reasoning:
- Reversing the base layer takes `O(n)` since there are `n` elements.
- The additional cost of reversing the higher layers is smaller because the number of elements decreases exponentially (e.g., the second layer has roughly `n/2`, the third layer has `n/4`, etc.). Therefore, the higher layers contribute a smaller overall cost, but the total complexity is still `O(n)` dominated by the base layer.

## 6. Memory Complexity – O(n) expected
###  
Each node in the skip list exists in the base layer, and some of them are promoted to higher layers based on a 50% chance. The expected number of nodes in each higher layer follows a geometric series with a sum proportional to the total number of elements in the base layer. This results in linear memory usage.

### Reasoning:
- The base layer contains `n` elements.
- The second layer contains about `n/2` elements, the third layer contains about `n/4`, and so on. The total memory consumption sums up to `n + n/2 + n/4 + ...`, which is `O(n)`.
- Hence, the expected memory complexity is `O(n)`.

## Visual Sketches

### Skip List Example (n = 8):
- Level 3: ------------- 16 -------------|
- Level 2: ------- 8 ------------- 16 ---|
- Level 1: -- 4 ---- 8 ---- 12 ---- 16 --|
- Level 0: 1 - 2 - 3 - 4 - 5 - 6 - 7 - 8 -|

Operation like `get(4)` starts at level 3 and jumps down when necessary.
In this example:
- At the highest level, the list skips over the largest segments.
- As we move down, more nodes appear, but the traversal cost remains logarithmic in expectation.

### Additional Visualizations

#### 1. Skip List Structure and Search Path (Logarithmic Traversal)
To show how searching through a skip list allows for logarithmic time complexity, imagine trying to find the value 13 in a skip list.

Skip List (n = 16):

- Level 3:          ------ 16 ---------------|
- Level 2:     ---- 8 ------------- 16 ------|
- Level 1: -- 4 ----- 8 ---- 12 ---- 16 -----|
- Level 0: 1- 2- 3- 4- 5- 6- 7- 8- 9- 10- 11- 12- 13- 14- 15- 16

Search path for `13` (shown by arrows):

         (start)   ↓
- Level 3: ------ 16 ----
         (drop to level 2) ↓
- Level 2: ---- 8 ------------→ 16
         (drop to level 1) ↓
- Level 1: -- 4 → 8 → 12 ----→ 16
         (drop to level 0) ↓
- Level 0: 1- 2- 3- 4- 5- 6- 7- 8- 9- 10- 11- 12 → 13

**Explanation:** In this search for 13, we start at the highest level (level 3), but there's no node smaller than 16. So we drop to level 2 and find node 8. From 8, we move to node 12, and from there, we drop down to level 0, finally reaching 13. This is a logarithmic traversal, skipping many intermediate nodes by moving through higher levels.

#### 2. Coin Flip Promotion – Node Insertion and Layer Representation
When you insert a new value into a skip list, the number of levels it occupies depends on a random coin flip. Here’s a visualization of how this works for several insertions.

Inserting nodes with random promotions (coin flip):

- Level 3: ---------------------------------------------------16 
- Level 2: ---------------------8-----------------------------16 
- Level 1: ---------4---------- 8-------------12--------------16
- Level 0: 1- 2- 3- 4- 5- 6- 7- 8- 9- 10- 11- 12- 13- 14- 15- 16 

For each new node (e.g., `13`), flip a coin for promotion:
- 1st flip (heads): promoted to Level 1
- 2nd flip (tails): stop promotion

Result: Insert `13` into Level 0 and Level 1:

- Level 1: 4 → 8 → 12 → 13 → 16 
- Level 0: 1- 2- 3- 4- 5- 6- 7- 8- 9- 10- 11- 12 → 13 → 14- 15


## Sequence of Trees
### 1. Make: O(n) expected
- **Initialization:** O(1)
- **Inserting each node:** For each node, we either push it to the left or right and call merge operations.
- **Inserting tree nodes:** Each insertion runs O(1) and we merge adjacent trees of the same type in O(log n).

Thus, merging runs logarithmically, resulting in an overall time complexity of O(n) for constructing the sequence of trees.

### 2. Push (Left/Right): O(log n) expected
- **Inserting a new tree:** Insertions are O(1), and merging adjacent trees of the same type requires logarithmic time due to the binary nature of the merging process (i.e., trees of increasing sizes like binomial heaps). The time complexity is O(log n).

### 3. Pop (Left/Right): O(log n) expected
- **Unmerging and popping:** When popping an element, we may need to unmerge trees, which is the reverse of merging. Each unmerge takes O(1), but it may require log n unmerging operations (due to the nature of tree sizes). Thus, the total time complexity for popping is O(log n).

### 4. Peek (Left/Right): O(1) worst-case
- **Accessing a value:** Directly accesses the leftmost or rightmost node in the head or tail tree in O(1) time.

### 5. Size: O(1) worst-case
- **Size function:** Simply returns the size of the list in constant time. Thus, the running time is always constant.

### 6. Empty: O(1) worst-case
- **Checking if empty:** Only checks the size of the list or whether the head and tail pointers are null. The complexity is O(1).

### 7. get Function: O(log n) worst case
**Traversal of Trees:** We start at the head or tail of the list, depending on whether the list is reversed. At each tree in the list, we check its size (which is `2^k`, where `k` is the tree type). We move through the trees, adjusting the index relative to the tree's size.
**Traversal within a Tree:** For a given tree, the index is used to navigate to the exact node within that tree. Since each tree has `2^k` elements, navigating within the tree involves walking down the tree, which takes `O(k)`, where `k` is the height of the tree. Traversing through trees takes `O(log n)` because the number of trees is logarithmic in terms of the total number of elements (i.e., `n`). Within each tree, we traverse down the tree to access the desired element, which takes `O(k)`. Since `k` is logarithmic in the size of the tree, the complexity of accessing a single element is expected to be `O(log n)`.

### 8. set Function: O(log n) worst case
**Traversal of Trees:** Just like `get`, we traverse through the list of trees to find the appropriate tree that contains the index `i`. The time complexity of this traversal is `O(log n)`, since we are effectively walking through a list of logarithmic length.
**Traversal within a Tree:** Once we find the correct tree, we need to navigate down the tree to find the node at index `i`. Since the tree is a complete binary tree, this traversal involves walking down a path from the root to the leaf node corresponding to the index, which takes `O(k)`, where `k` is the height of the tree. The time complexity is similar to `get`. We have `O(log n)` complexity for traversing through the trees and `O(k)` complexity for traversing down a tree. Since `k` is logarithmic in the number of elements, the overall expected time complexity is `O(log n)`.

### 9. Reverse: O(1) worst-case
- **Toggling reverse state:** Reversing the list only requires flipping the is_reversed boolean flag, so the running time is always constant.

### 10. Memory Complexity: O(n) expected
- **Space for tree nodes:** Each tree node requires a constant amount of space, and the total number of nodes is proportional to the number of elements in the list. Thus, the space complexity is O(n).

### Proving There Are O(log n) Trees

1. **Definition:**
   - Let \( k \) be the type of the tree, and we know that \( k \) is also the height of the tree.
   - In a binary tree, a node has exactly 2 children, hence the size of the tree (sequence of length using the leaves of the tree) is \( 2^k \).

2. **Maximum Tree Type:**
   - Let's say \( k \) is the largest tree type. Then, the maximum tree type would be \( 2^k \), hence \( n \geq 2^k \).
   - \( 2^k \) can have concatenation of some decreasing and increasing tree types of positive integer that is less than \( k \), abiding by the additional rule of the problem.
   - _Example:_ \( 2^k - k + 2^k - 1 + 2^k + 2^k - 1 + 2^k - k \)

3. **Logarithmic Representation:**
   - Since \( n \geq 2^k \), then \( \log n = k \).
   - And since \( k \) is the highest value, other trees must be strictly smaller than \( k \) but more than 0 (this is possible with the help of inserting a new tree of type zero and merging it into a higher tree type, where merging runs \( O(\log n) \) since the highest possible merge is \( 2^k \)).

4. **Visualization for \( n = 15 \):**
   - Maximum tree type: \( \lfloor \log n \rfloor = 3 \).
   - \( [k] = (1, 3, 2, 0) \) (Note: \( 2^1 + 2^3 + 2^2 + 2^0 = n \)).
   - With this maximum number of trees created would be \( \lfloor \log n \rfloor + 1 \).

5. **Conclusion:**
   - Therefore, in the worst case, it runs \( O(\log n) \).

### For Get and Set:

1. **Accessing Any Index \( i \):**
   - Since there are \( \lfloor \log n \rfloor + 1 \) number of trees, finding the right tree runs \( O(\log n) \).
   - Since the max tree type is \( \lfloor \log n \rfloor \), accessing the correct index runs \( O(\log n) \) in the worst case.
   - Therefore, \( O(\log n) + O(\log n) = O(\log n) \).

2. **Time Complexity:**
   - Time complexity goes the same with accessing index \( i \) and replacing its values, since replacing values runs \( O(1) \).
