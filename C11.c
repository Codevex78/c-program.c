#include <stdio.h>
#include <string.h>

#define SIZE 10

struct Employee {
    int empNo;
    char name[30];
    char designation[30];
    char department[20];
    int used;
};

struct Employee table[SIZE];

int hash(int empNo) {
    return empNo % SIZE;
}

void addEmployee() {
    int index, start, empNo;

    printf("Enter Employee Number: ");
    scanf("%d", &empNo);

    index = hash(empNo);
    start = index;

    while (table[index].used) {
        index = (index + 1) % SIZE;

        if (index == start) {
            printf("Table Full\n");
            return;
        }
    }

    table[index].empNo = empNo;

    printf("Enter Name: ");
    scanf("%s", table[index].name);

    printf("Enter Designation: ");
    scanf("%s", table[index].designation);

    printf("Enter Department: ");
    scanf("%s", table[index].department);

    table[index].used = 1;

    printf("Employee Added Successfully\n");
}

void searchEmployee() {
    int empNo, i;

    printf("Enter Employee Number: ");
    scanf("%d", &empNo);

    for (i = 0; i < SIZE; i++) {
        if (table[i].used && table[i].empNo == empNo) {
            printf("\nEmployee Number: %d", table[i].empNo);
            printf("\nName: %s", table[i].name);
            printf("\nDesignation: %s", table[i].designation);
            printf("\nDepartment: %s\n", table[i].department);
            return;
        }
    }

    printf("Employee Not Found\n");
}

void removeEmployee() {
    int empNo, i;

    printf("Enter Employee Number: ");
    scanf("%d", &empNo);

    for (i = 0; i < SIZE; i++) {
        if (table[i].used && table[i].empNo == empNo) {
            table[i].used = 0;
            printf("Employee Removed Successfully\n");
            return;
        }
    }

    printf("Employee Not Found\n");
}

void displayDepartment() {
    char dept[20];
    int i, found = 0;

    printf("Enter Department: ");
    scanf("%s", dept);

    for (i = 0; i < SIZE; i++) {
        if (table[i].used && strcmp(table[i].department, dept) == 0) {
            found = 1;
            printf("\n%d %s %s %s",
                   table[i].empNo,
                   table[i].name,
                   table[i].designation,
                   table[i].department);
        }
    }

    if (found == 0)
        printf("No Employees Found\n");

    printf("\n");
}

void displayAll() {
    int i;

    for (i = 0; i < SIZE; i++) {
        if (table[i].used) {
            printf("\n%d %s %s %s",
                   table[i].empNo,
                   table[i].name,
                   table[i].designation,
                   table[i].department);
        }
    }

    printf("\n");
}

int main() {
    int ch;

    do {
        printf("\n1. Add Employee");
        printf("\n2. Search Employee");
        printf("\n3. Remove Employee");
        printf("\n4. Display by Department");
        printf("\n5. Display All");
        printf("\n6. Exit");
        printf("\nEnter Choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1:
                addEmployee();
                break;
            case 2:
                searchEmployee();
                break;
            case 3:
                removeEmployee();
                break;
            case 4:
                displayDepartment();
                break;
            case 5:
                displayAll();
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
