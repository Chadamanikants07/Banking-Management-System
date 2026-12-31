
#include "banking.h"

// Function to modify customer account details
void update_account(Customer **customers)
{
    if (*customers == NULL)
    {
        fprintf(stderr, "Error: No Records Found!...\n");
        pause_screen();
        return;
    }

    long int accountNo;
    int customerPin, status = 0;

    printf("Enter Customer Account Number: ");
    scanf("%ld", &accountNo);
    flush_line();

    printf("Enter Customer PIN: ");
    scanf("%d", &customerPin);
    flush_line();

    Customer *ptr = *customers;

    while (ptr != NULL)
    {
        if (ptr->account_number == accountNo && ptr->pin == customerPin)
        {
            status = 1;
            print_account_details(ptr, 0);
            break;
        }

        ptr = ptr->next;
    }

    if (status == 0)
    {
        fprintf(stderr, "Error: No Records Found!...\n");
        pause_screen();
        return;
    }

    int choice;

    do
    {
        update_account_menu();
        scanf("%d", &choice);
        flush_line();

        switch (choice)
        {
            case 1:
                printf("\n\tEnter the Customer Name: ");
                scanf(" %[^\n]", ptr->holder_name);
                printf("Success: Customer name updated.\n");
                break;

            case 2:
                printf("\n\tEnter the Customer Address: ");
                scanf(" %[^\n]", ptr->holder_address);
                printf("Success: Customer address updated.\n");
                break;

            case 3:
                printf("\n\tEnter the Customer Phone Number: ");
                scanf(" %[^\n]", ptr->phone_number);
                printf("Success: Customer phone number updated.\n");
                break;

            case 4:
                printf("\n\tEnter the Customer Email: ");
                scanf(" %[^\n]", ptr->email);
                printf("Success: Customer email updated.\n");
                break;

            case 5:
                ptr->dob = read_dob("Customer DOB (DD/MM/YYYY): ");
                printf("Success: Customer date of birth updated.\n");
                break;

            case 6:
                ptr->type = read_account_type("Customer Account Type (Savings(S)/Current(C)): ");

                printf("Success: Customer account type updated to %s.\n",
                       ptr->type == SAVINGS ? "SAVINGS" : "CURRENT");
                break;

            case 0:
                printf("\n\tBack to main menu.......!\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }

    } while (choice != 0);
}


// Function to remove a customer account
void delete_account(Customer **customers)
{
    if (*customers == NULL)
    {
        fprintf(stderr, "Error: No Records Found!...\n");
        pause_screen();
        return;
    }

    long int accountNo;
    int customerPin, status = 0;

    printf("Enter Customer Account Number: ");
    scanf("%ld", &accountNo);
    flush_line();

    printf("Enter Customer PIN: ");
    scanf("%d", &customerPin);
    flush_line();

    Customer *ptr = *customers;
    Customer *previous = NULL;

    while (ptr != NULL)
    {
        if (ptr->account_number == accountNo && ptr->pin == customerPin)
        {
            status = 1;
            print_account_details(ptr, 0);
            break;
        }

        previous = ptr;
        ptr = ptr->next;
    }

    if (status == 0)
    {
        fprintf(stderr, "Error: No Records Found!...\n");
        pause_screen();
        return;
    }

    char choice;

    printf("Are you sure you want to delete your account (Y/N)? ");
    scanf(" %c", &choice);
    flush_line();

    if (tolower(choice) == 'y')
    {
        if (previous == NULL)
        {
            *customers = ptr->next;
        }
        else
        {
            previous->next = ptr->next;
        }

        // Release transaction history nodes
        Transaction *temp = ptr->history_head;

        while (temp != NULL)
        {
            Transaction *nextNode = temp->next;
            free(temp);
            temp = nextNode;
        }

        free(ptr);

        printf("Success: Account deleted successfully.\n");
    }
    else
    {
        printf("Account deletion canceled.\n");
    }
}
