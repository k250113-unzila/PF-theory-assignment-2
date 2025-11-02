#include <stdio.h>

// Define constants for bit positions
#define POWER_ON        0   // Bit 0
#define OVERLOAD        1   // Bit 1
#define MAINTENANCE     2   // Bit 2

#define ROWS 3  // You can change grid size as needed
#define COLS 3

// Function declarations
void updateStatus(int grid[ROWS][COLS], int row, int col, int flag, int set);
void queryStatus(int grid[ROWS][COLS], int row, int col);
void runDiagnostic(int grid[ROWS][COLS]);

int main() {
    int grid[ROWS][COLS] = {0}; // Initialize all statuses to 0 (all bits OFF)
    int choice, row, col, flag, set;

    while (1) {
        printf("\n=== IESCO Power Grid Monitoring System ===\n");
        printf("1. Update Sector Status\n");
        printf("2. Query Sector Status\n");
        printf("3. Run System Diagnostic\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter sector coordinates (row col): ");
                scanf("%d %d", &row, &col);
                if (row >= ROWS || col >= COLS || row < 0 || col < 0) {
                    printf("Invalid coordinates!\n");
                    break;
                }
                printf("Choose flag to modify:\n");
                printf("0 - Power Status\n1 - Overload Warning\n2 - Maintenance Required\n");
                printf("Enter flag number: ");
                scanf("%d", &flag);
                printf("Enter 1 to SET or 0 to CLEAR the flag: ");
                scanf("%d", &set);
                updateStatus(grid, row, col, flag, set);
                break;

            case 2:
                printf("Enter sector coordinates (row col): ");
                scanf("%d %d", &row, &col);
                if (row >= ROWS || col >= COLS || row < 0 || col < 0) {
                    printf("Invalid coordinates!\n");
                    break;
                }
                queryStatus(grid, row, col);
                break;

            case 3:
                runDiagnostic(grid);
                break;

            case 4:
                printf("Exiting system...\n");
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}

// Function to update sector status
void updateStatus(int grid[ROWS][COLS], int row, int col, int flag, int set) {
    if (set)
        grid[row][col] |= (1 << flag);   // Set bit
    else
        grid[row][col] &= ~(1 << flag);  // Clear bit

    printf("Sector (%d,%d) updated successfully.\n", row, col);
}

// Function to display status of a single sector
void queryStatus(int grid[ROWS][COLS], int row, int col) {
    int status = grid[row][col];

    printf("\nSector (%d,%d) Status Report:\n", row, col);
    printf("Power Status: %s\n", (status & (1 << POWER_ON)) ? "ON" : "OFF");
    printf("Overload Warning: %s\n", (status & (1 << OVERLOAD)) ? "Overloaded" : "Normal");
    printf("Maintenance Required: %s\n", (status & (1 << MAINTENANCE)) ? "Yes" : "No");
}

// Function to run system diagnostic
void runDiagnostic(int grid[ROWS][COLS]) {
    int overloadedCount = 0, maintenanceCount = 0;

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] & (1 << OVERLOAD))
                overloadedCount++;
            if (grid[i][j] & (1 << MAINTENANCE))
                maintenanceCount++;
        }
    }

    printf("\n=== System Diagnostic Report ===\n");
    printf("Total Overloaded Sectors: %d\n", overloadedCount);
    printf("Total Sectors Requiring Maintenance: %d\n", maintenanceCount);
}

