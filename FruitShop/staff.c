/* ============================================================
 * staff.c  -  MODULE A (Member 1): staff accounts
 *
 * Functions: loadStaffData, saveStaffData, login,
 *            registerAssistantManager, registerCashier
 *
 * staff.txt format (one staff member per line, fields split by |):
 *     role|username|password|counterNo|fullName
 *     1|manager|manager123|0|Store Manager
 *     2|asst1|asst123|0|Alice Tan
 *     3|cashier1|cash123|1|Bob Lim
 * role: 1 = Store Manager, 2 = Assistant Store Manager, 3 = Cashier
 * ============================================================ */
#include "common.h"

/* ---------------- Private helper functions (static = only used in this file) ---------------- */

/* Returns the index of the staff with this username, or -1 if not found. */
static int findStaffByUsername(const Staff staffList[], int count, const char *username)
{
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(staffList[i].username, username) == 0)
            return i;
    }
    return -1;
}

/* Returns 1 if text is not empty and has no '|' (which would break our file format). */
static int isValidField(const char *text)
{
    if (text[0] == '\0')
        return 0;
    if (strchr(text, '|') != NULL)
        return 0;
    return 1;
}

/* Keeps asking until the user types a valid (non-empty, no '|') text. */
static void readValidField(const char *prompt, char *buffer, int size)
{
    while (1) {
        readLine(prompt, buffer, size);
        if (isValidField(buffer))
            return;
        printf("Invalid input: it cannot be empty or contain the '|' character.\n");
    }
}

/* Returns the smallest counter number (1,2,3...) that no cashier is using yet. */
static int nextFreeCounter(const Staff staffList[], int count)
{
    int counter = 1;
    int i, used;

    while (1) {
        used = 0;
        for (i = 0; i < count; i++) {
            if (staffList[i].role == ROLE_CASHIER && staffList[i].counterNo == counter)
                used = 1;
        }
        if (!used)
            return counter;
        counter++;
    }
}

/* Shared code for both register functions. role = ROLE_ASSISTANT or ROLE_CASHIER. */
static void registerStaff(Staff staffList[], int *count, int role)
{
    Staff newStaff;

    if (*count >= MAX_STAFF) {
        printf("Staff list is full. Cannot register more staff.\n");
        return;
    }

    /* Username must be valid AND not already used */
    while (1) {
        readValidField("Enter username: ", newStaff.username, USER_LEN);
        if (findStaffByUsername(staffList, *count, newStaff.username) == -1)
            break;
        printf("That username already exists. Please choose another.\n");
    }
    readValidField("Enter password: ", newStaff.password, PASS_LEN);
    readValidField("Enter full name: ", newStaff.fullName, NAME_LEN);

    newStaff.role = role;
    if (role == ROLE_CASHIER)
        newStaff.counterNo = nextFreeCounter(staffList, *count);   /* each cashier gets a unique counter */
    else
        newStaff.counterNo = 0;

    staffList[*count] = newStaff;      /* add to the array */
    (*count)++;
    saveStaffData(staffList, *count);  /* write to file straight away so nothing is lost */

    printf("\nRegistered successfully: %s (%s)\n", newStaff.fullName, newStaff.username);
    if (role == ROLE_CASHIER)
        printf("Assigned to Counter %d.\n", newStaff.counterNo);
}

/* ---------------- Public functions ---------------- */

/* Reads staff.txt into staffList. Returns how many staff were loaded.
 * If staff.txt does not exist yet (first run), creates it with one
 * default Store Manager account so someone can log in. */
int loadStaffData(Staff staffList[], int maxCount)
{
    FILE *fp;
    int count = 0;
    Staff s;

    if (!checkFileExists(STAFF_FILE)) {
        printf("staff.txt not found. Creating it with a default Store Manager account.\n");
        staffList[0].role = ROLE_MANAGER;
        strcpy(staffList[0].username, "manager");
        strcpy(staffList[0].password, "manager123");
        staffList[0].counterNo = 0;
        strcpy(staffList[0].fullName, "Store Manager");
        saveStaffData(staffList, 1);
        return 1;
    }

    fp = fopen(STAFF_FILE, "r");
    if (fp == NULL) {
        printf("Error: cannot open %s\n", STAFF_FILE);
        return 0;
    }

    /* The leading space in " %d" skips the newline of the previous line.
     * %19[^|] means: read up to 19 characters, stopping at a '|'.
     * %49[^\n] means: read the rest of the line (the full name).
     * fscanf returns 5 when all five fields were read successfully. */
    while (count < maxCount &&
           fscanf(fp, " %d|%19[^|]|%19[^|]|%d|%49[^\n]",
                  &s.role, s.username, s.password, &s.counterNo, s.fullName) == 5) {
        staffList[count] = s;
        count++;
    }

    fclose(fp);
    return count;
}

/* Writes ALL staff in the array to staff.txt (overwrites the old file). */

int loadStaffData(Staff staffList[], int maxCount)
{
    FILE *fp;
    int count = 0;
    int result;
    Staff s;

    if (!checkFileExists(STAFF_FILE)) {
        printf("staff.txt not found. Creating it with a default Store Manager account.\n");

        staffList[0].role = ROLE_MANAGER;
        strcpy(staffList[0].username, "manager");
        strcpy(staffList[0].password, "manager123");
        staffList[0].counterNo = 0;
        strcpy(staffList[0].fullName, "Store Manager");

        saveStaffData(staffList, 1);
        return 1;
    }

    fp = fopen(STAFF_FILE, "r");

    if (fp == NULL) {
        printf("Error: cannot open %s\n", STAFF_FILE);
        return -1;
    }

    while (count < maxCount) {
        result = fscanf(fp, " %d|%19[^|]|%19[^|]|%d|%49[^\n]",
                        &s.role, s.username, s.password,
                        &s.counterNo, s.fullName);

        if (result == EOF)
            break;

        if (result != 5) {
            printf("Error: Invalid or incomplete staff record at record %d.\n",
                   count + 1);
            printf("Please check %s before continuing.\n", STAFF_FILE);

            fclose(fp);
            return -1;
        }

        staffList[count] = s;
        count++;
    }

    fclose(fp);
    return count;
}


/* Asks for username + password (max MAX_LOGIN_ATTEMPTS tries).
 * Returns 1 and copies the staff record into *loggedIn on success, else 0. */
int login(const Staff staffList[], int count, Staff *loggedIn)
{
    char username[USER_LEN];
    char password[PASS_LEN];
    int attempt, index;

    for (attempt = 1; attempt <= MAX_LOGIN_ATTEMPTS; attempt++) {
        readLine("Username: ", username, USER_LEN);
        readLine("Password: ", password, PASS_LEN);

        index = findStaffByUsername(staffList, count, username);
        if (index != -1 && strcmp(staffList[index].password, password) == 0) {
            *loggedIn = staffList[index];
            printf("\nLogin successful. Welcome, %s!\n", loggedIn->fullName);
            return 1;
        }
        printf("Wrong username or password. Attempts left: %d\n", MAX_LOGIN_ATTEMPTS - attempt);
    }

    printf("Too many failed attempts. Returning to main menu.\n");
    return 0;
}

/* Store Manager only: register a new Assistant Store Manager. */
void registerAssistantManager(Staff staffList[], int *count)
{
    printf("\n--- Register Assistant Store Manager ---\n");
    registerStaff(staffList, count, ROLE_ASSISTANT);
}

/* Assistant Store Manager only: register a new Cashier. */
void registerCashier(Staff staffList[], int *count)
{
    printf("\n--- Register Cashier ---\n");
    registerStaff(staffList, count, ROLE_CASHIER);
}
