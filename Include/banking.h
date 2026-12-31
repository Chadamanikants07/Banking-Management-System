
#ifndef BANKING_H
#define BANKING_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <time.h>

// Account categories
typedef enum
{
    SAVINGS,
    CURRENT
} AccountType;

// Types of transactions
typedef enum
{
    DEPOSIT,
    WITHDRAWAL
} TransactionType;

// Transaction information
typedef struct Transaction
{
    unsigned long transaction_id;
    long int account_number;
    TransactionType type;
    double amount;
    double balance_after;
    time_t timestamp;

    struct Transaction *next;

} Transaction;

// Customer account information
typedef struct Customer
{
    unsigned long account_number;
    int pin;

    char holder_name[50];
    char holder_address[100];
    char phone_number[15];
    char email[50];

    AccountType type;
    double balance;

    time_t dob;
    time_t opening_date;

    Transaction *history_head;
    struct Customer *next;

} Customer;


// Main menu functions
void main_menu(void);
void update_account_menu(void);


// Account management functions
void update_account(Customer **customers);
void delete_account(Customer **customers);


// Customer management functions
void create_account(Customer **customers);
int transactionExists(Customer *customers, unsigned long transactionId);
unsigned long generate_transactionId(Customer *customers);


// Account display functions
void view_account_details(Customer *customers);
void view_all_account_details(Customer *customers);
void print_account_details(Customer *customer, int show_pin);


// Transaction management functions
void deposit_money(Customer **customers);
void withdraw_money(Customer **customers);
void view_transaction_history(Customer *customers);


// File management functions
int save_data_file(Customer *customers);
Customer *load_account_details(void);


// Input handling functions
void flush_line(void);
void pause_screen(void);

time_t read_dob(const char *prompt);
AccountType read_account_type(const char *prompt);

unsigned int secure_random(void);
int generate_pin(void);

#endif
