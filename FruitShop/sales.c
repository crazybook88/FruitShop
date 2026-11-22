/* ============================================================
 * sales.c  -  MODULE C (Member 2): checkout, receipts, transactions
 *
 * STATUS: SKELETON. Everything compiles; each function is a stub.
 * Replace each stub body with the real code, then delete the
 * "STUB" lines and the (void) lines.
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
 * Write it with several fprintf calls (header, then a loop over items,
 * then the grand total and "\n"). Member 3 reads it back with fscanf.
 * Descriptions must not contain '|'.
 *
 * ---------- FILE FORMAT 2: Receipts/TXN_xxxx.txt (readable receipt) ----------
 * One file per transaction, named after the ID: "Receipts/TXN_0001.txt"
 * (build the name with sprintf(path, "%s/%s.txt", RECEIPT_FOLDER, txn->transactionID)).
 * The folder is created by main.c at start-up. Same text as displayReceipt():
 *
 *   ==============================================
 *               FRUIT SHOP RECEIPT
 *   ==============================================
 *   Transaction ID : TXN_0001
 *   Date           : 2026-11-20
 *   Time           : 09:15:30
 *   Counter No     : 1
 *   Cashier        : cashier1
 *   ----------------------------------------------
 *   Code   Description        Qty   Unit    Total
 *   F001   Apple                3   2.50     7.50
 *   F002   Banana               2   1.20     2.40
 *   ----------------------------------------------
 *   GRAND TOTAL (RM)                         9.90
 *   ==============================================
 *           Thank you for shopping with us!
 *
 * (See Receipts/TXN_0001.txt in the project folder for a sample.)
 * Tip: write ONE helper that prints the receipt to any FILE*; call it
 * with stdout for displayReceipt() and with fp for saveReceipt().
 *
 * Remember: money is INTEGER sen. Use formatMoney() when printing.
 * ============================================================ */
#include "common.h"

/* TODO: Run one complete customer checkout.
 *  INPUT : cashier = the logged-in cashier (use cashier->counterNo and cashier->username)
 *  STEPS :
 *   1. Declare a Transaction txn; set itemCount = 0, grandTotalSen = 0.
 *   2. Call loadProducts(products, MAX_PRODUCTS) (see product.c).
 *   3. Fill txn.counterNo, txn.cashierUsername, txn.txnDate (getCurrentDate),
 *      txn.txnTime (getCurrentTime).
 *   4. Loop: while (txn.itemCount < MAX_ITEMS && enterProduct(...) == 1) { }
 *   5. If itemCount == 0, print "No items. Transaction cancelled." and return.
 *   6. txn.grandTotalSen = calculateGrandTotal(&txn);
 *   7. generateTransactionID(txn.transactionID);
 *   8. displayReceipt(&txn); saveReceipt(&txn); saveTransaction(&txn);
 */
void createTransaction(const Staff *cashier)
{
    /* ---- STUB ---- */
    printf("[STUB] createTransaction() not implemented yet. (Cashier: %s, Counter %d)\n",
           cashier->username, cashier->counterNo);
}

/* TODO: Ask for ONE product code + quantity and add it to txn->items[].
 *  INPUT : products[]/productCount (from loadProducts), txn = transaction being built
 *  OUTPUT: returns 1 if an item was added (keep asking for more),
 *          returns 0 when the cashier is finished (e.g. types "0" or "DONE").
 *  STEPS : readLine("Enter product code (0 to finish): ", ...) -> if finished return 0
 *          -> validateProduct() (print "Invalid product code" and ask again if 0)
 *          -> readInt("Quantity: ", 1, 999)  (quantity must be positive)
 *          -> fill txn->items[txn->itemCount] (code, description, quantity,
 *             unitPriceSen, totalSen = calculateItemTotal(...)) -> itemCount++ -> return 1.
 *  Optional: if the same code is entered twice, add to the existing line instead.
 */
int enterProduct(const Product products[], int productCount, Transaction *txn)
{
    (void)products; (void)productCount; (void)txn;
    return 0;                             /* STUB: finished immediately */
}

/* TODO: Check that the product code exists.
 *  OUTPUT: 1 if it exists, 0 if not. (Simply use searchProduct() from product.c.)
 */
int validateProduct(const Product products[], int productCount, const char *code)
{
    (void)products; (void)productCount; (void)code;
    return 0;                             /* STUB */
}

/* TODO: Return quantity * unitPriceSen (an integer number of sen). */
int calculateItemTotal(int quantity, int unitPriceSen)
{
    (void)quantity; (void)unitPriceSen;
    return 0;                             /* STUB */
}

/* TODO: Return the sum of totalSen for txn->items[0 .. itemCount-1]. */
int calculateGrandTotal(const Transaction *txn)
{
    (void)txn;
    return 0;                             /* STUB */
}

/* TODO: Create a unique ID like "TXN_0001", "TXN_0002", ... that stays
 *       unique after the program restarts.
 *  OUTPUT: writes the ID into idBuffer (at least ID_LEN chars).
 *  IDEA  : read transactions.txt (use loadTransactions() from report.c, or
 *          scan the file yourself), find the LARGEST number after "TXN_"
 *          (sscanf(id, "TXN_%d", &n)), then use largest + 1.
 *          If the file is missing/empty, start at 1.
 *          Build the text with sprintf(idBuffer, "TXN_%04d", number);
 */
void generateTransactionID(char *idBuffer)
{
    /* ---- STUB ---- */
    strcpy(idBuffer, "TXN_0000");
}

/* TODO: Print the receipt on screen (format in the comment at the top of this file).
 *  Must show: every product, quantity, unit price, line total and grand total. */
void displayReceipt(const Transaction *txn)
{
    (void)txn;
    printf("[STUB] displayReceipt() not implemented yet.\n");
}

/* TODO: Save the readable receipt to Receipts/<transactionID>.txt (mode "w").
 *  If fopen returns NULL, print an error (is the Receipts folder there?). */
void saveReceipt(const Transaction *txn)
{
    (void)txn;
    printf("[STUB] saveReceipt() not implemented yet.\n");
}

/* TODO: APPEND one line to transactions.txt (format at the top of this file).
 *  MUST use fopen(TRANSACTION_FILE, "a") so old records are never erased. */
void saveTransaction(const Transaction *txn)
{
    (void)txn;
    printf("[STUB] saveTransaction() not implemented yet.\n");
}
