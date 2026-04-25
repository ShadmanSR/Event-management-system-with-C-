#include <stdio.h>
#include<string.h>
#include <stdlib.h>
#include "customer.h"
#include "events.h"
#include "bookings.h"


int main()
{
    int choice;
    int loggedInAse = 0;
    char loggedInNaam[50] ="";

    while(1)
    {
        if(loggedInAse)
        {
            printf("\n\nCurrently logged in as: %s\n", loggedInNaam);

        }
        else
        {
            printf("\n\nNot logged in!\n");
        }

        printf("\n1.Register Customer\n");
        printf("2.View Customers\n");
        printf("3.Login\n");
        printf("4.Log out\n");
        printf("5.Edit My Profile\n");
        printf("6.Delete my Account\n");
        printf("7.Create Event\n");
        printf("8.View Events\n");
        printf("9.Search Events\n");
        printf("10.Buy Tickets\n");
        printf("11.View Bookings\n");
        printf("12.Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
        case 1:
            registerCustomer();
            break;
        case 2:
            viewCustomers();
            break;
        case 3:
            if(loggedInAse)
            {
                printf("Already logged in as %s.\n",loggedInNaam);
            }
            else
            {
                loggedInAse = loginCustomer(loggedInNaam);
            }
            break;
        case 4:
            if(loggedInAse)
            {
                printf("Tata %s! Logging out!\n", loggedInNaam);
                loggedInAse = 0;
                strcpy(loggedInNaam, "");
            }
            else
            {
                printf("Not logged in!\n");
            }
            break;
        case 5:
            if(!loggedInAse)
            {
                printf("Please login first to edit your profile.\n");
            }
            else
            {
                customerEdit(loggedInNaam);
            }
            break;
        case 6:
            if(!loggedInAse)
            {
                printf("Please login first to delete your profile.\n");
            }
            else
            {
                customerDelete(loggedInNaam, &loggedInAse);
            }
            break;
        case 7:
            createEvent();
            break;
        case 8:
            viewEvents();
            break;
        case 9:
            searchEvent();
            break;
        case 10:
           if(!loggedInAse)
           {
               printf("Need to login to buy tickets!\n");
           }
           else
           {
               buyTicket(loggedInNaam);
           }
           break;
        case 11:
            viewBookings();
            break;
        case 12:
            printf("Exiting.\n");
            return 0;

        default:
            printf("Invalid \n");
        }

    }

}
