#include <stdio.h>

#define ROWS 3
#define COLS 3
#define POWER_ON 1
#define OVERLOAD 2
#define MAINTENANCE 4

void updateSectorStatus(int grid[ROWS][COLS]);
void querySectorStatus(int grid[ROWS][COLS]);
void runSystemDiagnostic(int grid[ROWS][COLS]);
void displayMenu();

int main() {
    int grid[ROWS][COLS] = {0};
    int choice;

    do {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                updateSectorStatus(grid);
                break;
            case 2:
                querySectorStatus(grid);
                break;
            case 3:
                runSystemDiagnostic(grid);
                break;
            case 4:
                printf("Exiting system. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Try again.\n");
        }
    } while (choice != 4);

    return 0;
}

void displayMenu() {
    printf("\n=================================\n");
    printf("  IESCO Power Grid Monitoring\n");
    printf("=================================\n");
    printf("1. Update Sector Status\n");
    printf("2. Query Sector Status\n");
    printf("3. Run System Diagnostic\n");
    printf("4. Exit\n");
    printf("Enter your choice: ");
}

void updateSectorStatus(int grid[ROWS][COLS]) {
    int row, col, flag, action;
    printf("Enter sector coordinates (row col): ");
    scanf("%d %d", &row, &col);

    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        printf("Invalid coordinates.\n");
        return;
    }

    printf("Select flag to modify:\n");
    printf("1. Power Status\n");
    printf("2. Overload Warning\n");
    printf("3. Maintenance Required\n");
    printf("Enter your choice: ");
    scanf("%d", &flag);

    printf("1. Set Flag\n2. Clear Flag\nEnter action: ");
    scanf("%d", &action);

    int mask = 0;
    switch (flag) {
        case 1: mask = POWER_ON; break;
        case 2: mask = OVERLOAD; break;
        case 3: mask = MAINTENANCE; break;
        default: printf("Invalid flag.\n"); return;
    }

    if (action == 1)
        grid[row][col] |= mask;
    else if (action == 2)
        grid[row][col] &= ~mask;
    else {
        printf("Invalid action.\n");
        return;
    }

    printf("Sector (%d,%d) updated successfully.\n", row, col);
}

void querySectorStatus(int grid[ROWS][COLS]) {
    int row, col;
    printf("Enter sector coordinates (row col): ");
    scanf("%d %d", &row, &col);

    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        printf("Invalid coordinates.\n");
        return;
    }

    int status = grid[row][col];
    printf("\nSector (%d,%d) Status Report:\n", row, col);
    printf("--------------------------------\n");
    printf("Power Status       : %s\n", (status & POWER_ON) ? "ON" : "OFF");
    printf("Overload Warning   : %s\n", (status & OVERLOAD) ? "OVERLOADED" : "Normal");
    printf("Maintenance Needed : %s\n", (status & MAINTENANCE) ? "Yes" : "No");
}

void runSystemDiagnostic(int grid[ROWS][COLS]) {
    int overloadCount = 0, maintenanceCount = 0;

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] & OVERLOAD)
                overloadCount++;
            if (grid[i][j] & MAINTENANCE)
                maintenanceCount++;
        }
    }

    printf("\n===== SYSTEM DIAGNOSTIC REPORT =====\n");
    printf("Total Sectors: %d\n", ROWS * COLS);
    printf("Overloaded Sectors     : %d\n", overloadCount);
    printf("Maintenance Required    : %d\n", maintenanceCount);
    printf("====================================\n");
}

