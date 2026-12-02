#include "doubleLinkedList.h"

int main(void)
{
    List *list = list_create();

    list_push_back(list, "world");
    list_push_front(list, "hello");
    list_push_back(list, "!");
    list_insert(list, 2, "dear");

    list_print_info(list);

    list_remove(list, 1);
    list_pop_back(list);

    list_print_info(list);

    return 0;
}