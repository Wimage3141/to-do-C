#include "list.h"
#include "util.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char *DATA_FILE = "task_data.txt";

void save(struct List *list) {
    FILE *fp;
    fp = fopen(DATA_FILE, "w");
    
    struct ListNode *curr_node = list->head;
    int line_number = 1;
    while(curr_node) {
        char* curr_task_name = curr_node->task.task_name;
        char* curr_task_description = curr_node->task.task_description;
        char* curr_task_time_added = curr_node->task.task_time_added;

        fprintf(
            fp, "%d. %s | %s | %s\n",
            line_number,
            curr_task_name,
            curr_task_description,
            curr_task_time_added);
        line_number++;
        curr_node = curr_node->next_task;
    }
    fclose(fp);
}

struct List *retrieve() {
    struct List *list = (struct List*)malloc(sizeof *list);
    struct ListNode *head = (struct ListNode*)malloc(sizeof *head);
    struct ListNode *curr_node = head;

    size_t list_size = 0;

    FILE *fp;
    if ((fp = fopen(DATA_FILE, "r")) == NULL) {
        printf("File specified does not exist. Creating the file\n");

        fp = fopen(DATA_FILE, "w");
        fclose(fp);

        list->head = NULL;
        list->tail = NULL;
        list->size = 0;

        return list;
    }
    char s[1024];
    int pipe_count = 0;
    while(fgets(s, sizeof s, fp) != NULL) {
        char curr_task_name[20];
        int curr_task_name_idx = 0;
        char curr_task_description[1024];
        int curr_task_description_idx = 0;
        char curr_task_time_added[20];
        int curr_task_time_added_idx = 0;
        pipe_count = 0;

        int size = strlen(s);
        int i = 0;
        while (i < size && (s[i] == ' ' || (s[i] >= '0' && s[i] <= '9') || s[i] == '.')) {
            i++;
        }

        for(; i < size - 1; i++) {
            if(s[i] == '|') {
                pipe_count++;
                continue;
            }
            if(pipe_count == 0) {
                curr_task_name[curr_task_name_idx] = s[i];
                curr_task_name_idx++;
            }
            if(pipe_count == 1) {
                curr_task_description[curr_task_description_idx] = s[i];
                curr_task_description_idx++;
            }
            if(pipe_count == 2) {
                curr_task_time_added[curr_task_time_added_idx] = s[i];
                curr_task_time_added_idx++;
            }
        }

        // Ending the string properly
        curr_task_name[curr_task_name_idx] = '\0';
        curr_task_description[curr_task_description_idx] = '\0';
        curr_task_time_added[curr_task_time_added_idx] = '\0';

        // White-space strip on the strings
        char* curr_task_name_strip = strip(curr_task_name);
        char* curr_task_description_strip = strip(curr_task_description);
        char* curr_task_time_added_strip = strip(curr_task_time_added);

        struct ListNode *new_task_node = (struct ListNode*)malloc(sizeof *new_task_node);
        new_task_node->next_task = NULL;

        // Deep Copy
        new_task_node->task.task_name = strdup(curr_task_name_strip);
        new_task_node->task.task_description = strdup(curr_task_description_strip);
        new_task_node->task.task_time_added = strdup(curr_task_time_added_strip);

        curr_node->next_task = new_task_node;
        curr_node = new_task_node;
        list_size++;
    }

    // Set the list
    list->head = head->next_task;
    list->tail = curr_node;
    list->size = list_size;

    fclose(fp);

    return list;
}