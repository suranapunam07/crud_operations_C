#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX_ATTEMPTS 3

struct Student
{
    unsigned int Id;
    struct Student *next;
};

struct Student *head = NULL;

int isIdExists(unsigned int id)
{
    struct Student *temp = head;

    while (temp != NULL)
    {
        if (temp->Id == id)
            return 1;

        temp = temp->next;
    }

    return 0;
}

unsigned int getValidId()
{
    unsigned int id;
    unsigned long int tempId;
    int attempts = 0;
    char ch;

    while (attempts < MAX_ATTEMPTS)
    {
        printf("Enter Data: ");

        if (scanf("%lu", &tempId) != 1)
        {
            printf("Invalid\n");
            while (getchar() != '\n');
            attempts++;
        }
        else
        {
            ch = getchar();

            if (ch != '\n')
            {
                printf("Invalid\n");
                while (getchar() != '\n');
                attempts++;
            }
            else if (tempId > UINT_MAX || tempId == 0)
            {
                printf("Invalid\n");
                attempts++;
            }
            else
            {
                id = (unsigned int)tempId;

                if (isIdExists(id))
                {
                    printf("Invalid\n");
                    attempts++;
                }
                else
                {
                    return id;
                }
            }
        }
    }

    printf("Invalid\n");
    return 0;
}

unsigned int getSearchId(char message[])
{
    unsigned int id;
    unsigned long int tempId;
    int attempts = 0;
    char ch;

    while (attempts < MAX_ATTEMPTS)
    {
        printf("%s", message);

        if (scanf("%lu", &tempId) != 1)
        {
            printf("Invalid\n");
            while (getchar() != '\n');
            attempts++;
        }
        else
        {
            ch = getchar();

            if (ch != '\n')
            {
                printf("Invalid\n");
                while (getchar() != '\n');
                attempts++;
            }
            else if (tempId > UINT_MAX || tempId == 0)
            {
                printf("Invalid\n");
                attempts++;
            }
            else
            {
                id = (unsigned int)tempId;
                return id;
            }
        }
    }

    printf("Invalid\n");
    return 0;
}

void CreateStudent()
{
    struct Student *newNode;

    newNode = (struct Student *)malloc(sizeof(struct Student));

    if (newNode == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }

    newNode->Id = getValidId();

    if (newNode->Id == 0)
    {
        free(newNode);
        return;
    }

    newNode->next = NULL;

    if (head == NULL)
    {
        head = newNode;
    }
    else
    {
        struct Student *temp = head;

        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
    }

    printf("Added!\n");
}

void ReadStudent()
{
    struct Student *temp = head;

    if (head == NULL)
    {
        printf("No data records\n");
        return;
    }

    printf("\nLINKED LIST DATA\n");

    while (temp != NULL)
    {
        printf("%u -> ", temp->Id);
        temp = temp->next;
    }

    printf("NULL\n");
}

void updateStudent()
{
    unsigned int id;
    struct Student *temp;

    if (head == NULL)
    {
        printf("No data records\n");
        return;
    }

    id = getSearchId("Enter data to update: ");

    if (id == 0)
        return;

    temp = head;

    while (temp != NULL)
    {
        if (temp->Id == id)
        {
            printf("Enter new data: ");

            if (scanf("%u", &temp->Id) != 1)
            {
                printf("Invalid\n");
                while (getchar() != '\n');
                return;
            }

            printf("Updated!\n");
            return;
        }

        temp = temp->next;
    }

    printf("Invalid\n");
}

void deleteStudent()
{
    unsigned int id;
    struct Student *temp;
    struct Student *prev = NULL;

    if (head == NULL)
    {
        printf("No data records\n");
        return;
    }

    id = getSearchId("Enter data to delete: ");

    if (id == 0)
        return;

    temp = head;

    while (temp != NULL)
    {
        if (temp->Id == id)
        {
            if (prev == NULL)
                head = temp->next;
            else
                prev->next = temp->next;

            free(temp);

            printf("Deleted!\n");
            return;
        }

        prev = temp;
        temp = temp->next;
    }

    printf("Invalid\n");
}

int main()
{
    int choice;
    int attempts;
    char ch;

    while (1)
    {
        printf("\nLINKED LIST CRUD\n");
        printf("1. Create\n");
        printf("2. Read\n");
        printf("3. Update\n");
        printf("4. Delete\n");
        printf("5. Exit\n");

        attempts = 0;

        while (attempts < MAX_ATTEMPTS)
        {
            printf("Enter choice: ");

            if (scanf("%d", &choice) != 1)
            {
                printf("Invalid\n");
                while (getchar() != '\n');
                attempts++;
            }
            else
            {
                ch = getchar();

                if (ch != '\n')
                {
                    printf("Invalid\n");
                    while (getchar() != '\n');
                    attempts++;
                }
                else if (choice < 1 || choice > 5)
                {
                    printf("Invalid\n");
                    attempts++;
                }
                else
                {
                    break;
                }
            }
        }

        if (attempts == MAX_ATTEMPTS)
        {
            printf("Invalid\n");
            continue;
        }

        switch (choice)
        {
            case 1:
                CreateStudent();
                break;

            case 2:
                ReadStudent();
                break;

            case 3:
                updateStudent();
                break;

            case 4:
                deleteStudent();
                break;

            case 5:
                return 0;
        }
    }
}