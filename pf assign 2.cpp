#include <stdio.h>
#include <string.h>

#define MAX_PRODUCTS 50
#define MAX_ITEMS_IN_CART 50
#define PROMO_CODE "Eid2025"
#define DISCOUNT_PERCENTAGE 0.25

// --- Global Data Structures ---
// Inventory data
char productNames[MAX_PRODUCTS][50] = {"Apple", "Bread", "Milk", "Eggs", "Chicken"};
float productPrices[MAX_PRODUCTS] = {1.50, 2.00, 3.50, 4.00, 10.00};
int productQuantities[MAX_PRODUCTS] = {50, 30, 20, 40, 15};
int numProducts = 5;

// Customer and invoice data
char customerName[50];
char customerCNIC[16];
int cartProductIndices[MAX_ITEMS_IN_CART];
int cartQuantities[MAX_ITEMS_IN_CART];
int cartItemCount = 0;
float totalBill = 0.0;
float finalBill = 0.0;

// --- Function Prototypes ---
void showMainMenu();
void getCustomerInfo();
void displayInventory();
void addToCart();
void updateInventory(int productIndex, int quantitySold);
void displayTotalBill();
void showInvoice();
void resetCartAndCustomer();

// --- Main Function ---
int main() {
    int choice;
    do {
        showMainMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                getCustomerInfo();
                break;
            case 2:
                displayInventory();
                break;
            case 3:
                addToCart();
                break;
            case 4:
                displayTotalBill();
                break;
            case 5:
                showInvoice();
                break;
            case 6:
                printf("Exiting the system. Thank you!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}

// --- Function Definitions ---

/**
 * @brief Displays the main menu for the application.
 */
void showMainMenu() {
    printf("\n--- Supermarket Management System ---\n");
    printf("1. Enter Customer Information\n");
    printf("2. Display Inventory\n");
    printf("3. Add Item to Cart\n");
    printf("4. Display Total Bill\n");
    printf("5. Show Invoice\n");
    printf("6. Exit System\n");
}

/**
 * @brief Prompts the user to enter customer's name and CNIC.
 */
void getCustomerInfo() {
    printf("\n--- Customer Information ---\n");
    printf("Enter customer name: ");
    scanf(" %[^\n]", customerName); // Reads a full line
    printf("Enter customer CNIC (e.g., 42101-1234567-8): ");
    scanf(" %[^\n]", customerCNIC); // Reads a full line
    printf("Customer information saved.\n");
}

/**
 * @brief Displays the list of all products in the inventory.
 */
void displayInventory() {
    printf("\n--- Supermarket Inventory ---\n");
    printf("%-5s %-20s %-10s %-10s\n", "ID", "Product", "Price", "In Stock");
    printf("--------------------------------------------\n");
    for (int i = 0; i < numProducts; i++) {
        printf("%-5d %-20s %-10.2f %-10d\n", i, productNames[i], productPrices[i], productQuantities[i]);
    }
}

/**
 * @brief Allows the user to add items to the shopping cart.
 */
void addToCart() {
    int id, quantity;
    printf("\n--- Add Item to Cart ---\n");
    displayInventory();
    
    if (cartItemCount >= MAX_ITEMS_IN_CART) {
        printf("Cart is full. Cannot add more items.\n");
        return;
    }

    printf("Enter product ID to add to cart: ");
    scanf("%d", &id);

    if (id < 0 || id >= numProducts) {
        printf("Invalid product ID.\n");
        return;
    }

    printf("Enter quantity: ");
    scanf("%d", &quantity);

    if (quantity <= 0) {
        printf("Quantity must be greater than 0.\n");
        return;
    }

    if (productQuantities[id] < quantity) {
        printf("Error: Insufficient stock. Only %d items of '%s' are available.\n", productQuantities[id], productNames[id]);
        return;
    }

    cartProductIndices[cartItemCount] = id;
    cartQuantities[cartItemCount] = quantity;
    cartItemCount++;

    // Immediately update inventory
    updateInventory(id, quantity);
    printf("%d x '%s' added to cart.\n", quantity, productNames[id]);
}

/**
 * @brief Updates the inventory after an item is purchased.
 * @param productIndex The index of the product in the inventory.
 * @param quantitySold The number of items sold.
 */
void updateInventory(int productIndex, int quantitySold) {
    if (productIndex >= 0 && productIndex < numProducts) {
        productQuantities[productIndex] -= quantitySold;
    }
}

/**
 * @brief Calculates and displays the total bill with and without discount.
 */
void displayTotalBill() {
    printf("\n--- Total Bill ---\n");
    if (cartItemCount == 0) {
        printf("Cart is empty.\n");
        return;
    }

    totalBill = 0.0;
    for (int i = 0; i < cartItemCount; i++) {
        totalBill += productPrices[cartProductIndices[i]] * cartQuantities[i];
    }
    
    printf("Subtotal: Rs. %.2f\n", totalBill);
    finalBill = totalBill;

    char promoCodeInput[20];
    printf("Do you have a promo code? (yes/no): ");
    scanf("%s", promoCodeInput);

    if (strcmp(promoCodeInput, "yes") == 0 || strcmp(promoCodeInput, "Yes") == 0) {
        printf("Enter promo code: ");
        scanf("%s", promoCodeInput);
        if (strcmp(promoCodeInput, PROMO_CODE) == 0) {
            finalBill = totalBill * (1.0 - DISCOUNT_PERCENTAGE);
            printf("Promo code '%s' applied. You get a 25%% discount.\n", PROMO_CODE);
            printf("Total after discount: Rs. %.2f\n", finalBill);
        } else {
            printf("Invalid promo code.\n");
        }
    }
    printf("Final bill amount: Rs. %.2f\n", finalBill);
}

/**
 * @brief Displays the complete invoice, including customer details and bill.
 */
void showInvoice() {
    printf("\n--- INVOICE ---\n");
    printf("Customer: %s\n", customerName);
    printf("CNIC: %s\n", customerCNIC);
    printf("--------------------------------------------\n");
    printf("%-5s %-20s %-10s %-10s %-10s\n", "ID", "Product", "Quantity", "Price", "Total");
    printf("--------------------------------------------\n");
    
    float originalTotal = 0.0;
    for (int i = 0; i < cartItemCount; i++) {
        int productIndex = cartProductIndices[i];
        float itemTotal = productPrices[productIndex] * cartQuantities[i];
        originalTotal += itemTotal;
        printf("%-5d %-20s %-10d %-10.2f %-10.2f\n",
               productIndex,
               productNames[productIndex],
               cartQuantities[i],
               productPrices[productIndex],
               itemTotal);
    }
    printf("--------------------------------------------\n");
    printf("Subtotal: Rs. %.2f\n", originalTotal);

    if (finalBill < originalTotal) {
        printf("Discount Applied: Rs. %.2f\n", originalTotal - finalBill);
        printf("Final Bill: Rs. %.2f\n", finalBill);
    } else {
        printf("Final Bill: Rs. %.2f\n", originalTotal);
    }
    
    printf("--------------------------------------------\n");
    printf("Thank you for shopping with us!\n");
    
    // Reset for the next customer
    resetCartAndCustomer();
}

/**
 * @brief Resets all customer and cart data for a new transaction.
 */
void resetCartAndCustomer() {
    cartItemCount = 0;
    totalBill = 0.0;
    finalBill = 0.0;
    strcpy(customerName, "");
    strcpy(customerCNIC, "");
}

