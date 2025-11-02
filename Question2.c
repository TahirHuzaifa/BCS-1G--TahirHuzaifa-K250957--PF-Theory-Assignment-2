#include <stdio.h>

int customer_info(int CNIC[4], char customer_name[4][50], int current_customer) {
    printf("\nEnter Customer Name: ");
    scanf(" %[^\n]", customer_name[current_customer]);
    printf("Enter Customer CNIC Number: ");
    scanf("%d", &CNIC[current_customer]);
    printf("Customer details have been added successfully.\n");
    current_customer += 1;
    return current_customer;
}

void Display_Inventory(int product_code[4], int quantities[4], float prices[4]) {
    int i;
    printf("\n*** Inventory Details ***\n");
    printf("Product Code\tQuantity in Stock\tPrice per Product\n");
    for (i = 0; i < 4; i++) {
        printf("%d\t\t%d\t\t\t%.2f\n", product_code[i], quantities[i], prices[i]);
    }
}

void Update_Inventory(int pcode, int quantity_sold, int product_code[4], int quantities[4]) {
    int found = 0, i;
    for (i = 0; i < 4; i++) {
        if (pcode == product_code[i]) {
            if (quantity_sold <= quantities[i]) {
                quantities[i] -= quantity_sold;
                printf("Inventory updated successfully.\n");
            } else {
                printf("Not enough stock available.\n");
            }
            found = 1;
            break;
        }
    }
    if (found == 0) {
        printf("Item not found in the inventory.\n");
    }
}

int Add_to_Cart(int product_code[4], int quantities[4], float prices[4], int cart_code[10], int cart_qty[10], int *cart_count) {
    int choice, pcode, qty;
    do {
        printf("\n1: Add a new item\n0: Stop adding\nEnter your choice: ");
        scanf("%d", &choice);
        if (choice == 1) {
            printf("Enter Product Code: ");
            scanf("%d", &pcode);
            printf("Enter Quantity: ");
            scanf("%d", &qty);
            cart_code[*cart_count] = pcode;
            cart_qty[*cart_count] = qty;
            (*cart_count)++;
            Update_Inventory(pcode, qty, product_code, quantities);
        }
    } while (choice != 0);
    return *cart_count;
}


float Display_Bill(int cart_code[10], int cart_qty[10], int cart_count, int product_code[4], float prices[4]) {
    float total = 0;
    int i, j, voucher;
    for (i = 0; i < cart_count; i++) {
        for (j = 0; j < 4; j++) {
            if (cart_code[i] == product_code[j]) {
                total += cart_qty[i] * prices[j];
            }
        }
    }
    printf("\nDo you have a promo code 'Eid2025'? Enter 1 for YES, 0 for NO: ");
    scanf("%d", &voucher);
    if (voucher == 1) {
        total = total * 0.75; 
        printf("Discount applied (25%% off)\n");
    }
    printf("Total Bill = %.2f\n", total);
    return total;
}


void Show_Invoice(char customer_name[4][50], int CNIC[4], int current_customer, float total) {
    printf("\n*** Invoice ***\n");
    if (current_customer > 0) {
        printf("Customer Name: %s\n", customer_name[current_customer - 1]);
        printf("Customer CNIC: %d\n", CNIC[current_customer - 1]);
    }
    printf("Final Bill (with/without discount): %.2f\n", total);
}

int main() {
    int CNIC[4] = {0};
    char customer_name[4][50];
    int product_code[4] = {001, 002, 003, 004};
    int quantities[4] = {50, 10, 20, 8};
    float prices[4] = {100, 200, 300, 150};

    int cart_code[10], cart_qty[10], cart_count = 0;
    int current_customer = 0;
    float total = 0;
    int userChoice;

    do {
        printf("\n=== Main Menu ===\n");
        printf("1 : Customer Information\n");
        printf("2 : Display Inventory\n");
        printf("3 : Add item to cart\n");
        printf("4 : Display total bill\n");
        printf("5 : Show invoice\n");
        printf("6 : Exit the system\n");
        printf("Enter your choice: ");
        scanf("%d", &userChoice);

        switch (userChoice) {
            case 1:
                current_customer = customer_info(CNIC, customer_name, current_customer);
                break;
            case 2:
                Display_Inventory(product_code, quantities, prices);
                break;
            case 3:
                Add_to_Cart(product_code, quantities, prices, cart_code, cart_qty, &cart_count);
                break;
            case 4:
                total = Display_Bill(cart_code, cart_qty, cart_count, product_code, prices);
                break;
            case 5:
                Show_Invoice(customer_name, CNIC, current_customer, total);
                break;
            case 6:
                printf("\nSystem exited successfully.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (userChoice != 6);

    return 0;
}
