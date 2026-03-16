#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_USERS 200
#define MAX_USERNAME_LENGTH 20
#define MAX_PASSWORD_LENGTH 20
#define MAX_FULLNAME_LENGTH 50
#define MAX_USERTYPE_LENGTH 10
#define MAX_PHONE_LENGTH 15
#define MAX_CITY_LENGTH 30
#define DATABASE_FILE "users_info.txt"
#define MAX_LOGIN_ATTEMPTS 3
#define MAX_CART_ITEMS 100
#define MAX_LEN 100
#define MAX_PRODUCTS 100
#define MAX_FEEDBACK_LENGTH 500
#define MAX_FEEDBACK 50
#define FEEDBACK_FILE "feedbacks.txt"
#define MAX_INVENTORY 100
#define max 50


typedef struct
{
    char productName[MAX_LEN];
    double RetailPrice;
    double CustomerPrice;
    int stockLimit;
} AdminInv; //admin's inventory.

typedef struct
{
    char farmerName[MAX_FULLNAME_LENGTH];
    char productName[MAX_LEN];
    int quantity;
} FarmerInv; //Farmers's inventory.

typedef struct
{
    char productName[MAX_LEN];
    int RetailerID;
    int stock;
    double price;
} RetailerInv; //retailer's inventory


typedef struct
{
    char productName[MAX_LEN];
    double totalPrice;
    double totalAmount;
    int quantity;
    int retailerID;
} CartItem;//buying cart items;

typedef struct
{
    CartItem items[MAX_PRODUCTS];
    int itemCount;
} Cart;//count cart


typedef struct
{
    char admin_username[MAX_USERNAME_LENGTH];
    char admin_password[MAX_PASSWORD_LENGTH];
    char admin_usertype[MAX_USERTYPE_LENGTH];
} Admin; //Hard-coded admin

Admin admin_info = {"admin", "admin", "Admin"};//Hard-coded admin

typedef struct user
{
    char Fullname[MAX_FULLNAME_LENGTH];
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    int id;
    char usertype[MAX_USERTYPE_LENGTH];
    int userID;

} user; //User info



typedef struct feedbacks
{
    int retailerID;
    char feedback[MAX_FEEDBACK_LENGTH];
} Feedback; //feedback struct


int productCount =0;//global variables to admin inventoty product count.
int numUsers = 0;//global variables to num users product count.
user users[max];//global struct array to users info.
int loggedInID;////global variables to logged in id.
char loggedInUserType[MAX_USERTYPE_LENGTH];//global variables to logged in user type
char loggedInUserFullName[100];//global variables to logged in full name
int retProductCount=0;//global variables to retailers inventory product count
int farmerProductCount=0;//global variables to farmers inventory product count



void generateInvoice(const Cart *cart);
void addToCart(Cart *cart, RetailerInv goods[], int retProductCount, const char productName[], int quantity, int retailerID);
void customerUI();
void viewYourInv(FarmerInv raw[], int farmerProductCount);//farmers can see their own inventory
void viewFarInv(FarmerInv raw[], int farmerProductCount);
void addFarInv(FarmerInv raw[], int *farmerProductCount);
void loadFarInv(FarmerInv raw[], int *farmerProductCount);
void trim(char *str);
void saveFarInv(FarmerInv raw[], int farmerProductCount);
void farmerUI();
void viewYourInv2(RetailerInv goods[], int retProductCount);//retailers can see their inventory
void saveRetailerInv(RetailerInv goods[], int retProductCount);
void loadRetailerInv(RetailerInv goods[], int *retProductCount);
void viewRetInv(RetailerInv goods[], int retProductCount);
void addRetInv(RetailerInv goods[], AdminInv products[], int *retProductCount, int productCount);
void retailerUI();
void viewAllProducts(AdminInv products[], int productCount);
void saveProductsToFile(AdminInv products[], int productCount);
void deleteProduct(AdminInv products[], int *productCount);
void editProduct(AdminInv products[], int *productCount);
void loadProductsFromFile(AdminInv products[], int *productCount);
int isDuplicateProduct(AdminInv products[], int productCount, char *productName);
void addNewProduct(AdminInv products[], int *productCount);
void adminUI();
int login(char *loggedInUserType);
void end();
void loadUsersFromFile(user users[], int *numUsers);
int generateUserID(const char *userType);
void saveUsersToFile(user users[], int numUsers);
void readFeedback();
void take_feedback();
void signup(user users[], int *numUsers);
void clearInputBuffer();
void header_main();
void header();


void header()
{
    system("cls");
    printf("\n");
    printf("     \t\t\t **************************************************************  ");
    printf("\n   \t\t\t *                                                            * \n");
    printf("     \t\t\t *             Farm2Fork - Justice In Every Steps             * \n");
    printf("     \t\t\t *                                                            * \n");
    printf("     \t\t\t **************************************************************  ");

    printf("\n");
    fflush(stdin);
    fflush(stdout);
}

void header_main()
{
    system("cls");
    printf("\n\n\n\n\n\n\n");
    printf("     \t\t\t **************************************************************  ");
    printf("\n   \t\t\t *                                                            * \n");
    printf("     \t\t\t *                        Farm2Fork                           * \n");
    printf("     \t\t\t *                                                            * \n");
    printf("     \t\t\t **************************************************************  ");
    printf("\n");
    fflush(stdin);
    fflush(stdout);
}

void clearInputBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}


void take_feedback()
{
    FILE *file = fopen("Feedback.txt", "a");
    if (file == NULL)
    {
        printf("Error opening file for writing!\n");
        return;
    }

    Feedback newfeedback;
    printf("Enter Retailer Id: ");
    scanf("%d", &newfeedback.retailerID);
    clearInputBuffer(); // Clear any remaining input

    printf("Enter your feedback: ");
    fgets(newfeedback.feedback, MAX_FEEDBACK_LENGTH, stdin);
    newfeedback.feedback[strcspn(newfeedback.feedback, "\n")] = '\0'; // Removing newline character and replacing null character

    fprintf(file, "Retailer Id: %d\nFeedback: %s\n\n", newfeedback.retailerID, newfeedback.feedback);
    fclose(file);
    printf("Thanks\n");
}





void readFeedback()
{
    FILE *file = fopen("Feedback.txt", "r");
    if (file == NULL)
    {
        printf("Error opening file for reading!\n");
        return;
    }

    Feedback feedbackentry;
    printf("----------------------------------------------------\n");
    printf("\t\t\tFeedbacks\n");
    while (fscanf(file, "Retailer Id: %d\nFeedback: %[^\n]\n\n", &feedbackentry.retailerID, feedbackentry.feedback) == 2)//reads feedback till newline
    {
        printf("----------------------------------------------------\n");
        printf("Retailer Id: %-15d|| Feedback: %-20s\n", feedbackentry.retailerID, feedbackentry.feedback);
        printf("----------------------------------------------------\n");
    }
    fclose(file);
}




void signup(user users[], int *numUsers)
{
    if (*numUsers >= MAX_USERS)
    {
        printf("Cannot sign up. Maximum number of users reached.\n");
        return;
    }

    printf("Enter full name: ");
    getchar(); // Consume newline character
    fgets(users[*numUsers].Fullname, sizeof(users[*numUsers].Fullname), stdin);
    users[*numUsers].Fullname[strcspn(users[*numUsers].Fullname, "\n")] = '\0';

    printf("Enter username: ");
    scanf("%s", users[*numUsers].username);

    printf("Enter password: ");
    scanf("%s", users[*numUsers].password);

    while (1)
    {
        printf("Enter user type (farmer/customer/retailer): ");
        scanf("%s", users[*numUsers].usertype);

        // Convert to lowercase
        for (int i = 0; users[*numUsers].usertype[i] != '\0'; i++)
        {
            users[*numUsers].usertype[i] = tolower(users[*numUsers].usertype[i]);
        }

        if (strcmp(users[*numUsers].usertype, "farmer") == 0 ||
                strcmp(users[*numUsers].usertype, "customer") == 0 ||
                strcmp(users[*numUsers].usertype, "retailer") == 0)
        {
            break;
        }
        else
        {
            printf("Invalid user type. Please enter 'farmer', 'customer', or 'retailer'.\n");
        }
    }

    users[*numUsers].userID = generateUserID(users[*numUsers].usertype);
    if (users[*numUsers].userID == -1)
    {
        printf("Error generating user ID. Signup failed.\n");
        return;
    }

    printf("\t\t\t\tSignup successful! Your User ID is %d\n\n\n", users[*numUsers].userID);

    (*numUsers)++; // Incrementing after assigning userID to the user
}

void saveUsersToFile(user users[], int numUsers)
{
    FILE *file = fopen(DATABASE_FILE, "w"); // Opening file in write mode to overwrite existing content
    if (file == NULL)
    {
        printf("Error opening file.\n");
        return;
    }

    for (int i = 0; i < numUsers; i++)
    {
        fprintf(file, "Username: %s\nPassword: %s\nFullName: %s\nUserType: %s\nID: %d\n\n",
                users[i].username,
                users[i].password,
                users[i].Fullname,
                users[i].usertype,
                users[i].userID);
    }

    fclose(file);
}

int generateUserID(const char *userType)
{
    int baseID;
    if (strcmp(userType, "farmer") == 0)
    {
        baseID = 2024;//initialization
    }
    else if (strcmp(userType, "customer") == 0)
    {
        baseID = 3024;
    }
    else if (strcmp(userType, "retailer") == 0)
    {
        baseID = 4024;
    }
    else
    {
        return -1; // Invalid user type
    }

    return baseID + numUsers;
}

void loadUsersFromFile(user users[], int *numUsers)
{
    FILE *file = fopen(DATABASE_FILE, "r");
    if (file == NULL)
    {
        printf("Error opening file.\n");
        return;
    }
    *numUsers = 0;// Reset numUsers to 0 before loading users from file

    while (*numUsers < MAX_USERS &&
            fscanf(file, "Username: %s\nPassword: %s\nFullName: %[^\n]%*c\nUserType: %s\nID: %d\n\n",
                   users[*numUsers].username,
                   users[*numUsers].password,
                   users[*numUsers].Fullname,
                   users[*numUsers].usertype,
                   &users[*numUsers].userID) == 5)
    {
        (*numUsers)++;
    }
}

void end()
{
    printf("\nExiting program...\n");
    sleep(2);
    exit(0);
}

int login(char *loggedInUserType)
{
    header();
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    int attempts = 0;

    while (attempts < MAX_LOGIN_ATTEMPTS)
    {
        printf("\t\t\t\t\t\tHello, Welcome!!!\n");
        printf("\t\t\t\t\t\t     Login\n");
        printf("Enter username: ");
        scanf("%s", username);
        printf("Enter password: ");
        scanf("%s", password);

        if(strcmp(admin_info.admin_username, username) == 0 && strcmp(admin_info.admin_password, password) == 0)//admin login
        {
            printf("\t\t\t\t\tAdmin Panel Logged In Successfully!!!");
            sleep(3);
            strcpy(loggedInUserType, admin_info.admin_usertype);
            return 1;
        }

        for (int i = 0; i < numUsers; i++)
        {
            if (strcmp(users[i].username, username) == 0 && strcmp(users[i].password, password) == 0)//users login
            {
                printf("\t\t\t\t\t\tLogin successful!\n");
                sleep(2);
                strcpy(loggedInUserType, users[i].usertype);
                strcpy(loggedInUserFullName, users[i].Fullname);
                loggedInID=users[i].userID;


                return 1; // Success
            }

        }

        attempts++;
        if (attempts < MAX_LOGIN_ATTEMPTS)
        {
            printf("Invalid password. You have %d attempt(s) remaining.\n", MAX_LOGIN_ATTEMPTS - attempts);
        }
    }

    printf("Too many failed attempts. Login failed.\n");
    return 0; // Failure
}


void adminUI()
{
    header();
    int choice;
    AdminInv products[MAX_PRODUCTS];//admin inventory information
    loadProductsFromFile(products, &productCount);

    do
    {
        printf("\t\t\t\t--------------------------------------------------\n");
        printf("\t\t\t\t\t\t Admin Panel\n");
        printf("\t\t\t\t--------------------------------------------------\n");
        printf("1. Add New Product Information\n");
        printf("2. Edit Existing Product Information\n");
        printf("3. Delete Product\n");
        printf("4. Review Feedback\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid choice. Please enter a valid number.\n");
            getchar();
            continue;
        }

        switch (choice)
        {
        case 1:
            viewAllProducts(products, productCount);
            addNewProduct(products, &productCount);
            saveProductsToFile(products, productCount);
            break;
        case 2:
            viewAllProducts(products, productCount);
            editProduct(products, &productCount);
            saveProductsToFile(products, productCount);
            break;
        case 3:
            viewAllProducts(products, productCount);
            deleteProduct(products, &productCount);
            saveProductsToFile(products, productCount);
            break;
        case 4:
            readFeedback();
            break;
        case 5:
            printf("Exiting...\n");
            end();
            break;
        default:
            printf("Invalid choice. Please enter a number between 1 and 7.\n");
        }
    }
    while (choice != 5);   // Repeat until choice is 6 (Exit)
}
void addNewProduct(AdminInv products[], int *productCount) {
    char choice_yn;

    printf("Do you want to add a new product? (y/n): ");
    scanf(" %c", &choice_yn);

    if (choice_yn == 'y') {
        if (*productCount < MAX_PRODUCTS) {
            printf("\nAdd New Product:\n");
            printf("Enter Product Name: ");
            scanf("%s", products[*productCount].productName);

            if (isDuplicateProduct(products, *productCount, products[*productCount].productName)) {
                printf("'%s' Already Exists. Please enter another product\n", products[*productCount].productName);
            } else {
                printf("Enter Retail Price: ");
                scanf("%lf", &products[*productCount].RetailPrice);
                printf("Enter Customer Price: ");
                scanf("%lf", &products[*productCount].CustomerPrice);
                printf("Enter Product Stock Limit: ");
                scanf("%d", &products[*productCount].stockLimit);
                (*productCount)++;
                printf("Product added successfully.\n");
            }
        } else {
            printf("Maximum product limit reached.\n");
        }
    } else {
        printf("Operation canceled.\n");
    }
}

int isDuplicateProduct(AdminInv products[], int productCount, char *productName)
{

    for (int i = 0; i < productCount; i++)
    {
        if (strcmp(products[i].productName, productName) == 0)
        {
            return 1;
        }
    }
    return 0;
}


void loadProductsFromFile(AdminInv products[], int *productCount)
{
    FILE *file = fopen("AdminInventory.txt", "r");
    *productCount = 0;
    if (file != NULL)
    {
        while (*productCount < MAX_INVENTORY &&
                fscanf(file, "Product Name: %49s | Retail Price: %lf TK per KG | Customer Price: %lf TK per KG | Stock Limit: %d KG\n",
                       products[*productCount].productName,
                       &products[*productCount].RetailPrice,
                       &products[*productCount].CustomerPrice,
                       &products[*productCount].stockLimit) == 4)
        {
            (*productCount)++;
        }
        fclose(file);
    }
    else
    {
        printf("Error: Unable to load products from file.\n");
    }
}

void editProduct(AdminInv products[], int *productCount)
{
    char choice_yn;
    char productName[MAX_LEN];
    printf("Do you want to update product info?(y/n)");
    scanf(" %c", &choice_yn);

    if (choice_yn == 'y')
    {
        printf("\nEdit Product:\n");
        printf("Enter the product name to edit: ");
        scanf("%s", productName);

        for (int i = 0; i < *productCount; i++)
        {
            if (strcmp(products[i].productName, productName) == 0)
            {
                printf("Enter new Retail Price: ");
                scanf("%lf", &products[i].RetailPrice);
                printf("Enter new Customer Price: ");
                scanf("%lf", &products[i].CustomerPrice);
                printf("Enter new Stock Limit: ");
                scanf("%d", &products[i].stockLimit);
                printf("\t\t\t\t\tProduct updated successfully.\n");
                sleep(2);
                return;
            }
        }
        printf("\t\t\t\t\tProduct not found.\n");
        sleep(2);
    }
}


void deleteProduct(AdminInv products[], int *productCount)
{
    char productName[MAX_LEN];
    printf("\nDelete Product:\n");
    printf("Enter the product name to delete: ");
    scanf("%s", productName);

    for (int i = 0; i < *productCount; i++)
    {
        if (strcmp(products[i].productName, productName) == 0)
        {
            for (int j = i; j < *productCount - 1; j++)
            {
                products[j] = products[j + 1];//left shifts the whole struct
            }
            (*productCount)--;
            saveProductsToFile(products, *productCount);
            printf("\t\t\t\t\tProduct deleted successfully.\n");
            sleep(2);
            return;
        }
    }
    printf("\t\t\t\t\tProduct not found.\n");
    sleep(2);

}


void saveProductsToFile(AdminInv products[], int productCount)
{
    FILE *file = fopen("AdminInventory.txt", "w");
    if (file != NULL)
    {
        for (int i = 0; i < productCount; i++)
        {
            fprintf(file, "Product Name: %-49s | Retail Price: %.2f TK per KG | Customer Price: %.2f TK per KG | Stock Limit: %-6d KG\n",
                    products[i].productName, products[i].RetailPrice, products[i].CustomerPrice, products[i].stockLimit);
        }
        fclose(file);
    }
    else
    {
        printf("Error: Unable to save product info.\n");
    }
}


void viewAllProducts(AdminInv products[], int productCount)
{
    printf("\nToday's Product Informations:\n");
    printf("----------------------------------------------------\n");
    for (int i = 0; i < productCount; i++)
    {
        printf("Product Name: %-10s | Retail Price: %.2f TK per KG | Customer Price: %.2f TK per KG | Stock Limit: %-3d KG\n",
               products[i].productName, products[i].RetailPrice, products[i].CustomerPrice, products[i].stockLimit);
    }
}


void retailerUI()
{
    header();
    RetailerInv goods[MAX_PRODUCTS];
    FarmerInv raw[MAX_PRODUCTS];
    AdminInv products[MAX_PRODUCTS];
    loadProductsFromFile(products, &productCount);
    loadRetailerInv(goods, &retProductCount);
    loadFarInv(raw, &farmerProductCount);
    int choice;

    do
    {
        printf("\t\t\n\nWelcome %s!\n", loggedInUserFullName);
        printf("----------------------------------------------------\n");
        printf("1. View Today's Chart\n");
        printf("2. Buy Products\n");
        printf("3. View Your Inventory\n");
        printf("4. View Farmers Inventory\n");
        printf("5. Logout\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid choice. Please enter a valid number.\n");
            clearInputBuffer(); // Clears the input buffer
            continue;
        }

        switch (choice)
        {
        case 1:
            viewAllProducts(products, productCount);
            sleep(2);
            break;
        case 2:
            viewAllProducts(products, productCount);
            addRetInv(goods, products, &retProductCount, productCount);
            sleep(2);
            saveRetailerInv(goods, retProductCount);
            break;
        case 3:
            viewYourInv2(goods, retProductCount);
            sleep(2);
            break;
        case 4:
            viewFarInv(raw, farmerProductCount);
            sleep(2);
            break;
        case 5:
            printf("Logging out...\n");
            sleep(2);
            break;
        default:
            printf("Invalid choice. Please enter a number between 1 and 4.\n");
        }
    }
    while (choice != 5);
}

void addRetInv(RetailerInv goods[], AdminInv products[], int *retProductCount, int productCount)
{
    char productName[MAX_LEN];
    int quantity;
    printf("\nEnter Product Name to buy: ");
    scanf("%s", productName);
    int found = 0;
    for (int i = 0; i < productCount; i++)
    {
        if (strcmp(products[i].productName, productName) == 0)// Finding the product in the admin inventory
        {
            found = 1;
            printf("Enter quantity to buy: ");
            scanf("%d", &quantity);
            if (quantity <= products[i].stockLimit)// Checking if the quantity exceeds the stock limit
            {
                int existingIndex = -1;
                for (int j = 0; j < *retProductCount; j++)
                {
                    if (strcmp(goods[j].productName, productName) == 0 && goods[j].RetailerID == loggedInID)// Checking if the retailer already has this product in their inventory
                    {
                        existingIndex = j;
                        break;
                    }
                }

                if (existingIndex != -1)
                {
                    if (goods[existingIndex].stock + quantity <= products[i].stockLimit)
                    {
                        goods[existingIndex].stock += quantity;// Update the existing product quantity
                        printf("Product quantity updated successfully.\n");
                    }
                    else
                    {
                        printf("Error: Total quantity exceeds the stock limit assigned by admin.\n");
                    }
                }
                else// Adding new product to retailer's inventory
                {
                    strcpy(goods[*retProductCount].productName, productName);
                    goods[*retProductCount].RetailerID = loggedInID;
                    goods[*retProductCount].stock = quantity;
                    goods[*retProductCount].price = products[i].RetailPrice; // Assign price from AdminInv
                    (*retProductCount)++;
                    printf("Product added to your inventory successfully.\n");
                }
            }
            else
            {
                printf("Error: Quantity exceeds the stock limit assigned by admin.\n");
            }
            break;
        }
    }

    if (!found)
    {
        printf("Product not found in admin inventory.\n");
    }
}

void viewRetInv(RetailerInv goods[], int retProductCount)
{
    printf("\nView Today's Product Informations:\n");
    printf("----------------------------------------------------\n");
    printf("%-15s%-20s%-10s%-10s\n", "Retailer ID", "Product Name", "Stock", "Price");
    printf("----------------------------------------------------\n");
    for (int i = 0; i < retProductCount; i++)
    {
        printf("%-15d%-20s%-10d%-10.2lf\n", goods[i].RetailerID, goods[i].productName, goods[i].stock, goods[i].price);
        printf("----------------------------------------------------\n");
    }
    printf("\n\n");
}


void loadRetailerInv(RetailerInv goods[], int *retProductCount)
{
    FILE *file = fopen("RetailerInventory.txt", "r");
    if (file != NULL)
    {
        *retProductCount = 0;
        while (fscanf(file, "Product Name: %s | Retailer ID: %d | Stock: %d | Price: %lf\n",
                      goods[*retProductCount].productName, &goods[*retProductCount].RetailerID, &goods[*retProductCount].stock, &goods[*retProductCount].price) == 4)
        {
            (*retProductCount)++;
        }
        fclose(file);
    }
    else
    {
        printf("Error: Unable to open the retailer inventory file.\n");
    }
}

void saveRetailerInv(RetailerInv goods[], int retProductCount)
{
    FILE *file = fopen("RetailerInventory.txt", "w");
    if (file != NULL)
    {
        for (int i = 0; i < retProductCount; i++)
        {
            fprintf(file, "Product Name: %s | Retailer ID: %d | Stock: %d | Price: %.2lf\n",
                    goods[i].productName, goods[i].RetailerID, goods[i].stock, goods[i].price);
        }
        fclose(file);
    }
    else
    {
        printf("Error: Unable to save retailer inventory.\n");
    }
}

void viewYourInv2(RetailerInv goods[], int retProductCount)
{
    printf("\nYour Inventory:\n");
    printf("----------------------\n");
    printf("%-20s%-10s\n", "Product Name", "Stock");
    printf("----------------------------------------------------\n");

    for (int i = 0; i < retProductCount; i++)
    {
        if (goods[i].RetailerID == loggedInID)
        {
            printf("%-20s%-10d\n", goods[i].productName, goods[i].stock);
            printf("----------------------------------------------------\n");

        }
    }
}


void farmerUI()
{
    header();
    FarmerInv raw[MAX_INVENTORY];
    AdminInv products[MAX_PRODUCTS];
    loadFarInv(raw, &farmerProductCount);
    loadProductsFromFile(products, &productCount);
    int choice;
    do
    {
        printf("\nWelcome %s!\n",loggedInUserFullName );
        printf("----------------------------------------------------\n");
        // Farmer-specific options can be added here
        printf("1. View Price chart today\n");
        printf("2. Add Product\n");
        printf("3. View Your Inventory\n");
        printf("4. Logout\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid choice. Please enter a valid number.\n");
            scanf("%*s"); // Clear input buffer
            continue;
        }

        switch (choice)
        {
        case 1:
            viewAllProducts(products, productCount);
            sleep(3);
            break;
        case 2:
            viewAllProducts(products, productCount);
            addFarInv(raw, &farmerProductCount);
            sleep(2);
            saveFarInv(raw, farmerProductCount);
            break;
        case 3:
            viewYourInv(raw, farmerProductCount);
            sleep(2);
            break;
        case 4:
            printf("Logging out...\n");
            sleep(2);
            break;
        default:
            printf("Invalid choice. Please enter a number between 1 and 3.\n");
        }
    }
    while (choice != 4);
}


void saveFarInv(FarmerInv raw[], int farmerProductCount)
{
    FILE *file = fopen("FarmerInventory.txt", "w");
    if (file != NULL)
    {
        for (int i = 0; i < farmerProductCount; i++)
        {
            fprintf(file, "Farmer Name: %s | Product Name: %s | Quantity: %d\n",
                    raw[i].farmerName, raw[i].productName, raw[i].quantity);
        }
        fclose(file);
    }
    else
    {
        printf("Error: Unable to save farmer inventory.\n");
    }
}

void trim(char *str)
{
    int end = strlen(str) - 1;  // Gets the index of the last character
    while (end >= 0 && isspace((char)str[end]))
    {
        end--;
    }
    str[end + 1] = '\0';  // Sets the character after the last non-whitespace character to null terminator
}

void loadFarInv(FarmerInv raw[], int *farmerProductCount)
{
    FILE *file = fopen("FarmerInventory.txt", "r");
    if (file != NULL)
    {
        *farmerProductCount = 0;
        while (fscanf(file, "Farmer Name: %99[^|]| Product Name: %99[^|]| Quantity: %d\n",
                      raw[*farmerProductCount].farmerName,
                      raw[*farmerProductCount].productName,
                      &raw[*farmerProductCount].quantity) == 3)
        {
            // Trim trailing whitespace
            trim(raw[*farmerProductCount].farmerName);
            trim(raw[*farmerProductCount].productName);
            (*farmerProductCount)++;
        }
        fclose(file);
    }
    else
    {
        printf("Error: Unable to open the farmer inventory file.\n");
    }
}



void addFarInv(FarmerInv raw[], int *farmerProductCount)
{
    char productName[MAX_LEN];
    int quantity;
    printf("\nEnter Product Name to add: ");
    scanf("%s", productName);
    printf("Enter quantity: ");
    scanf("%d", &quantity);

    int existingIndex = -1;
    for (int i = 0; i < *farmerProductCount; i++)
    {
        if (strcmp(raw[i].productName, productName) == 0 &&
                strcmp(raw[i].farmerName,loggedInUserFullName) == 0)
        {
            existingIndex = i;
            break;
        }
    }

    if (existingIndex != -1)
    {
        raw[existingIndex].quantity += quantity;
        printf("Product quantity updated successfully.\n");
    }
    else
    {
        strcpy(raw[*farmerProductCount].farmerName, loggedInUserFullName);
        strcpy(raw[*farmerProductCount].productName, productName);
        raw[*farmerProductCount].quantity = quantity;
        (*farmerProductCount)++;
        printf("Product added to your inventory successfully.\n");
    }
}

void viewFarInv(FarmerInv raw[], int farmerProductCount)
{
    printf("\nFarmers Inventory:\n");
    printf("----------------------------------------------------\n");
    for (int i = 0; i < farmerProductCount; i++)
    {
        printf("Farmer Name: %-20s | Product Name: %-10s | Stock: %-6d\n",
               raw[i].farmerName, raw[i].productName, raw[i].quantity);
    }
}

void viewYourInv(FarmerInv raw[], int farmerProductCount)
{
    header();
    printf("\n%s, Your Inventory:\n", loggedInUserFullName); // Print logged-in user name
    printf("----------------------------------------------------\n");
    int found = 0; // Flag to check if any items are found for the logged-in farmer
    for (int i = 0; i < farmerProductCount; i++)
    {
        if (strcmp(raw[i].farmerName, loggedInUserFullName) == 0)
        {
            printf("Product Name: %-10s | Stock: %-3d\n", raw[i].productName, raw[i].quantity);
            printf("----------------------------------------------------\n");
            found = 1; // Set flag to indicate that at least one item was found
        }
    }
    if (!found)
    {
        printf("No inventory items found for %s.\n", loggedInUserFullName);
    }
}


void customerUI()
{
    header();
    RetailerInv goods[MAX_PRODUCTS];
    AdminInv products[MAX_PRODUCTS];
    loadRetailerInv(goods, &retProductCount);
    loadProductsFromFile(products, &productCount);
    int choice;
    Cart cart;
    cart.itemCount = 0; // Initialize the cart item count to 0
    do
    {
        printf("\nWelcome %s!\n", loggedInUserFullName);
        printf("----------------------------------------------------\n");
        // Customer-specific options can be added here
        printf("1. View Product Prices\n");
        printf("2. Add Product to Cart\n");
        printf("3. Submit Feedback\n");
        printf("4. Logout\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid choice. Please enter a valid number.\n");
            scanf("%*s"); // Clear input buffer
            continue;
        }

        switch (choice)
        {
        case 1:
            viewRetInv(goods, retProductCount);
            sleep(3);
            break;
        case 2:
        {
            char productName[MAX_LEN];
            int quantity;
            int retailerID;
            int addMore;
            do
            {
                printf("Enter retailer ID: ");
                scanf("%d", &retailerID);
                printf("Enter product name: ");
                scanf("%s", productName);
                printf("Enter quantity: ");
                scanf("%d", &quantity);
                addToCart(&cart, goods, retProductCount, productName, quantity, retailerID);
                printf("Would you like to:\n");
                printf("1. Add more products\n");
                printf("2. Generate Invoice\n");
                printf("Enter your choice: ");
                if (scanf("%d", &addMore) != 1)
                {
                    printf("Invalid choice. Please enter a valid number.\n");
                    scanf("%*s"); // Clear input buffer
                    addMore = 1; // Default to adding more products if input is invalid
                }
                if (addMore == 2)
                {
                    generateInvoice(&cart);
                    addMore = 0; // Exit loop after generating invoice
                    sleep(3);
                }
            }
            while (addMore == 1);
            break;
        }
        case 3:
            take_feedback();
            break;
        case 4:
            printf("Logging out...\n");
            sleep(2);
            break;
        default:
            printf("Invalid choice. Please enter a number between 1 and 4.\n");
        }
    }
    while (choice != 4);
}



void addToCart(Cart *cart, RetailerInv goods[], int retProductCount, const char productName[], int quantity, int retailerID)
{
    int found = 0;
    for (int i = 0; i < retProductCount; i++)
    {
        if (strcmp(goods[i].productName, productName) == 0 && goods[i].RetailerID == retailerID)
        {
            found = 1;
            // Check if the requested quantity is available in stock
            if (quantity <= goods[i].stock)
            {
                // Check if the product already exists in the cart
                int cartIndex = -1;
                for (int j = 0; j < cart->itemCount; j++)
                {
                    if (strcmp(cart->items[j].productName, productName) == 0 && cart->items[j].retailerID == retailerID)
                    {
                        cartIndex = j;
                        break;
                    }
                }

                // Update cart quantity if the product already exists
                if (cartIndex != -1)
                {
                    cart->items[cartIndex].quantity += quantity;
                    cart->items[cartIndex].totalPrice += quantity * goods[i].price; // Assuming Retail Price
                }
                else
                {
                    // Add new product to the cart
                    strcpy(cart->items[cart->itemCount].productName, productName);
                    cart->items[cart->itemCount].quantity = quantity;
                    cart->items[cart->itemCount].totalPrice = quantity * goods[i].price; // Assuming Retail Price
                    cart->items[cart->itemCount].retailerID = retailerID;
                    cart->itemCount++;
                }

                // Update the stock in the retailer's inventory
                goods[i].stock -= quantity;
                saveRetailerInv(goods, retProductCount);
            }
            else
            {
                printf("Error: Requested quantity exceeds available stock.\n");
            }
            break;
        }
    }
    if (!found)
    {
        printf("Error: Product not found in retailer inventory.\n");
    }
}


void generateInvoice(const Cart *cart)
{
    header();
    double totalAmount = 0;

    printf("\n**********************************************************************\n");
    printf("*                            INVOICE                                  *\n");
    printf("************************************************************************\n");
    printf("Customer Name: %-36s*\n", loggedInUserFullName);
    printf("---------------------------------------------------------------------\n");

     printf("%-15s %-25s %-10s %-10s*\n", "Retailer ID", "Product Name", "Price", "Quantity");
    printf("---------------------------------------------------------------------\n");

    for (int i = 0; i < cart->itemCount; i++)
        {
         printf("%-15d %-25s %-10.2lf %-10d*\n",
               cart->items[i].retailerID,
               cart->items[i].productName,
               cart->items[i].totalPrice,
               cart->items[i].quantity);
        totalAmount += cart->items[i].totalPrice;
    }

    printf("-----------------------------------------------------------------------\n");
    printf("Total items : %-37d*\n", cart->itemCount);
    printf("Total Amount: %-37.2lf*\n", totalAmount);
    printf("************************************************************************\n");
    printf("\n\n");
}


int main()
{
    system("color 0c");
//    system("color 8b");
//    system("color 8b");
//    system("color fc");

    header_main();
    sleep(2);

    int choice;
    loadUsersFromFile(users, &numUsers);

    do
    {
        header();
        printf("\nWelcome!\n");
        printf("----------------------------------------------------\n");
        printf("1. Login\n");
        printf("2. Sign up\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid choice. Please enter a valid number.\n");
            scanf("%*s"); // Clear input buffer
            continue;
        }

        switch (choice)
        {
        case 1:
            if (login(loggedInUserType))
            {
                if (strcmp(loggedInUserType, "farmer") == 0)
                {
                    farmerUI();
                }
                else if (strcmp(loggedInUserType, "customer") == 0)
                {
                    customerUI();
                }
                else if (strcmp(loggedInUserType, "retailer") == 0)
                {
                    retailerUI();
                }
                else if(strcmp(loggedInUserType, "Admin") == 0)
                {
                    adminUI();
                }
            }
            break;
        case 2:
            signup(users, &numUsers);
            saveUsersToFile(users, numUsers);
            break;
        case 3:
            printf("Exiting...\n");
            end();
            break;
        default:
            printf("Invalid choice. Please enter a number between 1 and 3.\n");
        }
    }
    while (choice != 3);

    return 0;
}



