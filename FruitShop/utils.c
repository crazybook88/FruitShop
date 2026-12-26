/* ============================================================
 * utils.c  -  SHARED UTILITY FUNCTIONS (fully implemented)
 * Everyone may call these. Do not change their behaviour
 * without telling the team.
 * ============================================================ */
#include <stdlib.h>     /* exit() */
#include <time.h>       /* time(), localtime(), strftime() */
#include "common.h"

/* Returns 1 if choice is between min and max (inclusive), else 0. */
int validateMenuChoice(int choice, int min, int max)
{
    if (choice >= min && choice <= max)
        return 1;
    return 0;
}

/* Returns 1 if number is greater than 0. Rejects zero and negatives. */
int validatePositiveNumber(int number)
{
    if (number > 0)
        return 1;
    return 0;
}

/* Writes today's date as "YYYY-MM-DD" into dateStr (needs DATE_LEN chars). */
void getCurrentDate(char *dateStr)
{
    time_t now = time(NULL);               /* seconds since 1970        */
    struct tm *t = localtime(&now);        /* break into year/month/day */
    strftime(dateStr, DATE_LEN, "%Y-%m-%d", t);
}

/* Writes the current time as "HH:MM:SS" into timeStr (needs TIME_LEN chars). */
void getCurrentTime(char *timeStr)
{
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(timeStr, TIME_LEN, "%H:%M:%S", t);
}

/* Returns 1 if the file exists (can be opened for reading), else 0. */
int checkFileExists(const char *filename)
{
    FILE *fp = fopen(filename, "r");
    if (fp == NULL)
        return 0;
    fclose(fp);
    return 1;
}

/* Discards everything left on the current input line.
 * Call it right AFTER scanf() so the leftover '\n' does not
 * break the next fgets()/scanf(). */
void clearInputBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;   /* do nothing, just throw characters away */
}

/* ---------------- Extra helpers ---------------- */

/* Shows prompt, keeps asking until the user types a whole number
 * between min and max. Safe against letters, blanks, etc.
 * Example: choice = readInt("Enter choice: ", 0, 4);              */
int readInt(const char *prompt, int min, int max)
{
    int value;
    char after;
    int result;

    while (1)
    {
        printf("%s", prompt);
        result = scanf("%d%c", &value, &after);
        if (result == EOF)
        { /* input stream closed */
            printf("\nInput closed. Exiting.\n");
            exit(0);
        }
        if (result == 2 && after == '\n')
        { /* a number and nothing else */
            if (validateMenuChoice(value, min, max))
                return value;
        }
        else
        {
            clearInputBuffer(); /* "1abc" or "abc": throw it away */
        }
        printf("Invalid input. Please enter a number from %d to %d.\n", min, max);
    }
}

/* Shows prompt and reads a whole line (spaces allowed) into buffer.
 * The trailing '\n' is removed. Use this instead of scanf("%s") for text. */

void readLine(const char *prompt, char *buffer, int size)
{
    int ch;
    int len;

    while (1)
    {
        printf("%s", prompt);

        if (fgets(buffer, size, stdin) == NULL)
        {
            printf("\nInput closed. Exiting.\n");
            exit(0);
        }

        len = (int)strlen(buffer);

        // Check whether the newline character was read.
        if (len > 0 && buffer[len - 1] == '\n')
        {
            buffer[len - 1] = '\0';
            return;
        }

        // Check whether there are extra characters in the input.
        ch = getchar();

        if (ch == '\n' || ch == EOF)
            return;

        // Clear the remaining characters from the input buffer.
        while (ch != '\n' && ch != EOF)
            ch = getchar();

        printf("Input is too long. Please try again.\n");
    }
}

/* Converts sen to text with 2 decimals: 250 -> "2.50", 1999 -> "19.99".
 * Use with %s:  formatMoney(sen, text);  printf("RM %s", text);
 * (Assumes sen >= 0.) */
void formatMoney(int sen, char *buffer)
{
    sprintf(buffer, "%d.%02d", sen / 100, sen % 100);
}
