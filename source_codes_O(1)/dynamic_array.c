#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <inttypes.h>
#include <stdio.h>

typedef struct list {
    int start;
    int end;
    int size;
    int capacity;
    bool is_reversed;
    int64_t *array;
} list;

list *make(int n, int64_t *seq);
void push_left(list *l, int64_t v);
void push_right(list *l, int64_t v);
bool pop_left(list *l);
bool pop_right(list *l);
int64_t peek_left(list *l);
int64_t peek_right(list *l);
int size(list *l);
bool empty(list *l);
int64_t get(list *l, int i);
void reverse(list* l);



list *make(int n, int64_t *seq) {
    // Memory Allocation
    list *listahan = (list*) malloc(sizeof(list));   
    int64_t *arr = (int64_t*) malloc(n * sizeof(int64_t));

    // Copies every element from the sequence
    for (int i = 0; i < n; i++) {
        arr[i] = seq[i];
    }

    // Sets the default values of the list depending from the input
    listahan->start = 0;
    listahan->end = n-1;
    listahan->size = n;
    listahan->capacity = n;
    listahan->is_reversed = false;
    listahan->array = arr;

    return listahan;
}

void push_left(list *l, int64_t v) {
    // Empty list -> does not push any element
    if (!l) { 
        return;
    }

    // 0 Capacity -> increment capacity by 1 and set the single element as the start and end element
    // memory is also allocated here for the inserted array
    if (l->capacity == 0) {
        l->capacity = 1; 
        l->array = (int64_t *)malloc(l->capacity * sizeof(int64_t));
        l->start = 0; 
        l->end = 0;   
    }

    // full capacity -> creates a copy of the array with twice the previous capacity
    // we free the previous array
    // set the index to the usual indexing (0 to n-1)
    if (l->size == l->capacity) { 
        int64_t *new_array = (int64_t *)malloc(2 * l->capacity * sizeof(int64_t));
        for (int i = 0; i < l->size; i++) {
            new_array[i] = l->array[(l->start + i) % l->capacity];
        }
        free(l->array);
        l->array = new_array;
        l->capacity *= 2;
        l->start = 0; 
        l->end = l->size-1;
    }

    // reversed list -> push right logic
    if (l->is_reversed){
        l->end = (l->end+1) % l->capacity; 
        l->array[l->end] = v;
        l->size++; 
        return;
    }

    // we update the index of the start array (using modulo for the ciruclar array logic)
    // then, we set the the value at the new start index to the desired value
    // then, increment size by 1
    l->start = (l->capacity - (1 - l->start)) % l->capacity;
    l->array[l->start] = v;
    l->size++; 
}

void push_right(list *l, int64_t v) {
    // Empty list -> does not push any element
    if (!l) { 
        return;
    }

    // 0 Capacity -> increment capacity by 1 and set the single element as the start and end element
    // memory is also allocated here for the inserted array
    if (l->capacity == 1) {
        l->capacity = 1; 
        l->start = 0; 
        l->end = 0;   
    }

    // full capacity -> creates a copy of the array with twice the previous capacity
    // we free the previous array
    // set the index to the usual indexing (0 to n-1)
    if (l->size == l->capacity) { 
        int64_t *new_array = (int64_t *)malloc(2 * l->capacity * sizeof(int64_t));
        for (int i = 0; i < l->size; i++) {
            new_array[i] = l->array[(l->start + i) % l->capacity];
        }
        free(l->array);
        l->array = new_array;
        l->capacity *= 2;
        l->start = 0; 
        l->end = l->size-1;
    }

    // reversed list -> push left logic
    if (l->is_reversed){
        l->start = (l->capacity - (1 - l->start)) % l->capacity;
        l->array[l->start] = v;
        l->size++;
        return;
    }
    
    // we update the index of the end array (using modulo for the ciruclar array logic)
    // then, we set the the value at the new end index to the desired value
    // then, increment size by 1
    l->end = (l->end+1) % l->capacity; 
    l->array[l->end] = v;
    l->size++; 
}

bool pop_left(list *l){
    // Empty list or invalid size -> popping is not succesful -> return false
    if (!l || l->size <=0) { 
        return false;
    }

    // If popping an element would lead to a capacity <= half of the capacity - (to account for odd n)
    // and the size after popping is not 0
    // -> make a copy with a capacity that is half of the original array
    // we free the previous array
    // set the index to the usual indexing (0 to n-1)
    if (l->size-1 <= l->capacity/2 && l->size-1 != 0) {
        int64_t *new_array = (int64_t *)malloc((l->capacity/2) * sizeof(int64_t));
        for (int i = 0; i < l->size; i++) {
            new_array[i] = l->array[(l->start + i) % l->capacity];
        }
        free(l->array);
        l->array = new_array;
        l->capacity = l->capacity/2;
        l->start = 0; 
        l->end = l->size-1;
    }

    // If popping an element would lead to empty array
    // -> set the start and end to 0
    // and decrement the size by 1
    if (l->size-1 == 0){
        l->start = 0;
        l->end = 0;
        l->size--;
        return true;
    }

    // reverse array -> pop right logic
    if (l->is_reversed){
        l->end = (l->capacity - (1 - l->end)) % l->capacity;
        l->size--;
        return true;
    }
    
    // adjust the start index and decrement size
    l->start = (l->start+1) % l->capacity;
    l->size--;
    return true;
}

bool pop_right(list *l){
    // Empty list or invalid size -> popping is not succesful -> return false
    if (!l || l->size <= 0) { 
        return false;
    }

    // If popping an element would lead to a capacity <= half of the capacity
    // and the size after popping is not 0
    // -> make a copy with a capacity that is half of the original array
    // we free the previous array
    // set the index to the usual indexing (0 to n-1)
    if (l->size-1 <= l->capacity/2 && l->size-1 != 0) {
        int64_t *new_array = (int64_t *)malloc((l->capacity/2) * sizeof(int64_t));
        for (int i = 0; i < l->size; i++) {
            new_array[i] = l->array[(l->start + i) % l->capacity];
        }
        free(l->array);
        l->array = new_array;
        l->capacity = l->capacity/2;
        l->start = 0; 
        l->end = l->size-1;
    }

    // If popping an element would lead to empty array
    // -> set the start and end to 0
    // and decrement the size by 1
    if (l->size-1 == 0){
        l->start = 0;
        l->end = 0;
        l->size--;
        return true;
    }
    
    // reverse array -> pop left logic
    if (l->is_reversed){
        l->start = (l->start+1) % l->capacity;
        l->size--;
        return true;
    }

    // adjust the end index and decrement size
    l->end = (l->capacity - (1 - l->end)) % l->capacity;
    l->size--;
    return true;
}

int64_t peek_left(list *l){
    // Empty list or invalid size -> print name error and stop executing the code
    if (!l || l->size <= 0){
        printf("Invalid list input for peek_left \n");
        exit(EXIT_FAILURE);
    }

    // reversed list -> peek right logic
    if (l->is_reversed){
        return l->array[l->end];
    }

    // peek leftmost or the start element
    return l->array[l->start];
}

int64_t peek_right(list *l){
    // Empty list or invalid size -> print name error and stop executing the code
    if (!l || l->size <= 0){
        printf("Invalid list input for peek_right \n");
        exit(EXIT_FAILURE);
    }

    // reversed list -> peek left logic
    if (l->is_reversed){
        return l->array[l->start];
    }
    // peek rightmost or the end element
    return l->array[l->end];
}

int size(list *l){
    // Empty list or invalid size -> print name error and stop executing the code
    if (!l){
        printf("Size function error: list does not exist\n");
        exit(EXIT_FAILURE);
    }
    // return the size
    return l->size;
}

bool empty(list *l){
    // Empty list or invalid size -> print name error and stop executing the code
    if (!l || l->size <= 0){
        return true;
    } else {
        return false;
    }
}

int64_t get(list *l, int i){
    // Empty list or invalid size -> print name error and stop executing the code
    if (l->size == 0 || i >= l->size || i<0){
        printf("Invalid input for get function \n");
        exit(EXIT_FAILURE);
    }
    // reverse -> treat the indexes of the array in reverse direction
    if (l->is_reversed){
        return l->array[(l->end - i + l->capacity) % l->capacity];
    }
    // get logic
    return (l->array[(l->start + i) % l->capacity]);
}

void set(list *l, int i, int64_t v){
    // Empty list or invalid size -> print name error and stop executing the code
    if (l->size == 0 || i >= l->size || i<0){
        printf("Invalid input for set function \n");
        exit(EXIT_FAILURE);
    }
    // reverse -> treat the indexes of the array in reverse direction
    if (l->is_reversed){
        l->array[(l->end - i + l->capacity) % l->capacity] = v;
        return;
    }
    // set logic
    l->array[(l->start + i) % l->capacity] = v;
}

void reverse(list *l) {
    // Empty list or invalid size or one element-> does nothing
    if (!l || l->size == 0 || l->size == 1) {
        return;
    }
    // Otherwise, flip the is_reversed state
    l->is_reversed = !l->is_reversed;
}

