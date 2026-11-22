/* ============================================================
 * product.c  -  MODULE B (Member 2): product management
 *
 * STATUS: SKELETON. Everything compiles; each function is a stub.
 * Replace each stub body with the real code, then delete the
 * "STUB" lines and the (void) lines.
 *
 * products.txt format (one product per line, fields split by |):
 *     code|description|priceSen
 *     F001|Apple|250          <- priceSen 250 = RM 2.50
 *     F004|Watermelon|1200    <- RM 12.00
 * Price is an INTEGER in sen. Never store it as a float.
 *
 * Useful hints:
 *   fscanf(fp, " %9[^|]|%49[^|]|%d", p.code, p.description, &p.priceSen) == 3
 *   (see loadStaffData() in staff.c for a finished example of this pattern)
 *   Use formatMoney(sen, text) from utils.c to print prices as 2.50
 * ============================================================ */
#include "common.h"

/* TODO: Read products.txt into products[] (at most maxCount items).
 *  INPUT : products[] = empty array to fill, maxCount = array capacity
 *  OUTPUT: returns number of products loaded (0 if file missing/empty)
 *  STEPS : fopen(PRODUCT_FILE,"r") -> loop fscanf until it stops
 *          returning 3 -> fclose -> return count.
 *  NOTE  : if the file does not exist, return 0 (do not crash).
 */
int loadProducts(Product products[], int maxCount)
{
    /* ---- STUB: returns 3 dummy products so the rest of the program can be tested ---- */
    if (maxCount < 3)
        return 0;
    strcpy(products[0].code, "F001"); strcpy(products[0].description, "Apple");
    products[0].priceSen = 250;
    strcpy(products[1].code, "F002"); strcpy(products[1].description, "Banana");
    products[1].priceSen = 120;
    strcpy(products[2].code, "F003"); strcpy(products[2].description, "Orange");
    products[2].priceSen = 180;
    return 3;
}

/* TODO: Write ALL products in the array back to products.txt.
 *  INPUT : products[] and how many (count)
 *  OUTPUT: none (print an error if the file cannot be opened)
 *  STEPS : fopen(PRODUCT_FILE,"w") -> fprintf(fp,"%s|%s|%d\n",...) per product.
 *  Only needed after addProduct()/updateProduct().
 */
void saveProducts(const Product products[], int count)
{
    (void)products; (void)count;          /* STUB: silences "unused parameter" warnings */
    printf("[STUB] saveProducts() not implemented yet.\n");
}

/* TODO: Print a neat table of all products.
 *  Example output:
 *      Code   Description          Price (RM)
 *      F001   Apple                      2.50
 *      F002   Banana                     1.20
 *  If count == 0, print "No products available."
 */
void displayProducts(const Product products[], int count)
{
    (void)products; (void)count;
    printf("[STUB] displayProducts() not implemented yet.\n");
}

/* TODO: Find a product by its code (compare with strcmp).
 *  INPUT : products[], count, code to look for (e.g. "F002")
 *  OUTPUT: index of the product in the array, or -1 if not found
 *  Used by validateProduct()/enterProduct() in sales.c (Member 2 too!).
 *  Tip: consider making the search case-insensitive (user may type "f002").
 */
int searchProduct(const Product products[], int count, const char *code)
{
    (void)products; (void)count; (void)code;
    return -1;                            /* STUB: "not found" */
}

/* TODO (OPTIONAL EXTENSION): Add a new product.
 *  Ask for code (must be unique, use searchProduct), description, price.
 *  Ask the price in RM (e.g. 2.50) then convert to sen, OR ask sen directly.
 *  Add to products[*count], increase *count, call saveProducts().
 *  (Not connected to any menu yet. Ask Member 1 to add a menu item if you build it.)
 */
void addProduct(Product products[], int *count)
{
    (void)products; (void)count;
    printf("[STUB] addProduct() not implemented yet.\n");
}

/* TODO (OPTIONAL EXTENSION): Update a product's description or price.
 *  Ask for the code -> searchProduct -> ask for new values -> saveProducts().
 */
void updateProduct(Product products[], int count)
{
    (void)products; (void)count;
    printf("[STUB] updateProduct() not implemented yet.\n");
}
