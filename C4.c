#include <stdio.h>

#define MAX 20

int q[MAX];
int front = -1, rear = -1;

void addJob()
{
    int job;

    if (rear == MAX - 1)
    {
        printf("Queue Overflow\n");
        return;
    }

    printf("Enter Print Job ID: ");
    scanf("%d", &job);

    if (front == -1)
        front = 0;

    q[++rear] = job;

    printf("Print Job Added\n");
}

void processJob()
{
    if (front == -1)
    {
        printf("Queue Underflow\n");
        return;
    }

    printf("Processed Job = %d\n", q[front]);

    front++;

    if (front > rear)
        front = rear = -1;
}

void displayCount()
{
    if (front == -1)
        printf("Jobs Waiting = 0\n");
    else
        printf("Jobs Waiting = %d\n", rear - front + 1);
}

int main()
{
    int ch;

    do
    {
        printf("\n1. Add Print Job");
        printf("\n2. Process Print Job");
        printf("\n3. Display Jobs Waiting");
        printf("\n4. Exit");

        printf("\nEnter Choice: ");
        scanf("%d", &ch);

        switch (ch)
        {
            case 1:
                addJob();
                break;

            case 2:
                processJob();
                break;

            case 3:
                displayCount();
                break;

            case 4:
                printf("Program Ended\n");
                break;

            default:
                printf("Invalid Choice\n");
        }

    } while (ch != 4);

    return 0;
}
