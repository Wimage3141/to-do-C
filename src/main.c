#include "list.h"
#include "util.h"
#include "storage.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main(void) {
    struct List *list = retrieve();
    while(1) {
        printf("Type 'help' to view all commands\n");
        char user_input[10];
        scanf("%s", user_input);
        char *user_input_processed = tolower_string(user_input);

        if(strcmp(user_input_processed, "help") == 0) {
            printf(
                "Available commands:\n"
                "show: Displays all the current tasks in the to-do list\n"
                "add <task_name> <task_description> <task_add_time>: Adds a new task to the to-do list\n"
                "delete <task_number>: Deletes the nth task in the to-do list\n"
                "edit <task_number>: Edits the nth task in the to-do list\n\n"
            );
        }

        if(strcmp(user_input_processed, "quit") == 0) {
            printf("Saving tasks...\n");
            save(list);
            usleep(500000);
            printf("Quitting the program\n");
            break;
        }

        if(strcmp(user_input_processed, "show") == 0) {
            show_task(list);
        }

        if(strcmp(user_input_processed, "add") == 0) {
            printf("Please enter the new task name:\n");
            char task_name[20];
            scanf("%s", task_name);

            printf("Please enter the new task description:\n");
            char task_description[1024];
            scanf("%s", task_description);

            printf("Please enter the new task time added:\n");
            char task_time_added[20];
            scanf("%s", task_time_added);

            struct Task new_task = {task_name, task_description, task_time_added};
            add_task(new_task, list);
        }

        if(strcmp(user_input_processed, "delete") == 0) {
            size_t task_number;
            printf("Please enter the task number you want to delete:\n");
            scanf("%zu", &task_number);
            delete_task(task_number, list);
        }

        if(strcmp(user_input_processed, "edit") == 0) {
            size_t task_number;
            printf("Please enter the task number to edit\n");
            scanf("%zu", &task_number);

            printf("Please enter the new task name:\n");
            char task_name[20];
            scanf("%s", task_name);

            printf("Please enter the new task description:\n");
            char task_description[1024];
            scanf("%s", task_description);

            printf("Please enter the new task time added:\n");
            char task_time_added[20];
            scanf("%s", task_time_added);

            struct Task new_task = {task_name, task_description, task_time_added};
            edit_task(task_number, new_task, list);
        }

        free(user_input_processed);
    }
}
