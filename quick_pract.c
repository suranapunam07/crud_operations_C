
#include <stdio.h>

int partition(int a[], int st, int end, int n)
{
    int pivot = a[end];
    int i = st - 1;
    int j, temp;

    for (j = st; j < end; j++)
    {
        if (a[j] < pivot)
        {
            i++;

            temp = a[i];
            a[i] = a[j];
            a[j] = temp;
        }
    }

    temp = a[i + 1];
    a[i + 1] = a[end];
    a[end] = temp;

    printf("Pass: ");

    for (j = 0; j < n; j++)
    {
        printf("%d ", a[j]);
    }

    printf("\n");

    return i + 1;
}

void quickSort(int a[], int st, int end, int n)
{
    if (st < end)
    {
        int p = partition(a, st, end, n);

        quickSort(a, st, p - 1, n);
        quickSort(a, p + 1, end, n);
    }
}

int main()
{
    int a[100], n, i;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements:\n");

    for (i = 0; i < n; i++)
    {
        scanf("%d", &a[i]);
    }

    printf("\nQuick Sort:\n");

    quickSort(a, 0, n - 1, n);

    printf("\nSorted array: ");

    for (i = 0; i < n; i++)
    {
        printf("%d ", a[i]);
    }

    printf("\n");

    return 0;
}
