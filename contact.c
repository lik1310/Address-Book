#include <stdio.h>
#include<ctype.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
int my_strstr(char *str , char *target);
int verify_Name(char *name);
int verify_Number(char *phone);
int verify_Email(char *email);
void decapitalize(char *email);
int between(char *);
void deleteName(char *name,AddressBook *addressBook);
void deleteNumber(char *name,AddressBook *addressBook);
void deleteEmail(char *name,AddressBook *addressBook);
void contactEdit(int choice,char *variable,AddressBook *addressBook);
void my_strcpy(char *dst, const char * src);
void checkName(char *name,AddressBook *addressBook);
void checkNumber(char *phone,AddressBook *addressBook);
void checkEmail(char *email,AddressBook *addressBook);
int verifycheckName(char *name,AddressBook *addressBook);
int verifycheckNumber(char *phone,AddressBook *addressBook);
int verifycheckEmail(char *email,AddressBook *addressBook);
void listContacts(AddressBook *addressBook)
{
    printf("---------------------------------------------\n");
    printf("%-25s %-15s %-30s\n", "Name", "phonenum", "email");
    printf("---------------------------------------------\n");

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%-25s %-15s %-30s\n",
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }
}

void createContact(AddressBook *addressBook)
{
    /* Define the logic to create a Contacts */
    while(1)
    {
        char name[50];
        char number[20];
        char email[50];
        printf("Enter the name:");
        if (fgets(name, sizeof name, stdin) == NULL) { /* EOF/error */ }
        name[strcspn(name, "\n")] = '\0'; 
        printf("Enter the Phone number:");
        scanf("%s",number);
        printf("Enter the Email:");
        scanf("%s",email);
        if(verify_Name(name) && verify_Number(number) && verify_Email(email))
        {
            strcpy(addressBook->contacts[addressBook->contactCount].name,name);
            strcpy(addressBook->contacts[addressBook->contactCount].phone,number);
            strcpy(addressBook->contacts[addressBook->contactCount].email,email);
            addressBook->contactCount++;
            printf("Contact added Sucessfully\n");
            break;
        }
        else
        {
            printf("The entered details are in wrong format.\n");
            printf("Please,Try again\n");
        }
    }
}
void searchContact(AddressBook *addressBook)
{
    /* Define the logic to search a Contacts */
    while(1)
    {
        char name[30];
        char number[20];
        char email[30];
        int ch;
        printf("Enter a choice name(1), phone number(2) or email(3):");
        scanf("%d",&ch);
        switch(ch)
        {
            case 1:
                printf("Enter name:");
                scanf("%s",name);
                checkName(name,addressBook);
                break;
            case 2:
                printf("Enter Phone number:");
                scanf("%s",number);
                checkNumber(number,addressBook);
                break;
            case 3:
                printf("Enter Email:");
                scanf("%s",email);
                checkEmail(email,addressBook);
                break;
            default:
                printf("Invalid Input");
        }
    }
}

void editContact(AddressBook *addressBook)
{
    /* Define the logic for Editcontact */
    while(1)
    {
        char name[30];
        char number[20];
        char email[30];
        int ch;
        printf("Enter a choice for searching and editing contact name(1), phone number(2) or email(3):");
        scanf("%d",&ch);
        switch(ch)
        {
            case 1:
                printf("Enter name:");
                scanf("%s",name);
                if(verify_Name(name) && verifycheckName(name,addressBook))
                {
                    int choice;
                    printf("Enter the choice for editing name(1), phone number(2) or email(3)");
                    scanf("%d",&choice);
                    contactEdit(choice,name,addressBook);
                }
                break;
            case 2:
                printf("Enter Phone number:");
                scanf("%s",number);
                if(verify_Number(number) && verifycheckNumber(number,addressBook))
                {
                    int choice;
                    printf("Enter the choice for editing name(1), phone number(2) or email(3)");
                    scanf("%d",&choice);
                    contactEdit(choice,number,addressBook);
                }
                break;
            case 3:
                printf("Enter Phone number:");
                scanf("%s",email);
                if(verify_Email(email) && verifycheckEmail(email,addressBook))
                {
                    int choice;
                    printf("Enter the choice for editing name(1), phone number(2) or email(3)");
                    scanf("%d",&choice);
                    contactEdit(choice,email,addressBook);
                }
                break;
            default:
                printf("Invalid Input");
        }
    }
}

void deleteContact(AddressBook *addressBook)
{
    /* Define the logic for DeleteContact */
    while(1)
    {
        char name[30];
        char number[20];
        char email[30];
        int ch;
        printf("Enter a choice for searching and delete contact name(1), phone number(2) or email(3):");
        scanf("%d",&ch);
        switch(ch)
        {
            case 1:
                printf("Enter name:");
                scanf("%s",name);
                if(verify_Name(name) && verifycheckName(name,addressBook))
                {
                    deleteName(name,addressBook);
                }
                break;
            case 2:
                printf("Enter Phone number:");
                scanf("%s",number);
                if(verify_Number(number) && verifycheckNumber(number,addressBook))
                {
                    deleteNumber(number,addressBook);
                }
                break;
            case 3:
                printf("Enter Phone number:");
                scanf("%s",email);
                if(verify_Email(email) && verifycheckEmail(email,addressBook))
                {
                    deleteNumber(email,addressBook);
                }
                break;
            default:
                printf("Invalid Input");
        }
    }
}
void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fp;
    fp=fopen("store.csv","w+");
    for(int i=0;i<addressBook->contactCount;i++)
    {
        fprintf(fp,"%s %s %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    fclose(fp);
}
int verify_Name(char *name)
{
    int i;

    // Reject empty name
    if (name[0] == '\0')
    {
        return 0;
    }

    for (i = 0; name[i] != '\0'; i++)
    {
        // Allow only alphabetic characters (upper/lower) and spaces
        if (!isalpha((unsigned char)name[i]) && name[i] != ' ')
        {
            return 0;   // invalid character found
        }
    }
    return 1;   // all characters valid
}
int verify_Number(char *phone)
{
    if(phone[0]=='9' || phone[0] == '6' || phone[0] == '7' || phone[0] == '8' || phone[0] == '1')
    {
        if(strlen(phone) == 10 || strlen(phone) == 3)
        {
            return 1;
        }
        else
        {
            return 0;
        }
    }

    return 0;
}
int verify_Email(char *email)
{
    if (!my_strstr(email, "@"))
        return 0;

    decapitalize(email);   // optional: normalize

    if (!between(email))
        return 0;

    /* Require ".com" to appear after the '@' */
    char *at = strchr(email, '@');
    if (at == NULL || strstr(at, ".com") == NULL)
        return 0;

    /* Optional: ensure ".com" is at the end (or at least last 4 chars) */
    size_t len = strlen(email);
    if (len < 4 || strcmp(email + len - 4, ".com") != 0)
        return 0;

    return 1;
}
int my_strstr(char *str , char *target)
{
    int i,j,found=0;
    for(i=0;str[i] != '\0';i++)
    {
        for(j=0;target[j] != '\0';j++)
        {
            if(str[i+j] != target[j])
            {
                break;
            }
        }
        if(target[j]=='\0')
        {
            found=1;
            break;
        }
    }
    return found;
}
void checkName(char *name,AddressBook *addressBook)
{
    int i,flag=0;
    for(i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].name,name) == 0)
        {
            printf("%s %s %s",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            flag=1;
        }
    }
    if(!(flag))
    {
        printf("Name not found\n");
    }
}
void checkNumber(char *number,AddressBook *addressBook)
{
    int i,flag=0;
    for(i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].phone,number) == 0)
        {
            printf("%s %s %s",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            flag=1;
        }
    }
    if(!(flag))
    {
        printf("Number not found\n");
    }
}
void checkEmail(char *email,AddressBook *addressBook)
{
    int i,flag=0;
    for(i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].email,email) == 0)
        {
            printf("%s %s %s",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            flag=1;
        }
    }
    if(!(flag))
    {
        printf("Email not found\n");
    }
}
int verifycheckName(char *name,AddressBook *addressBook)
{
    int i;
    for(i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].name,name) == 0)
        {
            return 1;
        }
    }
    return 0;
}
int verifycheckNumber(char *phone,AddressBook *addressBook)
{
    int i;
    for(i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].phone,phone) == 0)
        {
            return 1;
        }
    }
    return 0;
}
int verifycheckEmail(char *email,AddressBook *addressBook)
{
    int i;
    for(i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].email,email) == 0)
        {
            return 1;
        }
    }
    return 0;
}
void contactEdit(int choice,char *variable,AddressBook *addressBook)
{
    int i;
    switch (choice)
    {
    case 1:
        for(i=0;i<addressBook->contactCount;i++)
        {
            if(strcmp(addressBook->contacts[i].name,variable) == 0)
            {
                my_strcpy(addressBook->contacts[i].name,variable);
            }
        }
        printf("%s %s %s",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
        break;
    case 2:
        for(i=0;i<addressBook->contactCount;i++)
        {
            if(strcmp(addressBook->contacts[i].phone,variable) == 0)
            {
                my_strcpy(addressBook->contacts[i].phone,variable);
            }
        }
        printf("%s %s %s",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
        break;
    case 3:
        for(i=0;i<addressBook->contactCount;i++)
        {
            if(strcmp(addressBook->contacts[i].phone,variable) == 0)
            {
                my_strcpy(addressBook->contacts[i].email,variable);
            }
        }
        printf("%s %s %s",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
        break;
    default:
        break;
    }
}
void decapitalize(char *email)
{
    int i;
    for(i=0;email[i] != '\0';i++)
    {
        if(isupper(email[i]))
        {
            email[i]=email[i]+32;
        }
    }
}
#include <string.h>

int between(char *email)
{
    char *at = strchr(email, '@');

    /* Must contain '@', must not be the first char,
       and must be the only '@' */
    if (at == NULL || at == email || strchr(at + 1, '@') != NULL)
        return 0;

    /* Find the '.' after the '@' */
    char *dot = strchr(at + 1, '.');
    if (dot == NULL)
        return 0;

    /* Domain part between '@' and '.' must be non-empty */
    if (dot == at + 1)
        return 0;

    /* Something must follow the '.' (e.g. "com") */
    if (*(dot + 1) == '\0')
        return 0;

    return 1;
}
void my_strcpy(char *dst, const char *src)
{
    int i=0;
    while(src[i])
    {
        dst[i]=src[i];
        i++;
    } 
    dst[i]='\0';
}
void deleteName(char *name,AddressBook *addressBook)
{
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].name,name)==0)
        {
            for(int j = i; j < addressBook->contactCount - 1; j++)
            {
                addressBook->contacts[j] = addressBook->contacts[j+1];
            }
            addressBook->contactCount--;
            break;
        }
    }
}
void deleteNumber(char *number,AddressBook *addressBook)
{
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].phone,number)==0)
        {
            while(i<addressBook->contactCount-1)
            {
                addressBook->contacts[i]=addressBook->contacts[i+1];
                addressBook->contactCount--;
            }
            break;
        }
    }
}
void deleteEmail(char *email,AddressBook *addressBook)
{
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].email,email)==0)
        {
            while(i<addressBook->contactCount-1)
            {
                addressBook->contacts[i]=addressBook->contacts[i+1];
                addressBook->contactCount--;
            }
            break;
        }
    }
}