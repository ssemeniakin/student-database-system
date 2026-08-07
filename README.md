# student-database-system

A simple student database program I wrote in C using a linked list. It lets you add, search for, update, delete, and save student records to a file.

## How it works

- Each student is stored as a node in a linked list (id, name, GPA, and a pointer to the next student).
- `addStudent` creates a new node and adds it to the front of the list.
- `searchStudent`, `updateStudent`, and `deleteStudent` all walk the list looking for a matching ID.
- `saveToFile` and `loadFromFile` read and write records as plain comma-separated text so the data can persist between runs.
- Everything is controlled through a simple text menu in `main`.

## Running it

1. Compile it:
   ```
   gcc student_database.c -o student_database
   ```
2. Run it:
   ```
   ./student_database
   ```
3. Follow the menu to add, search, update, delete, save, or load students.

## Why I made this

This was a project for practicing linked lists, pointers, and manual memory management (malloc/free) in C, along with basic file I/O, building on what I learned in my Program Structures coursework.
