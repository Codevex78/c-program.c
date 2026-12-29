#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int coef;
    int pow;
    struct Node *next;
};

struct Node* createHeader()
{
    struct Node *head;

    head = (struct Node*)malloc(sizeof(struct Node));
    head->next = head;

    return head;
}

void insert(struct Node *head, int c, int p)
{
    struct Node *newnode, *temp;

    newnode = (struct Node*)malloc(sizeof(struct Node));

    newnode->coef = c;
    newnode->pow = p;

    temp = head;

    while (temp->next != head)
        temp = temp->next;

    newnode->next = head;
    temp->next = newnode;
}

struct Node* createPoly()
{
    struct Node *head;
    int n, i, c, p;

    head = createHeader();

    printf("Enter number of terms: ");
    scanf("%d", &n);

    printf("Enter terms in descending order of power\n");

    for (i = 0; i < n; i++)
    {
        printf("Enter coefficient and power: ");
        scanf("%d%d", &c, &p);

        insert(head, c, p);
    }

    return head;
}

void display(struct Node *head)
{
    struct Node *temp;

    temp = head->next;

    if (temp == head)
    {
        printf("Polynomial is Empty\n");
        return;
    }

    while (temp != head)
    {
        printf("%dx^%d", temp->coef, temp->pow);

        temp = temp->next;

        if (temp != head)
            printf(" + ");
    }

    printf("\n");
}

struct Node* addPoly(struct Node *p1, struct Node *p2)
{
    struct Node *sum;
    struct Node *a, *b;
    int c;

    sum = createHeader();

    a = p1->next;
    b = p2->next;

    while (a != p1 && b != p2)
    {
        if (a->pow == b->pow)
        {
            c = a->coef + b->coef;

            if (c != 0)
                insert(sum, c, a->pow);

            a = a->next;
            b = b->next;
        }
        else if (a->pow > b->pow)
        {
            insert(sum, a->coef, a->pow);
            a = a->next;
        }
        else
        {
            insert(sum, b->coef, b->pow);
            b = b->next;
        }
    }

    while (a != p1)
    {
        insert(sum, a->coef, a->pow);
        a = a->next;
    }

    while (b != p2)
    {
        insert(sum, b->coef, b->pow);
        b = b->next;
    }

    return sum;
}

int main()
{
    struct Node *poly1, *poly2, *polysum;

    printf("Enter POLY1\n");
    poly1 = createPoly();

    printf("\nEnter POLY2\n");
    poly2 = createPoly();

    printf("\nPOLY1 = ");
    display(poly1);

    printf("POLY2 = ");
    display(poly2);

    polysum = addPoly(poly1, poly2);

    printf("POLYSUM = ");
    display(polysum);

    return 0;
}
