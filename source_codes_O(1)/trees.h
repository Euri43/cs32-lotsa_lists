#ifndef TREES_H
#define TREES_H

#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

typedef struct tree_node;
typedef struct trees;
typedef struct list;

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

#endif