/* ============================================================
 * sales.c  -  MODULE C (Member 2): checkout, receipts, transactions
 *
 * ---------- FILE FORMAT 1: transactions.txt (for reports) ----------
 * ONE LINE PER TRANSACTION, fields split by |. APPEND with fopen(...,"a").
 *
 *   id|date|time|counterNo|cashierUsername|itemCount| then for EACH item:
 *       code|description|quantity|unitPriceSen|totalSen|   ... and finally grandTotalSen
 *
 * Example (2 items):
 *   TXN_0001|2026-11-20|09:15:30|1|cashier1|2|F001|Apple|3|250|750|F002|Banana|2|120|240|990
 *
 * ---------- FILE FORMAT 2: Receipts/TXN_xxxx.txt (readable receipt) ----------
 * One file per transaction, named after the ID: "Receipts/TXN_0001.txt"
 * The folder is created by main.c at start-up.
 *
 * Remember: money is INTEGER sen. Use formatMoney() when printing.
 * ============================================================ */
#include "common.h"

/* ------------------------------------------------------------
 * PRIVATE HELPER (not in common.h, only used inside this file)
 * Prints the receipt to ANY stream:
 *   stdout -> displayReceipt()
 *   fp     -> saveReceipt()
 * so the screen and the file always look exactly the same.
 * ------------------------------------------------------------ */
static void printReceiptToStream(FILE *fp, const Transaction *txn)
{
    char unitStr[MONEY_LEN];
    char totalStr[MONEY_LEN];
    char grandStr[MONEY_LEN];
    int i;

    fprintf(fp, "==============================================\n");
    fprintf(fp, "            FRUIT SHOP RECEIPT\n");
    fprintf(fp, "==============================================\n");
    fprintf(fp, "Transaction ID : %s\n", txn->transactionID);
    fprintf(fp, "Date           : %s\n", txn->txnDate);
    fprintf(fp, "Time           : %s\n", txn->txnTime);
    fprintf(fp, "Counter No     : %d\n", txn->counterNo);
    fprintf(fp, "Cashier        : %s\n", txn->cashierUsername);
    fprintf(fp, "----------------------------------------------\n");
    fprintf(fp, "%-6s %-18s %3s %6s %8s\n", "Code", "Description", "Qty", "Unit", "Total");

    for (i = 0; i < txn->itemCount; i++)
    {
        formatMoney(txn->items[i].unitPriceSen, unitStr);
        formatMoney(txn->items[i].totalSen, totalStr);
        fprintf(fp, "%-6s %-18.18s %3d %6s %8s\n",
                txn->items[i].productCode,
                txn->items[i].description,
                txn->items[i].quantity,
                unitStr,
                totalStr);
    }

    formatMoney(txn->grandTotalSen, grandStr);
    fprintf(fp, "----------------------------------------------\n");
    fprintf(fp, "%-16s%29s\n", "GRAND TOTAL (RM)", grandStr);
    fprintf(fp, "==============================================\n");
    fprintf(fp, "        Thank you for shopping with us!\n");
}

/* ============================================================
 * 1. createTransaction
 *    Run one complete customer checkout.
 * ============================================================ */
void createTransaction(const Staff *cashier)
{
    Product products[MAX_PRODUCTS];
    Transaction txn;
    int productCount;

    /* Step 1: start with an empty transaction */
    memset(&txn, 0, sizeof(txn));
    txn.itemCount = 0;
    txn.grandTotalSen = 0;

    /* Step 2: load the product list */
    productCount = loadProducts(products, MAX_PRODUCTS);
    if (productCount <= 0)
    {
        printf("No products available. Please check %s.\n", PRODUCT_FILE);
        return;
    }

    /* Step 3: fill in who / where / when */
    txn.counterNo = cashier->counterNo;
    strncpy(txn.cashierUsername, cashier->username, USER_LEN - 1);
    txn.cashierUsername[USER_LEN - 1] = '\0';
    getCurrentDate(txn.txnDate);
    getCurrentTime(txn.txnTime);

    /* Step 4: keep adding items until the cashier finishes (or the list is full) */
    while (txn.itemCount < MAX_ITEMS && enterProduct(products, productCount, &txn) == 1)
    {
        /* enterProduct does all the work */
    }

    if (txn.itemCount >= MAX_ITEMS)
    {
        printf("Maximum number of items (%d) reached for this transaction.\n", MAX_ITEMS);
    }

    /* Step 5: nothing bought -> cancel */
    if (txn.itemCount == 0)
    {
        printf("No items. Transaction cancelled.\n");
        return;
    }

    /* Step 6: total */
    txn.grandTotalSen = calculateGrandTotal(&txn);

    /* Step 7: unique ID */
    generateTransactionID(txn.transactionID);

    /* Step 8: show + save */
    displayReceipt(&txn);
    saveReceipt(&txn);
    saveTransaction(&txn);
}

/* ============================================================
 * 2. enterProduct
 *    Ask for ONE product code + quantity and add it to txn->items[].
 *    Returns 1 = item added (keep asking), 0 = cashier finished.
 * ============================================================ */
int enterProduct(const Product products[], int productCount, Transaction *txn)
{
    char input[64]; /* bigger than CODE_LEN so long input cannot overflow */
    int index;
    int quantity;
    int i;

    /* Keep asking until a valid code, or the cashier finishes */
    while (1)
    {
        readLine("Enter product code (0 to finish): ", input, (int)sizeof(input));

        if (strcmp(input, "0") == 0 ||
            strcmp(input, "DONE") == 0 ||
            strcmp(input, "done") == 0)
        {
            return 0; /* finished */
        }

        if (input[0] == '\0') /* empty line: ask again */
        {
            continue;
        }

        if (strlen(input) >= CODE_LEN || !validateProduct(products, productCount, input))
        {
            printf("Invalid product code. Please try again.\n");
            continue;
        }

        break; /* valid code */
    }

    index = searchProduct(products, productCount, input);
    quantity = readInt("Quantity: ", 1, 999);

    /* Optional extension: same code entered twice -> add to the existing line */
    for (i = 0; i < txn->itemCount; i++)
    {
        if (strcmp(txn->items[i].productCode, products[index].code) == 0)
        {
            if (txn->items[i].quantity + quantity > 999)
            {
                printf("Total quantity for %s cannot exceed 999. Item not added.\n",
                       products[index].code);
                return 1;
            }
            txn->items[i].quantity += quantity;
            txn->items[i].totalSen = calculateItemTotal(txn->items[i].quantity,
                                                        txn->items[i].unitPriceSen);
            printf("Updated: %s x %d\n", txn->items[i].description, txn->items[i].quantity);
            return 1;
        }
    }

    /* New line on the receipt */
    i = txn->itemCount;
    strncpy(txn->items[i].productCode, products[index].code, CODE_LEN - 1);
    txn->items[i].productCode[CODE_LEN - 1] = '\0';
    strncpy(txn->items[i].description, products[index].description, NAME_LEN - 1);
    txn->items[i].description[NAME_LEN - 1] = '\0';
    txn->items[i].quantity = quantity;
    txn->items[i].unitPriceSen = products[index].priceSen;
    txn->items[i].totalSen = calculateItemTotal(quantity, products[index].priceSen);
    txn->itemCount++;

    printf("Added: %s x %d\n", txn->items[i].description, quantity);
    return 1;
}

/* ============================================================
 * 3. validateProduct
 *    1 if the product code exists, 0 if not.
 *    (The Product struct has no stock field, so "valid" = code exists.)
 * ============================================================ */
int validateProduct(const Product products[], int productCount, const char *code)
{
    return searchProduct(products, productCount, code) != -1;
}

/* ============================================================
 * 4. calculateItemTotal
 * ============================================================ */
int calculateItemTotal(int quantity, int unitPriceSen)
{
    return quantity * unitPriceSen;
}

/* ============================================================
 * 5. calculateGrandTotal
 * ============================================================ */
int calculateGrandTotal(const Transaction *txn)
{
    int total = 0;
    int i;

    for (i = 0; i < txn->itemCount; i++)
    {
        total += txn->items[i].totalSen;
    }
    return total;
}

/* ============================================================
 * 6. generateTransactionID
 *    Reads transactions.txt, finds the LARGEST TXN_ number, uses +1.
 *    Missing/empty file -> TXN_0001.  Survives program restarts.
 * ============================================================ */
void generateTransactionID(char *idBuffer)
{
    FILE *fp;
    char line[4096];
    int largest = 0;
    int n;

    fp = fopen(TRANSACTION_FILE, "r");
    if (fp != NULL)
    {
        while (fgets(line, sizeof(line), fp) != NULL)
        {
            /* If the line was longer than the buffer, throw away the rest of it */
            if (strchr(line, '\n') == NULL && !feof(fp))
            {
                int ch;
                while ((ch = fgetc(fp)) != '\n' && ch != EOF)
                {
                    /* skip */
                }
            }

            if (sscanf(line, "TXN_%d", &n) == 1 && n > largest)
            {
                largest = n;
            }
        }
        fclose(fp);
    }

    sprintf(idBuffer, "TXN_%04d", largest + 1);
}

/* ============================================================
 * 7. displayReceipt  (screen)
 * ============================================================ */
void displayReceipt(const Transaction *txn)
{
    printf("\n");
    printReceiptToStream(stdout, txn);
    printf("\n");
}

/* ============================================================
 * 8. saveReceipt  ->  Receipts/<transactionID>.txt  (mode "w")
 * ============================================================ */
void saveReceipt(const Transaction *txn)
{
    char path[100];
    FILE *fp;

    sprintf(path, "%s/%s.txt", RECEIPT_FOLDER, txn->transactionID);

    fp = fopen(path, "w");
    if (fp == NULL)
    {
        printf("Error: cannot create receipt file '%s'. Does the %s folder exist?\n",
               path, RECEIPT_FOLDER);
        return;
    }

    printReceiptToStream(fp, txn);
    fclose(fp);
}

/* ============================================================
 * 9. saveTransaction  ->  APPEND one line to transactions.txt
 *    MUST be "a" (append). Never "w", or old records are erased.
 * ============================================================ */
void saveTransaction(const Transaction *txn)
{
    FILE *fp;
    int i;

    fp = fopen(TRANSACTION_FILE, "a");
    if (fp == NULL)
    {
        printf("Error: cannot open %s for appending.\n", TRANSACTION_FILE);
        return;
    }

    /* header: id|date|time|counterNo|cashier|itemCount| */
    fprintf(fp, "%s|%s|%s|%d|%s|%d|",
            txn->transactionID,
            txn->txnDate,
            txn->txnTime,
            txn->counterNo,
            txn->cashierUsername,
            txn->itemCount);

    /* each item: code|description|qty|unitPriceSen|totalSen| */
    for (i = 0; i < txn->itemCount; i++)
    {
        fprintf(fp, "%s|%s|%d|%d|%d|",
                txn->items[i].productCode,
                txn->items[i].description,
                txn->items[i].quantity,
                txn->items[i].unitPriceSen,
                txn->items[i].totalSen);
    }

    /* finally: grandTotalSen and end of line */
    fprintf(fp, "%d\n", txn->grandTotalSen);

    fclose(fp);
}