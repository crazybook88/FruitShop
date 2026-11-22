/* ============================================================
 * report.c  -  MODULE D (Member 3): sales reporting and analysis
 *
 * STATUS: SKELETON. Everything compiles; each function is a stub that
 * prints dummy numbers. Replace each stub with the real code, then
 * delete the "STUB" lines and the (void) lines.
 *
 * transactions.txt format (written by Member 2's saveTransaction()):
 * ONE LINE PER TRANSACTION, fields split by |
 *
 *   id|date|time|counterNo|cashierUsername|itemCount| then for EACH item:
 *       code|description|quantity|unitPriceSen|totalSen|   ... and finally grandTotalSen
 *
 * Example (2 items):
 *   TXN_0001|2026-11-20|09:15:30|1|cashier1|2|F001|Apple|3|250|750|F002|Banana|2|120|240|990
 *
 * How to read ONE transaction `t` with fscanf (hint):
 *   fscanf(fp, " %11[^|]|%10[^|]|%8[^|]|%d|%19[^|]|%d|",
 *          t.transactionID, t.txnDate, t.txnTime, &t.counterNo,
 *          t.cashierUsername, &t.itemCount)  == 6
 *   then loop i from 0 to itemCount-1:
 *   fscanf(fp, "%9[^|]|%49[^|]|%d|%d|%d|",
 *          it.productCode, it.description, &it.quantity,
 *          &it.unitPriceSen, &it.totalSen) == 5
 *   finally: fscanf(fp, "%d", &t.grandTotalSen)
 * (Check itemCount <= MAX_ITEMS before filling the array.)
 * See loadStaffData() in staff.c for a finished example of the pattern.
 *
 * Dates are text "YYYY-MM-DD". Because of this format:
 *   - same day    -> strcmp(t.txnDate, wantedDate) == 0
 *   - same month  -> strncmp(t.txnDate, "2026-11", 7) == 0
 *   - a week range (Monday..Sunday) -> compare dates as text with
 *     strcmp(date, start) >= 0 && strcmp(date, end) <= 0 (works because
 *     the format is year-month-day). Work out `end` from `start` with
 *     struct tm + mktime(), or ask the user for both dates.
 * Reports must use the TRANSACTION date, not today's date.
 * Money is INTEGER sen: use formatMoney() when printing.
 * ============================================================ */
#include "common.h"

/* Big array lives here (file level, "static") instead of inside a function,
 * so it does not overflow the stack. All reports can share it. */
static Transaction allTransactions[MAX_TRANSACTIONS];

/* TODO: Read transactions.txt into txns[] (at most maxCount).
 *  OUTPUT: number of transactions loaded; 0 if the file is missing or empty.
 *  If the file is missing, just return 0 (no crash, no error spam).
 */
int loadTransactions(Transaction txns[], int maxCount)
{
    (void)txns; (void)maxCount;
    (void)allTransactions;                /* STUB: silences "unused variable" warning; remove later */
    return 0;                             /* STUB: no data */
}

/* TODO: Daily summary report.
 *  Ask the user for a date ("YYYY-MM-DD") or let them press a key for today
 *  (getCurrentDate). Load all transactions with loadTransactions(allTransactions, MAX_TRANSACTIONS),
 *  keep only those on that date, then print:
 *    Total transactions, total products sold (quantity), total revenue (RM).
 *  Tip: copy the matching transactions into a second array, then reuse
 *  calculateTotalRevenue() / calculateTotalTransactions() / calculateTotalProductsSold().
 */
void generateDailyReport(void)
{
    /* ---- STUB: dummy output ---- */
    printf("\n[STUB] Daily Sales Report (dummy data)\n");
    printf("Transactions: 3 | Products sold: 12 | Revenue: RM 53.20\n");
}

/* TODO: Weekly summary report (week = Monday to Sunday, define it clearly).
 *  Same idea as the daily report but for a 7-day date range.
 */
void generateWeeklyReport(void)
{
    /* ---- STUB: dummy output ---- */
    printf("\n[STUB] Weekly Sales Report (dummy data)\n");
    printf("Transactions: 20 | Products sold: 85 | Revenue: RM 410.50\n");
}

/* TODO: Monthly summary report.
 *  Ask for year and month (or "YYYY-MM"); match with strncmp(t.txnDate, "YYYY-MM", 7).
 */
void generateMonthlyReport(void)
{
    /* ---- STUB: dummy output ---- */
    printf("\n[STUB] Monthly Sales Report (dummy data)\n");
    printf("Transactions: 90 | Products sold: 400 | Revenue: RM 1980.00\n");
}

/* TODO: Transactions grouped by cashier counter.
 *  For each counter number (1,2,3...) print its transactions (ID, date, time,
 *  cashier, total) and a subtotal. Option: ask for a date first, or show all.
 */
void generateCounterReport(void)
{
    /* ---- STUB: dummy output ---- */
    printf("\n[STUB] Counter Report (dummy data)\n");
    printf("Counter 1: 2 transactions, RM 35.00\n");
    printf("Counter 2: 1 transaction,  RM 18.00\n");
}

/* TODO: Highest-selling products report.
 *  1. Load all transactions.
 *  2. Build a ProductSales list: for each item sold, find its productCode in
 *     the list; if found add quantity/totalSen, otherwise add a new entry.
 *     (Make a local array: ProductSales list[MAX_PRODUCTS]; int n = 0;)
 *  3. sortTopProducts(list, n);
 *  4. Print the top 5 (or all): rank, code, description, quantity, revenue.
 */
void generateTopProductsReport(void)
{
    /* ---- STUB: dummy output ---- */
    printf("\n[STUB] Top-Selling Products (dummy data)\n");
    printf("1. F001 Apple      - 30 sold\n");
    printf("2. F003 Orange     - 22 sold\n");
    printf("3. F002 Banana     - 15 sold\n");
}

/* TODO: Return the sum of grandTotalSen of all transactions (in sen). */
int calculateTotalRevenue(const Transaction txns[], int count)
{
    (void)txns; (void)count;
    return 0;                             /* STUB */
}

/* TODO: Return how many transactions there are (simply count, if no filtering). */
int calculateTotalTransactions(const Transaction txns[], int count)
{
    (void)txns;
    return count;                         /* STUB (already correct for the simple case) */
}

/* TODO: Return the total quantity of all items in all transactions
 *       (loop over transactions, then over txns[i].items[0..itemCount-1]). */
int calculateTotalProductsSold(const Transaction txns[], int count)
{
    (void)txns; (void)count;
    return 0;                             /* STUB */
}

/* TODO: Sort list[] so the product with the HIGHEST totalQuantity comes first.
 *  Use bubble sort (two nested for loops and a temporary ProductSales variable
 *  to swap). Beginner-friendly and easy to explain in the demo.
 */
void sortTopProducts(ProductSales list[], int count)
{
    (void)list; (void)count;              /* STUB: does nothing */
}
