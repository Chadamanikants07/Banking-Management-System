
#include "banking.h"

#define DATA_FILE  "customersDetails.dat"
#define DATA_TMP   "customersDetails.dat.tmp"
#define DATA_MAGIC "BANK1"


// Release customer records and their transaction history
static void free_list(Customer *customer)
{
    while (customer != NULL)
    {
        Customer *nextCustomer = customer->next;

        Transaction *record = customer->history_head;

        while (record != NULL)
        {
            Transaction *nextRecord = record->next;

            free(record);

            record = nextRecord;
        }

        free(customer);

        customer = nextCustomer;
    }
}


// Store customer information in a binary file
int save_data_file(Customer *customers)
{
    FILE *file = fopen(DATA_TMP, "wb");

    if (file == NULL)
        return 0;

    unsigned long total = 0;

    Customer *ptr = customers;

    while (ptr != NULL)
    {
        total++;
        ptr = ptr->next;
    }

    int success = 1;

    if (fwrite(DATA_MAGIC, 1, 5, file) != 5 ||
        fwrite(&total, sizeof(total), 1, file) != 1)
    {
        success = 0;
    }

    ptr = customers;

    while (ptr != NULL && success)
    {
        Customer temp = *ptr;

        temp.next = NULL;
        temp.history_head = NULL;

        unsigned long transactions = 0;

        Transaction *record = ptr->history_head;

        while (record != NULL)
        {
            transactions++;
            record = record->next;
        }

        if (fwrite(&temp, sizeof(temp), 1, file) != 1 ||
            fwrite(&transactions, sizeof(transactions), 1, file) != 1)
        {
            success = 0;
            break;
        }

        record = ptr->history_head;

        while (record != NULL && success)
        {
            Transaction copy = *record;

            copy.next = NULL;

            if (fwrite(&copy, sizeof(copy), 1, file) != 1)
                success = 0;

            record = record->next;
        }

        ptr = ptr->next;
    }

    if (fclose(file) != 0)
        success = 0;

    if (success == 0)
    {
        remove(DATA_TMP);
        return 0;
    }

    return rename(DATA_TMP, DATA_FILE) == 0;
}


// Read customer records from the binary file
Customer *load_account_details(void)
{
    FILE *file = fopen(DATA_FILE, "rb");

    if (file == NULL)
        return NULL;

    Customer *first = NULL;
    Customer *last = NULL;

    char signature[5];
    unsigned long total;

    if (fread(signature, 1, 5, file) != 5 ||
        memcmp(signature, DATA_MAGIC, 5) != 0 ||
        fread(&total, sizeof(total), 1, file) != 1)
    {
        goto error;
    }

    for (unsigned long i = 0; i < total; i++)
    {
        Customer *newCustomer = calloc(1, sizeof(Customer));

        if (newCustomer == NULL)
            goto error;

        unsigned long transactionCount;

        if (fread(newCustomer, sizeof(Customer), 1, file) != 1 ||
            fread(&transactionCount, sizeof(transactionCount), 1, file) != 1)
        {
            free(newCustomer);
            goto error;
        }

        newCustomer->next = NULL;
        newCustomer->history_head = NULL;

        if (first == NULL)
        {
            first = newCustomer;
        }
        else
        {
            last->next = newCustomer;
        }

        last = newCustomer;

        Transaction *previous = NULL;

        for (unsigned long j = 0; j < transactionCount; j++)
        {
            Transaction *newRecord = calloc(1, sizeof(Transaction));

            if (newRecord == NULL)
                goto error;

            if (fread(newRecord, sizeof(Transaction), 1, file) != 1)
            {
                free(newRecord);
                goto error;
            }

            newRecord->next = NULL;

            if (previous == NULL)
            {
                newCustomer->history_head = newRecord;
            }
            else
            {
                previous->next = newRecord;
            }

            previous = newRecord;
        }
    }

    fclose(file);

    return first;


error:

    fclose(file);

    free_list(first);

    rename(DATA_FILE, DATA_FILE ".bad");

    fprintf(stderr,
            "Warning: %s was damaged. Saved as %s.bad. Starting empty.\n",
            DATA_FILE, DATA_FILE);

    return NULL;
}


// Save customer information and display the result
void save_account_details(Customer *customers)
{
    if (save_data_file(customers) == 0)
    {
        fprintf(stderr,
                "Error: could not save %s. Your data was NOT saved.\n",
                DATA_FILE);

        return;
    }

    printf("Data saved to %s\n", DATA_FILE);
}
