#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Student {
    int id;
    char name[50];
    float gpa;
    struct Student *next;
} Student;

Student *head = NULL;

void addStudent(int id, char *name, float gpa) {
    Student *newStudent = malloc(sizeof(Student));
    newStudent->id = id;
    strcpy(newStudent->name, name);
    newStudent->gpa = gpa;
    newStudent->next = head;
    head = newStudent;
    printf("Student added.\n");
}

Student *findStudent(int id) {
    Student *current = head;
    while (current != NULL) {
        if (current->id == id) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

void searchStudent(int id) {
    Student *found = findStudent(id);
    if (found == NULL) {
        printf("No student found with that ID.\n");
    } else {
        printf("ID: %d, Name: %s, GPA: %.2f\n", found->id, found->name, found->gpa);
    }
}

void updateStudent(int id, char *newName, float newGpa) {
    Student *found = findStudent(id);
    if (found == NULL) {
        printf("No student found with that ID.\n");
        return;
    }
    strcpy(found->name, newName);
    found->gpa = newGpa;
    printf("Student updated.\n");
}

void deleteStudent(int id) {
    Student *current = head;
    Student *previous = NULL;

    while (current != NULL && current->id != id) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("No student found with that ID.\n");
        return;
    }

    if (previous == NULL) {
        head = current->next;
    } else {
        previous->next = current->next;
    }

    free(current);
    printf("Student deleted.\n");
}

void printAllStudents() {
    Student *current = head;
    if (current == NULL) {
        printf("No students in the database.\n");
        return;
    }
    while (current != NULL) {
        printf("ID: %d, Name: %s, GPA: %.2f\n", current->id, current->name, current->gpa);
        current = current->next;
    }
}

void saveToFile(char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Could not open file for saving.\n");
        return;
    }

    Student *current = head;
    while (current != NULL) {
        fprintf(file, "%d,%s,%.2f\n", current->id, current->name, current->gpa);
        current = current->next;
    }

    fclose(file);
    printf("Saved to %s\n", filename);
}

void loadFromFile(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Could not open file for loading.\n");
        return;
    }

    int id;
    char name[50];
    float gpa;

    while (fscanf(file, "%d,%49[^,],%f\n", &id, name, &gpa) == 3) {
        addStudent(id, name, gpa);
    }

    fclose(file);
    printf("Loaded from %s\n", filename);
}

void freeAllStudents() {
    Student *current = head;
    while (current != NULL) {
        Student *temp = current;
        current = current->next;
        free(temp);
    }
    head = NULL;
}

int main() {
    int choice;
    int id;
    char name[50];
    float gpa;
    char filename[50];

    while (1) {
        printf("\n--- Student Database ---\n");
        printf("1. Add student\n");
        printf("2. Search student\n");
        printf("3. Update student\n");
        printf("4. Delete student\n");
        printf("5. Print all students\n");
        printf("6. Save to file\n");
        printf("7. Load from file\n");
        printf("8. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter ID: ");
                scanf("%d", &id);
                printf("Enter name: ");
                scanf("%s", name);
                printf("Enter GPA: ");
                scanf("%f", &gpa);
                addStudent(id, name, gpa);
                break;
            case 2:
                printf("Enter ID to search: ");
                scanf("%d", &id);
                searchStudent(id);
                break;
            case 3:
                printf("Enter ID to update: ");
                scanf("%d", &id);
                printf("Enter new name: ");
                scanf("%s", name);
                printf("Enter new GPA: ");
                scanf("%f", &gpa);
                updateStudent(id, name, gpa);
                break;
            case 4:
                printf("Enter ID to delete: ");
                scanf("%d", &id);
                deleteStudent(id);
                break;
            case 5:
                printAllStudents();
                break;
            case 6:
                printf("Enter filename to save: ");
                scanf("%s", filename);
                saveToFile(filename);
                break;
            case 7:
                printf("Enter filename to load: ");
                scanf("%s", filename);
                loadFromFile(filename);
                break;
            case 8:
                freeAllStudents();
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid option, try again.\n");
        }
    }

    return 0;
}
