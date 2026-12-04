#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *left, *right;
};

struct node *root = NULL;

struct node* createNode(int value)
{
    struct node *newNode = (struct node*)malloc(sizeof(struct node));

    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

struct node* insert(struct node *root, int value)
{
    if (root == NULL)
        return createNode(value);

    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);

    return root;
}

void inorder(struct node *root)
{
    if (root != NULL)
    {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

void preorder(struct node *root)
{
    if (root != NULL)
    {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

void postorder(struct node *root)
{
    if (root != NULL)
    {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->data);
    }
}

struct node* search(struct node *root, int value)
{
    if (root == NULL || root->data == value)
        return root;

    if (value < root->data)
        return search(root->left, value);

    return search(root->right, value);
}

struct node* findMin(struct node *root)
{
    while (root->left != NULL)
        root = root->left;

    return root;
}

struct node* deleteNode(struct node *root, int value)
{
    if (root == NULL)
        return root;

    if (value < root->data)
        root->left = deleteNode(root->left, value);

    else if (value > root->data)
        root->right = deleteNode(root->right, value);

    else
    {
        if (root->left == NULL)
        {
            struct node *temp = root->right;
            free(root);
            return temp;
        }
        else if (root->right == NULL)
        {
            struct node *temp = root->left;
            free(root);
            return temp;
        }

        struct node *temp = findMin(root->right);

        root->data = temp->data;

        root->right = deleteNode(root->right, temp->data);
    }

    return root;
}

void updateNode(int oldValue, int newValue)
{
    if (search(root, oldValue) != NULL)
    {
        root = deleteNode(root, oldValue);
        root = insert(root, newValue);
        printf("Node updated successfully.\n");
    }
    else
    {
        printf("Node not found.\n");
    }
}

int main()
{
    int choice, value, oldValue, newValue;

    while (1)
    {
        printf("\n--- BST CRUD OPERATIONS ---");
        printf("\n1. Create");
        printf("\n2. Read");
        printf("\n3. Update");
        printf("\n4. Delete");
        printf("\n5. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter value to insert: ");
                scanf("%d", &value);

                root = insert(root, value);
                printf("Node inserted successfully.\n");
                break;

            case 2:
                printf("\nInorder Traversal: ");
                inorder(root);

                printf("\nPreorder Traversal: ");
                preorder(root);

                printf("\nPostorder Traversal: ");
                postorder(root);
                printf("\n");
                break;

            case 3:
                printf("Enter value to update: ");
                scanf("%d", &oldValue);

                printf("Enter new value: ");
                scanf("%d", &newValue);

                updateNode(oldValue, newValue);
                break;

            case 4:
                printf("Enter value to delete: ");
                scanf("%d", &value);

                root = deleteNode(root, value);
                printf("Delete operation completed.\n");
                break;

            case 5:
                exit(0);

            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}