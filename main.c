#include "doubleLinkedList.h"

int main(void) {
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

    return 0;
}
