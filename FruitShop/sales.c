/* ============================================================
 * sales.c  -  MODULE C (Member 2): checkout, receipts, transactions
 *
 * ---------- FILE FORMAT 1: transactions.txt (for reports) ----------
 * ONE LINE PER TRANSACTION, fields split by |. APPEND with fopen(...,"a").
 *
 *   id|date|time|counterNo|cashierUsername|itemCount| then for EACH item:
 *       code|description|quantity|weight|unitPriceSen|totalSen|   ... and finally grandTotalSen
 *
 *   quantity    = number of units bought (unit-based product)
 *                 OR number of times the product was entered (weight-based product)
 *   weight      = total kg with 2 decimals (e.g. 3.00). Always 0.00 for unit-based products.
 *   unitPriceSen= price per unit (unit-based) or price per kg (weight-based), in sen
 *   totalSen    = quantity * unitPriceSen (unit-based) or weight * unitPriceSen (weight-based)
 *
 * Example (2 items: 3.00 kg of Apple at RM 2.00/kg, and 2 units of Banana at RM 1.20):
 *   TXN_0001|2026-11-20|09:15:30|1|cashier1|2|F001|Apple|2|3.00|200|600|F002|Banana|2|0.00|120|240|840
 *
 * ---------- FILE FORMAT 2: Receipts/TXN_xxxx.txt (readable receipt) ----------
 * One file per transaction, named after the ID: "Receipts/TXN_0001.txt"
 * The folder is created by main.c at start-up.
 * Unit-based items show the quantity and the price per unit.
 * Weight-based items show the weight (kg) and the price per kg.
 *
 * Remember: money is INTEGER sen. Use formatMoney() when printing.
 * Weight is a float in kg, always rounded to 2 decimal places (0.01 kg).
 * ============================================================ */
#include "common.h"
#include <stdlib.h>

#define MAX_QUANTITY   999       /* max units (or purchases) per receipt line */
#define MAX_WEIGHT_KG  999.99    /* max total kg per receipt line             */
#define PRICE_TEXT_LEN (MONEY_LEN + 4)   /* room for "/kg" after the money text */
#define QTY_TEXT_LEN   16        /* text such as "999" or "999.99kg"      */

/* ------------------------------------------------------------
 * PRIVATE HELPERS (not in common.h, only used inside this file)
 * ------------------------------------------------------------ */

/* Rounds a weight to 2 decimal places (0.01 kg). */
static float roundWeight(double w)
{
    return (float)((long long)(w * 100.0 + 0.5)) / 100.0f;
}

/* Keeps asking until the cashier types a weight from 0.01 to 999.99 kg. */
static float readWeight(const char *prompt)
{
    char buf[32];
    char *end;
    double w;

    while (1)
    {
        readLine(prompt, buf, (int)sizeof(buf));
        w = strtod(buf, &end);

        while (*end == ' ' || *end == '\t') /* ignore spaces after the number */
        {
            end++;
        }

        if (end == buf || *end != '\0')
        {
            printf("Invalid weight. Please enter a number such as 1.5\n");
        }
        else if (!(w >= 0.01 && w <= MAX_WEIGHT_KG)) /* also rejects "nan" */
        {
            printf("Weight must be from 0.01 to %.2f kg.\n", MAX_WEIGHT_KG);
        }
        else
        {
            return roundWeight(w);
        }
    }
}

/* Prints the receipt to ANY stream:
 *   stdout -> displayReceipt()
 *   fp     -> saveReceipt()
 * so the screen and the file always look exactly the same.
 * A line with weight > 0 is a weight-based item. */
static void printReceiptToStream(FILE *fp, const Transaction *txn)
{
    char priceStr[PRICE_TEXT_LEN];   /* "2.50" or "2.00/kg" */
    char qtyStr[QTY_TEXT_LEN];       /* "3"    or "3.00kg"  */
    char totalStr[MONEY_LEN];
    char grandStr[MONEY_LEN];
    int i;

    fprintf(fp, "======================================================\n");
    fprintf(fp, "                  FRUIT SHOP RECEIPT\n");
    fprintf(fp, "======================================================\n");
    fprintf(fp, "Transaction ID : %s\n", txn->transactionID);
    fprintf(fp, "Date           : %s\n", txn->txnDate);
    fprintf(fp, "Time           : %s\n", txn->txnTime);
    fprintf(fp, "Counter No     : %d\n", txn->counterNo);
    fprintf(fp, "Cashier        : %s\n", txn->cashierUsername);
    fprintf(fp, "------------------------------------------------------\n");
    fprintf(fp, "%-6s %-18s %8s %9s %9s\n", "Code", "Description", "Qty/Wt", "Price", "Total");

    for (i = 0; i < txn->itemCount; i++)
    {
        formatMoney(txn->items[i].unitPriceSen, priceStr);
        formatMoney(txn->items[i].totalSen, totalStr);

        if (txn->items[i].weight > 0.0f)
        {
            /* weight-based: show kg and price per kg */
            sprintf(qtyStr, "%.2fkg", txn->items[i].weight);
            strcat(priceStr, "/kg");
        }
        else
        {
            /* unit-based: show quantity and price per unit */
            sprintf(qtyStr, "%d", txn->items[i].quantity);
        }

        fprintf(fp, "%-6s %-18.18s %8s %9s %9s\n",
                txn->items[i].productCode,
                txn->items[i].description,
                qtyStr,
                priceStr,
                totalStr);
    }

    formatMoney(txn->grandTotalSen, grandStr);
    fprintf(fp, "------------------------------------------------------\n");
    fprintf(fp, "%-16s%38s\n", "GRAND TOTAL (RM)", grandStr);
    fprintf(fp, "======================================================\n");
    fprintf(fp, "           Thank you for shopping with us!\n");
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
 *    Ask for ONE product code and add it to txn->items[].
 *      - unit-based product   (isWeightBased == 0): ask for quantity
 *      - weight-based product (isWeightBased == 1): ask for weight in kg
 *    quantity and weight are stored separately:
 *      - unit-based:   quantity = units,            weight = 0
 *      - weight-based: quantity = number of entries, weight = total kg
 *    Entering the same product again accumulates it, e.g.
 *      Apple 1 kg, then Apple 2 kg  ->  quantity = 2, weight = 3.00
 *    Returns 1 = keep asking, 0 = cashier finished.
 * ============================================================ */
int enterProduct(const Product products[], int productCount, Transaction *txn)
{
    char input[64]; /* bigger than CODE_LEN so long input cannot overflow */
    int index;
    int quantity = 0;
    float weight = 0.0f;
    int isWeight;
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
    isWeight = (products[index].isWeightBased == 1);

    /* Ask for weight (kg) or quantity, depending on how the product is sold */
    if (isWeight)
    {
        printf("%s is sold per kg.\n", products[index].description);
        weight = readWeight("Weight in kg: ");
    }
    else
    {
        quantity = readInt("Quantity: ", 1, MAX_QUANTITY);
    }

    /* Same code entered again -> add to the existing line */
    for (i = 0; i < txn->itemCount; i++)
    {
        if (strcmp(txn->items[i].productCode, products[index].code) == 0)
        {
            if (isWeight)
            {
                float newWeight = roundWeight((double)txn->items[i].weight + (double)weight);

                if (newWeight > MAX_WEIGHT_KG || txn->items[i].quantity >= MAX_QUANTITY)
                {
                    printf("Total weight for %s cannot exceed %.2f kg. Item not added.\n",
                           products[index].code, MAX_WEIGHT_KG);
                    return 1;
                }
                txn->items[i].quantity += 1;          /* one more purchase */
                txn->items[i].weight = newWeight;     /* total kg so far   */
                txn->items[i].totalSen = calculateWeightTotal(txn->items[i].weight,
                                                              txn->items[i].unitPriceSen);
                printf("Updated: %s x %d purchases, %.2f kg\n",
                       txn->items[i].description,
                       txn->items[i].quantity,
                       txn->items[i].weight);
            }
            else
            {
                if (txn->items[i].quantity + quantity > MAX_QUANTITY)
                {
                    printf("Total quantity for %s cannot exceed %d. Item not added.\n",
                           products[index].code, MAX_QUANTITY);
                    return 1;
                }
                txn->items[i].quantity += quantity;
                txn->items[i].totalSen = calculateItemTotal(txn->items[i].quantity,
                                                            txn->items[i].unitPriceSen);
                printf("Updated: %s x %d\n", txn->items[i].description, txn->items[i].quantity);
            }
            return 1;
        }
    }

    /* New line on the receipt */
    i = txn->itemCount;
    strncpy(txn->items[i].productCode, products[index].code, CODE_LEN - 1);
    txn->items[i].productCode[CODE_LEN - 1] = '\0';
    strncpy(txn->items[i].description, products[index].description, NAME_LEN - 1);
    txn->items[i].description[NAME_LEN - 1] = '\0';
    txn->items[i].unitPriceSen = products[index].priceSen;

    if (isWeight)
    {
        txn->items[i].quantity = quantity;      /* first purchase of this product */
        txn->items[i].weight = weight;
        txn->items[i].totalSen = calculateWeightTotal(weight, products[index].priceSen);
    }
    else
    {
        txn->items[i].quantity = quantity;
        txn->items[i].weight = 0.0f;
        txn->items[i].totalSen = calculateItemTotal(quantity, products[index].priceSen);
    }
    txn->itemCount++;

    if (isWeight)
    {
        printf("Added: %s %.2f kg\n", txn->items[i].description, txn->items[i].weight);
    }
    else
    {
        printf("Added: %s x %d\n", txn->items[i].description, txn->items[i].quantity);
    }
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
 * 4. calculateItemTotal   (unit-based products)
 * ============================================================ */
int calculateItemTotal(int quantity, int unitPriceSen)
{
    return quantity * unitPriceSen;
}

/* ============================================================
 * 4b. calculateWeightTotal   (weight-based products)
 *     weight (kg) x price per kg (sen), rounded to the nearest sen.
 *     The weight is first converted to whole hundredths of a kg
 *     (3.00 kg -> 300) so the money part uses integers only.
 * ============================================================ */
int calculateWeightTotal(float weight, int pricePerKgSen)
{
    long long hundredths = (long long)((double)weight * 100.0 + 0.5);

    return (int)((hundredths * pricePerKgSen + 50) / 100);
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

    /* each item: code|description|qty|weight|unitPriceSen|totalSen| */
    for (i = 0; i < txn->itemCount; i++)
    {
        fprintf(fp, "%s|%s|%d|%.2f|%d|%d|",
                txn->items[i].productCode,
                txn->items[i].description,
                txn->items[i].quantity,
                txn->items[i].weight,
                txn->items[i].unitPriceSen,
                txn->items[i].totalSen);
    }

    /* finally: grandTotalSen and end of line */
    fprintf(fp, "%d\n", txn->grandTotalSen);

    fclose(fp);
}