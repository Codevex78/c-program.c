#include <stdio.h>
#define MAX 10

struct Term
{
    int row;
    int col;
    int value;
};

void readMatrix(int a[MAX][MAX], int r, int c)
{
    int i, j;

    for(i = 0; i < r; i++)
        for(j = 0; j < c; j++)
            scanf("%d", &a[i][j]);
}

void displayMatrix(int a[MAX][MAX], int r, int c)
{
    int i, j;

    for(i = 0; i < r; i++)
    {
        for(j = 0; j < c; j++)
            printf("%d ", a[i][j]);

        printf("\n");
    }
}

void sparse(int a[MAX][MAX], int r, int c)
{
    struct Term s[100];
    int i, j, k = 0;

    for(i = 0; i < r; i++)
    {
        for(j = 0; j < c; j++)
        {
            if(a[i][j] != 0)
            {
                s[k].row = i;
                s[k].col = j;
                s[k].value = a[i][j];
                k++;
            }
        }
    }

    printf("\nRow\tCol\tValue\n");

    for(i = 0; i < k; i++)
        printf("%d\t%d\t%d\n",
               s[i].row, s[i].col, s[i].value);
}

void add(int a[MAX][MAX], int b[MAX][MAX],
         int r, int c)
{
    int sum[MAX][MAX];
    int i, j;

    printf("\nSum Matrix:\n");

    for(i = 0; i < r; i++)
    {
        for(j = 0; j < c; j++)
        {
            sum[i][j] = a[i][j] + b[i][j];
            printf("%d ", sum[i][j]);
        }

        printf("\n");
    }

    printf("\nSparse Representation of Sum:\n");
    sparse(sum, r, c);
}

void transpose(int a[MAX][MAX], int r, int c)
{
    int i, j;

    printf("\nTranspose Matrix:\n");

    for(i = 0; i < c; i++)
    {
        for(j = 0; j < r; j++)
            printf("%d ", a[j][i]);

        printf("\n");
    }
}

int main()
{
    int a[MAX][MAX], b[MAX][MAX];
    int r, c, ch;

    printf("Enter rows and columns: ");
    scanf("%d%d", &r, &c);

    printf("\nEnter Matrix A:\n");
    readMatrix(a, r, c);

    printf("\nEnter Matrix B:\n");
    readMatrix(b, r, c);

    do
    {
        printf("\n1. Display Sparse Matrix A");
        printf("\n2. Add Matrices");
        printf("\n3. Transpose Matrix A");
        printf("\n4. Exit");

        printf("\nEnter choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                sparse(a, r, c);
                break;

            case 2:
                add(a, b, r, c);
                break;

            case 3:
                transpose(a, r, c);
                break;

            case 4:
                printf("Program Ended\n");
                break;

            default:
                printf("Invalid Choice\n");
        }

    } while(ch != 4);

    return 0;
}
