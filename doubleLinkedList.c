#include <stdio.h>
#include <stdbool.h>

typedef struct Node {
    char *data;
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct List {
    Node *head;
    Node *tail;
    size_t size;
} List;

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
        free(new_node);
        return false;
    }
    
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
    new_node->data = value;
    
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
        free(new_node);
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
    
    new_node->data = value;
    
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

void list_print_info(const List *list)
{
    if (list == NULL) {
        return;
    }
    
    if (list->size == 0) {
        puts("List is empty.");
        return;
    }
    
    Node *current_node = list->head;
    
    puts("-----------------");
    
    while (true) {
        printf("%s\n", current_node->data);
        
        if (current_node == list->tail) {
            break;
        }
        
        current_node = current_node->next;
    }
    
    printf("Size: %zu\n", list->size);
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

int main() {
	List *list = list_create();
	
	if (list == NULL) {
	    puts("list create error");
	}
	
	
    list_push_back(list, "q");
    list_push_back(list, "w");
    list_push_back(list, "e");
    list_push_back(list, "r");
    list_push_back(list, "t");
    list_push_back(list, "y");
    
    list_print_info(list);
    
    list_insert(list, 7, "z");
    
    list_print_info(list);
    
    return 0;
}

