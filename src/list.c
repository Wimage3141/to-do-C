#include "list.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void show_task(struct List *list) {
    if(list->size == 0) {
        printf("You have no tasks, please add tasks by using the 'add' command");
        return;
    }
    struct ListNode *curr_node = list->head;
    int counter = 1;

    while(curr_node) {
        struct Task curr_task = curr_node->task;
        char *curr_task_name = curr_task.task_name;
        char *curr_task_description = curr_task.task_description;
        char *curr_task_time_added = curr_task.task_time_added;

        printf(
            "%d. %s | %s | %s\n",
            counter,
            curr_task_name,
            curr_task_description,
            curr_task_time_added);
        
        counter++;
        curr_node = curr_node->next_task;
    }
}

void add_task(struct Task task, struct List *list) {
    struct ListNode *new_task_node = (struct ListNode*)malloc(sizeof *new_task_node);

    // Deep Copy
    new_task_node->task.task_name = strdup(task.task_name);
    new_task_node->task.task_description = strdup(task.task_description);
    new_task_node->task.task_time_added = strdup(task.task_time_added);

    // new_task_node->task = task; // Shallow Copy
    new_task_node->next_task = NULL;

    if(list->tail)
        list->tail->next_task = new_task_node;
    else {
        list->head = new_task_node;
    }
          
    list->tail = new_task_node;
    list->size++;
    printf("New task added!\n");

    show_task(list);
}

void delete_task(size_t delete_this_task, struct List *list) {
    if(list->size == 0) {
        printf("Can not delete. The to-do list is empty\n");
    }

    if(delete_this_task > list->size || delete_this_task < 1) {
        printf("Please use a valid task number!");
        return;
    }

    size_t curr_num = 1;
    struct ListNode *curr_node = list->head;
    if(delete_this_task == 1) {
        struct ListNode *to_delete = curr_node;
        list->head = list->head->next_task;
        to_delete->next_task = NULL;
        free(to_delete);
        list->size--;
        if(list->size == 0) list->tail = NULL;
        return;
    }

    while(curr_node) {
        if(curr_num == delete_this_task - 1) {
            struct ListNode *to_delete = curr_node->next_task;
            if(curr_node->next_task) curr_node->next_task = curr_node->next_task->next_task;
            free(to_delete);
            printf("Successfully deleted task %zu\n", delete_this_task);
            list->size--;
            if(list->size == 0) list->tail = NULL;
            return;
        }
        curr_num++;
        curr_node = curr_node->next_task;
    }
}

void edit_task(size_t task_to_replace, struct Task new_task, struct List *list) {
    if(task_to_replace > list->size || task_to_replace < 1) {
        printf("Please use a valid task number!\n");
        return;
    }
    struct ListNode *curr_node = list->head;
    size_t curr_num = 1;
    while(curr_node) {
        if(curr_num == task_to_replace) {
            curr_node->task.task_name = strdup(new_task.task_name);
            curr_node->task.task_description = strdup(new_task.task_description);
            curr_node->task.task_time_added = strdup(new_task.task_time_added);
            printf("\nSuccessfully completed editing\n\n");
            return;
        }
        curr_num++;
        curr_node = curr_node->next_task;
    }
}