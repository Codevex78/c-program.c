#include <stdio.h>
#include <stdlib.h>

struct Book
{
    int id;
    char title[30];
    char author[30];
    float price;
    int status;
};

struct Book *b;
int n;

void create()
{
    int i;

    printf("Enter number of books: ");
    scanf("%d", &n);

    b = (struct Book*)malloc(n * sizeof(struct Book));

    for(i = 0; i < n; i++)
    {
        printf("\nEnter Book %d details\n", i + 1);

        printf("Book ID: ");
        scanf("%d", &b[i].id);

        printf("Title: ");
        scanf(" %[^\n]", b[i].title);

        printf("Author: ");
        scanf(" %[^\n]", b[i].author);

        printf("Price: ");
        scanf("%f", &b[i].price);

        b[i].status = 1;
    }
}

void display()
{
    int i;

    for(i = 0; i < n; i++)
    {
        printf("\nBook ID: %d", b[i].id);
        printf("\nTitle: %s", b[i].title);
        printf("\nAuthor: %s", b[i].author);
        printf("\nPrice: %.2f", b[i].price);

        if(b[i].status == 1)
            printf("\nStatus: Available\n");
        else
            printf("\nStatus: Issued\n");
    }
}

void search()
{
    int id, i;

    printf("Enter Book ID: ");
    scanf("%d", &id);

    for(i = 0; i < n; i++)
    {
        if(b[i].id == id)
        {
            printf("\nBook Found");
            printf("\nID: %d", b[i].id);
            printf("\nTitle: %s", b[i].title);
            printf("\nAuthor: %s", b[i].author);
            printf("\nPrice: %.2f\n", b[i].price);
            return;
        }
    }

    printf("Book Not Found\n");
}

void issueBook()
{
    int id, i;

    printf("Enter Book ID to Issue: ");
    scanf("%d", &id);

    for(i = 0; i < n; i++)
    {
        if(b[i].id == id)
        {
            if(b[i].status == 1)
            {
                b[i].status = 0;
                printf("Book Issued Successfully\n");
            }
            else
                printf("Book Already Issued\n");

            return;
        }
    }

    printf("Book Not Found\n");
}

void returnBook()
{
    int id, i;

    printf("Enter Book ID to Return: ");
    scanf("%d", &id);

    for(i = 0; i < n; i++)
    {
        if(b[i].id == id)
        {
            if(b[i].status == 0)
            {
                b[i].status = 1;
                printf("Book Returned Successfully\n");
            }
            else
                printf("Book Already Available\n");

            return;
        }
    }

    printf("Book Not Found\n");
}

int main()
{
    int ch;

    do
    {
        printf("\n1. Add Book Records");
        printf("\n2. Display all Book Records");
        printf("\n3. Search Book by Book ID");
        printf("\n4. Issue a Book");
        printf("\n5. Return a Book");
        printf("\n6. Exit");

        printf("\nEnter Choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                create();
                break;

            case 2:
                display();
                break;

            case 3:
                search();
                break;

            case 4:
                issueBook();
                break;

            case 5:
                returnBook();
                break;

            case 6:
                free(b);
                printf("Program Ended\n");
                break;

            default:
                printf("Invalid Choice\n");
        }

    } while(ch != 6);

    return 0;
}
