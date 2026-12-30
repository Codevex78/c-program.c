#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    char usn[20], name[30], dept[20];
    int sem;
    struct Student *next;
};

struct Student *head = NULL;

struct Student *newStudent() {
    struct Student *p = malloc(sizeof(struct Student));

    printf("Enter USN, Name, Semester, Department: ");
    scanf("%19s %29s %d %19s",
          p->usn, p->name, &p->sem, p->dept);

    p->next = NULL;
    return p;
}

void create() {
    int n;

    printf("Enter number of students: ");
    scanf("%d", &n);

    while (n--) {
        struct Student *p = newStudent();

        if (head == NULL)
            head = p;
        else {
            struct Student *t = head;

            while (t->next != NULL)
                t = t->next;

            t->next = p;
        }
    }
}

void display() {
    struct Student *t = head;

    while (t != NULL) {
        printf("\n%s %s %d %s\n",
               t->usn, t->name, t->sem, t->dept);

        t = t->next;
    }
}

void displaySem() {
    int sem, found = 0;

    printf("Enter semester: ");
    scanf("%d", &sem);

    struct Student *t = head;

    while (t != NULL) {
        if (t->sem == sem) {
            printf("%s %s %d %s\n",
                   t->usn, t->name, t->sem, t->dept);
            found = 1;
        }

        t = t->next;
    }

    if (!found)
        printf("No Student Found\n");
}

void insertAfter() {
    char name[30];

    printf("Enter student name: ");
    scanf("%29s", name);

    struct Student *t = head;

    while (t != NULL && strcmp(t->name, name) != 0)
        t = t->next;

    if (t == NULL) {
        printf("Student Not Found\n");
        return;
    }

    struct Student *p = newStudent();

    p->next = t->next;
    t->next = p;
}

void deleteStudent() {
    char usn[20];

    printf("Enter USN to delete: ");
    scanf("%19s", usn);

    struct Student *t = head, *prev = NULL;

    while (t != NULL && strcmp(t->usn, usn) != 0) {
        prev = t;
        t = t->next;
    }

    if (t == NULL) {
        printf("Student Not Found\n");
        return;
    }

    if (prev == NULL)
        head = t->next;
    else
        prev->next = t->next;

    free(t);

    printf("Student Deleted\n");
}

int main() {
    int ch;

    do {
        printf("\n1.Create 2.Display 3.Semester");
        printf("\n4.Insert 5.Delete 6.Exit");

        printf("\nEnter choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1:
                create();
                break;

            case 2:
                display();
                break;

            case 3:
                displaySem();
                break;

            case 4:
                insertAfter();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                printf("Program Ended\n");
                break;

            default:
                printf("Invalid Choice\n");
        }

    } while (ch != 6);

    return 0;
}
