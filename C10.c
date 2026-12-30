#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int key;
    struct Node *left;
    struct Node *right;
};

struct Node* newNode(int key)
{
    struct Node *p;
    p = (struct Node*)malloc(sizeof(struct Node));
    p->key = key;
    p->left = NULL;
    p->right = NULL;
    return p;
}

struct Node* insert(struct Node *root, int key)
{
    if (root == NULL)
        return newNode(key);

    if (key < root->key)
        root->left = insert(root->left, key);
    else if (key > root->key)
        root->right = insert(root->right, key);

    return root;
}

void inorder(struct Node *root)
{
    if (root != NULL)
    {
        inorder(root->left);
        printf("%d ", root->key);
        inorder(root->right);
    }
}

struct Node* search(struct Node *root, int key)
{
    if (root == NULL || root->key == key)
        return root;

    if (key < root->key)
        return search(root->left, key);

    return search(root->right, key);
}

int main()
{
    struct Node *root = NULL;
    struct Node *result;
    int ch, key;

    do
    {
        printf("\n1.Insert");
        printf("\n2.Display");
        printf("\n3.Search");
        printf("\n4.Exit");
        printf("\nEnter Choice: ");
        scanf("%d", &ch);

        switch (ch)
        {
            case 1:
                printf("Enter Numeric Key: ");
                scanf("%d", &key);
                root = insert(root, key);
                printf("Key Inserted\n");
                break;

            case 2:
                if (root == NULL)
                    printf("Tree is Empty\n");
                else
                {
                    printf("BST Elements: ");
                    inorder(root);
                    printf("\n");
                }
                break;

            case 3:
                printf("Enter Key to Search: ");
                scanf("%d", &key);
                result = search(root, key);
                if (result != NULL)
                    printf("Key Found\n");
                else
                    printf("Key Not Found\n");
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
