#ifndef LIST_H
#define LIST_H

#include <stdlib.h>

struct Task {
    char* task_name;
    char* task_description;
    char* task_time_added;
};

struct ListNode {
    struct Task task;
    struct ListNode* next_task;
};

struct List {
    struct ListNode *head;
    struct ListNode *tail;
    int size;
};

void show_task(struct List *list);
void add_task(struct Task task, struct List *list);
void delete_task(size_t delete_this_task, struct List *list);
void edit_task(size_t task_to_replace, struct Task new_task, struct List *list);

#endif