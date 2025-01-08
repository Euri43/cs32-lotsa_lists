#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <time.h>

#define MAX_NUM_OF_LAYERS 16  //Maximum number of layers (can be adjusted based on memory capacity)

//Structure definition for a skip list node
typedef struct skip_node {
    int64_t value;
    struct skip_node *next;    //Pointer to the next node in the same layer
    struct skip_node *below;   //Pointer to the node in the layer below
    struct skip_node *prev;    //Pointer to the previous node in the same layer
} skip_node;

//Structure definition for the skip list
typedef struct list {
    skip_node *layers[MAX_NUM_OF_LAYERS];  //Array of sentinel nodes for each layer
    skip_node *rightmost;                  //Pointer to the rightmost node in the bottom layer
    int size;                              //Current number of elements in the skip list
    int max_level;                         //Current maximum level of the skip list
} list;

//Function prototypes
bool coin_flip();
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

//Coin flip function with a fixed 50% probability for "promotion" of nodes to higher layers
bool coin_flip() {
    return rand() % 2 == 0;  //Returns true with 50% probability
}

//Function to create a new skip list node
skip_node *create_node(int64_t value) {
    skip_node *node = malloc(sizeof(skip_node));
    node->value = value;
    node->next = NULL;
    node->below = NULL;
    node->prev = NULL;
    return node;
}

list *make(int n, int64_t *seq) {
    srand(time(NULL));

    list *l = malloc(sizeof(list));
    l->size = 0;
    l->max_level = 1;
    l->rightmost = NULL;

    //Initialize sentinel nodes for each layer
    for (int i = 0; i < MAX_NUM_OF_LAYERS; i++) {
        l->layers[i] = create_node(0);  //Sentinel head node for the layer
    }

    //Insert elements into the base layer
    for (int i = 0; i < n; i++) {
        skip_node *new_node = create_node(seq[i]);

        //Add the node at the end of the base layer
        skip_node *current = l->layers[0];
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
        new_node->prev = current;

        //Update the rightmost pointer
        l->rightmost = new_node;
        l->size++;

        //Promote the node to higher layers based on coin flip
        skip_node *lower_node = new_node;
        int level = 1;

        while (coin_flip() && level < MAX_NUM_OF_LAYERS) {
            skip_node *higher_node = create_node(seq[i]);
            higher_node->below = lower_node;  //Link the higher node to the lower node
            lower_node = higher_node;

            //Add the new node at the end of the current layer
            current = l->layers[level];
            while (current->next != NULL) {
                current = current->next;
            }
            current->next = higher_node;
            higher_node->prev = current;

            level++;

            //Update the maximum level if necessary
            if (level > l->max_level) {
                l->max_level = level;
            }
        }
    }

    return l;
}

void push_left(list *l, int64_t v) {
    skip_node *new_node = create_node(v);

    //Insert the node at the start of the base layer
    skip_node *first = l->layers[0]->next;
    new_node->next = first;

    if (first != NULL) {
        first->prev = new_node;
    }

    l->layers[0]->next = new_node;
    new_node->prev = l->layers[0];

    //Update the rightmost pointer if the list was empty
    if (l->size == 0) {
        l->rightmost = new_node;
    }

    l->size++;

    //Promote the node to higher layers based on coin flip
    skip_node *lower_node = new_node;
    int level = 1;
    while (coin_flip() && level < MAX_NUM_OF_LAYERS) {
        skip_node *higher_node = create_node(v);
        higher_node->below = lower_node;

        //Insert the node at the start of the current layer
        skip_node *current = l->layers[level];
        higher_node->next = current->next;
        if (current->next != NULL) {
            current->next->prev = higher_node;
        }
        current->next = higher_node;
        higher_node->prev = current;

        lower_node = higher_node;
        level++;

        if (level > l->max_level) {
            l->max_level = level;
        }
    }
}

void push_right(list *l, int64_t v) {
    skip_node *new_node = create_node(v);

    //Insert the node at the end of the base layer
    if (l->rightmost != NULL) {
        l->rightmost->next = new_node;
        new_node->prev = l->rightmost;
    } else {
        l->layers[0]->next = new_node;
        new_node->prev = l->layers[0];
    }

    l->rightmost = new_node;  //Update the rightmost pointer
    l->size++;

    //Promote the node to higher layers based on coin flip
    skip_node *lower_node = new_node;
    int level = 1;
    while (coin_flip() && level < MAX_NUM_OF_LAYERS) {
        skip_node *higher_node = create_node(v);
        higher_node->below = lower_node;

        //Insert the node at the end of the current layer
        skip_node *current = l->layers[level];
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = higher_node;
        higher_node->prev = current;

        lower_node = higher_node;
        level++;

        if (level > l->max_level) {
            l->max_level = level;
        }
    }
}

bool pop_left(list *l) {
    if (l->size == 0) {
        return false;  //List is empty
    }

    skip_node *node_to_remove = l->layers[0]->next;

    for (int level = 0; level < l->max_level; level++) {
        skip_node *current = l->layers[level];
        if (current->next != NULL && current->next->value == node_to_remove->value) {
            skip_node *to_remove = current->next;
            current->next = to_remove->next;
            if (to_remove->next != NULL) {
                to_remove->next->prev = current;
            }
            free(to_remove);
        }
    }

    l->size--;
    if (l->size == 0) {
        l->rightmost = NULL;
    }

    return true;
}

bool pop_right(list *l) { 
    if (l->size == 0) {
        return false;  //List is empty
    }

    skip_node *node_to_remove = l->rightmost;

    //Traverse all layers and remove the corresponding nodes
    for (int level = 0; level < l->max_level; level++) {
        skip_node *current = l->layers[level];

        //Traverse to the last node in the current layer
        while (current->next != NULL && current->next->next != NULL) {
            current = current->next;
        }

        if (current->next != NULL && current->next->value == node_to_remove->value) {
            skip_node *to_remove = current->next;
            current->next = NULL;  //Remove the last node
            free(to_remove);       //Free memory
        }
    }

    //Update the rightmost pointer
    l->rightmost = l->layers[0];
    while (l->rightmost->next != NULL) {
        l->rightmost = l->rightmost->next;
    }

    l->size--;
    return true;  //Operation successful
}

int64_t peek_left(list *l) {
    if (l->layers[0]->next == NULL) {
        return -1;  //List is empty
    }
    return l->layers[0]->next->value;
}

int64_t peek_right(list *l) {
    if (l->rightmost == NULL) {
        return -1;  //List is empty
    }
    return l->rightmost->value;
}

int size(list *l) {
    return l->size;
}

bool empty(list *l) {
    return l->size == 0;
}

int64_t get(list *l, int i) {
    if (i < 0 || i >= l->size) {
        return -1;  //Invalid index
    }

    skip_node *current = l->layers[0]->next;  //Start at the base layer
    int index = 0;

    while (current != NULL) {
        if (index == i) {
            return current->value;
        }
        current = current->next;
        index++;
    }

    return -1;  //Should not reach this point for valid indices
}

void set(list *l, int i, int64_t v) {
    if (i < 0 || i >= l->size) {
        return;  //Invalid index
    }

    skip_node *current = l->layers[0]->next;
    int index = 0;

    while (current != NULL && index < i) {
        current = current->next;
        index++;
    }

    if (current != NULL) {
        current->value = v;

        //Update values in higher layers
        skip_node *upper = current;
        while (upper->below != NULL) {
            upper->below->value = v;
            upper = upper->below;
        }
    }
}

void reverse(list *l) {
    //Reverse the base layer
    skip_node *current = l->layers[0]->next;
    skip_node *prev = NULL, *next = NULL;

    while (current != NULL) {
        next = current->next;
        current->next = prev;
        current->prev = next;
        prev = current;
        current = next;
    }

    l->layers[0]->next = prev;

    //Update the rightmost pointer
    l->rightmost = l->layers[0];
    while (l->rightmost->next != NULL) {
        l->rightmost = l->rightmost->next;
    }

    //Reverse higher layers
    for (int level = 1; level < l->max_level; level++) {
        current = l->layers[level]->next;
        prev = NULL;

        while (current != NULL) {
            current->below = current->prev ? current->prev->below : NULL;
            next = current->next;
            current->next = prev;
            current->prev = next;
            prev = current;
            current = next;
        }

        l->layers[level]->next = prev;
    }
}