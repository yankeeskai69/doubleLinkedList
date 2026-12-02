#include "doubleLinkedList.h"

List *list_create(void)
{
    List *new_list = malloc(sizeof *new_list);

    if (new_list == NULL) {
        return NULL;
    }

    new_list->head = NULL;
    new_list->tail = NULL;
    new_list->size = 0;

    return new_list;
}

bool list_push_front(List *list, char *value)
{
    if (list == NULL) {
        return false;
    }

    Node *new_node = malloc(sizeof *new_node);

    if (new_node == NULL) {
        return false;
    }

    size_t len = strlen(value) + 1;          // +1 для завершающего нуля '\0'
    char *copy = malloc(len);                // Выделяем память под копию

    if (copy == NULL) {                      // Проверка на случай, если памяти нет
        free(new_node);
        return false;
    }

    memcpy(copy, value, len);

    if (copy == NULL) {
        free(new_node);
        return false;
    }

    new_node->data = copy;

    if (list->size == 0) {
        list->head = new_node;
        list->tail = new_node;
    }
    else {
        new_node->next = list->head;
        list->head->prev = new_node;
        list->head = new_node;
    }

    new_node->prev = NULL;

    list->size += 1;

    return true;
}

bool list_push_back(List *list, char *value)
{
    if (list == NULL) {
        return false;
    }

    Node *new_node = malloc(sizeof *new_node);

    if (new_node == NULL) {
        return false;
    }

    if (list->size == 0) {
        list->head = new_node;
        list->tail = new_node;

        new_node->prev = NULL;
        new_node->next = NULL;
    }
    else {
        new_node->prev = list->tail;
        new_node->next = NULL;

        list->tail->next = new_node;
        list->tail = new_node;
    }

    size_t len = strlen(value) + 1;          // +1 для завершающего нуля '\0'
    char *copy = malloc(len);                // Выделяем память под копию

    if (copy == NULL) {                      // Проверка на случай, если памяти нет
        free(new_node);
        return false;
    }

    memcpy(copy, value, len);

    if (copy == NULL) {
        free(new_node);
        return false;
    }

    new_node->data = copy;

    list->size += 1;

    return true;
}

bool list_pop_front(List *list)
{
    if (list == NULL) {
        return false;
    }

    if (list->size == 0) {
        return false;
    }

    Node *node_for_delete = list->head;

    if (list->size == 1) {
        list->head = NULL;
        list->tail = NULL;
    }
    else {
        list->head = node_for_delete->next;
        list->head->prev = NULL;
    }

    free(node_for_delete);
    node_for_delete = NULL;

    list->size -= 1;

    return true;
}

bool list_pop_back(List *list)
{
    if (list == NULL) {
        return false;
    }

    if (list->size == 0) {
        return false;
    }

    Node *node_for_delete = list->tail;

    if (list->size == 1) {
        list->head = NULL;
        list->tail = NULL;
    }
    else {
        list->tail = node_for_delete->prev;
        list->tail->next = NULL;
    }

    free(node_for_delete);
    node_for_delete = NULL;

    list->size -= 1;

    return true;
}

bool list_insert(List *list, size_t insert_idx, char *value)
{
    if (list == NULL) {
        return false;
    }

    if (insert_idx == 0) {
        return list_push_front(list, value);
    }
    else if (insert_idx == list->size) {
        return list_push_back(list, value);
    }
    else if (insert_idx > list->size) {
        return false;
    }

    if (list->size == 0) {
        return false;
    }

    if (insert_idx > list->size) {
        return false;
    }

    Node *new_node = malloc(sizeof *new_node);

    if (new_node == NULL) {
        return false;
    }

    Node *current_node = list->head;

    for (size_t i = 0; i <= insert_idx - 1; i++) {
        current_node = current_node->next;
    }

    new_node->next = current_node;
    new_node-> prev = current_node->prev;

    current_node->prev->next = new_node;

    current_node->prev = new_node;

    new_node->data = value;

    list->size += 1;

    return true;
}

bool list_remove(List *list, size_t idx)
{
    if (list == NULL) {
        return false;
    }

    if (list->size == 0 || idx >= list->size) {
        return false;
    }

    if (idx == list->size - 1) {
        return list_pop_back(list);
    }
    if (idx == 0) {
        return list_pop_front(list);
    }

    Node *node_for_delete = list->head;

    for (size_t i = 0; i <= idx - 1; i++) {
        node_for_delete = node_for_delete->next;
    }

    node_for_delete->prev->next = node_for_delete->next;
    node_for_delete->next->prev = node_for_delete->prev;

    free(node_for_delete);
    node_for_delete = NULL;

    list->size -= 1;

    return true;
}

char *list_get(const List *list, size_t idx)
{
    if (list == NULL) {
        return NULL;
    }

    if (idx >= list->size) {
        return NULL;
    }

    Node *node_for_get = list->head;

    if (idx == 0) {
        node_for_get = list->head;
    }
    else {
        for (size_t i = 0; i <= idx - 1; i++) {
            node_for_get = node_for_get->next;
        }
    }

    return node_for_get->data;
}

bool list_set(List *list, size_t idx, char *value)
{
    if (list == NULL) {
        return false;
    }

    if (idx >= list->size) {
        return false;
    }

    Node *node_for_set = list->head;

    if (idx == 0) {
        node_for_set = list->head;
    }
    else {
        for (size_t i = 0; i <= idx - 1; i++) {
            node_for_set = node_for_set->next;
        }
    }

    node_for_set->data = value;

    return true;
}

size_t list_size(const List *list)
{
    if (list == NULL) {
        return 0;
    }

    return list->size;
}

void list_print_info(const List *list)
{
    if (list == NULL) {
        return;
    }

    if (list->size == 0) {
        puts("List is empty.");
        return;
    }

    puts("-------------------");
    for (size_t i = 0; i < list->size; i++) {
        printf("[%zu]: %s\n", i, list_get(list, i));
    }

    printf("Size: %zu\n", list->size);
}
