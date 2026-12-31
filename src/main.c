
#include "banking.h"

// Main function
int main(void)
{
    int choice;

    // Load existing customer details
    Customer *customerList = load_account_details();

    do
    {
        system("cls");

        printf("\tWelcome to Banking System\n");

        main_menu();

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Please enter a number.\n");
            flush_line();
            pause_screen();
            continue;
        }

        flush_line();

        switch (choice)
        {
            case 1:
                system("cls");
                create_account(&customerList);
                break;

            case 2:
                system("cls");
                update_account(&customerList);
                break;

            case 3:
                system("cls");
                delete_account(&customerList);
                break;

            case 4:
                system("cls");
                view_account_details(customerList);
                break;

            case 5:
                system("cls");
                deposit_money(&customerList);
                break;

            case 6:
                system("cls");
                withdraw_money(&customerList);
                break;

            case 7:
                system("cls");
                view_all_account_details(customerList);
                break;

            case 8:
                system("cls");
                view_transaction_history(customerList);
                break;

            case 9:
                system("cls");
                save_data_file(customerList);
                break;

            case 0:
                printf("\nExiting the Banking System...\n");

                // Save customer details before exiting
                save_data_file(customerList);

                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
                break;
        }

        if (choice != 0)
        {
            pause_screen();
        }

    } while (choice != 0);

    return 0;
}


// Display the main banking menu
void main_menu(void)
{
    printf("\n\n\t----------------------------------+\n");
    printf("\t|       Banking Management Menu   |\n");
    printf("\t|---------------------------------|\n");
    printf("\t| 1. Create New Account           |\n");
    printf("\t| 2. Update Account Details       |\n");
    printf("\t| 3. Delete Account               |\n");
    printf("\t| 4. View Account Details         |\n");
    printf("\t| 5. Deposit Money                |\n");
    printf("\t| 6. Withdraw Money               |\n");
    printf("\t| 7. View All Account Details     |\n");
    printf("\t| 8. Transaction History          |\n");
    printf("\t| 9. Save Account Details         |\n");
    printf("\t| 0. Exit                         |\n");
    printf("\t+---------------------------------+\n");

    printf("\n\tEnter your choice: ");
}


// Display the account update menu
void update_account_menu(void)
{
    printf("\n\n\t----------------------------------+\n");
    printf("\t|       Update Account Menu       |\n");
    printf("\t|---------------------------------|\n");
    printf("\t| 1. Update Customer Name          |\n");
    printf("\t| 2. Update Address                |\n");
    printf("\t| 3. Update Phone Number           |\n");
    printf("\t| 4. Update Email                  |\n");
    printf("\t| 5. Update Date of Birth          |\n");
    printf("\t| 6. Update Account Type           |\n");
    printf("\t| 0. Return to Main Menu           |\n");
    printf("\t+---------------------------------+\n");

    printf("\n\tEnter your choice: ");
}
