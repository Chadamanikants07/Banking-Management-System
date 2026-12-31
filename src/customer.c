
#include "banking.h"

// Check whether a transaction ID is already available
int transactionExists(Customer *customers, unsigned long transactionId)
{
    Customer *ptr = customers;

    while (ptr != NULL)
    {
        Transaction *history = ptr->history_head;

        while (history != NULL)
        {
            if (history->transaction_id == transactionId)
                return 1;

            history = history->next;
        }

        ptr = ptr->next;
    }

    return 0;
}


// Generate a unique 10-digit transaction ID
unsigned long generate_transactionId(Customer *customers)
{
    unsigned long id;

    do
    {
        id = (rand() % 9) + 1;

        int count = 1;

        while (count < 10)
        {
            id = id * 10 + (rand() % 10);
            count++;
        }

    } while (transactionExists(customers, id));

    return id;
}


// Create a new customer account
void create_account(Customer **customers)
{
    srand(time(NULL) + rand());

    Customer *account = calloc(1, sizeof(Customer));

    if (account == NULL)
    {
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }

    unsigned long accNumber = 626001;
    int i = 0;

    while (i < 10)
    {
        accNumber = accNumber * 10 + (secure_random() % 10);
        i++;
    }

    account->account_number = accNumber;

    account->pin = generate_pin();

    printf("\nCustomer Details::\n");

    printf("Customer Name : ");
    scanf(" %[^\n]", account->holder_name);
    flush_line();

    printf("Customer Address : ");
    scanf(" %[^\n]", account->holder_address);
    flush_line();

    printf("Customer Phone Number : ");
    scanf(" %[^\n]", account->phone_number);
    flush_line();

    printf("Customer Email : ");
    scanf(" %[^\n]", account->email);
    flush_line();

    account->type = read_account_type(
        "Customer Account Type(Savings(S)/Current(C)) : ");

    account->balance = 2000;

    account->dob = read_dob("Customer DOB (DD/MM/YYYY): ");

    account->opening_date = time(NULL);


    // Create initial deposit transaction
    Transaction *history = calloc(1, sizeof(Transaction));

    if (history == NULL)
    {
        free(account);
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }

    history->transaction_id = generate_transactionId(*customers);
    history->timestamp = time(NULL);
    history->type = DEPOSIT;
    history->amount = account->balance;
    history->balance_after = account->balance;
    history->next = NULL;

    account->history_head = history;


    // Insert account into customer linked list
    if (*customers == NULL)
    {
        *customers = account;
    }
    else
    {
        Customer *temp = *customers;

        while (temp->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = account;
    }

    system("clear");

    printf("Account created successfully!\n");

    print_account_details(account, 1);
}
