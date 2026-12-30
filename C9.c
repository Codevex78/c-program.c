#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 17

typedef struct PartNode {
    char part_no[30];
    char part_name[50];
    char model_no[30];
    char description[100];
    struct PartNode *next;
} PartNode;

PartNode* hashTable[TABLE_SIZE];

unsigned int hash(const char *key) {
    unsigned long hashVal = 0;
    while (*key) {
        hashVal = (hashVal * 31) + (unsigned char)(*key);
        key++;
    }
    return hashVal % TABLE_SIZE;
}

void addPart() {
    PartNode *newNode = (PartNode *)malloc(sizeof(PartNode));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    printf("\nEnter Part Number (e.g., P1001, BOLT23): ");
    scanf(" %s", newNode->part_no);
    printf("Enter Part Name (e.g., Bolt, Wheel): ");
    scanf(" %[^\n]", newNode->part_name);
    printf("Enter Model Number (e.g., M2024, X100): ");
    scanf(" %s", newNode->model_no);
    printf("Enter Description (e.g., Stainless steel): ");
    scanf(" %[^\n]", newNode->description);

    unsigned int index = hash(newNode->part_no);

    newNode->next = hashTable[index];
    hashTable[index] = newNode;

    printf("Part '%s' added to repository successfully (Bucket: %u).\n", newNode->part_no, index);
}

void removePart() {
    int opt;
    printf("\nRemove Part by:\n1. Part Number\n2. Model Number\nEnter option (1-2): ");
    if (scanf("%d", &opt) != 1) return;

    char key[50];
    printf("Enter identifier to remove: ");
    scanf(" %s", key);

    int removedCount = 0;

    if (opt == 1) {
        unsigned int index = hash(key);
        PartNode *curr = hashTable[index];
        PartNode *prev = NULL;

        while (curr != NULL) {
            if (strcmp(curr->part_no, key) == 0) {
                if (prev == NULL) {
                    hashTable[index] = curr->next;
                } else {
                    prev->next = curr->next;
                }
                free(curr);
                printf("Part with Part Number '%s' removed successfully.\n", key);
                return;
            }
            prev = curr;
            curr = curr->next;
        }
        printf("No part found with Part Number '%s'.\n", key);
    } else if (opt == 2) {

        for (int i = 0; i < TABLE_SIZE; i++) {
            PartNode *curr = hashTable[i];
            PartNode *prev = NULL;

            while (curr != NULL) {
                if (strcmp(curr->model_no, key) == 0) {
                    PartNode *toDelete = curr;
                    if (prev == NULL) {
                        hashTable[i] = curr->next;
                        curr = hashTable[i];
                    } else {
                        prev->next = curr->next;
                        curr = curr->next;
                    }
                    free(toDelete);
                    removedCount++;
                } else {
                    prev = curr;
                    curr = curr->next;
                }
            }
        }

        if (removedCount > 0) {
            printf("Removed %d obsolete part(s) matching Model Number '%s'.\n", removedCount, key);
        } else {
            printf("No part found with Model Number '%s'.\n", key);
        }
    } else {
        printf("Invalid option.\n");
    }
}

void searchPart() {
    int opt;
    printf("\nSearch Part by:\n1. Part Number\n2. Model Number\nEnter option (1-2): ");
    if (scanf("%d", &opt) != 1) return;

    char key[50];
    printf("Enter identifier to search: ");
    scanf(" %s", key);

    int found = 0;

    if (opt == 1) {
        unsigned int index = hash(key);
        PartNode *curr = hashTable[index];

        while (curr != NULL) {
            if (strcmp(curr->part_no, key) == 0) {
                printf("\nPart Found!\n");
                printf("  Part Number : %s\n", curr->part_no);
                printf("  Part Name   : %s\n", curr->part_name);
                printf("  Model Number: %s\n", curr->model_no);
                printf("  Description : %s\n", curr->description);
                found = 1;
                break;
            }
            curr = curr->next;
        }
    } else if (opt == 2) {
        printf("\nMatching parts for Model Number '%s':\n", key);
        for (int i = 0; i < TABLE_SIZE; i++) {
            PartNode *curr = hashTable[i];
            while (curr != NULL) {
                if (strcmp(curr->model_no, key) == 0) {
                    printf("------------------------------------------\n");
                    printf("  Part Number : %s\n", curr->part_no);
                    printf("  Part Name   : %s\n", curr->part_name);
                    printf("  Model Number: %s\n", curr->model_no);
                    printf("  Description : %s\n", curr->description);
                    found = 1;
                }
                curr = curr->next;
            }
        }
    } else {
        printf("Invalid option.\n");
        return;
    }

    if (!found) {
        printf("No part found matching '%s'.\n", key);
    }
}

void freeHashTable() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        PartNode *curr = hashTable[i];
        while (curr != NULL) {
            PartNode *temp = curr;
            curr = curr->next;
            free(temp);
        }
        hashTable[i] = NULL;
    }
}

int main() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        hashTable[i] = NULL;
    }

    int choice;
    while (1) {
        printf("\n======= MACHINE PARTS REPOSITORY (HASH TABLE) =======\n");
        printf("1. Add Part\n");
        printf("2. Remove Obsolete Part\n");
        printf("3. Search Part Details\n");
        printf("4. Exit\n");
        printf("Enter choice (1-4): ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Exiting.\n");
            break;
        }

        switch (choice) {
            case 1:
                addPart();
                break;
            case 2:
                removePart();
                break;
            case 3:
                searchPart();
                break;
            case 4:
                freeHashTable();
                printf("Exiting repository. Goodbye!\n");
                return 0;
            default:
                printf("Invalid selection! Please enter 1-4.\n");
        }
    }

    freeHashTable();
    return 0;
}
