#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int vertex;
    struct Node *next;
};

struct Node *adj[20];
int visited[20];
int n;

void createGraph()
{
    int edges, u, v, i;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
        adj[i] = NULL;

    printf("Enter number of edges: ");
    scanf("%d", &edges);

    for (i = 0; i < edges; i++)
    {
        printf("Enter edge (u v): ");
        scanf("%d %d", &u, &v);

        struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
        newNode->vertex = v;
        newNode->next = adj[u];
        adj[u] = newNode;

        newNode = (struct Node *)malloc(sizeof(struct Node));
        newNode->vertex = u;
        newNode->next = adj[v];
        adj[v] = newNode;
    }
}

void displayGraph()
{
    int i;
    struct Node *temp;

    printf("\nAdjacency List:\n");

    for (i = 0; i < n; i++)
    {
        printf("%d -> ", i);

        temp = adj[i];

        while (temp != NULL)
        {
            printf("%d -> ", temp->vertex);
            temp = temp->next;
        }

        printf("NULL\n");
    }
}

void BFS(int start)
{
    int queue[20];
    int front = 0, rear = -1;
    int i;

    for (i = 0; i < n; i++)
        visited[i] = 0;

    visited[start] = 1;
    queue[++rear] = start;

    printf("BFS Traversal: ");

    while (front <= rear)
    {
        int current = queue[front++];
        printf("%d ", current);

        struct Node *temp = adj[current];

        while (temp != NULL)
        {
            if (!visited[temp->vertex])
            {
                visited[temp->vertex] = 1;
                queue[++rear] = temp->vertex;
            }

            temp = temp->next;
        }
    }

    printf("\n");
}

void DFS(int vertex)
{
    struct Node *temp;

    visited[vertex] = 1;
    printf("%d ", vertex);

    temp = adj[vertex];

    while (temp != NULL)
    {
        if (!visited[temp->vertex])
            DFS(temp->vertex);

        temp = temp->next;
    }
}

int main()
{
    int start, i, choice;

    createGraph();

    do
    {
        printf("\n\n1. Display Graph");
        printf("\n2. BFS Traversal");
        printf("\n3. DFS Traversal");
        printf("\n4. Exit");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                displayGraph();
                break;

            case 2:
                printf("Enter starting vertex: ");
                scanf("%d", &start);
                BFS(start);
                break;

            case 3:
                for (i = 0; i < n; i++)
                    visited[i] = 0;

                printf("Enter starting vertex: ");
                scanf("%d", &start);

                printf("DFS Traversal: ");
                DFS(start);
                printf("\n");
                break;

            case 4:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 4);

    return 0;
}