#ifndef SKIP_H
#define SKIP_H

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <time.h>
#include <stdio.h>

#define MAX_NUM_OF_LAYERS 16  //Maximum number of layers (can be adjusted based on memory capacity)

typedef struct skip_node;
typedef struct list;

bool coin_flip();
skip_node *create_node(int64_t value);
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

#endif