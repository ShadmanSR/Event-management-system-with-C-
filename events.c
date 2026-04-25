#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include "events.h"

void createEvent()
{
    FILE *fp;
    fp = fopen("events.txt" , "a");

    if (fp == NULL)
    {
        printf("File Error!");
        return;
    }

    struct Event e;

    printf("Enter the name of the event: ");
    scanf(" %[^\n]", e.name);

    printf("Enter the name of the host: ");
    scanf(" %[^\n]", e.host);

    printf("Enter the location of the event: ");
    scanf(" %[^\n]", e.location);

    printf("Enter the date of the event(DD-MM-YYYY): ");
    scanf(" %[^\n]", e.date);

    printf("Enter Total Seats: ");
    scanf("%d", &e.totalSeats);

    e.availableSeats= e.totalSeats;

    fprintf(fp ,"%s|%s|%s|%s|%d|%d\n", e.name, e.host, e.location, e.date, e.totalSeats, e.availableSeats);

    fclose(fp);

    printf("Event created successfully!\n");
}

void viewEvents()
{
    FILE *fp;
    fp = fopen("events.txt" , "r");

    if (fp == NULL)
    {
        printf("There are no events!\n");
        return;
    }

    struct Event e;

    printf("\n -- Event list --\n");

    while(fscanf(fp, "%[^|]|%[^|]|%[^|]|%[^|]|%d|%d", e.name, e.host,e.location, e.date,&e.availableSeats, &e.totalSeats) == 6)
    {
        printf("Name: %s | Host: %s | Location : %s | Date: %s | Seats: %d/%d\n", e.name, e.host, e.location, e.date, e.availableSeats, e.totalSeats);
    }
    fclose(fp);
}

void searchEvent()
{
    FILE *fp = fopen("events.txt", "r");

    if(fp == NULL)
    {
        printf("File error!\n");
        return;
    }

    char naamEvent[50];
    printf("Search events(by name or location): ");
    scanf(" %[^\n]", naamEvent);

    for(int i=0;naamEvent[i]; i++)
    {
        naamEvent[i] = tolower(naamEvent[i]);
    }

    struct Event e;
    int found =0;

    printf("-- Search Results --\n");

    while(fscanf(fp,"%[^|]|%[^|]|%[^|]|%[^|]|%d|%d", e.name, e.host, e.location, e.date, &e.totalSeats, &e.availableSeats) == 6)
    {
        char chotonaam[50] , chotolocation[50];
        strcpy(chotonaam, e.name);
        strcpy(chotolocation , e.location);
        for (int i=0; chotonaam[i];i++)
        {
            chotonaam[i] = tolower(chotonaam[i]);
        }
        for(int i=0; chotolocation[i]; i++)
        {
            chotolocation[i]=tolower(chotolocation[i]);
        }

        if((strstr(chotonaam,naamEvent)!= NULL) || (strstr(chotolocation, naamEvent)!= NULL))
        {
            found =1;
            printf("Name: %s | Host: %s | Location %s | Date: %s | Available Seats/Total Seats: %d/%d\n", e.name, e.host, e.location, e.date, e.availableSeats, e.totalSeats);

        }
    }
    if(!found)
    {
        printf("No Match!\n");

    }
    fclose(fp);



}
