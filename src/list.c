
#include "banking.h"

// Display details of all customer accounts
void view_all_account_details(Customer *customers)
{
    if (customers == NULL)
    {
        fprintf(stderr, "Error : No Records Found!...\n");
        sleep(2);
        return;
    }

    Customer *ptr = customers;

    while (ptr != NULL)
    {
        print_account_details(ptr, 0);
        ptr = ptr->next;
    }
}


// Display details of a particular customer account
void view_account_details(Customer *customers)
{
    if (customers == NULL)
    {
        fprintf(stderr, "Error : No Records Found!...\n");
        sleep(2);
        return;
    }

    long int accountNo;
    int customerPin;
    int status = 0;

    printf("Enter Customer Account Number : ");
    scanf("%ld", &accountNo);

    printf("Enter Customer Pin : ");
    scanf("%d", &customerPin);

    Customer *ptr = customers;

    while (ptr != NULL)
    {
        if (ptr->account_number == accountNo &&
            ptr->pin == customerPin)
        {
            status = 1;
            print_account_details(ptr, 1);
            break;
        }

        ptr = ptr->next;
    }

    if (status == 0)
    {
        fprintf(stderr, "Error : No Records Found!...\n");
        sleep(2);
        return;
    }

    pause_screen();
}


// Print customer account information
void print_account_details(Customer *customer, int show_pin)
{
    char dob[20];
    char openingDate[20];

    struct tm *birth = localtime(&customer->dob);

    strftime(dob, sizeof(dob), "%d/%m/%Y", birth);

    struct tm *opened = localtime(&customer->opening_date);

    strftime(openingDate, sizeof(openingDate),
             "%d/%m/%Y %H:%M:%S", opened);


    printf("\n+--------------------- ACCOUNT DETAILS ---------------------+\n");

    printf("| %-20s | %-32ld |\n",
           "Account Number:", customer->account_number);

    printf("| %-20s | %-32s |\n",
           "Customer Name:", customer->holder_name);

    printf("| %-20s | %-32s |\n",
           "Account Type:",
           customer->type == SAVINGS ? "SAVINGS" : "CURRENT");

    printf("| %-20s | $%-31.2lf |\n",
           "Balance:", customer->balance);

    printf("| %-20s | %-32s |\n",
           "Date of Birth:", dob);

    printf("| %-20s | %-32s |\n",
           "Contact Number:", customer->phone_number);

    printf("| %-20s | %-32s |\n",
           "Email:", customer->email);

    printf("| %-20s | %-32s |\n",
           "Address:", customer->holder_address);

    printf("| %-20s | %-32s |\n",
           "Account Opened:", openingDate);


    if (show_pin == 1)
    {
        printf("| %-20s | %-32d |\n",
               "PIN:", customer->pin);
    }
    else
    {
        printf("| %-20s | %-32s |\n",
               "PIN:", "********");
    }

    printf("+---------------------+------------------------------------+\n");
}
