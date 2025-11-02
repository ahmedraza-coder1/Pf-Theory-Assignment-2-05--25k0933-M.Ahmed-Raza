#include <stdio.h>
#include <string.h>

#define MAX_PRODUCTS 4
#define MAX_CART_ITEMS 10

void getCustomerInfo(char name[], char cnic[]);
void displayInventory(int productCodes[], int quantities[], int prices[]);
void addToCart(int productCodes[], int quantities[], int prices[], int cartCodes[], int cartQty[], int *cartCount);
void updateInventory(int productCodes[], int quantities[], int cartCodes[], int cartQty[], int cartCount);
float displayTotalBill(int productCodes[], int prices[], int cartCodes[], int cartQty[], int cartCount);
void showInvoice(char name[], char cnic[], float totalBill, float discountedBill, int hasDiscount);

int main() {
    int productCodes[MAX_PRODUCTS] = {1, 2, 3, 4};
    int quantities[MAX_PRODUCTS] = {50, 10, 20, 8};
    int prices[MAX_PRODUCTS] = {100, 200, 300, 150};

    int cartCodes[MAX_CART_ITEMS];
    int cartQty[MAX_CART_ITEMS];
    int cartCount = 0;

    char customerName[50];
    char customerCNIC[20];
    float totalBill = 0.0, discountedBill = 0.0;
    int hasDiscount = 0;
    int choice;

    do {
        printf("\n=============================\n");
        printf("  SUPERMARKET MANAGEMENT\n");
        printf("=============================\n");
        printf("1. Enter Customer Information\n");
        printf("2. Display Inventory\n");
        printf("3. Add Item to Cart\n");
        printf("4. Display Total Bill\n");
        printf("5. Show Invoice\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                getCustomerInfo(customerName, customerCNIC);
                break;
            case 2:
                displayInventory(productCodes, quantities, prices);
                break;
            case 3:
                addToCart(productCodes, quantities, prices, cartCodes, cartQty, &cartCount);
                break;
            case 4:
                totalBill = displayTotalBill(productCodes, prices, cartCodes, cartQty, cartCount);
                updateInventory(productCodes, quantities, cartCodes, cartQty, cartCount);

                char promo[20];
                printf("Do you have a promocode? (Enter code or 'no'): ");
                scanf("%s", promo);

                if (strcmp(promo, "Eid2025") == 0) {
                    discountedBill = totalBill * 0.75;
                    hasDiscount = 1;
                    printf("Promocode applied! 25%% discount given.\n");
                } else {
                    discountedBill = totalBill;
                    hasDiscount = 0;
                    printf("No discount applied.\n");
                }
                break;
            case 5:
                showInvoice(customerName, customerCNIC, totalBill, discountedBill, hasDiscount);
                break;
            case 6:
                printf("Exiting system. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while(choice != 6);

    return 0;
}

void getCustomerInfo(char name[], char cnic[]) {
    printf("Enter customer name: ");
    getchar();
    fgets(name, 50, stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("Enter CNIC number: ");
    scanf("%s", cnic);
    printf("Customer information recorded successfully.\n");
}

void displayInventory(int productCodes[], int quantities[], int prices[]) {
    printf("\n%-10s %-15s %-15s\n", "Code", "Quantity", "Price");
    printf("---------------------------------------\n");
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        printf("%-10d %-15d %-15d\n", productCodes[i], quantities[i], prices[i]);
    }
}

void addToCart(int productCodes[], int quantities[], int prices[], int cartCodes[], int cartQty[], int *cartCount) {
    int code, qty;
    printf("Enter product code to add: ");
    scanf("%d", &code);
    int found = 0;

    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (productCodes[i] == code) {
            found = 1;
            printf("Enter quantity: ");
            scanf("%d", &qty);
            if (qty > quantities[i]) {
                printf("Insufficient stock. Available: %d\n", quantities[i]);
                return;
            }
            cartCodes[*cartCount] = code;
            cartQty[*cartCount] = qty;
            (*cartCount)++;
            printf("Item added to cart successfully.\n");
            break;
        }
    }

    if (!found) printf("Invalid product code!\n");
}

void updateInventory(int productCodes[], int quantities[], int cartCodes[], int cartQty[], int cartCount) {
    for (int i = 0; i < cartCount; i++) {
        for (int j = 0; j < MAX_PRODUCTS; j++) {
            if (cartCodes[i] == productCodes[j]) {
                quantities[j] -= cartQty[i];
                break;
            }
        }
    }
}

float displayTotalBill(int productCodes[], int prices[], int cartCodes[], int cartQty[], int cartCount) {
    float total = 0.0;
    printf("\n%-10s %-15s %-15s\n", "Code", "Quantity", "Subtotal");
    printf("---------------------------------------\n");
    for (int i = 0; i < cartCount; i++) {
        for (int j = 0; j < MAX_PRODUCTS; j++) {
            if (cartCodes[i] == productCodes[j]) {
                float subtotal = prices[j] * cartQty[i];
                printf("%-10d %-15d %-15.2f\n", cartCodes[i], cartQty[i], subtotal);
                total += subtotal;
            }
        }
    }
    printf("---------------------------------------\n");
    printf("Total Bill: %.2f\n", total);
    return total;
}

void showInvoice(char name[], char cnic[], float totalBill, float discountedBill, int hasDiscount) {
    printf("\n=========== INVOICE ===========\n");
    printf("Customer Name : %s\n", name);
    printf("CNIC          : %s\n", cnic);
    printf("--------------------------------\n");
    printf("Total Bill    : %.2f\n", totalBill);
    if (hasDiscount) {
        printf("Discounted Bill (25%% off): %.2f\n", discountedBill);
    } else {
        printf("Final Bill    : %.2f\n", discountedBill);
    }
    printf("================================\n");
}

