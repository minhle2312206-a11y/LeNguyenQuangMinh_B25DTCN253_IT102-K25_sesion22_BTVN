#include <stdio.h>
#include <string.h>
struct contact
{
    char name[50];
    char phonenumber[15];
    char emall[50];
};
void addcontact(struct contact *c)
{
    printf("Enter name: ");
    fgets(c->name, sizeof(c->name), stdin);
    printf("Enter phone number: ");
    fgets(c->phonenumber, sizeof(c->phonenumber), stdin);
    printf("Enter email: ");
    fgets(c->emall, sizeof(c->emall), stdin);
}
void displaycontacts(struct contact contacts[], int n)
{
    printf("\n==== CONTACT LIST ====\n");
    for (int i = 0; i < n; i++)
    {
        printf("\nContact %d:\n", i + 1);
        printf("Name: %s", contacts[i].name);
        printf("Phone Number: %s", contacts[i].phonenumber);
        printf("Email: %s", contacts[i].emall);
    }
}
void searchContactByName(struct contact contacts[], int n, char name[])
{
    int found = 0;
    for (int i = 0; i < n; i++)
    {
        if (strstr(contacts[i].name, name) != NULL)
        {
            printf("\nContact found:\n");
            printf("Name: %s", contacts[i].name);
            printf("Phone Number: %s", contacts[i].phonenumber);
            printf("Email: %s", contacts[i].emall);
            found = 1;
        }
    }
    if (!found)
    {
        printf("\nNo contact found with the name: %s\n", name);
    }
}
void deleteContactByName(struct contact contacts[], int *n, char name[])
{
    int pos = -1;
    for (int i = 0; i < *n; i++)
    {
        if (strcmp(contacts[i].name, name) == 0)
        {
            pos = i;
            break;
        }
    }
    if (pos == -1)
    {
        printf("No contact found with the name: %s\n", name);
        return;
    }
    for (int i = pos; i < *n - 1; i++)
    {
        contacts[i] = contacts[i + 1];
    }
    (*n)--;
    printf("Contact deleted!\n");
}
int main(){
    struct contact contacts[100];
    int n = 0;
    int choice;
    do
    {
        printf("\n======== CONTACT MANAGEMENT ========\n");
        printf("1. Add contacts\n");
        printf("2. Display contacts\n");
        printf("3. Search contact by name\n");
        printf("4. Delete contact by name\n");
        printf("0. Exit\n");
        printf("Your choice: ");
        if (scanf("%d", &choice) != 1)
        {
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
                ;
            choice = -1;
            continue;
        }
        getchar();
        switch (choice)
        {
        case 1:
            printf("Enter number of contacts: ");
            if (scanf("%d", &n) != 1 || n < 0 || n > 100)
            {
                printf("Invalid number of contacts.\n");
                n = 0;
            }
            else
            {
                getchar();
                for (int i = 0; i < n; i++)
                {
                    printf("\nContact %d:\n", i + 1);
                    addcontact(&contacts[i]);
                }
            }
            break;
        case 2:
            displaycontacts(contacts, n);
            break;
        case 3:
        {
            char name[50];
            printf("Enter name to search: ");
            fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\n")] = '\0';
            searchContactByName(contacts, n, name);
            break;
        }
        case 4:
        {
            char name[50];
            printf("Enter name to delete: ");
            fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\n")] = '\0';
            deleteContactByName(contacts, &n, name);
            break;
        }
        }
    } while (choice != 0);
    return 0;
}
