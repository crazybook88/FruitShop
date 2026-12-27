/* ============================================================
 * main.c  -  MODULE A (Member 1): program start + role menus
 *
 * Flow:  main menu -> login() -> role menu -> (logout) -> main menu
 *
 * Each role only sees the functions the project description allows:
 *   Store Manager     : register assistant managers, weekly/monthly
 *                       reports, top-selling products report
 *   Assistant Manager : register cashiers, daily report,
 *                       transactions by cashier counter
 *   Cashier           : checkout (enter products, receipt), view products
 * ============================================================ */
#include <stdlib.h>      /* system() */
#include "common.h"

/* Makes sure the Receipts folder exists. Standard C cannot create folders,
 * so we ask the operating system to do it. Safe to call many times. */
static void createReceiptsFolder(void)
{
#ifdef _WIN32
    system("if not exist Receipts mkdir Receipts");   /* Windows */
#else
    system("mkdir -p Receipts");                      /* Linux / macOS */
#endif
}

/* ---------------- Role menus ---------------- */


void displayManagerMenu(Staff staffList[], int *count, const Staff *user)
{
    Product products[MAX_PRODUCTS];
    int productCount;
    int choice;

    /* Load existing products from products.txt */
    productCount = loadProducts(products, MAX_PRODUCTS);

    do {
        printf("\n=====================================\n");
        printf("  STORE MANAGER MENU  (%s)\n", user->fullName);
        printf("=====================================\n");
        printf("1. Register Assistant Store Manager\n");
        printf("2. View Weekly Summary Sales Report\n");
        printf("3. View Monthly Summary Sales Report\n");
        printf("4. View Top-Selling Products Report\n");
        printf("5. Add New Product\n");
        printf("6. Update Existing Product\n");
        printf("0. Logout\n");

        choice = readInt("Enter choice: ", 0, 6);

        switch (choice) {
            case 1:
                registerAssistantManager(staffList, count);
                break;

            case 2:
                generateWeeklyReport();
                break;

            case 3:
                generateMonthlyReport();
                break;

            case 4:
                generateTopProductsReport();
                break;

            case 5:
                addProduct(products, &productCount);
                break;

            case 6:
                updateProduct(products, productCount);
                break;

            case 0:
                printf("Logging out...\n");
                break;
        }

    } while (choice != 0);
}

void displayAssistantMenu(Staff staffList[], int *count, const Staff *user)
{
    int choice;

    do {
        printf("\n=====================================\n");
        printf("  ASSISTANT STORE MANAGER MENU  (%s)\n", user->fullName);
        printf("=====================================\n");
        printf("1. Register Cashier\n");
        printf("2. View Daily Summary Sales Report\n");
        printf("3. View Transaction Report by Cashier Counter\n");
        printf("0. Logout\n");
        choice = readInt("Enter choice: ", 0, 3);

        switch (choice) {
            case 1: registerCashier(staffList, count);  break;
            case 2: generateDailyReport();              break;    /* Member 3 */
            case 3: generateCounterReport();            break;    /* Member 3 */
            case 0: printf("Logging out...\n");         break;
        }
    } while (choice != 0);
}

void displayCashierMenu(const Staff *user)
{
    Product products[MAX_PRODUCTS];     /* only used for "View product list" */
    int productCount;
    int choice;

    do {
        printf("\n=====================================\n");
        printf("  CASHIER MENU  (%s, Counter %d)\n", user->fullName, user->counterNo);
        printf("=====================================\n");
        printf("1. New Customer Checkout\n");
        printf("2. View Product List\n");
        printf("0. Logout\n");
        choice = readInt("Enter choice: ", 0, 2);

        switch (choice) {
            case 1:
                createTransaction(user);                                  /* Member 2 */
                break;
            case 2:
                productCount = loadProducts(products, MAX_PRODUCTS);      /* Member 2 */
                displayProducts(products, productCount);                  /* Member 2 */
                break;
            case 0:
                printf("Logging out...\n");
                break;
        }
    } while (choice != 0);
}

/* ---------------- Program entry ---------------- */

int main(void)
{
    Staff staffList[MAX_STAFF];
    int staffCount;
    Staff currentUser;
    int choice;

    createReceiptsFolder();
   
staffCount = loadStaffData(staffList, MAX_STAFF);

if (staffCount < 0) {
    printf("Staff data loading failed. Program cannot continue.\n");
    return 1;
}


    do {
        printf("\n=====================================\n");
        printf("  FRUIT SHOP SALES MANAGEMENT SYSTEM\n");
        printf("=====================================\n");
        printf("1. Login\n");
        printf("0. Exit\n");
        choice = readInt("Enter choice: ", 0, 1);

        if (choice == 1) {
            if (login(staffList, staffCount, &currentUser)) {
                /* Send the user to the menu that matches their role */
                if (currentUser.role == ROLE_MANAGER)
                    displayManagerMenu(staffList, &staffCount, &currentUser);
                else if (currentUser.role == ROLE_ASSISTANT)
                    displayAssistantMenu(staffList, &staffCount, &currentUser);
                else if (currentUser.role == ROLE_CASHIER)
                    displayCashierMenu(&currentUser);
                else
                    printf("Unknown role in staff.txt. Please check the file.\n");
            }
        }
    } while (choice != 0);

    printf("Goodbye!\n");
    return 0;
}
