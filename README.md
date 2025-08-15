Making a to-do app!

what data structure should I use?
I probably would care about order, if i add an item, it should be added at the end but i should be able to delete any todo I want and not just the last one (so that rules out linked-list), then maybe use a heap based map? oh fuck wait, i'm using C so no built-in data structure LOL(if i remember correctly), i don't want to make a heap based map from scratch. The easiest to use would be array since that's built-in, but then i'd have to use a dynamic array. Pain.

Easiest is probably a linked-list implemntation then! (to easily add and remove tasks)

It should be a linked list of an object

The object should hold the task name, task description and time the task was added.

EDIT:
After doing the first 4 tasks, I realized while making the 'storage' system that I don't even need a linked list lol
I can just add to a 'task_data.txt' file
read from it to 'show'
add a newline for adding new tasks
remove the last line to remove the latest
will only maybe need some sort of data structure deleting/completing a specific data structure!
(will probably need a linked list then, one thing I could do is never use linked list for show/add/delete_last_element until the user decides to delete a specific task, then I can load all the data up in a linked list and then delete accordingly and then rewrite the task_data.txt. Kinda seems like a waste lol, I might also be possible to do that just through files, but I'm not sure how to do that so I'll take the linked list approach)

Ok, nvm I think I have to take the linked-list approach anyway, because I want my tasks to be numbered so it's easy to identify and perform actions on (edit/delete), but to do that if I take the read/write on files with NO linked list method, then the problem is, when trying to perform actions, I'd need to perform an O(n) operation anyway to find that number

NO linked-list:
Add O(n) (have to perform an O(n) operation to find the number of tasks to find the task number of the new task)
Delete Last O(1)
Delete nth O(n)
Edit O(n)

linked-list:
Add O(1)
Delete Last O(1)
Delete nth O(n)
Edit O(n)

Hmm, only Add would improve, but Add would be a common enough operation to worth taking the effort to implement the whole linked-list structure. More importantly, it'll be one loop (just going to the point of interest and performing the action - delete/edit) instead of multiple loops and file open/closes (copying all the tasks, cleaning all the tasks, adding back all the tasks)


ok so here's the final structure

For add:
retrieve all the tasks from a file to a linked list.
add the task
write all those tasks back to that file
Sounds very inefficient

what if I just add a task to the linked list
append that task to the file?
Better

I think this whole linked list thing would've worked if it was a cli program
Like you run the program and it shows you the to-do list
and then you can add by pressing 'a', then it prompts you for 'Task Name', 'Description', etc.
When you press enter, it shows you the updated list.

Actually this is much more user friendly then the stupid command + argument thing that i'm doing. And when the user quits, I'll store all the info in a file and open it the next time the user runs the program.

But how do I keep the program running? Do I do the while(true) trick? or do I keep expecting a user input? Probably both.

Breaking it down into small tasks:  
1) [DONE] Learn how to use the cli for the app, e.g.  
./todo show
./todo add <task_name> <task_desc> etc.
not the actual implementations but how to do it
2) [DONE] make the struct 'Task' which contains task_name, task_description, task_time_added
3) [DONE] Make a linked list to add the objects
3) [DONE] Hard-code a task object and implement 'show'
4) [DONE] implement 'add'
5) [DONE] make a storage system! always load the tasks from a .txt/.md file and when adding tasks, add it to the file so that it can be used for the subsequent executions of the program
6) [DONE] implement 'delete-last'
7) delete nth element
8) Implement numbering (each task is numbered so it's easier to identify and perform actions on (edit/delete))
9) edit nth element