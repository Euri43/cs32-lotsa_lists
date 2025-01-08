#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <inttypes.h>
#include <stdio.h>

typedef struct node {
    struct node *left, *right;
    int64_t data;
} node;

typedef struct list {
    struct node *leftmost, *rightmost;
    int size;
    bool is_reversed;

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
void set(list *l, int i, int64_t v);
void reverse(list *l);

list *make(int n, int64_t *seq){
    // Memory Allocation
    list *listahan = (list*) malloc(sizeof(list));

    // Sets the default values of the list
    listahan->leftmost = listahan->rightmost = NULL; 
    listahan->is_reversed = false;
    listahan->size = 0;
    
    // empty list -> return list with size 0
    if (n == 0){
        return listahan;
    }

    // Copies every element from the sequence
    for (int i=0; i<n; i++){
        push_right(listahan, seq[i]);
    }

    return listahan;
}

void push_left(list *l, int64_t v){
    // memory allocation and set default values
    node *new_node = (node*) malloc(sizeof(node));
    new_node->data = v;
    new_node->left = new_node->right = NULL;

    // empty list or invalid size -> does nothing
    if (!l || l->size < 0){
        return;

    // size is 0 -> element to be push is the leftmost and rightmost
    } else if (l->size == 0){
        l->leftmost = l->rightmost = new_node;
    
    // reversed list -> push_right logic
    }else if (l->is_reversed){
        new_node->left = l->rightmost;
        l->rightmost->right = new_node;
        l->rightmost = new_node;
    
    // elements are present -> place the element to be push at the left
    }else{
        new_node->right = l->leftmost;
        l->leftmost->left = new_node;
        l->leftmost = new_node;
    }

    // increment size by 1
    l->size++;
}

void push_right(list *l, int64_t v){
    // memory allocation and set default values
    node *new_node = (node*) malloc(sizeof(node));
    new_node->data = v;
    new_node->left = new_node->right = NULL;

    // empty list or invalid size -> does nothing
    if (!l || l->size < 0){
        return;
    
    // size is 0 -> element to be push is the leftmost and rightmost
    } else if (l->size == 0){
        l->leftmost = l->rightmost = new_node;

    // reversed list -> push_left logic
    } else if (l->is_reversed){
        new_node->right = l->leftmost;
        l->leftmost->left = new_node;
        l->leftmost = new_node;
    
    // elements are present -> place the element to be push at the right
    }else{
        new_node->left = l->rightmost;
        l->rightmost->right = new_node;
        l->rightmost = new_node;
    }

    // increment size by 1
    l->size++;
}

bool pop_left(list *l){
    node *node_to_be_popped;

    // empty list or invalid size -> return false (no pop)
    if (!l || l->size <= 0){
        return false;
    
    // reversed list -> pop right logic
    } else if (l->is_reversed){
        node_to_be_popped = l->rightmost;
        l->rightmost = node_to_be_popped->left;
        if (l->rightmost){
            l->rightmost->right = NULL;
        }
    
    // pop the leftmost
    } else{
        node_to_be_popped = l->leftmost;
        l->leftmost = node_to_be_popped->right;
        if (l->leftmost){
            l->leftmost->left = NULL;
        }
    }
    
    // free the popped element and decrement size by 1
    free(node_to_be_popped);
    l->size--;

    // list became empty after pop -> leftmost and rightmost are NULL
    if (l->size == 0){
        l->leftmost = l->rightmost = NULL;
    }

    //succesful pop by this time -> return true
    return true;
}

bool pop_right(list *l){
    node *node_to_be_popped;

    // empty list or invalid size -> return false (no pop)
    if (!l || l->size <= 0){
        return false;

    // reversed list -> pop right logic
    } else if (l->is_reversed){
        node_to_be_popped = l->leftmost;
        l->leftmost = node_to_be_popped->right;
        if (l->leftmost){
            l->leftmost->left = NULL;
        }
    
    // pop the rightmost
    } else{
        node_to_be_popped = l->rightmost;
        l->rightmost = node_to_be_popped->left;
        if (l->rightmost){
            l->rightmost->right = NULL;
        }
    }
    // free the popped element and decrement size by 1
    free(node_to_be_popped);
    l->size--;

    // list became empty after pop -> leftmost and rightmost are NULL
    if (l->size == 0){
        l->leftmost = l->rightmost = NULL;
    }
    //succesful pop by this time -> return true
    return true;
}

int64_t peek_left(list *l){
    // Empty list or invalid size -> print name error and stop executing the code
    if (!l || l->size <= 0){
        printf("Invalid list input for peek_right \n");
        exit(EXIT_FAILURE);

    // reversed list -> peek right logic
    } else if (l->is_reversed){
        return l->rightmost->data;
    
    // peek leftmost or the start element
    } else {
        return l->leftmost->data;
    }
}


int64_t peek_right(list *l){
    // Empty list or invalid size -> print name error and stop executing the code
    if (!l || l->size <= 0){
        printf("Invalid list input for peek_right \n");
        exit(EXIT_FAILURE);
    } 

    // reversed list -> peek left logic
    else if (l->is_reversed){
        return l->leftmost->data;
    }
    
    // peek rightmost or the end element
    else{
        return l->rightmost->data;
    }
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
    if (!l || l->size == 0){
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
    } else { 
        // reverse -> treat the indexes of the array in reverse direction
        if (l->is_reversed){
            node *cur = l->leftmost;
            for (int idx = 0; idx<((l->size-1)-i); idx++){
                cur = cur->right;
            }
            return cur->data;

        // get logic - loops through the loop until in the right node (not in reverse)
        } else {
            node *cur = l->leftmost;
            for (int idx = 0; idx<i; idx++){
                cur = cur->right;
            }
            return cur->data;
        }
    
    }
}
void set(list *l, int i, int64_t v){
    // Empty list or invalid size -> print name error and stop executing the code
    if (l->size == 0 || i >= l->size || i<0){
        printf("Invalid input for set function \n");
        exit(EXIT_FAILURE);
    } else {
        // reverse -> treat the indexes of the array in reverse direction
        if (l->is_reversed){
            node *cur = l->leftmost;
            for (int idx = 0; idx<((l->size-1)-i); idx++){
                cur = cur->right;
            }
            cur->data = v;
        } else {

            // get logic - loops through the loop until in the right node (not in reverse)
            node *cur = l->leftmost;
            for (int idx = 0; idx<i; idx++){
                cur = cur->right;
            }
            cur->data = v;
        };
    }
}
void reverse(list *l) {
    // Empty list or invalid size -> does nothing
    if (!l || l->size == 0 || l->size == 1) {
        return;
    }
    // Otherwise, flip the is_reversed state
    l->is_reversed = !l->is_reversed;

}

