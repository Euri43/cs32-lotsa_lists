#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

// for one tree
typedef struct tree_node{
    int64_t val;
    struct tree_node *left;
    struct tree_node *right;
    struct tree_node *leftmost_child; //leftmost and rightmost of each node
    struct tree_node *rightmost_child;
} tree_node;

// for every tree
typedef struct trees{
    int type;
    tree_node *root;
    tree_node *leftmost;
    tree_node *rightmost;
    struct trees *prev;
    struct trees *next;
} trees;

typedef struct list{
    int size;
    trees *head;
    trees *tail;
    bool is_reversed;
} list;

//function signatures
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
tree_node *set_node_val(int val);
trees *make_tree_0(int64_t val);
trees *merge(trees *x, trees *y);
void merge_left(list *l);
void merge_right(list *l);
void insert_tree(list *l, trees *new_tree, int insert_left);
trees *unmerge(trees *del_tree);
void unmerge_left(list *l, trees *del_tree);
void unmerge_right(list *l, trees *del_tree);
bool pop(list *l, trees *del_tree, int popLeft);
tree_node *go_down(tree_node *root, int index, int height, int reversed);

//helper fxn for setting type zero and nodes with values(will be leaves onwards)
tree_node *set_node_val(int val){
    tree_node *node = (tree_node*)malloc(sizeof(tree_node));
    node->val= val;
    node->left = node -> right = NULL;
    node->leftmost_child = node->rightmost_child = node;
    return node;
}

//setup the trees
trees *make_tree_0(int64_t val){
    trees *tree = (trees*)malloc(sizeof(trees));
    tree->type = 0;
    tree_node *node = set_node_val(val);
    tree->root = node;
    tree->leftmost = tree->rightmost = node;
    tree->next = tree->prev = NULL;
    return tree;
}

//operates merge
trees *merge(trees *x, trees *y){
    if (!x || !y || x->type != y->type){
        return NULL; //invalid merge
    }

    trees *merged = (trees*)malloc(sizeof(trees));

    merged-> type = x-> type + 1;
    tree_node *root = set_node_val(0);
    root->left = x->root;
    root->right = y->root;
    root->leftmost_child = x->root->leftmost_child;
    root->rightmost_child = y->root->rightmost_child;
    merged->root = root;
    merged->leftmost = x->leftmost;
    merged->rightmost = y->rightmost;
    merged->next = merged->prev = NULL;
    free(x);
    free(y);
    return merged;
}

//calls merge from the head
void merge_left(list *l){
    if (!l || !l->head){
        return; 
    }

    trees *curr_tree = l -> head;
    while (curr_tree && curr_tree->next && curr_tree->type == curr_tree->next->type){
        trees *nextTree = curr_tree->next;
        trees *merged_tree = merge(curr_tree, nextTree);
        if(!merged_tree){
            break;
        }

        merged_tree->next = nextTree->next;
        merged_tree->prev = curr_tree->prev;

        //restore connection
        if(curr_tree->prev){
            curr_tree->prev->next = merged_tree;
        }else{
            l->head = merged_tree;
        }
        
        if(nextTree->next){
            nextTree->next->prev = merged_tree;
        }else{
            l -> tail = merged_tree;            
        }
        curr_tree = merged_tree;
    }
}

//calls merges from the tail
void merge_right(list *l){
    if (!l || !l->tail){
        return; 
    }

    trees *curr_tree = l -> tail;
    while(curr_tree && curr_tree->prev &&curr_tree->type == curr_tree->prev->type){
        trees *prev_tree = curr_tree->prev;
        trees *merged_tree = merge(prev_tree, curr_tree);
        if(!merged_tree){
            break;
        }

        merged_tree->next = curr_tree->next;
        merged_tree->prev = prev_tree->prev;

        if (prev_tree->prev){
            prev_tree->prev->next = merged_tree;
        }else{
            l -> head = merged_tree;
        }

        if (curr_tree->next){
            curr_tree->next->prev = merged_tree;
        }else{
            l->tail = merged_tree;
        }
        curr_tree = merged_tree;
    }
}

//insert from left or right
void insert_tree(list *l, trees *new_tree, int insert_left){
    if(insert_left){
        new_tree->next = l -> head;
        if(l -> head){
            l-> head->prev = new_tree; 
        }else{
            l->tail = new_tree;
        }
        new_tree->prev = NULL;
        l->head = new_tree;
    }else{
        new_tree->prev = l->tail;
        if(l -> tail){
            l->tail->next = new_tree;
        }else{
            l->head = new_tree;
        }
        new_tree->next = NULL;
        l -> tail = new_tree;
    }
}

//processes unmerging
trees *unmerge(trees *del_tree){
    if(!del_tree || del_tree->type == 0){
        return NULL;
    }

    trees *left_tree = (trees*)malloc(sizeof(trees));
    trees *right_tree = (trees*)malloc(sizeof(trees));

    left_tree->type = right_tree->type =del_tree->type - 1;
    left_tree->root = del_tree->root->left;
    right_tree->root = del_tree->root->right;
        
    left_tree->leftmost = del_tree ->leftmost;
    right_tree->rightmost = del_tree->rightmost;
    left_tree->rightmost = del_tree->root->left->rightmost_child;
    right_tree->leftmost = del_tree->root->right->leftmost_child;

    left_tree->next = right_tree;
    left_tree->prev = NULL;
    right_tree->prev = left_tree;
    right_tree->next = NULL;

    free(del_tree->root);
    free(del_tree);

    return left_tree;
}

void unmerge_left(list *l, trees *del_tree) {
    if(!l || !del_tree || del_tree->type == 0){
        return;
    } 

    trees *unmerge_tree = unmerge(del_tree);
    if(!unmerge_tree) return;
    
    int reinsert = 1;
    trees *right_tree = unmerge_tree->next;
    trees *store_next = del_tree->next;

    l->head = store_next;

    insert_tree(l, right_tree, reinsert);  
    
    if(store_next) {
        merge_left(l);
    }
    
    insert_tree(l, unmerge_tree, reinsert);  // Insert left tree at head
}

void unmerge_right(list *l, trees *del_tree) {
    if(!l || !del_tree || del_tree->type == 0){
        return;
    } 

    int reinsert = 0;
    trees *unmerge_tree = unmerge(del_tree);
    if(!unmerge_tree) return;
    
    trees *right_tree = unmerge_tree->next;
    trees *store_prev = del_tree->prev;

    l->tail = store_prev;
    insert_tree(l, unmerge_tree, reinsert);  // Insert left tree at tail
    
    if(store_prev) {
        merge_right(l);
    }
    
    insert_tree(l, right_tree, reinsert);  // Insert right tree at tail
}

bool pop(list *l, trees *del_tree, int popLeft){
    if (!l || !del_tree){
        return false;
    }

    //handle trees of type >0 (process unmerge)
    while(del_tree && del_tree->type >0){
        if(popLeft){
            unmerge_left(l, del_tree);
            del_tree = l->head;
        }else{
            unmerge_right(l, del_tree);
            del_tree = l ->tail;
        }
    }

    //handle type 0, delete 
    if(del_tree && del_tree->type == 0){
        if(del_tree == l->head){
            l->head = del_tree->next;
            if (l->head) {
                l->head->prev = NULL;
            }
        }else if (del_tree == l->tail) {
            l->tail = del_tree->prev;
            if (l->tail) {
                l->tail->next = NULL;
            }
        }

        if (l->head == NULL) {
            l->tail = NULL;
        }

        free(del_tree->root);
        free(del_tree);
        l->size--;
        return true;
    }
    return false;
}

tree_node *go_down(tree_node *root, int index, int height, int reversed){
    if (!root){
        printf("Behavior is undefined, invalid tree \n");
        exit(EXIT_FAILURE);
    }

    for (int h = height - 1; h>=0; h--){
        int treeSize = 1<<h;
        if(reversed){
            if (index & treeSize){
                root = root -> left; //go down left
            }else{
                root = root -> right;  //go down right
            }
        }else{
            if (index & treeSize){
                root = root -> right; //go down right
            }else{
                root = root -> left;  //go down left
            }
        }
    }
    return root;
}

//every function here are the functions required, functions above are helper
list *make(int n, int64_t *seq){
    list *l = (list* )malloc(sizeof(list));
    l -> head = l->tail = NULL;
    l->size = n;
    l->is_reversed = false;

    if (n == 0){
        return l;
    }

    int insert_left = 1;
    int mid = n/2;
    trees *mid_ = make_tree_0(seq[mid]);
    insert_tree(l, mid_, insert_left);

    for (int i = 1; i<=mid; i++){
        if (mid - i >= 0){
            trees *left = make_tree_0(seq[mid -i]);
            insert_tree(l, left, insert_left);
            merge_left(l);
        }
        if (mid + i < n){
            trees *right = make_tree_0(seq[mid + i]);
            insert_tree(l, right, !insert_left);
            merge_right(l);
        }
    }
    return l;
}


void push_left(list *l, int64_t v){
    if(!l){  //list does not exist    
        return;
    }
    int insert_left;
    if (l->is_reversed){
        insert_left = 0;
    }else{
        insert_left = 1;
    }

    trees *new_tree = make_tree_0(v);

    if (!l->head && !l->tail){
        l->head = l->tail = new_tree;
    }else{
        insert_tree(l, new_tree, insert_left);
        if (insert_left){
            merge_left(l);
        }else{
            merge_right(l);
        }
    }
    l->size++;
}

void push_right(list *l, int64_t v){
    if(!l){  //list does not exist
        return;
    }
    int insert_left;
    if (l->is_reversed){
        insert_left = 1;
    }else{
        insert_left = 0;
    }

    trees *new_tree = make_tree_0(v);

    if (!l->head && !l->tail){
        l->head = l->tail = new_tree;
    }else{
        insert_tree(l, new_tree, insert_left);
        if (insert_left){
            merge_left(l);
        }else{
            merge_right(l);
        }
    }
    l->size++;
}

//to pop one element in both sides, reduce leftmost, or rightmost to type 0 (single node)
bool pop_left(list *l){
    if (!l || (!l->head && !l->tail) || l->size <=0){ //empty list or invalid size
        return false;
    }
    trees *del_tree;
    int popLeft;
    if (l->is_reversed){
        popLeft = 0;
        del_tree = l->tail;
    }else{
        popLeft = 1;
        del_tree = l -> head;
    }

    return pop(l, del_tree, popLeft);
}

bool pop_right(list *l){
    if (!l || (!l->head && !l->tail) || l->size <=0){
        return false;
    }

    trees *del_tree;
    int popLeft;
    if (l->is_reversed){
        popLeft = 1;
        del_tree = l -> head;
    }else{
        popLeft = 0;
        del_tree = l->tail;
    }

    return pop(l, del_tree, popLeft);
}   

int64_t peek_left(list *l){
    if (!l || (!l->head && !l->tail) || l->size <=0){
        printf("Behavior is undefined, unsuccessful peek_left, invalid/empty list \n");
        exit(EXIT_FAILURE);
    }

    if (l->is_reversed){
        return l->tail->rightmost->val;
    }else{
        return l->head->leftmost->val;
    }
}

int64_t peek_right(list *l){
    if (!l || (!l->head && !l->tail) || l->size <=0){
        printf("Behavior is undefined, unsuccessful peek_right, invalid/empty list \n");
        exit(EXIT_FAILURE);
    }

    if (l->is_reversed){
        return l->head->leftmost->val;
    }else{
        return l->tail->rightmost->val;
    }
}

int size(list *l){
    if (!l || l->size < 0){ //if (!l->head && !l->tail) or l->size == 0: size is zero
        printf("Invalid list or list does not exist \n");
        exit(EXIT_FAILURE);
    }
    return l->size;
}

bool empty(list *l){
    if((!l->head && !l->tail) || l->size == 0){
        return true;
    }else if(!l || l->size < 0){
        printf("Invalid list \n");
        exit(EXIT_FAILURE);
    }else{
        return false;
    }
}

int64_t get(list *l, int i){
    if (!l || (!l->head && !l->tail) || l->size == 0  || i<0 || i >= l->size){
        printf("Behavior is undefined, Either invalid/empty list or index out of bounds");
        exit(EXIT_FAILURE);
    }

    int reversed;
    if (l->is_reversed){
        reversed = 1;
        trees *curr = l -> tail;
        int index = 0;

        while (curr){
            int treeSize = (1 << curr ->type);
            if (index + treeSize > i){
                int treeIndex = i - index;
                tree_node *node = go_down(curr->root, treeIndex, curr->type, reversed);
                return node->val;
            }
            index += treeSize;
            curr = curr ->prev;
        }
    }else{
        reversed = 0;
        trees *curr = l -> head;
        int index = 0;

        while (curr){
            int treeSize = (1 << curr ->type);
            if (index + treeSize > i){
                int treeIndex = i - index;
                tree_node *node = go_down(curr->root, treeIndex, curr->type, reversed);
                return node->val;
            }
            index += treeSize;
            curr = curr ->next;
        }
    }

}

void set(list *l, int i, int64_t v){
    if (!l || (!l->head && !l->tail) || l->size == 0  || i<0 || i >= l->size){
        printf("Behavior is undefined, Either empty list or index out of bounds");
        exit(EXIT_FAILURE);
    }

    int reversed;
    if (l->is_reversed){
        reversed = 1;

        trees *curr = l -> tail;
        int index = 0;

        while (curr){
            int treeSize = (1 << curr ->type);
            if (index + treeSize > i){
                int treeIndex = i - index;
                tree_node *node = go_down(curr->root, treeIndex, curr->type, reversed);
                node->val = v;
                return;
            }
            index += treeSize;
            curr = curr ->prev;
        }
    }else{
        reversed = 0;
        trees *curr = l -> head;
        int index = 0;

        while (curr){
            int treeSize = (1 << curr ->type);
            if (index + treeSize > i){
                int treeIndex = i - index;
                tree_node *node = go_down(curr->root, treeIndex, curr->type, reversed);
                node->val = v;
                return;
            }
            index += treeSize;
            curr = curr ->next;
        }
    }
}

void reverse(list *l){
    if(!l || (!l->head && !l->tail) || l->size == 0 || l->size == 1){
        return; //does nothing, no list to reverse, or only one element in list
    }

    l->is_reversed = !l->is_reversed;
}

