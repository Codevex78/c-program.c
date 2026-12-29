#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *left;
    struct Node *right;
};

struct Node* newNode(int x)
{
    struct Node *p;

    p = (struct Node*)malloc(sizeof(struct Node));

    p->data = x;
    p->left = NULL;
    p->right = NULL;

    return p;
}

struct Node* createTree()
{
    struct Node *root, *q[20], *temp, *p;
    int front = 0, rear = -1;
    int n, i, x;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    if(n == 0)
        return NULL;

    printf("Enter root value: ");
    scanf("%d", &x);

    root = newNode(x);
    q[++rear] = root;

    for(i = 1; i < n; i++)
    {
        temp = q[front];

        printf("Enter value: ");
        scanf("%d", &x);

        p = newNode(x);

        if(temp->left == NULL)
        {
            temp->left = p;
            q[++rear] = p;
        }
        else
        {
            temp->right = p;
            q[++rear] = p;
            front++;
        }
    }

    return root;
}

void preorder(struct Node *root)
{
    if(root != NULL)
    {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

void inorder(struct Node *root)
{
    if(root != NULL)
    {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

void postorder(struct Node *root)
{
    if(root != NULL)
    {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->data);
    }
}

int main()
{
    struct Node *root = NULL;
    int ch;

    do
    {
        printf("\n1. Create Tree");
        printf("\n2. Preorder");
        printf("\n3. Inorder");
        printf("\n4. Postorder");
        printf("\n5. Exit");

        printf("\nEnter Choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                root = createTree();
                break;

            case 2:
                printf("Preorder: ");
                preorder(root);
                printf("\n");
                break;

            case 3:
                printf("Inorder: ");
                inorder(root);
                printf("\n");
                break;

            case 4:
                printf("Postorder: ");
                postorder(root);
                printf("\n");
                break;

            case 5:
                printf("Program Ended\n");
                break;

            default:
                printf("Invalid Choice\n");
        }

    } while(ch != 5);

    return 0;
}
