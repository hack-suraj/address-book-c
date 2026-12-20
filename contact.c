#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"

#define RESET "\033[0m"
#define RED "\033[0;31m"
#define GREEN "\033[0;32m"
#define YELLOW "\033[0;33m"
#define BLUE "\033[0;34m"

//------------------------------------------------------------------------------------------------------------------------------//
//------------------------------------------------------------------------------------------------------------------------------//
// Initialization
void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;

    FILE *fp = fopen("contacts.txt", "r");

    if (fp == NULL)
        return;

    char line[150];
    while (fgets(line, sizeof(line), fp) != NULL)
    {
        int i = addressBook->contactCount;
        char *name = strtok(line, ",");
        char *phone = strtok(NULL, ",");
        char *email = strtok(NULL, "\n");

        strcpy(addressBook->contacts[i].name, name);
        strcpy(addressBook->contacts[i].phone, phone);
        strcpy(addressBook->contacts[i].email, email);

        addressBook->contactCount++;
    }

    fclose(fp);
}

//------------------------------------------------------------------------------------------------------------------------------//
//------------------------------------------------------------------------------------------------------------------------------//
// list contacts
void listContacts(AddressBook *addressBook)
{
    printf(YELLOW "Listing contacts...\n" RESET);

    printf("+--------+----------------------+----------------------+----------------------+\n");
    printf("| %-6s | %-20s | %-20s | %-20s |\n", "Sr.No", "Name", "Phone", "Email");
    printf("+--------+----------------------+----------------------+----------------------+\n");

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        printf("| %-6d | %-20s | %-20s | %-20s |\n",
               i + 1,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }

    printf("+--------+----------------------+----------------------+----------------------+\n");
}
//------------------------------------------------------------------------------------------------------------------------------//
//------------------------------------------------------------------------------------------------------------------------------//
// save and exit
void saveAndExit(AddressBook *addressBook)
{
    FILE *fp = fopen("contacts.txt", "w");

    if (fp == NULL)
        return;

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fp, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }
    
    fclose(fp);
}
//------------------------------------------------------------------------------------------------------------------------------//
//------------------------------------------------------------------------------------------------------------------------------//
// validate name
int validateName(char name[])
{
    int i, valid = 1;

    // Check whether the name contains only alphabets and spaces
    for (i = 0; name[i] != '\0'; i++)
    {
        if (!isalpha((unsigned char)name[i]) && name[i] != ' ')
        {
            valid = 0;
            break;
        }
    }

    // Validate name length and characters
    if (strlen(name) >= 3 && valid)
    {
        return 0;
    }
    else
    {
        if (strlen(name) < 3)
            printf(RED "Error Message : Name must contain at least 3 characters!\n" RESET);

        if (!valid)
            printf(RED "Error Message : Name should contain only alphabets!\n" RESET);

        return 1;
    }
}

//------------------------------------------------------------------------------------------------------------------------------//
//------------------------------------------------------------------------------------------------------------------------------//
// validate phone number
int validatePhone(AddressBook *addressBook, char phone[])
{
    int i, isDigit = 1;

    // Check whether the phone number contains only digits
    for (i = 0; phone[i] != '\0'; i++)
    {
        if (!isdigit((unsigned char)phone[i]))
        {
            isDigit = 0;
            break;
        }
    }

    // Check for duplicate phone numbers
    int valid = 1;

    for (i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].phone, phone) == 0)
        {
            valid = 0;
            break;
        }
    }

    // Validate phone number
    if (strlen(phone) == 10 && phone[0] >= '6' && phone[0] <= '9' && valid && isDigit)
    {
        return 0;
    }
    else
    {
        if (strlen(phone) != 10)
            printf(BLUE "Phone number must contain exactly 10 digits!\n" RESET);

        if (phone[0] < '6' || phone[0] > '9')
            printf(BLUE "The first digit must be between 6 and 9!\n" RESET);

        if (!valid)
            printf(BLUE "Phone number already exists!\n" RESET);

        if (!isDigit)
            printf(BLUE "Other than Digits any other Character not allowed in phone number!\n" RESET);

        return 1;
    }
}

//------------------------------------------------------------------------------------------------------------------------------//
//------------------------------------------------------------------------------------------------------------------------------//
// validate email
int validateEmail(AddressBook *addressBook, char Email[])
{
    int i, isLower = 1;
    int dotCount = 0;
    int atCount = 0;
    int isAlnum = 1;

    // Check lowercase letters, dots, @
    for (i = 0; Email[i] != '\0'; i++)
    {
        if (isalpha(Email[i]) &&
            !islower(Email[i]))
        {
            isLower = 0;
        }

        if (Email[i] == '.')
            dotCount++;
        else if (Email[i] == '@')
            atCount++;
        else if (!isalpha(Email[i]) &&
                 !isdigit(Email[i]))
        {
            isAlnum = 0;
        }
    }

    // Check duplicate email addresses
    int found = 0;

    for (i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].email, Email) == 0)
        {
            found = 1;
            break;
        }
    }

    // Check dot position relative to @
    int isValid = 1;
    int atPosition = -1;
    int dotPosition = -1;

    if (dotCount == 1 && atCount == 1)
    {
        for (i = 0; Email[i] != '\0'; i++)
        {
            if (Email[i] == '@')
                atPosition = i;

            if (Email[i] == '.')
                dotPosition = i;
        }

        if (atPosition > dotPosition ||
            dotPosition - atPosition == 1)
        {
            isValid = 0;
        }
    }

    // Check .com domain
    int len = strlen(Email);
    int isValidDomain = 0;

    if (len >= 4 && strcmp(&Email[len - 4], ".com") == 0)
    {
        isValidDomain = 1;
    }

    // Final validation
    if (isLower && dotCount == 1 && atCount == 1 &&
        found == 0 && isValid && isValidDomain && isAlnum)
    {
        return 0;
    }
    else
    {
        if (atCount == 0)
            printf(RED "Error Message : Missing @\n" RESET);

        if (!isAlnum)
            printf(RED "Error Message : Invalid symbol\n" RESET);

        if (!isValidDomain)
            printf(RED "Error Message : Extra characters after the domain\n" RESET);

        if (found)
            printf(RED "Error Message : Email already exists!\n" RESET);

        return 1;
    }
}
//------------------------------------------------------------------------------------------------------------------------------//
//------------------------------------------------------------------------------------------------------------------------------//
// CREATE CONTACT
void createContact(AddressBook *addressBook)
{
    int startAt = addressBook->contactCount;

    // Name validation
    char name[50];

    printf("Enter name:");

    while (1)
    {
        scanf(" %[^\n]", name);

        if (validateName(name) == 0)
        {
            strcpy(addressBook->contacts[startAt].name, name);
            break;
        }

        printf("Enter the name again:");
    }

    // Phone validation
    char phone[20];

    printf("Enter phone number:");

    while (1)
    {
        scanf(" %[^\n]", phone);

        if (validatePhone(addressBook, phone) == 0)
        {
            strcpy(addressBook->contacts[startAt].phone, phone);
            break;
        }

        printf("Enter the number again:");
    }

    // Email validation
    char Email[50];
    printf("Enter Email:");

    while (1)
    {
        scanf(" %[^\n]", Email);

        if (validateEmail(addressBook, Email) == 0)
        {
            strcpy(addressBook->contacts[startAt].email, Email);
            break;
        }

        printf("Enter the email again:");
    }

    addressBook->contactCount++;

    return;
}

//------------------------------------------------------------------------------------------------------------------------------//
//------------------------------------------------------------------------------------------------------------------------------//
// SEARCHES CONATCT BY NAME
int searchByname(AddressBook *addressBook)
{
    char search[50];
    int matchIndex[50];
    int found = 0;
    int choice;

    printf("Enter name to search:");
    scanf(" %[^\n]", search);

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcasestr(addressBook->contacts[i].name, search) != NULL)
        {
            printf("%d. %s\n", found + 1, addressBook->contacts[i].name);

            matchIndex[found] = i;
            found++;
        }
    }

    if (found == 0)
    {
        printf(RED "No contact found\n" RESET);
        return -1;
    }

    printf(YELLOW "\nSelect Contact:" RESET);
    scanf("%d", &choice);

    if (choice < 1 || choice > found)
    {
        printf(RED "Invalid choice\n" RESET);
        return -1;
    }

    int index = matchIndex[choice - 1];

    printf(YELLOW "\nContact Details\n" RESET);
    printf("Name:%s\n", addressBook->contacts[index].name);
    printf("Phone:%s\n", addressBook->contacts[index].phone);
    printf("Email:%s\n", addressBook->contacts[index].email);

    return index;
}
//------------------------------------------------------------------------------------------------------------------------------//
//------------------------------------------------------------------------------------------------------------------------------//
// SEARCHES CONATCT BY PHONE NUMBER

int searchByPhone(AddressBook *addressBook)
{
    char search[50];
    int matchIndex[100];
    int found = 0;
    int choice;

    printf("Enter Phone:");
    scanf(" %[^\n]", search);

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcasestr(addressBook->contacts[i].phone, search) != NULL)
        {
            printf("%d. %-15s %-15s %-15s",
                   found + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
            printf("\n");

            matchIndex[found] = i;
            found++;
        }
    }

    if (found == 0)
    {
        printf(RED "No conatct found!\n" RESET);
        return -1;
    }

    printf(YELLOW "\nEnter choice:" RESET);
    scanf("%d", &choice);

    if (choice < 1 || choice > found)
    {
        printf(RED "Invalid Choice\n" RESET);
        return -1;
    }

    int index = matchIndex[choice - 1];

    printf(YELLOW "\nContact Details:" RESET);
    printf("\nName:%s\n", addressBook->contacts[index].name);
    printf("Phone:%s\n", addressBook->contacts[index].phone);
    printf("Email:%s\n", addressBook->contacts[index].email);

    return index;
}
//------------------------------------------------------------------------------------------------------------------------------//
//------------------------------------------------------------------------------------------------------------------------------//
// SEARCHES CONATCT BY EMAIL
int searchByEmail(AddressBook *addressBook)
{
    char search[50];
    int matchIndex[100];
    int found = 0;
    int choice;

    printf("Enter Email:");
    scanf(" %[^\n]", search);

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcasestr(addressBook->contacts[i].email, search) != NULL)
        {
            printf("%d. %-15s %-15s %-15s",
                   found + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
            printf("\n");

            matchIndex[found] = i;
            found++;
        }
    }

    if (found == 0)
    {
        printf(RED "No conatct found!\n" RESET);
        return -1;
    }

    printf(YELLOW "\nEnter choice:" RESET);
    scanf("%d", &choice);

    if (choice < 1 || choice > found)
    {
        printf(RED "Invalid Choice\n" RESET);
        return -1;
    }

    int index = matchIndex[choice - 1];

    printf(YELLOW "\nContact Details:" RESET);
    printf("\nName:%s\n", addressBook->contacts[index].name);
    printf("Phone:%s\n", addressBook->contacts[index].phone);
    printf("Email:%s\n", addressBook->contacts[index].email);

    return index;
}
//------------------------------------------------------------------------------------------------------------------------------//
//------------------------------------------------------------------------------------------------------------------------------//
// SERACHES CONTACT
int searchContact(AddressBook *addressBook)
{
    int choice;

    printf("1. Search by Name\n");
    printf("2. Search by Phone Number\n");
    printf("3. Search by Email\n");
    printf("4. Exit\n");

    printf(YELLOW "\nEnter choice: " RESET);
    scanf("%d", &choice);

    switch (choice)
    {
    case 1:
        return searchByname(addressBook);

    case 2:
        return searchByPhone(addressBook);

    case 3:
        return searchByEmail(addressBook);

    case 4:
        return -1;

    default:
        printf(RED "Invalid choice\n" RESET);
        return -1;
    }
}
//------------------------------------------------------------------------------------------------------------------------------//
//------------------------------------------------------------------------------------------------------------------------------//
// EDIT CONTACT
void editContact(AddressBook *addressBook)
{
    int index = searchContact(addressBook);

    if (index == -1)
        return;

    printf(YELLOW "\nEdit options:\n" RESET);
    printf("1.Name | ");
    printf("2.Phone | ");
    printf("3.Email\n");

    int choice;

    printf(YELLOW "\nEnter choice:" RESET);
    scanf("%d", &choice);

    if (choice < 1 || choice > 3)
    {
        printf(RED "Invalid choice\n" RESET);
        return;
    }

    char edit[50];
    int res;
    if (choice == 1)
    {
        printf("Enter name: ");
        scanf(" %[^\n]", edit);

        res = validateName(edit);

        if (!res)
        {
            strcpy(addressBook->contacts[index].name, edit);
            printf(GREEN "saved successfully!\n" RESET);
        }
    }
    else if (choice == 2)
    {
        printf("Enter phone: ");
        scanf("%s", edit);

        res = validatePhone(addressBook, edit);

        if (!res)
        {
            strcpy(addressBook->contacts[index].phone, edit);
            printf(GREEN "saved successfully!\n" RESET);
        }
    }
    else if (choice == 3)
    {
        printf("Enter email: ");
        scanf("%s", edit);

        res = validateEmail(addressBook, edit);

        if (!res)
        {
            strcpy(addressBook->contacts[index].email, edit);
            printf(GREEN "saved successfully!\n" RESET);
        }
    }
}

//------------------------------------------------------------------------------------------------------------------------------//
//------------------------------------------------------------------------------------------------------------------------------//

// DELETE CONTACT
void deleteContact(AddressBook *addressBook)
{
    int index = searchContact(addressBook);

    if (index == -1)
        return;

    for (int i = index; i < addressBook->contactCount - 1; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }
    addressBook->contactCount--;
    printf(GREEN "Contact deleted successfully!\n" RESET);
}

//------------------------------------------------------------------------------------------------------------------------------//
//------------------------------------------------------------------------------------------------------------------------------//