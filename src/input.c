
#include "banking.h"

#define MAX_AGE 120

// Read and validate customer's date of birth
time_t read_dob(const char *prompt)
{
    char date[32];

    while (1)
    {
        int day, month, year;
        int position;

        printf("%s", prompt);

        if (fgets(date, sizeof(date), stdin) == NULL)
            exit(0);

        date[strcspn(date, "\n")] = '\0';

        // Validate date format: DD/MM/YYYY
        if (sscanf(date, "%2d/%2d/%4d%n",
                   &day, &month, &year, &position) != 3 ||
            position != 10 ||
            date[2] != '/' || date[5] != '/' ||
            date[10] != '\0')
        {
            printf("Invalid format. Use DD/MM/YYYY (example: 25/12/2000).\n");
            continue;
        }

        struct tm dob = {0};

        dob.tm_mday = day;
        dob.tm_mon = month - 1;
        dob.tm_year = year - 1900;
        dob.tm_hour = 12;
        dob.tm_isdst = -1;

        int originalDay = dob.tm_mday;
        int originalMonth = dob.tm_mon;
        int originalYear = dob.tm_year;

        time_t birthDate = mktime(&dob);

        // Validate actual calendar date
        if (birthDate == (time_t)-1 ||
            dob.tm_mday != originalDay ||
            dob.tm_mon != originalMonth ||
            dob.tm_year != originalYear)
        {
            puts("That date does not exist. Try again.");
            continue;
        }

        time_t currentTime = time(NULL);

        if (birthDate > currentTime)
        {
            puts("Date of birth cannot be in the future.");
            continue;
        }

        double age = difftime(currentTime, birthDate);

        if (age > MAX_AGE * 365.25 * 24 * 3600)
        {
            puts("Date of birth is too far in the past.");
            continue;
        }

        return birthDate;
    }
}


// Generate a secure random number
unsigned int secure_random(void)
{
    unsigned int number;

    FILE *file = fopen("/dev/urandom", "rb");

    if (file != NULL)
    {
        size_t result = fread(&number, sizeof(number), 1, file);

        fclose(file);

        if (result == 1)
            return number;
    }

    return (unsigned int)rand();
}


// Generate a four-digit customer PIN
int generate_pin(void)
{
    unsigned int pin = secure_random();

    return 1000 + (int)(pin % 9000);
}


// Read and validate account type
AccountType read_account_type(const char *prompt)
{
    char input[16];

    while (1)
    {
        printf("%s", prompt);

        if (fgets(input, sizeof(input), stdin) == NULL)
            exit(0);

        input[strcspn(input, "\n")] = '\0';

        if (input[1] == '\0')
        {
            char option = (char)tolower((unsigned char)input[0]);

            switch (option)
            {
                case 's':
                    return SAVINGS;

                case 'c':
                    return CURRENT;
            }
        }

        puts("Invalid type. Enter S for Savings or C for Current.");
    }
}


// Clear remaining characters from input buffer
void flush_line(void)
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        // Continue reading
    }
}


// Pause program execution until Enter is pressed
void pause_screen(void)
{
    printf("\nPress Enter to continue...");

    fflush(stdout);

    flush_line();
}
