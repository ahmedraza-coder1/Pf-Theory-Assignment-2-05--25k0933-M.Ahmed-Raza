#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100

void addBook(int isbns[], char titles[][50], float prices[], int quantities[], int *count);
void processSale(int isbns[], int quantities[], int count);
void generateLowStockReport(int isbns[], char titles[][50], float prices[], int quantities[], int count);
int findBookByISBN(int isbns[], int count, int isbn);

int main() {
    int isbns[MAX_BOOKS];
    char titles[MAX_BOOKS][50];
    float prices[MAX_BOOKS];
    int quantities[MAX_BOOKS];
    int count = 0;
    int choice;

    do {
        printf("\n==============================\n");
        printf("   LIBERTY BOOKS INVENTORY\n");
        printf("==============================\n");
        printf("1. Add New Book\n");
        printf("2. Process a Sale\n");
        printf("3. Generate Low-Stock Report\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addBook(isbns, titles, prices, quantities, &count);
                break;
            case 2:
                processSale(isbns, quantities, count);
                break;
            case 3:
                generateLowStockReport(isbns, titles, prices, quantities, count);
                break;
            case 4:
                printf("Exiting program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}

int findBookByISBN(int isbns[], int count, int isbn) {
    for (int i = 0; i < count; i++) {
        if (isbns[i] == isbn)
            return i;
    }
    return -1;
}

void addBook(int isbns[], char titles[][50], float prices[], int quantities[], int *count) {
    if (*count >= MAX_BOOKS) {
        printf("Inventory full! Cannot add more books.\n");
        return;
    }

    int isbn;
    printf("Enter ISBN: ");
    scanf("%d", &isbn);

    if (findBookByISBN(isbns, *count, isbn) != -1) {
        printf("A book with ISBN %d already exists.\n", isbn);
        return;
    }

    isbns[*count] = isbn;
    printf("Enter Title: ");
    getchar();
    fgets(titles[*count], 50, stdin);
    titles[*count][strcspn(titles[*count], "\n")] = '\0';

    printf("Enter Price: ");
    scanf("%f", &prices[*count]);

    printf("Enter Quantity: ");
    scanf("%d", &quantities[*count]);

    (*count)++;
    printf("Book added successfully!\n");
}

void processSale(int isbns[], int quantities[], int count) {
    int isbn, soldQty;
    printf("Enter ISBN of the book sold: ");
    scanf("%d", &isbn);

    int index = findBookByISBN(isbns, count, isbn);
    if (index == -1) {
        printf("Book not found in inventory.\n");
        return;
    }

    printf("Enter number of copies sold: ");
    scanf("%d", &soldQty);

    if (soldQty > quantities[index]) {
        printf("Error: Not enough stock available (Only %d in stock).\n", quantities[index]);
    } else {
        quantities[index] -= soldQty;
        printf("Sale processed successfully. Remaining stock: %d\n", quantities[index]);
    }
}

void generateLowStockReport(int isbns[], char titles[][50], float prices[], int quantities[], int count) {
    int found = 0;
    printf("\nLow-Stock Report (Less than 5 units):\n");
    printf("-------------------------------------------------\n");
    printf("%-10s %-30s %-10s %-10s\n", "ISBN", "Title", "Price", "Qty");
    printf("-------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        if (quantities[i] < 5) {
            printf("%-10d %-30s %-10.2f %-10d\n", isbns[i], titles[i], prices[i], quantities[i]);
            found = 1;
        }
    }

    if (!found)
        printf("All books are sufficiently stocked.\n");
}


