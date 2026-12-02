#ifndef DOUBLE_LINKED_LIST_H
#define DOUBLE_LINKED_LIST_H

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char *data;
    struct Node *prev, *next;
} Node;

typedef struct List {
    Node *head, *tail;
    size_t size;
} List;

List *list_create(void);

bool list_push_front(List *list, char *value);
bool list_push_back(List *list, char *value);

bool list_pop_front(List *list);
bool list_pop_back(List *list);

bool list_insert(List *list, size_t idx, char *value);
bool list_remove(List *list, size_t idx);

char *list_get(const List *list, size_t idx);
bool list_set(List *list, size_t idx, char *value);

size_t list_size(const List *list);

void list_print_info(const List *list);

#endif // DOUBLE_LINKED_LIST_H