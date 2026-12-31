
#include "banking.h"

void deposit_money(Customer **customers)
{
    if (*customers == NULL)
    {
        fprintf(stderr, "Error: No Records Found!...\n");
        sleep(2);
        return;
    }

    long int accountNumber;
    int customerPin;
    int accountFound = 0;

    printf("Enter Customer Account Number: ");
    scanf("%ld", &accountNumber);

    printf("Enter Customer PIN: ");
    scanf("%d", &customerPin);

    Customer *customer = *customers;

    while (customer != NULL)
    {
        if (customer->account_number == accountNumber &&
            customer->pin == customerPin)
        {
            accountFound = 1;
            print_account_details(customer, 0);
            break;
        }

        customer = customer->next;
    }

    if (accountFound == 0)
    {
        fprintf(stderr, "Error: No Records Found!...\n");
        sleep(2);
        return;
    }

    double amount;

    printf("Enter The Amount For Deposit: ");
    scanf("%lf", &amount);

    if (amount <= 0)
    {
        printf("Error: Deposit amount must be greater than zero.\n");
        return;
    }

    Transaction *transaction = calloc(1, sizeof(Transaction));

    if (transaction == NULL)
    {
        fprintf(stderr, "Error: Memory allocation failed!\n");
        return;
    }

    customer->balance += amount;

    transaction->transaction_id = generate_transactionId(customer);
    transaction->timestamp = time(NULL);
    transaction->type = DEPOSIT;
    transaction->amount = amount;
    transaction->balance_after = customer->balance;

    if (customer->history_head == NULL)
    {
        customer->history_head = transaction;
    }
    else
    {
        Transaction *last = customer->history_head;

        while (last->next != NULL)
        {
            last = last->next;
        }

        last->next = transaction;
    }

    printf("Success: Amount deposited successfully.\n");
    printf("Available balance: %.2lf\n", customer->balance);

    pause_screen();
}


void withdraw_money(Customer **customers)
{
    if (*customers == NULL)
    {
        fprintf(stderr, "Error: No Records Found!...\n");
        sleep(2);
        return;
    }

    long int accountNumber;
    int customerPin;
    int accountFound = 0;

    printf("Enter Customer Account Number: ");
    scanf("%ld", &accountNumber);

    printf("Enter Customer PIN: ");
    scanf("%d", &customerPin);

    Customer *customer = *customers;

    while (customer != NULL)
    {
        if (customer->account_number == accountNumber &&
            customer->pin == customerPin)
        {
            accountFound = 1;
            print_account_details(customer, 0);
            break;
        }

        customer = customer->next;
    }

    if (accountFound == 0)
    {
        fprintf(stderr, "Error: No Records Found!...\n");
        sleep(2);
        return;
    }

    double amount;

    printf("Enter The Amount For Withdrawal: ");
    scanf("%lf", &amount);

    if (amount <= 0)
    {
        printf("Error: Withdrawal amount must be greater than zero.\n");
        return;
    }

    if (customer->balance < amount)
    {
        printf("Error: Insufficient funds. Available balance: %.2lf\n",
               customer->balance);
        return;
    }

    Transaction *transaction = calloc(1, sizeof(Transaction));

    if (transaction == NULL)
    {
        fprintf(stderr, "Error: Memory allocation failed!\n");
        return;
    }

    customer->balance -= amount;

    transaction->transaction_id = generate_transactionId(customer);
    transaction->timestamp = time(NULL);
    transaction->type = WITHDRAWAL;
    transaction->amount = amount;
    transaction->balance_after = customer->balance;

    if (customer->history_head == NULL)
    {
        customer->history_head = transaction;
    }
    else
    {
        Transaction *last = customer->history_head;

        while (last->next != NULL)
        {
            last = last->next;
        }

        last->next = transaction;
    }

    printf("Success: Amount withdrawn successfully.\n");
    printf("Available balance: %.2lf\n", customer->balance);

    pause_screen();
}


void view_transaction_history(Customer *customers)
{
    if (customers == NULL)
    {
        printf("No customer records found.\n");
        return;
    }

    long int accountNumber;
    int customerPin;
    int accountFound = 0;

    printf("Enter Customer Account Number: ");
    scanf("%ld", &accountNumber);

    printf("Enter Customer PIN: ");
    scanf("%d", &customerPin);

    Customer *customer = customers;

    while (customer != NULL)
    {
        if (customer->account_number == accountNumber &&
            customer->pin == customerPin)
        {
            accountFound = 1;
            break;
        }

        customer = customer->next;
    }

    if (accountFound == 0)
    {
        fprintf(stderr, "Error: No Records Found!...\n");
        return;
    }

    printf("\nAccount Number: %ld\n", customer->account_number);
    printf("\nAccount Name: %s\n", customer->holder_name);

    printf("\nAccount Type: %s\n",
           customer->type == SAVINGS ? "SAVINGS" : "CURRENT");

    if (customer->history_head == NULL)
    {
        printf("No transaction history available.\n");
        return;
    }

    printf("\nTransaction History:\n");

    printf("%-10s %-12s %-12s %-12s %s\n",
           "ID", "Type", "Amount", "Balance", "Timestamp");

    printf("--------------------------------------------------------------------------------\n");

    Transaction *transaction = customer->history_head;

    while (transaction != NULL)
    {
        char *transactionType;

        switch (transaction->type)
        {
            case DEPOSIT:
                transactionType = "Deposit";
                break;

            case WITHDRAWAL:
                transactionType = "Withdrawal";
                break;

            default:
                transactionType = "Unknown";
                break;
        }

        char timeString[26];

        struct tm *timeInfo = localtime(&transaction->timestamp);

        if (timeInfo != NULL)
        {
            strftime(timeString, sizeof(timeString),
                     "%Y-%m-%d %H:%M:%S", timeInfo);
        }
        else
        {
            snprintf(timeString, sizeof(timeString), "Invalid time");
        }

        printf("%-10ld %-12s %-12.2lf %-12.2lf %s\n",
               transaction->transaction_id,
               transactionType,
               transaction->amount,
               transaction->balance_after,
               timeString);

        transaction = transaction->next;
    }

    pause_screen();
}
