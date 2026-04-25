#ifndef EVENTS_H_INCLUDED
#define EVENTS_H_INCLUDED

struct Event
{
    char name[50];
    char host[50];
    char date[40];
    char location[200];
    int totalSeats;
    int availableSeats;
};

void createEvent();
void viewEvents();
void searchEvent();

#endif // EVENTS_H_INCLUDED
