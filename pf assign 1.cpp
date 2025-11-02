#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 50
#define LOW_STOCK_THRESHOLD 5

// Function prototypes
void mainMenu(int *isbns, char titles[][MAX_TITLE_LENGTH], float *prices, int *quantities, int *bookCount);
void addNewBook(int *isbns, char titles[][MAX_TITLE_LENGTH], float *prices, int *quantities, int *bookCount);
void processSale(int *isbns, int *quantities, int bookCount);
void generateLowStockReport(int *isbns, char titles[][MAX_TITLE_LENGTH], float *prices, int *quantities, int bookCount);
int findBookIndex(int isbn, const int *isbns, int bookCount);

int main() {
    // Parallel arrays for book data
    int isbns[MAX_BOOKS];
    char titles[MAX_BOOKS][MAX_TITLE_LENGTH];
    float prices[MAX_BOOKS];
    int quantities[MAX_BOOKS];
    int bookCount = 0; // Tracks the current number of books

    mainMenu(isbns, titles, prices, quantities, &bookCount);

    return 0;
}

// Displays the main menu and handles user input
void mainMenu(int *isbns, char titles[][MAX_TITLE_LENGTH], float *prices, int *quantities, int *bookCount) {
    int choice;
    do {
        printf("\n--- Liberty Books Inventory System ---\n");
        printf("1. Add New Book\n");
        printf("2. Process a Sale\n");
        printf("3. Generate Low-Stock Report\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addNewBook(isbns, titles, prices, quantities, bookCount);
                break;
            case 2:
                processSale(isbns, quantities, *bookCount);
                break;
            case 3:
                generateLowStockReport(isbns, titles, prices, quantities, *bookCount);
                break;
            case 4:
                printf("Exiting program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);
}

// Adds a new book to the inventory
void addNewBook(int *isbns, char titles[][MAX_TITLE_LENGTH], float *prices, int *quantities, int *bookCount) {
    if (*bookCount >= MAX_BOOKS) {
        printf("Inventory is full. Cannot add more books.\n");
        return;
    }

    int newIsbn;
    printf("\n--- Add New Book ---\n");
    printf("Enter ISBN: ");
    scanf("%d", &newIsbn);

    if (findBookIndex(newIsbn, isbns, *bookCount) != -1) {
        printf("Error: A book with this ISBN already exists.\n");
        return;
    }

    isbns[*bookCount] = newIsbn;
    printf("Enter title: ");
    scanf(" %[^\n]", titles[*bookCount]); // Read a full line including spaces
    printf("Enter price: ");
    scanf("%f", &prices[*bookCount]);
    printf("Enter quantity: ");
    scanf("%d", &quantities[*bookCount]);

    (*bookCount)++;
    printf("Book added successfully!\n");
}

// Processes a sale, updating book quantities
void processSale(int *isbns, int *quantities, int bookCount) {
    int isbnToSell, copiesSold, index;
    printf("\n--- Process a Sale ---\n");
    printf("Enter ISBN of the book sold: ");
    scanf("%d", &isbnToSell);
    printf("Enter number of copies sold: ");
    scanf("%d", &copiesSold);

    index = findBookIndex(isbnToSell, isbns, bookCount);

    if (index == -1) {
        printf("Error: Book not found.\n");
        return;
    }

    if (quantities[index] < copiesSold) {
        printf("Error: Not enough stock available. Only %d copies remaining.\n", quantities[index]);
    } else {
        quantities[index] -= copiesSold;
        printf("Sale processed successfully. Remaining stock: %d\n", quantities[index]);
    }
}

// Generates and displays a report of low-stock books
void generateLowStockReport(int *isbns, char titles[][MAX_TITLE_LENGTH], float *prices, int *quantities, int bookCount) {
    int i;
    int foundLowStock = 0;
    printf("\n--- Low-Stock Report (Quantity < %d) ---\n", LOW_STOCK_THRESHOLD);
    
    for (i = 0; i < bookCount; i++) {
        if (quantities[i] < LOW_STOCK_THRESHOLD) {
            printf("ISBN: %d, Title: %s, Price: %.2f, Quantity: %d\n",
                   isbns[i], titles[i], prices[i], quantities[i]);
            foundLowStock = 1;
        }
    }

    if (!foundLowStock) {
        printf("No books are currently low on stock.\n");
    }
}

// Helper function to find a book's index by its ISBN
int findBookIndex(int isbn, const int *isbns, int bookCount) {
    int i;
    for (i = 0; i < bookCount; i++) {
        if (isbns[i] == isbn) {
            return i;
        }
    }
    return -1;
}

