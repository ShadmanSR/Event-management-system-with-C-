#include<stdio.h>
#include<string.h>
#include "customer.h"

void registerCustomer()
{
    FILE *fp;
    fp = fopen("customers.txt", "a");

    if(fp == NULL)
    {
        printf("File Error!");
        return;
    }

    struct Customer c;

    printf("Enter Name: ");
    scanf(" %[^\n]", c.name);

    printf("Enter a password: ");
    scanf(" %[^\n]" , c.password);

    printf("Enter your phone number: ");
    scanf("%lld", &c.phone);

    printf("Enter your gmail: ");
    scanf(" %[^\n]", c.gmail);

    fprintf(fp , "%s|%lld|%s|%s\n",  c.name, c.phone, c.gmail, c.password);

    fclose(fp);

    printf("Customer registered Successfully!");

}

void viewCustomers()
{
    FILE *fp = fopen("customers.txt", "r");

    if(fp == NULL)
    {
        printf("File Error!");
        return;
    }

    struct Customer c;

    printf("\n-- Customer List --\n");

    while (fscanf(fp, "%[^|]|%lld|%[^|]|%[^\n]\n",  c.name, &c.phone, c.gmail, c.password) == 4)
    {
        printf("\nName: %s | Phone: %lld | Gmail: %s\n",  c.name, c.phone , c.gmail);

    }
    fclose(fp);

}

int loginCustomer(char *loginName)
{
    FILE *fp;
    fp = fopen("customers.txt" , "r");
    if (fp == NULL)
    {
        printf("File Error!");
        return 0;
    }
    char naamdao[100] , passworddao[50];

    printf("Enter your name: ");
    scanf(" %[^\n]", naamdao);

    printf("Enter your password: ");
    scanf(" %[^\n]", passworddao);

    struct Customer c;
    int found = 0;

    while (fscanf(fp, "%[^|]|%lld|%[^|]|%[^\n]\n", c.name, &c.phone, c.gmail, c.password) == 4)
    {
        if(strcmp(c.name , naamdao) == 0 && strcmp(c.password, passworddao) == 0)
        {
            found =1;
            strcpy(loginName, c.name);
            break;
        }
    }
    fclose(fp);
    if (found)
    {
        printf("You logged in successfully!");
        return 1;
    }
    else
    {
        printf("Error!\n");
    return 0;
    }
}

void customerEdit(char *loginNaam)
{
    FILE *fp;
    fp = fopen("customers.txt" , "r");
    FILE *temp;
    temp = fopen ("temp.txt", "w");

    if (fp == NULL || temp == NULL)
    {
        printf("File Error!\n");
        return;
    }

    struct Customer c;
    int found = 0;
    while(fscanf(fp , "%[^|]|%lld|%[^|]|%[^\n] ", c.name, &c.phone, c.gmail, c.password) == 4)
    {
        if(strcmp(c.name, loginNaam) == 0)
        {
            found =1;
            int choice;
            printf("\nWhat would you like to update?\n");
            printf("1.Phone Number\n");
            printf("2.Gmail\n");
            printf("3.Password\n");
            printf("Enter choice: ");
            scanf("%d", &choice);

            if (choice == 1)
            {
                printf("Enter new phone number: ");
                scanf("%lld", &c.phone);
                printf("Phone number updated successfully!\n");
            }
            else if (choice==2)
            {
                printf("Enter new gmail: ");
                scanf(" %[^\n]", c.gmail);
                printf("Gmail changed successfully!\n");
            }
            else if(choice ==3 )
            {
                char agerPassword[50];
                printf("Enter your current password: ");
                scanf(" %[^\n]" , agerPassword);

                if(strcmp(agerPassword, c.password) !=0)
                {
                    printf("Incorrect password. No changes made.\n");
                }
                else
                {
                    printf("Enter new password: ");
                    scanf(" %[^\n]", c.password);
                    printf("Password updated successfully!\n");
                }
            }
            else
            {
                printf("Invalid Choice!\n");
            }
            fprintf(temp,"%s|%lld|%s|%s\n", c.name,c.phone,c.gmail, c.password);
        }
    }
        fclose(fp);
        fclose(temp);

        if (found)
        {
            remove("customers.txt");
            rename("temp.txt", "customers.txt");
        }
        else
        {
            remove("temp.txt");
            printf("Customer not found!\n");
        }

}
    void customerDelete(char *loggedInNaam , int *loggedInAse)
    {
        FILE *fp;
        fp = fopen("customers.txt", "r");
        FILE *temp;
        temp= fopen ("temp.txt" , "w");

        if (fp == NULL || temp == NULL)
        {
            printf("File Error!\n");
            return;
        }

        char passwordConfirmation[50];

        printf("To confirm account deletion, Confirm password: ");
        scanf(" %[^\n]", passwordConfirmation);

        struct Customer c;
        int found = 0;

        while (fscanf(fp, "%[^|]|%lld|%[^|]|%[^\n]", c.name, &c.phone, c.gmail, c.password)== 4)
        {
            if ((strcmp(c.name, loggedInNaam)== 0) && (strcmp(c.password, passwordConfirmation)==0))
                {
                    found =1;
                    continue;
                }
                fprintf(temp, "%s|%lld|%s|%s\n", c.name, c.phone, c.gmail, c.password);
        }
        fclose(fp);
        fclose(temp);

        if (found)
        {
            remove("customers.txt");
            rename("temp.txt","customers.txt");
            printf("Your account has been deleted! Logged out !\n");
            *loggedInAse = 0;
            strcpy(loggedInNaam, "");
        }
         else
        {
            remove("temp.txt");
            printf("Incorrect password!\n");
        }
    }

