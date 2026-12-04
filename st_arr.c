#include <stdio.h>
#include <stdlib.h>

#define MAX 5

int stack[MAX];
int top = -1;

void push()
{
    int value;

    if (top == MAX - 1)
    {
        printf("Stack is full.\n");
        return;
    }

    printf("Enter element: ");
    scanf("%d", &value);

    stack[++top] = value;

    printf("Element pushed.\n");
}

void pop()
{
    if (top == -1)
    {
        printf("Stack is empty.\n");
        return;
    }

    printf("Deleted element: %d\n", stack[top--]);
}

void display()
{
    int i;

    if (top == -1)
    {
        printf("Stack is empty.\n");
        return;
    }

    for (i = top; i >= 0; i--)
        printf("%d ", stack[i]);

    printf("\n");
}

int main()
{
    int choice;

    while (1)
    {
        printf("\n1. Push");
        printf("\n2. Pop");
        printf("\n3. Check Empty");
        printf("\n4. Check Full");
        printf("\n5. Display");
        printf("\n6. Exit");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                push();
                break;

            case 2:
                pop();
                break;

            case 3:
                if (top == -1)
                    printf("Stack is empty.\n");
                else
                    printf("Stack is not empty.\n");
                break;

            case 4:
                if (top == MAX - 1)
                    printf("Stack is full.\n");
                else
                    printf("Stack is not full.\n");
                break;

            case 5:
                display();
                break;

            case 6:
                exit(0);

            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}