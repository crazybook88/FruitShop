
/* ============================================================
 * product.c - MODULE B (Member 2): product management
 *
 * Supports:
 * 1 = Weight-based selling (per kg)
 * 0 = Quantity-based selling (per box/unit)
 *
 * Product file format:
 * code|description|priceSen|isWeightBased
 * ============================================================ */

#include "common.h"
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ------------------------------------------------------------
 * PRIVATE HELPER FUNCTIONS
 * ------------------------------------------------------------ */

/* Compare two strings without considering uppercase/lowercase. */
static int equalsIgnoreCase(const char *a, const char *b)
{
    if (a == NULL || b == NULL)
        return 0;

    while (*a != '\0' && *b != '\0')
    {
        unsigned char ca = (unsigned char)*a;
        unsigned char cb = (unsigned char)*b;

        if (tolower(ca) != tolower(cb))
            return 0;

        a++;
        b++;
    }

    return *a == '\0' && *b == '\0';
}

/* Remove newline characters from the end of a string. */
static void trimNewline(char *str)
{
    if (str == NULL)
        return;

    size_t len = strlen(str);

    while (len > 0 &&
           (str[len - 1] == '\n' || str[len - 1] == '\r'))
    {
        str[len - 1] = '\0';
        len--;
    }
}

/* Read a complete input line safely. */
static int readProductLine(char *buf, size_t size)
{
    if (buf == NULL || size == 0)
        return 0;

    if (fgets(buf, (int)size, stdin) == NULL)
        return 0;

    /* Detect input that is too long. */
    if (strchr(buf, '\n') == NULL && !feof(stdin))
    {
        int ch;

        while ((ch = getchar()) != '\n' && ch != EOF)
        {
            /* Discard remaining input. */
        }

        printf("Input is too long. Please try again.\n");
        return 0;
    }

    trimNewline(buf);
    return 1;
}

/* Convert RM into integer sen.
 * Example: RM 2.50 = 250 sen.
 */
static int parseRmToSen(const char *input, int *outSen)
{
    if (input == NULL || outSen == NULL || *input == '\0')
        return 0;

    char *endPtr = NULL;
    double rm = strtod(input, &endPtr);

    while (*endPtr == ' ' || *endPtr == '\t')
        endPtr++;

    if (endPtr == input ||
        *endPtr != '\0' ||
        !isfinite(rm) ||
        rm <= 0.0 ||
        rm > 1000000.0)
    {
        return 0;
    }

    long sen = lround(rm * 100.0);

    if (sen <= 0 || sen > 100000000L)
        return 0;

    *outSen = (int)sen;
    return 1;
}

/* Read and validate selling method.
 * 1 = weight-based
 * 0 = quantity-based
 */
static int parseSellingMode(const char *input, int *mode)
{
    if (input == NULL || mode == NULL)
        return 0;

    char *endPtr = NULL;
    long value = strtol(input, &endPtr, 10);

    while (*endPtr == ' ' || *endPtr == '\t')
        endPtr++;

    if (endPtr == input ||
        *endPtr != '\0' ||
        (value != 0 && value != 1))
    {
        return 0;
    }

    *mode = (int)value;
    return 1;
}

/* Display the selling method of a product. */
static void displaySellingMethod(int isWeightBased)
{
    if (isWeightBased == 1)
        printf("Weight-based (per kg)");
    else
        printf("Quantity-based (per box/unit)");
}

/* ============================================================
 * 1. loadProducts
 *
 * Read products.txt into products[].
 *
 * New format:
 * code|description|priceSen|isWeightBased
 *
 * Also supports the old three-field format.
 * Old records without a selling method default to weight-based.
 *
 * Returns the number of products loaded.
 * ============================================================ */

int loadProducts(Product products[], int maxCount)
{
    if (products == NULL || maxCount <= 0)
        return 0;

    FILE *fp = fopen(PRODUCT_FILE, "r");

    if (fp == NULL)
        return 0;

    int count = 0;
    char line[256];

    while (count < maxCount &&
           fgets(line, sizeof(line), fp) != NULL)
    {
        Product temp;
        int fields;
        int fileMode = 1;
        char extra;

        trimNewline(line);

        if (line[0] == '\0')
            continue;

        /* Read the new four-field format. */
        fields = sscanf(
            line,
            " %9[^|]|%49[^|]|%d|%d %c",
            temp.code,
            temp.description,
            &temp.priceSen,
            &fileMode,
            &extra
        );

        /* Accept four fields or the old three-field format. */
        if (fields != 4 && fields != 3)
            continue;

        if (temp.code[0] == '\0' ||
            temp.description[0] == '\0' ||
            temp.priceSen <= 0)
        {
            continue;
        }

        if (fields == 4)
        {
            if (fileMode != 0 && fileMode != 1)
                continue;

            temp.isWeightBased = fileMode;
        }
        else
        {
            /* Old product records default to weight-based. */
            temp.isWeightBased = 1;
        }

        products[count] = temp;
        count++;
    }

    fclose(fp);
    return count;
}

/* ============================================================
 * 2. saveProducts
 *
 * Save all products using the four-field format.
 * Preserve each product's actual selling method.
 * ============================================================ */

void saveProducts(const Product products[], int count)
{
    if (count < 0)
        return;

    if (count > 0 && products == NULL)
    {
        printf("Error: invalid product list.\n");
        return;
    }

    FILE *fp = fopen(PRODUCT_FILE, "w");

    if (fp == NULL)
    {
        printf("Error: could not open %s for writing.\n",
               PRODUCT_FILE);
        return;
    }

    for (int i = 0; i < count; i++)
    {
        int mode = products[i].isWeightBased;

        if (mode != 0 && mode != 1)
            mode = 1;

        fprintf(fp, "%s|%s|%d|%d\n",
                products[i].code,
                products[i].description,
                products[i].priceSen,
                mode);
    }

    fclose(fp);
}

/* ============================================================
 * 3. displayProducts
 *
 * Display all products and their selling methods.
 * ============================================================ */

void displayProducts(const Product products[], int count)
{
    if (count <= 0 || products == NULL)
    {
        printf("No products available.\n");
        return;
    }

    printf("\n");
    printf("===============================================================\n");
    printf("                    FRUIT PRODUCT LIST\n");
    printf("===============================================================\n");

    printf("%-8s %-20s %-13s %-25s\n",
           "Code", "Description", "Price (RM)", "Selling Method");

    printf("---------------------------------------------------------------\n");

    for (int i = 0; i < count; i++)
    {
        char priceStr[MONEY_LEN];

        formatMoney(products[i].priceSen, priceStr);

        printf("%-8s %-20.20s %-13s ",
               products[i].code,
               products[i].description,
               priceStr);

        if (products[i].isWeightBased == 1)
            printf("%-25s\n", "Per kg");
        else
            printf("%-25s\n", "Per box/unit");
    }

    printf("===============================================================\n");
}

/* ============================================================
 * 4. searchProduct
 *
 * Search for a product using its code.
 *
 * Returns:
 * Product index if found.
 * -1 if not found.
 * ============================================================ */

int searchProduct(const Product products[], int count,
                  const char *code)
{
    if (products == NULL || code == NULL || count <= 0)
        return -1;

    for (int i = 0; i < count; i++)
    {
        if (equalsIgnoreCase(products[i].code, code))
            return i;
    }

    return -1;
}

/* ============================================================
 * 5. addProduct
 *
 * Add a new product.
 *
 * Manager enters:
 * - Product code
 * - Product description
 * - Price in RM
 * - Selling method
 *
 * Selling method:
 * 1 = Weight-based (per kg)
 * 0 = Quantity-based (per box/unit)
 * ============================================================ */

void addProduct(Product products[], int *count)
{
    if (products == NULL || count == NULL)
        return;

    if (*count >= MAX_PRODUCTS)
    {
        printf("Product list is full (max %d).\n",
               MAX_PRODUCTS);
        return;
    }

    char codeBuf[32];
    char descBuf[80];
    char priceBuf[32];
    char modeBuf[32];

    int priceSen = 0;
    int sellingMode = 1;

    printf("\n========== ADD NEW PRODUCT ==========\n");

    /* Step 1: Product code */
    printf("Enter product code: ");

    if (!readProductLine(codeBuf, sizeof(codeBuf)) ||
        codeBuf[0] == '\0')
    {
        printf("Invalid code.\n");
        return;
    }

    if (strchr(codeBuf, '|') != NULL ||
        strlen(codeBuf) > 9)
    {
        printf("Code must be at most 9 characters "
               "and cannot contain '|'.\n");
        return;
    }

    if (searchProduct(products, *count, codeBuf) != -1)
    {
        printf("Error: product code '%s' already exists.\n",
               codeBuf);
        return;
    }

    /* Step 2: Product description */
    printf("Enter product description: ");

    if (!readProductLine(descBuf, sizeof(descBuf)) ||
        descBuf[0] == '\0')
    {
        printf("Invalid description.\n");
        return;
    }

    if (strchr(descBuf, '|') != NULL ||
        strlen(descBuf) > 49)
    {
        printf("Description must be at most 49 characters "
               "and cannot contain '|'.\n");
        return;
    }

    /* Step 3: Product price */
    printf("Enter product price in RM (e.g. 2.50): ");

    if (!readProductLine(priceBuf, sizeof(priceBuf)) ||
        !parseRmToSen(priceBuf, &priceSen))
    {
        printf("Invalid price.\n");
        return;
    }

    /* Step 4: Selling method */
    printf("\nSelect selling method:\n");
    printf("1. Weight-based (per kg)\n");
    printf("0. Quantity-based (per box/unit)\n");

    printf("Enter selling method (1 or 0): ");

    if (!readProductLine(modeBuf, sizeof(modeBuf)) ||
        !parseSellingMode(modeBuf, &sellingMode))
    {
        printf("Invalid selling method. Enter 1 or 0.\n");
        return;
    }

    /* Step 5: Create product */
    Product newProd;

    strcpy(newProd.code, codeBuf);
    strcpy(newProd.description, descBuf);

    newProd.priceSen = priceSen;
    newProd.isWeightBased = sellingMode;

    products[*count] = newProd;
    (*count)++;

    /* Step 6: Save product list */
    saveProducts(products, *count);

    char formattedPrice[MONEY_LEN];
    formatMoney(newProd.priceSen, formattedPrice);

    printf("\nProduct added successfully!\n");
    printf("-----------------------------------\n");
    printf("Product Code : %s\n", newProd.code);
    printf("Description  : %s\n", newProd.description);
    printf("Price        : RM %s\n", formattedPrice);
    printf("Selling Mode : ");

    displaySellingMethod(newProd.isWeightBased);

    printf("\n-----------------------------------\n");
}

/* ============================================================
 * 6. updateProduct
 *
 * Update an existing product's:
 * - Description
 * - Price
 * - Selling method
 *
 * Press Enter to keep the existing information.
 * ============================================================ */

void updateProduct(Product products[], int count)
{
    if (products == NULL || count <= 0)
    {
        printf("No products available to update.\n");
        return;
    }

    char codeBuf[32];

    printf("\n========== UPDATE PRODUCT ==========\n");

    printf("Enter product code to update: ");

    if (!readProductLine(codeBuf, sizeof(codeBuf)) ||
        codeBuf[0] == '\0')
    {
        printf("Invalid code.\n");
        return;
    }

    int idx = searchProduct(products, count, codeBuf);

    if (idx == -1)
    {
        printf("Product '%s' not found.\n", codeBuf);
        return;
    }

    char priceStr[MONEY_LEN];

    formatMoney(products[idx].priceSen, priceStr);

    /* Display current product information. */
    printf("\nCurrent product details:\n");
    printf("-----------------------------------\n");
    printf("Code        : %s\n", products[idx].code);
    printf("Description : %s\n", products[idx].description);
    printf("Price       : RM %s\n", priceStr);
    printf("Selling Mode: ");

    displaySellingMethod(products[idx].isWeightBased);

    printf("\n-----------------------------------\n");

    char inputBuf[80];

    /* Step 1: Update description */
    printf("\nEnter new description "
           "(or press Enter to keep current): ");

    if (!readProductLine(inputBuf, sizeof(inputBuf)))
        return;

    if (inputBuf[0] != '\0')
    {
        if (strchr(inputBuf, '|') != NULL ||
            strlen(inputBuf) > 49)
        {
            printf("Description must be at most 49 characters "
                   "and cannot contain '|'.\n");
            return;
        }

        strcpy(products[idx].description, inputBuf);
    }

    /* Step 2: Update price */
    printf("Enter new price in RM "
           "(or press Enter to keep current): ");

    if (!readProductLine(inputBuf, sizeof(inputBuf)))
        return;

    if (inputBuf[0] != '\0')
    {
        int newSen = 0;

        if (!parseRmToSen(inputBuf, &newSen))
        {
            printf("Invalid price.\n");
            return;
        }

        products[idx].priceSen = newSen;
    }

    /* Step 3: Update selling method */
    printf("\nSelect new selling method:\n");
    printf("1. Weight-based (per kg)\n");
    printf("0. Quantity-based (per box/unit)\n");

    printf("Enter new selling method "
           "(1 or 0, or press Enter to keep current): ");

    if (!readProductLine(inputBuf, sizeof(inputBuf)))
        return;

    if (inputBuf[0] != '\0')
    {
        int newMode = 0;

        if (!parseSellingMode(inputBuf, &newMode))
        {
            printf("Invalid selling method. Enter 1 or 0.\n");
            return;
        }

        products[idx].isWeightBased = newMode;
    }

    /* Step 4: Save changes */
    saveProducts(products, count);

    formatMoney(products[idx].priceSen, priceStr);

    printf("\nProduct updated successfully!\n");
    printf("-----------------------------------\n");
    printf("Code        : %s\n", products[idx].code);
    printf("Description : %s\n", products[idx].description);
    printf("Price       : RM %s\n", priceStr);
    printf("Selling Mode: ");

    displaySellingMethod(products[idx].isWeightBased);

    printf("\n-----------------------------------\n");
}
