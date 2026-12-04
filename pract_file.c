
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Person
{
    char name[50];
    char email[50];
    char mobile[15];
};

// CREATE

void create()
{
    FILE *fp;
    struct Person p;

    fp = fopen("person.dat", "ab");

    printf("Enter Name: ");
    scanf(" %[^\n]", p.name);

    printf("Enter Email: ");
    scanf(" %[^\n]", p.email);

    printf("Enter Mobile Number: ");
    scanf(" %[^\n]", p.mobile);

    fwrite(&p, sizeof(p), 1, fp);

    fclose(fp);

    printf("Record created successfully.\n");
}

// READ

void read()
{
    FILE *fp;
    struct Person p;

    fp = fopen("person.dat", "rb");

    if (fp == NULL)
    {
        printf("No records found.\n");
        return;
    }

    printf("\nPERSON RECORDS\n");

    while (fread(&p, sizeof(p), 1, fp) == 1)
    {
        printf("\nName: %s", p.name);
        printf("\nEmail: %s", p.email);
        printf("\nMobile Number: %s\n", p.mobile);
    }

    fclose(fp);
}

// UPDATE

void update()
{
    FILE *fp;
    struct Person p;
    char name[50];
    int found = 0;

    fp = fopen("person.dat", "rb+");

    if (fp == NULL)
    {
        printf("No records found.\n");
        return;
    }

    printf("Enter name to update: ");
    scanf(" %[^\n]", name);

    while (fread(&p, sizeof(p), 1, fp) == 1)
    {
        if (strcmp(p.name, name) == 0)
        {
            printf("Enter new Name: ");
            scanf(" %[^\n]", p.name);

            printf("Enter new Email: ");
            scanf(" %[^\n]", p.email);

            printf("Enter new Mobile Number: ");
            scanf(" %[^\n]", p.mobile);

            fseek(fp, -sizeof(p), SEEK_CUR);

            fwrite(&p, sizeof(p), 1, fp);

            found = 1;
            break;
        }
    }

    fclose(fp);

    if (found == 1)
        printf("Record updated successfully.\n");
    else
        printf("Record not found.\n");
}

// DELETE

void delete_record()
{
    FILE *fp, *temp;
    struct Person p;
    char name[50];
    int found = 0;

    fp = fopen("person.dat", "rb");
    temp = fopen("temp.dat", "wb");

    if (fp == NULL)
    {
        printf("No records found.\n");
        fclose(temp);
        remove("temp.dat");
        return;
    }

    printf("Enter name to delete: ");
    scanf(" %[^\n]", name);

    while (fread(&p, sizeof(p), 1, fp) == 1)
    {
        if (strcmp(p.name, name) == 0)
        {
            found = 1;
        }
        else
        {
            fwrite(&p, sizeof(p), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("person.dat");
    rename("temp.dat", "person.dat");

    if (found == 1)
        printf("Record deleted successfully.\n");
    else
        printf("Record not found.\n");
}

// MAIN

int main()
{
    int choice;

    while (1)
    {
        printf("\n\nPERSON RECORD MANAGEMENT");
        printf("\n1. Create Record");
        printf("\n2. Read Records");
        printf("\n3. Update Record");
        printf("\n4. Delete Record");
        printf("\n5. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        if (choice == 1)
            create();
        else if (choice == 2)
            read();
        else if (choice == 3)
            update();
        else if (choice == 4)
            delete_record();
        else if (choice == 5)
        {
            printf("Program exited successfully.\n");
            break;
        }
    }

    return 0;
}
