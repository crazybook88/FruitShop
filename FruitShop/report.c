/* ============================================================
 * report.c: Sales Reporting and Analysis
 * ============================================================ */

#include <time.h> // Used to calculate the weekly date range.
#include "common.h"

static Transaction allTransactions[MAX_TRANSACTIONS];
static Transaction selected[MAX_TRANSACTIONS];

/* ============================================================
 * HELPER FUNCTIONS
 * ============================================================ */

// check whether the date is valid and follows YYYY-MM-DD format
static int isValidDate(const char *text)
{
    int y, m, d;

    // Check that the date has exactly 10 characters
    if (strlen(text) != 10)
        return 0;

    // Check that the dashes are in the 5th and 8th positions
    if (text[4] != '-' || text[7] != '-')
        return 0;

    // Check that all other characters are numbers
    for (int i = 0; i < 10; i++)
    {
        if (i != 4 && i != 7)
        {
            if (text[i] < '0' || text[i] > '9')
                return 0;
        }
    }

    // Separate the date into year, month and day
    sscanf(text, "%d-%d-%d", &y, &m, &d);

    // Check whether the year and month are valid
    if (y < 2000 || m < 1 || m > 12)
        return 0;

    // Store the number of days in each month
    int daysInMonth[] = {31, 28, 31, 30, 31, 30,
                         31, 31, 30, 31, 30, 31};

    // Adjust February if the year is a leap year
    if (y % 400 == 0 || (y % 4 == 0 && y % 100 != 0))
        daysInMonth[1] = 29;

    // Check whether the day is valid for the selected month
    if (d < 1 || d > daysInMonth[m - 1])
        return 0;

    return 1;
}

// ask the user for a valid date
// if Enter is pressed, use today's date instead.
static void askForDate(const char *prompt, char *date)
{
    char input[50];

    while (1)
    {
        readLine(prompt, input, sizeof(input));

        if (input[0] == '\0') // Check whether the user pressed Enter
        {
            getCurrentDate(date);
            printf("Using today's date: %s\n", date);
            return;
        }
        if (isValidDate(input))
        {
            strcpy(date, input);
            return;
        }
        printf("Invalid date. Please use the format YYYY-MM-DD.\n");
    }
}

// Calculate the date of Monday and Sunday of the selected week
// this is used for generating the weekly report
static void getWeekRange(const char *date, char *start, char *end)
{
    // struct tm is used to store date & time info
    struct tm t = {0}; // set all time fields to zero
    int y, m, d, daysSinceMonday;

    sscanf(date, "%d-%d-%d", &y, &m, &d); // reads formatted data
    t.tm_year = y - 1900;                 // C struct tm's starting year = 1900
    t.tm_mon = m - 1;                     // month start from 0 (Jan),1(Feb)..
    t.tm_mday = d;
    mktime(&t); /* store date info in struct tm and calculate weekday (0 = Sunday, 1 = Monday)..*/

    // move back how many days to reach monday, t.tm_wday is the day
    daysSinceMonday = (t.tm_wday + 6) % 7;
    // turn sunday calendar to monday, mon = 0, sun = 6

    t.tm_mday = t.tm_mday - daysSinceMonday; // calculate Mon's date
    mktime(&t);                              // adjust invalid date to correct calendar date
    // sprinf(store, string, values), %04 = at least 4 digits
    sprintf(start, "%04d-%02d-%02d", t.tm_year + 1900, t.tm_mon + 1, t.tm_mday);

    t.tm_mday = t.tm_mday + 6;
    mktime(&t);
    sprintf(end, "%04d-%02d-%02d", t.tm_year + 1900, t.tm_mon + 1, t.tm_mday);
}

// Display the total transactions, products sold and revenue
static void printSummary(const Transaction txns[], int count)
{
    char money[MONEY_LEN];

    if (count == 0)
    {
        printf("No transactions found for this period.\n");
        return;
    }

    formatMoney(calculateTotalRevenue(txns, count), money);
    printf("Total transactions : %d\n", calculateTotalTransactions(txns, count));
    printf("Total products sold: %d\n", calculateTotalProductsSold(txns, count));
    printf("Total revenue      : RM %s\n", money);
}

/* ============================================================
 * LOADING TRANSACTION DATA
 * ============================================================ */

// Read transaction records from the file into the array.


int loadTransactions(Transaction txns[], int maxCount)
{
    FILE *fp = fopen(TRANSACTION_FILE, "r");
    int count = 0;
    int i;

    if (fp == NULL)
    {
        printf("Error: There was a problem loading transaction records. Please check the file and try again.\n");
        return 0;
    }

    while (count < maxCount)
    {
        Transaction *t = &txns[count];

        // Read the transaction details at the beginning of the record.
        if (fscanf(fp, " %11[^|]|%10[^|]|%8[^|]|%d|%19[^|]|%d|",
                   t->transactionID, t->txnDate, t->txnTime,
                   &t->counterNo, t->cashierUsername, &t->itemCount) != 6)
        {
            if (!feof(fp))
            {
                printf("Error: There was a problem loading transaction records. Please check the file and try again.\n");
                fclose(fp);
                return 0;
            }
            break;
        }

        if (t->itemCount < 0 || t->itemCount > MAX_ITEMS)
        {
            printf("Error: There was a problem loading transaction records. Please check the file and try again.\n");
            fclose(fp);
            return 0;
        }

        // Read the details of each item in the transaction
        int ok = 1;
        for (i = 0; i < t->itemCount; i++)
        {
            ReceiptItem *it = &t->items[i];

            if (fscanf(fp, "%9[^|]|%49[^|]|%d|%f|%d|%d|",
                       it->productCode, it->description, &it->quantity,
                       &it->weight, &it->unitPriceSen, &it->totalSen) != 6)
            {
                ok = 0;
                break;
            }
        }

        if (!ok)
        {
            printf("Error: There was a problem loading transaction records. Please check the file and try again.\n");
            fclose(fp);
            return 0;
        }

        if (fscanf(fp, " %d", &t->grandTotalSen) != 1)
        {
            printf("Error: There was a problem loading transaction records. Please check the file and try again.\n");
            fclose(fp);
            return 0;
        }

        count++;
    }

    fclose(fp);
    return count;
}


/* ============================================================
 * CALCULATION AND SORTING FUNCTIONS
 * ============================================================ */

// Calculate the total revenue from all transactions
int calculateTotalRevenue(const Transaction txns[], int count)
{
    int total = 0;
    int i;

    for (i = 0; i < count; i++)
        // add transaction's grand total to total revenue
        total += txns[i].grandTotalSen;

    return total;
}

// Return the number of transactions
int calculateTotalTransactions(const Transaction txns[], int count)
{
    (void)txns;
    return count;
}

// Calculate the total quantity of products sold
int calculateTotalProductsSold(const Transaction txns[], int count)
{
    int total = 0;
    int i, j;

    for (i = 0; i < count; i++)                 // each transactions
        for (j = 0; j < txns[i].itemCount; j++) // each item
            total += txns[i].items[j].quantity;

    return total;
}

// Sort products by quantity sold, from highest to lowest, using bubble sort
void sortTopProducts(ProductSales list[], int count)
{
    int i, j;
    ProductSales temp;

    for (i = 0; i < count - 1; i++) // num of sorting rounds
    {
        for (j = 0; j < count - 1 - i; j++) // compare to next product
        {
            // compare the total quantity sold of the product
            if (list[j].totalQuantity < list[j + 1].totalQuantity)
            {
                temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }
}

/* ============================================================
 * SALES REPORTS
 * ============================================================ */

// Generate a sales summary for a selected date
void generateDailyReport(void)
{
    char date[DATE_LEN];
    int total, n = 0;
    int i;

    askForDate("Enter date (YYYY-MM-DD) or press Enter for today: ", date);

    total = loadTransactions(allTransactions, MAX_TRANSACTIONS);

    // Go through all loaded transactions
    for (i = 0; i < total; i++)
    {
        if (strcmp(allTransactions[i].txnDate, date) == 0)
        {
            selected[n] = allTransactions[i];
            n++;
        }
    }

    printf("\n===== Daily Sales Report: %s =====\n", date);
    printSummary(selected, n);
}

// Generate a sales summary from Monday to Sunday of a selected week
void generateWeeklyReport(void)
{
    char date[DATE_LEN], start[DATE_LEN], end[DATE_LEN];
    int total, n = 0;
    int i;

    askForDate("Enter any date in the week (YYYY-MM-DD) or press Enter for today: ", date);
    getWeekRange(date, start, end); // calculate date of Mon and Sunday

    total = loadTransactions(allTransactions, MAX_TRANSACTIONS);

    for (i = 0; i < total; i++)
    {
        // Check whether the transaction date is between Monday and Sunday
        // >= 0 means the transaction date is the same as or after the start date
        // <= 0 means the transaction date is the same as or before the end date
        if (strcmp(allTransactions[i].txnDate, start) >= 0 &&
            strcmp(allTransactions[i].txnDate, end) <= 0)
        {
            selected[n] = allTransactions[i];
            n++;
        }
    }

    printf("\n===== Weekly Sales Report: %s (Mon) to %s (Sun) =====\n", start, end);
    printSummary(selected, n);
}

void generateMonthlyReport(void)
{
    char prefix[DATE_LEN]; // Store the selected year and month, e.g. "2026-11"
    int year, month;
    int total, n = 0;
    int i;

    year = readInt("Enter year (e.g. 2026): ", 2000, 2100);
    month = readInt("Enter month (1-12): ", 1, 12);
    sprintf(prefix, "%04d-%02d", year, month);

    total = loadTransactions(allTransactions, MAX_TRANSACTIONS);

    for (i = 0; i < total; i++)
    {
        // Compare the first 7 characters of the transaction date with the selected year and month, year-month have 7 characters
        if (strncmp(allTransactions[i].txnDate, prefix, 7) == 0)
        {
            selected[n] = allTransactions[i];
            n++;
        }
    }

    printf("\n===== Monthly Sales Report: %s =====\n", prefix);
    printSummary(selected, n);
}

// Generate report based on different checkout counters
void generateCounterReport(void)
{
    char date[50]; /* An empty date means that all dates are included. */
    char money[MONEY_LEN];
    int total, maxCounter = 0;
    int counter, i;

    while (1)
    {
        readLine("Enter date (YYYY-MM-DD) or press Enter for ALL dates: ", date, sizeof(date));
        if (date[0] == '\0' || isValidDate(date))
            break;
        printf("Invalid date. Please use the format YYYY-MM-DD.\n");
    }

    total = loadTransactions(allTransactions, MAX_TRANSACTIONS);

    // Find the highest counter number in the transaction records
    for (i = 0; i < total; i++)
        if (allTransactions[i].counterNo > maxCounter)
            maxCounter = allTransactions[i].counterNo;

    if (date[0] == '\0')
        printf("\n===== Counter Report: All Dates =====\n");
    else
        printf("\n===== Counter Report: %s =====\n", date);

    // Display the transactions for each counter
    for (counter = 1; counter <= maxCounter; counter++)
    {
        int n = 0;   // Count the transactions for the current counter
        int sum = 0; // Store the total revenue for the current counter in sen

        printf("\n--- Counter %d ---\n", counter);
        printf("%-10s %-11s %-9s %-12s %10s\n",
               "ID", "Date", "Time", "Cashier", "Total(RM)");

        for (i = 0; i < total; i++)
        {
            Transaction *t = &allTransactions[i];

            // Skip the transaction if its counter number does not match
            if (t->counterNo != counter)
                continue;
            // If a date was selected, skip transactions from other dates
            if (date[0] != '\0' && strcmp(t->txnDate, date) != 0)
                continue;

            formatMoney(t->grandTotalSen, money);
            printf("%-10s %-11s %-9s %-12s %10s\n",
                   t->transactionID, t->txnDate, t->txnTime,
                   t->cashierUsername, money);

            // Add the transaction amount to counter's revenue
            sum += t->grandTotalSen;
            n++;
        }

        if (n == 0)
        {
            printf("No transactions.\n");
        }
        else
        {
            formatMoney(sum, money);
            printf("Subtotal: %d transaction(s), RM %s\n", n, money);
        }
    }

    if (maxCounter == 0)
        printf("No transactions found.\n");
}

void generateTopProductsReport(void)
{
    ProductSales list[MAX_PRODUCTS];
    char money[MONEY_LEN];
    int total, n = 0;
    int i, j, k;
    int found, showCount;

    total = loadTransactions(allTransactions, MAX_TRANSACTIONS);

    for (i = 0; i < total; i++)
    {
        for (j = 0; j < allTransactions[i].itemCount; j++) // Go through each item
        {
            ReceiptItem *it = &allTransactions[i].items[j];

            found = -1; // Assume the product has not been found in the list
            for (k = 0; k < n; k++)
            {
                // Search for the product code in the list
                if (strcmp(list[k].code, it->productCode) == 0)
                {
                    found = k;
                    break;
                }
            }

            if (found >= 0)
            {
                // Add the current item's quantity to the existing product's total quantity
                list[found].totalQuantity += it->quantity;
                // Add the current item's weight to the existing product's total weight
                list[found].totalWeight += it->weight;
                list[found].totalRevenueSen += it->totalSen;
            }
            else if (n < MAX_PRODUCTS) // Add a new product record if not found
            {
                strcpy(list[n].code, it->productCode);
                strcpy(list[n].description, it->description);
                list[n].totalQuantity = it->quantity;
                list[n].totalWeight = it->weight;
                list[n].totalRevenueSen = it->totalSen;
                n++;
            }
        }
    }

    printf("\n===== Top-Selling Products =====\n");

    if (n == 0)
    {
        printf("No sales data found.\n");
        return;
    }

    sortTopProducts(list, n);

    // Display up to five products
    showCount = (n < 5) ? n : 5;
    printf("%-5s %-8s %-20s %8s %12s %12s\n",
           "Rank", "Code", "Description", "Qty Sold", "Weight(kg)", "Revenue(RM)");

    // Display the sorted products and their sales information
    for (i = 0; i < showCount; i++)
    {
        formatMoney(list[i].totalRevenueSen, money);
        printf("%-5d %-8s %-20s %8d %12.2f %12s\n",
               i + 1, list[i].code, list[i].description,
               list[i].totalQuantity, list[i].totalWeight, money);
    }
}