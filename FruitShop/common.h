/* ============================================================
 * common.h  -  SHARED HEADER (all members include this file)
 * Fruit Shop Sales Management System
 *
 * RULE: Treat this file as "frozen". If you must change a struct
 * or a function signature, tell the whole team first, because
 * everybody's code depends on it. Changing it silently is the
 * #1 cause of integration problems.
 *
 * DATA FORMAT RULES (all .txt files)
 *  - One record per line, fields separated by the pipe character |
 *  - So NO field (name, description, ...) may contain a '|'
 *  - Money is stored as an INTEGER number of sen (RM 2.50 = 250)
 *    so we never have floating-point rounding problems.
 * ============================================================ */
#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <string.h>

/* ---------------- File paths ---------------- */
#define STAFF_FILE        "staff.txt"
#define PRODUCT_FILE      "products.txt"
#define TRANSACTION_FILE  "transactions.txt"
#define RECEIPT_FOLDER    "Receipts"      /* receipts are saved as Receipts/TXN_0001.txt */

/* ---------------- Size limits (fixed arrays, no malloc) ---------------- */
#define USER_LEN          20     /* username / password, including '\0' */
#define PASS_LEN          20
#define NAME_LEN          50     /* full name / product description     */
#define CODE_LEN          10     /* product code e.g. "F001"            */
#define ID_LEN            12     /* transaction ID e.g. "TXN_0001"      */
#define DATE_LEN          11     /* "YYYY-MM-DD"                        */
#define TIME_LEN          9      /* "HH:MM:SS"                          */
#define MONEY_LEN         16     /* text such as "12.50"                */

#define MAX_STAFF         50
#define MAX_PRODUCTS      100
#define MAX_ITEMS         20     /* max different items in ONE transaction */
#define MAX_TRANSACTIONS  500
#define MAX_LOGIN_ATTEMPTS 3

/* ---------------- Staff roles ---------------- */
#define ROLE_MANAGER      1      /* Store Manager            */
#define ROLE_ASSISTANT    2      /* Assistant Store Manager  */
#define ROLE_CASHIER      3      /* Cashier                  */

/* ============================================================
 * STRUCTS
 * ============================================================ */

/* One staff member.   staff.txt line:  role|username|password|counterNo|fullName */
typedef struct {
    int  role;                   /* ROLE_MANAGER / ROLE_ASSISTANT / ROLE_CASHIER */
    char username[USER_LEN];
    char password[PASS_LEN];
    int  counterNo;              /* cashier's counter number (1,2,3...). 0 for managers */
    char fullName[NAME_LEN];
} Staff;

/* One product. products.txt line: code|description|priceSen */
typedef struct
{
    char code[CODE_LEN];
    char description[NAME_LEN];
    int priceSen; /* price in sen per kg or per unit */
    int isWeightBased; // 1 = by kg, 0 = by box/unit
} Product;

/* One line on a receipt (one product bought in a transaction) */
typedef struct
{
    char productCode[CODE_LEN];
    char description[NAME_LEN];
    int quantity;     /* number of purchases */
    float weight;     /* total weight purchased in kg */
    int unitPriceSen; /* price per kg or per unit */
    int totalSen;     /* final item total in sen */
} ReceiptItem;

/* One complete customer transaction (one checkout) */
typedef struct {
    char        transactionID[ID_LEN];       /* "TXN_0001"           */
    char        txnDate[DATE_LEN];           /* "2026-11-22"         */
    char        txnTime[TIME_LEN];           /* "14:30:05"           */
    int         counterNo;                   /* cashier's counter    */
    char        cashierUsername[USER_LEN];
    int         itemCount;                   /* how many items[] are used */
    ReceiptItem items[MAX_ITEMS];
    int         grandTotalSen;               /* sum of all item totals */
} Transaction;

/* Helper struct for the "top products" report (used by Member 3). */
typedef struct
{
    char code[CODE_LEN];
    char description[NAME_LEN];
    int totalQuantity;   /* total number of purchases */
    float totalWeight;   /* total weight sold in kg */
    int totalRevenueSen; /* total money earned from product */
} ProductSales;

/* ============================================================
 * SHARED UTILITIES  -  utils.c   (fully implemented)
 * ============================================================ */
int  validateMenuChoice(int choice, int min, int max);   /* 1 if min<=choice<=max, else 0 */
int  validatePositiveNumber(int number);                 /* 1 if number > 0, else 0       */
void getCurrentDate(char *dateStr);                      /* writes "YYYY-MM-DD" (>= DATE_LEN chars) */
void getCurrentTime(char *timeStr);                      /* writes "HH:MM:SS"   (>= TIME_LEN chars) */
int  checkFileExists(const char *filename);              /* 1 if file can be opened, else 0 */
void clearInputBuffer(void);                             /* throws away the rest of the input line */

/* Extra helpers (bonus, make input handling much safer) */
int  readInt(const char *prompt, int min, int max);      /* keeps asking until a whole number in [min,max] is typed */
void readLine(const char *prompt, char *buffer, int size);/* reads a whole line (spaces allowed), removes '\n' */
void formatMoney(int sen, char *buffer);                 /* 250 -> "2.50"  (buffer >= MONEY_LEN) */

/* ============================================================
 * MODULE A  -  Member 1  -  staff.c and main.c
 * ============================================================ */
/* staff.c */
int  loadStaffData(Staff staffList[], int maxCount);          /* returns number of staff loaded */
void saveStaffData(const Staff staffList[], int count);
int  login(const Staff staffList[], int count, Staff *loggedIn);  /* 1 = success, loggedIn filled in */
void registerAssistantManager(Staff staffList[], int *count);
void registerCashier(Staff staffList[], int *count);
/* main.c */
void displayManagerMenu(Staff staffList[], int *count, const Staff *user);
void displayAssistantMenu(Staff staffList[], int *count, const Staff *user);
void displayCashierMenu(const Staff *user);

/* ============================================================
 * MODULE B  -  Member 2  -  product.c
 * ============================================================ */
int  loadProducts(Product products[], int maxCount);          /* returns number of products loaded */
void saveProducts(const Product products[], int count);
void displayProducts(const Product products[], int count);
int  searchProduct(const Product products[], int count, const char *code);  /* returns index, or -1 if not found */
void addProduct(Product products[], int *count);              /* optional extension */
void updateProduct(Product products[], int count);            /* optional extension */

/* ============================================================
 * MODULE C  -  Member 2  -  sales.c
 * ============================================================ */
void createTransaction(const Staff *cashier);                 /* full checkout for the logged-in cashier */
int  enterProduct(const Product products[], int productCount, Transaction *txn);  /* 1 = item added, 0 = finished/cancelled */
int  validateProduct(const Product products[], int productCount, const char *code); /* 1 if code exists, else 0 */
int  calculateItemTotal(int quantity, int unitPriceSen);
int calculateWeightTotal(float weight, int pricePerKgSen);
int  calculateGrandTotal(const Transaction *txn);
void generateTransactionID(char *idBuffer);                   /* writes e.g. "TXN_0004" (>= ID_LEN chars) */
void displayReceipt(const Transaction *txn);
void saveReceipt(const Transaction *txn);                     /* writes Receipts/<ID>.txt */
void saveTransaction(const Transaction *txn);                 /* APPENDS one line to transactions.txt */

/* ============================================================
 * MODULE D  -  Member 3  -  report.c
 * ============================================================ */
int  loadTransactions(Transaction txns[], int maxCount);      /* returns number of transactions loaded */
void generateDailyReport(void);                               /* each report asks for its own date input */
void generateWeeklyReport(void);
void generateMonthlyReport(void);
void generateCounterReport(void);
void generateTopProductsReport(void);
int  calculateTotalRevenue(const Transaction txns[], int count);        /* in sen */
int  calculateTotalTransactions(const Transaction txns[], int count);
int  calculateTotalProductsSold(const Transaction txns[], int count);   /* total quantity */
float calculateTotalWeightSold(const Transaction txns[], int count);
void sortTopProducts(ProductSales list[], int count);                   /* highest quantity first */

#endif
