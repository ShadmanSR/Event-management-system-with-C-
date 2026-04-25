#ifndef BOOKINGS_H_INCLUDED
#define BOOKINGS_H_INCLUDED

struct bookings
{

    char customerName[50];
    char eventName[50];
    int seatsBooked;
};

void buyTicket(char*loginName);
void viewBookings();

#endif // BOOKINGS_H_INCLUDED
