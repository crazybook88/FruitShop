/* ============================================================
 * product.c  -  MODULE B (Member 2): product management
 * ============================================================ */
#include "common.h"
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

static void trimNewline(char *str)
{
    if (str == NULL)
        return;
    size_t len = strlen(str);
    while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r'))
    {
        str[len - 1] = '\0';
        len--;
    }
}

static int readProductLine(char *buf, size_t size)
{
    if (buf == NULL || size == 0)
        return 0;
    if (fgets(buf, (int)size, stdin) == NULL)
        return 0;
    trimNewline(buf);
    return 1;
}

static int parseRmToSen(const char *input, int *outSen)
{
    if (input == NULL || outSen == NULL || *input == '\0')
        return 0;

    char *endPtr = NULL;
    double rm = strtod(input, &endPtr);
    if (endPtr == input || *endPtr != '\0' || !isfinite(rm) || rm <= 0.0)
        return 0;

    long sen = lround(rm * 100.0);
    if (sen <= 0 || sen > 100000000L)
        return 0;

    *outSen = (int)sen;
    return 1;
}

/* Read products.txt into products[] (at most maxCount items).
 * Returns number of products loaded (0 if file missing/empty).
 */
int loadProducts(Product products[], int maxCount)
{
    if (products == NULL || maxCount <= 0)
        return 0;

    FILE *fp = fopen(PRODUCT_FILE, "r");
    if (fp == NULL)
        return 0;

    int count = 0;
    Product temp;

    while (count < maxCount &&
           fscanf(fp, " %9[^|]|%49[^|]|%d", temp.code, temp.description, &temp.priceSen) == 3)
    {
        products[count] = temp;
        count++;
    }

    fclose(fp);
    return count;
}

/* Write ALL products in the array back to products.txt.
 * Prints an error message if the file cannot be opened.
 */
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
        printf("Error: could not open %s for writing.\n", PRODUCT_FILE);
        return;
    }

    for (int i = 0; i < count; i++)
    {
        fprintf(fp, "%s|%s|%d\n",
                products[i].code,
                products[i].description,
                products[i].priceSen);
    }

    fclose(fp);
}

/* Print a neat table of all products.
 * Uses formatMoney(sen, text) from utils.c to format prices.
 */
void displayProducts(const Product products[], int count)
{
    if (count <= 0 || products == NULL)
    {
        printf("No products available.\n");
        return;
    }

    printf("%-6s %-20s %10s\n", "Code", "Description", "Price (RM)");
    printf("--------------------------------------\n");

    for (int i = 0; i < count; i++)
    {
        char priceStr[32];
        formatMoney(products[i].priceSen, priceStr);
        printf("%-6s %-20s %10s\n",
               products[i].code,
               products[i].description,
               priceStr);
    }
}

/* Find a product by its code (case-insensitive).
 * Returns index in products[], or -1 if not found.
 */
int searchProduct(const Product products[], int count, const char *code)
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

/* Add a new product if capacity allows and code is unique.
 * Price is entered in RM (e.g., 2.50) and stored as integer sen.
 */
void addProduct(Product products[], int *count)
{
    if (products == NULL || count == NULL)
        return;

    if (*count >= MAX_PRODUCTS)
    {
        printf("Product list is full (max %d).\n", MAX_PRODUCTS);
        return;
    }

    char codeBuf[32];
    char descBuf[80];
    char priceBuf[32];
    int priceSen = 0;

    printf("Enter product code: ");
    if (!readProductLine(codeBuf, sizeof(codeBuf)) || codeBuf[0] == '\0')
    {
        printf("Invalid code.\n");
        return;
    }
    if (strchr(codeBuf, '|') != NULL || strlen(codeBuf) > 9)
    {
        printf("Code must be at most 9 characters and cannot contain '|'.\n");
        return;
    }
    if (searchProduct(products, *count, codeBuf) != -1)
    {
        printf("Error: product code '%s' already exists.\n", codeBuf);
        return;
    }

    printf("Enter description: ");
    if (!readProductLine(descBuf, sizeof(descBuf)) || descBuf[0] == '\0')
    {
        printf("Invalid description.\n");
        return;
    }
    if (strchr(descBuf, '|') != NULL || strlen(descBuf) > 49)
    {
        printf("Description must be at most 49 characters and cannot contain '|'.\n");
        return;
    }

    printf("Enter price in RM (e.g. 2.50): ");
    if (!readProductLine(priceBuf, sizeof(priceBuf)) || !parseRmToSen(priceBuf, &priceSen))
    {
        printf("Invalid price.\n");
        return;
    }

    Product newProd;
    strcpy(newProd.code, codeBuf);
    strcpy(newProd.description, descBuf);
    newProd.priceSen = priceSen;

    products[*count] = newProd;
    (*count)++;

    saveProducts(products, *count);
    printf("Product added successfully.\n");
}

/* Update an existing product's description and/or price.
 */
void updateProduct(Product products[], int count)
{
    if (products == NULL || count <= 0)
    {
        printf("No products available to update.\n");
        return;
    }

    char codeBuf[32];
    printf("Enter product code to update: ");
    if (!readProductLine(codeBuf, sizeof(codeBuf)) || codeBuf[0] == '\0')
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

    char priceStr[32];
    formatMoney(products[idx].priceSen, priceStr);
    printf("Found: %s | %s | RM %s\n",
           products[idx].code,
           products[idx].description,
           priceStr);

    char inputBuf[80];
    printf("Enter new description (or press Enter to keep current): ");
    if (readProductLine(inputBuf, sizeof(inputBuf)) && inputBuf[0] != '\0')
    {
        if (strchr(inputBuf, '|') != NULL || strlen(inputBuf) > 49)
        {
            printf("Description must be at most 49 characters and cannot contain '|'.\n");
            return;
        }
        strcpy(products[idx].description, inputBuf);
    }

    printf("Enter new price in RM (or press Enter to keep current): ");
    if (readProductLine(inputBuf, sizeof(inputBuf)) && inputBuf[0] != '\0')
    {
        int newSen = 0;
        if (!parseRmToSen(inputBuf, &newSen))
        {
            printf("Invalid price.\n");
            return;
        }
        products[idx].priceSen = newSen;
    }

    saveProducts(products, count);
    printf("Product updated successfully.\n");
}