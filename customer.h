#ifndef CUSTOMER_H_INCLUDED
#define CUSTOMER_H_INCLUDED

struct Customer
{

    char name[50];
    long long int phone;
    char gmail[100];
    char password[50];
};

    void registerCustomer();
    void viewCustomers();
    int  loginCustomer(char *loggedInNaam);
    void customerEdit(char *loggedInNaam);
    void customerDelete(char *loggedInNaam, int *loggedInAse);

#endif // CUSTOMER_H_INCLUDED
