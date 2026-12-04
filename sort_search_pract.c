
#include <stdio.h>

int main()
{
    int a[100], n, i, j, temp;
    int key, st, end, mid, found = 0;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements:\n");
    for (i = 0; i < n; i++)
    {
        scanf("%d", &a[i]);
    }

    // BUBBLE SORT

    printf("\nBubble Sort:\n");

    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - i - 1; j++)
        {
            if (a[j] > a[j + 1])
            {
                temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }

        printf("Pass %d: ", i + 1);

        for (j = 0; j < n; j++)
        {
            printf("%d ", a[j]);
        }

        printf("\n");
    }

    // BINARY SEARCH

    printf("\nEnter element to search: ");
    scanf("%d", &key);

    st = 0;
    end = n - 1;

    while (st <= end)
    {
        mid = (st + end) / 2;

        if (a[mid] == key)
        {
            found = 1;
            break;
        }
        else if (key < a[mid])
        {
            end = mid - 1;
        }
        else
        {
            st = mid + 1;
        }
    }

    if (found == 1)
        printf("Element found at position %d\n", mid + 1);
    else
        printf("Element not found.\n");

    return 0;
}
