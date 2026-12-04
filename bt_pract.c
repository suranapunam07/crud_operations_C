#include <stdio.h>
#include <stdlib.h>

struct tree
{
    int data;
    struct tree *left;
    struct tree *right;
};

struct queue
{
    struct tree *items[100];
    int front;
    int rear;
};

struct stack
{
    struct tree *items[100];
    int top;
};

struct tree *root = NULL;

void init_queue(struct queue *q)
{
    q->front = 0;
    q->rear = 0;
}

void enqueue(struct queue *q, struct tree *node)
{
    q->items[q->rear++] = node;
}

struct tree *dequeue(struct queue *q)
{
    return q->items[q->front++];
}

int queue_is_empty(struct queue *q)
{
    return q->front >= q->rear;
}

void init_stack(struct stack *s)
{
    s->top = -1;
}

void push(struct stack *s, struct tree *node)
{
    s->items[++s->top] = node;
}

struct tree *pop(struct stack *s)
{
    return s->items[s->top--];
}

struct tree *peek(struct stack *s)
{
    return s->items[s->top];
}

int stack_is_empty(struct stack *s)
{
    return s->top == -1;
}

void create_node()
{
    int value;
    struct tree *newNode, *temp;
    struct queue q;

    printf("Enter value: ");
    scanf("%d", &value);

    newNode = (struct tree *)malloc(sizeof(struct tree));

    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;

    if (root == NULL)
    {
        root = newNode;
        printf("Node inserted successfully.\n");
        return;
    }

    init_queue(&q);
    enqueue(&q, root);

    while (!queue_is_empty(&q))
    {
        temp = dequeue(&q);

        if (temp->left == NULL)
        {
            temp->left = newNode;
            break;
        }
        else
            enqueue(&q, temp->left);

        if (temp->right == NULL)
        {
            temp->right = newNode;
            break;
        }
        else
            enqueue(&q, temp->right);
    }

    printf("Node inserted successfully.\n");
}

void recursive_preorder(struct tree *node)
{
    if (node == NULL)
        return;

    printf("%d ", node->data);
    recursive_preorder(node->left);
    recursive_preorder(node->right);
}

void recursive_inorder(struct tree *node)
{
    if (node == NULL)
        return;

    recursive_inorder(node->left);
    printf("%d ", node->data);
    recursive_inorder(node->right);
}

void recursive_postorder(struct tree *node)
{
    if (node == NULL)
        return;

    recursive_postorder(node->left);
    recursive_postorder(node->right);
    printf("%d ", node->data);
}

void iterative_preorder(struct tree *root)
{
    struct stack s;
    struct tree *node;

    init_stack(&s);
    push(&s, root);

    while (!stack_is_empty(&s))
    {
        node = pop(&s);
        printf("%d ", node->data);

        if (node->right != NULL)
            push(&s, node->right);

        if (node->left != NULL)
            push(&s, node->left);
    }
}

void iterative_inorder(struct tree *root)
{
    struct stack s;
    struct tree *node = root;

    init_stack(&s);

    while (node != NULL || !stack_is_empty(&s))
    {
        while (node != NULL)
        {
            push(&s, node);
            node = node->left;
        }

        node = pop(&s);
        printf("%d ", node->data);
        node = node->right;
    }
}

void iterative_postorder(struct tree *root)
{
    struct stack s;
    struct tree *node = root;
    struct tree *previous = NULL;

    init_stack(&s);

    while (node != NULL || !stack_is_empty(&s))
    {
        while (node != NULL)
        {
            push(&s, node);
            node = node->left;
        }

        node = peek(&s);

        if (node->right != NULL && node->right != previous)
        {
            node = node->right;
        }
        else
        {
            printf("%d ", node->data);
            previous = node;
            pop(&s);
            node = NULL;
        }
    }
}

void normal_order(struct tree *root)
{
    struct queue q;
    struct tree *node;

    init_queue(&q);
    enqueue(&q, root);

    while (!queue_is_empty(&q))
    {
        node = dequeue(&q);
        printf("%d ", node->data);

        if (node->left != NULL)
            enqueue(&q, node->left);

        if (node->right != NULL)
            enqueue(&q, node->right);
    }

    printf("\n");
}

void read_tree()
{
    int choice;

    printf("\n1. Recursive Traversal\n");
    printf("2. Iterative Traversal\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    if (choice == 1)
    {
        printf("Recursive Preorder: ");
        recursive_preorder(root);

        printf("\nRecursive Inorder: ");
        recursive_inorder(root);

        printf("\nRecursive Postorder: ");
        recursive_postorder(root);

        printf("\n");
    }
    else if (choice == 2)
    {
        printf("Iterative Preorder: ");
        iterative_preorder(root);

        printf("\nIterative Inorder: ");
        iterative_inorder(root);

        printf("\nIterative Postorder: ");
        iterative_postorder(root);

        printf("\nNormal Order: ");
        normal_order(root);
    }
}

void update_node()
{
    int old_value, new_value;
    struct queue q;
    struct tree *temp;

    printf("Enter value to search: ");
    scanf("%d", &old_value);

    printf("Enter new value: ");
    scanf("%d", &new_value);

    init_queue(&q);
    enqueue(&q, root);

    while (!queue_is_empty(&q))
    {
        temp = dequeue(&q);

        if (temp->data == old_value)
        {
            temp->data = new_value;
            printf("Node updated successfully.\n");
            return;
        }

        if (temp->left != NULL)
            enqueue(&q, temp->left);

        if (temp->right != NULL)
            enqueue(&q, temp->right);
    }

    printf("Value not found.\n");
}

void delete_node()
{
    int value;
    struct queue q;
    struct tree *temp, *target = NULL;
    struct tree *last = NULL, *parent_last = NULL;

    printf("Enter value to delete: ");
    scanf("%d", &value);

    init_queue(&q);
    enqueue(&q, root);

    while (!queue_is_empty(&q))
    {
        temp = dequeue(&q);

        if (temp->data == value && target == NULL)
            target = temp;

        if (temp->left != NULL)
        {
            enqueue(&q, temp->left);
            parent_last = temp;
            last = temp->left;
        }

        if (temp->right != NULL)
        {
            enqueue(&q, temp->right);
            parent_last = temp;
            last = temp->right;
        }
    }

    if (target == NULL)
    {
        printf("Value not found.\n");
        return;
    }

    if (last == NULL)
    {
        free(root);
        root = NULL;
        printf("Node deleted successfully.\n");
        return;
    }

    target->data = last->data;

    if (parent_last->left == last)
        parent_last->left = NULL;
    else
        parent_last->right = NULL;

    free(last);

    printf("Node deleted successfully.\n");
}

int main()
{
    int choice;

    while (1)
    {
        printf("\n--- BINARY TREE CRUD ---\n");
        printf("1. Create\n");
        printf("2. Read\n");
        printf("3. Update Node\n");
        printf("4. Delete Node\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1)
            create_node();
        else if (choice == 2)
            read_tree();
        else if (choice == 3)
            update_node();
        else if (choice == 4)
            delete_node();
        else if (choice == 5)
            break;
    }

    return 0;
}