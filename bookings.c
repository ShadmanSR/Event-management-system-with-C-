#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include "bookings.h"
#include "events.h"

void chotostring(char *str)
{
    for(int i=0; str[i] ; i++)
    {
        str[i] = tolower(str[i]);
    }
}

void kata(char *str)
{
    int i=0;
    while(str[i]!= '\0')
    {
        if(str[i] == '\n')
        {
            str[i] = '\0';
            break;
        }
        i++;
    }
}

void buyTicket(char *loginName)
{
    FILE *fpEvent;
    fpEvent = fopen("events.txt" , "r");
    FILE *temp;
    temp = fopen("temp.txt" , "w");
    FILE *fpBuy;
    fpBuy = fopen ("buytickets.txt" , "a");

    if (fpEvent == NULL || temp == NULL || fpBuy == NULL)
    {
        printf("File Error!\n");
        return;
    }
    struct Event e;

    char eventName[50];
    int seats, found = 0 , buySuccess = 0;

    printf("Which event's tickets you want to buy? ");
    scanf(" %[^\n]" , eventName);


    printf("How many tickets you want to buy? ");
    scanf("%d", &seats);

    while(fscanf(fpEvent,"%[^|]|%[^|]|%[^|]|%[^|]|%d|%d\n", e.name, e.host, e.location,e.date,&e.totalSeats, &e.availableSeats) == 6)
    {
        char tempEvent[50], tempInput[50];
        strcpy(tempEvent, e.name);
        strcpy(tempInput, eventName);
        kata(tempEvent);
        kata(tempInput);
        chotostring(tempEvent);
        chotostring(tempInput);


    if (strcmp(tempEvent, tempInput) == 0)
        {
            found = 1;

            if(seats <= e.availableSeats)
            {
                e.availableSeats -= seats;
                buySuccess = 1;

                char customerName[50];
                printf("Enter your name: ");
                scanf(" %[^\n]" , customerName);

                fprintf(fpBuy, "%s|%s|%d\n", customerName, e.name, seats);

                printf("Booking successful!\n");
            }
            else
            {
                printf("Enough seats not available!\n");
            }
        }
        fprintf(temp , "%s|%s|%s|%s|%d|%d\n", e.name , e.host,e.location, e.date, e.totalSeats, e.availableSeats);

    }
    if (!found)
    {

        printf("There are no events like this!\n");
    }
     fclose(fpEvent);
     fclose(temp);
     fclose(fpBuy);
    if(buySuccess)
    {
     remove("events.txt");
     rename("temp.txt" , "events.txt");
    }
    else
    {
            remove("temp.txt");
    }

}

void viewBookings()
{
    FILE *fp;
    fp = fopen("buytickets.txt" , "r");

    if (fp == NULL)
    {
        printf("No one bought tickets till now.\n");
        return;
    }

    struct bookings b;

    printf("\n -- Booking List --\n");

    while(fscanf(fp , "%[^|]|%[^|]|%d\n" , b.customerName, b.eventName , &b.seatsBooked) == 3)
    {
        printf("\nName: %s | Event: %s | Seats %d\n" , b.customerName, b.eventName , b.seatsBooked);
    }

    fclose(fp);
}
