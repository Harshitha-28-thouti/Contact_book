#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for a contact
struct Contact
{
    char name[100];
    char phone[15];
    char email[100];
    struct Contact *next;
};

struct Contact *head = NULL;

// Function to create a new contact node
struct Contact *createContact(char name[], char phone[], char email[])
{
    struct Contact *newContact = (struct Contact *)malloc(sizeof(struct Contact));
    strcpy(newContact->name, name);
    strcpy(newContact->phone, phone);
    strcpy(newContact->email, email);
    newContact->next = NULL;
    return newContact;
}

// Add contact at the end
void addContact()
{
    char name[100], phone[15], email[100];
    printf("Enter Name: ");
    scanf(" %s", name);
    printf("Enter Phone: ");
    scanf("%s", phone);
    printf("Enter Email: ");
    scanf("%s", email);

    struct Contact *newContact = createContact(name, phone, email);

    if (head == NULL)
    {
        head = newContact;
    }
    else
    {
        struct Contact *temp = head;
        while (temp->next != NULL)
        {
            temp = temp->next;
        }
        temp->next = newContact;
    }

    printf("Contact added successfully!\n");
}

// Display all contacts
void displayContacts()
{
    if (head == NULL)
    {
        printf("Contact book is empty.\n");
        return;
    }

    struct Contact *temp = head;
    printf("\n--- Contact List ---\n");
    while (temp != NULL)
    {
        printf("Name : %s\n", temp->name);
        printf("Phone: %s\n", temp->phone);
        printf("Email: %s\n", temp->email);
        printf("---------------------\n");
        temp = temp->next;
    }
}

// Search by name
void searchContact()
{
    char searchName[100];
    printf("Enter name to search: ");
    scanf(" %s", searchName);

    struct Contact *temp = head;
    int found = 0;
    while (temp != NULL)
    {
        if (strcasecmp(temp->name, searchName) == 0)
        {
            printf("Contact found:\n");
            printf("Name : %s\n", temp->name);
            printf("Phone: %s\n", temp->phone);
            printf("Email: %s\n", temp->email);
            found = 1;
            break;
        }
        temp = temp->next;
    }

    if (!found)
    {
        printf("Contact not found.\n");
    }
}

// Delete contact by name
void deleteContact()
{
    char deleteName[100];
    printf("Enter name to delete: ");
    scanf(" %s", deleteName);

    struct Contact *temp = head, *prev = NULL;
    while (temp != NULL)
    {
        if (strcasecmp(temp->name, deleteName) == 0)
        {
            if (prev == NULL)
            {
                head = temp->next;
            }
            else
            {
                prev->next = temp->next;
            }
            free(temp);
            printf("Contact deleted successfully.\n");
            return;
        }
        prev = temp;
        temp = temp->next;
    }

    printf("Contact not found.\n");
}

// Free all memory
void freeContacts()
{
    struct Contact *temp;
    while (head != NULL)
    {
        temp = head;
        head = head->next;
        free(temp);
    }
}

// Menu
int main()
{
    int choice;
    while (1)
    {
        printf("\n--- Contact Book ---\n");
        printf("1. Add Contact\n");
        printf("2. Display Contacts\n");
        printf("3. Search Contact\n");
        printf("4. Delete Contact\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            addContact();
            break;
        case 2:
            displayContacts();
            break;
        case 3:
            searchContact();
            break;
        case 4:
            deleteContact();
            break;
        case 5:
            freeContacts();
            printf("Exiting...\n");
            return 0;
        default:
            printf("Invalid choice. Try again.\n");
        }
    }
}