#include <stdio.h>

#define MAX 100

int arr[MAX];
int n = 0;

void create()
{
    int i;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter array elements:\n");

    for (i = 0; i < n; i++)
        scanf("%d", &arr[i]);
}

void display()
{
    int i;

    printf("Array elements: ");

    for (i = 0; i < n; i++)
        printf("%d ", arr[i]);

    printf("\n");
}

void insert()
{
    int pos, value, i;

    printf("Enter position: ");
    scanf("%d", &pos);

    printf("Enter value: ");
    scanf("%d", &value);

    for (i = n; i >= pos; i--)
        arr[i] = arr[i - 1];

    arr[pos - 1] = value;
    n++;

    printf("Element inserted.\n");
}

void deleteElement()
{
    int pos, i;

    printf("Enter position: ");
    scanf("%d", &pos);

    for (i = pos - 1; i < n - 1; i++)
        arr[i] = arr[i + 1];

    n--;

    printf("Element deleted.\n");
}

void search()
{
    int value, i;

    printf("Enter element to search: ");
    scanf("%d", &value);

    for (i = 0; i < n; i++)
    {
        if (arr[i] == value)
        {
            printf("Element found at position %d\n", i + 1);
            return;
        }
    }

    printf("Element not found.\n");
}

void update()
{
    int pos, value;

    printf("Enter position to update: ");
    scanf("%d", &pos);

    printf("Enter new value: ");
    scanf("%d", &value);

    arr[pos - 1] = value;

    printf("Element updated.\n");
}

void sparseMatrix()
{
    int matrix[10][10];
    int triplet[100][3];
    int rows, cols, i, j, k = 1;

    printf("Enter number of rows and columns: ");
    scanf("%d %d", &rows, &cols);

    printf("Enter matrix elements:\n");

    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < cols; j++)
        {
            scanf("%d", &matrix[i][j]);

            if (matrix[i][j] != 0)
            {
                triplet[k][0] = i;
                triplet[k][1] = j;
                triplet[k][2] = matrix[i][j];
                k++;
            }
        }
    }

    triplet[0][0] = rows;
    triplet[0][1] = cols;
    triplet[0][2] = k - 1;

    printf("\nSparse Matrix Triplet Representation:\n");
    printf("Row\tColumn\tValue\n");

    for (i = 0; i < k; i++)
    {
        printf("%d\t%d\t%d\n",
               triplet[i][0],
               triplet[i][1],
               triplet[i][2]);
    }
}

int main()
{
    int choice;

    do
    {
        printf("\n--- ARRAY OPERATIONS ---\n");
        printf("1. Create Array\n");
        printf("2. Display Array\n");
        printf("3. Insert Element\n");
        printf("4. Delete Element\n");
        printf("5. Search Element\n");
        printf("6. Update Element\n");
        printf("7. Sparse Matrix Representation\n");
        printf("8. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1: create(); break;
            case 2: display(); break;
            case 3: insert(); break;
            case 4: deleteElement(); break;
            case 5: search(); break;
            case 6: update(); break;
            case 7: sparseMatrix(); break;
            case 8: printf("Exiting...\n"); break;
            default: printf("Invalid choice.\n");
        }

    } while (choice != 8);

    return 0;
}