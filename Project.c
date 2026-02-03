#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define PHONE_LEN 10

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    float qty_std;
    float price;
    float total;
    int unit;
} Item;

Item cart[MAX_ITEMS];
int itemCount = 0;

// ------------------- UTILITY FUNCTIONS -----------------------

void chomp(char *s){
    size_t L = strlen(s);
    if(L > 0 && s[L-1] == '\n') s[L-1] = '\0';
}

int isValidLettersOnly(const char *s){
    int seen = 0;
    for(int i = 0; s[i]; i++){
        if(s[i] == ' ') continue;
        if(!isalpha((unsigned char)s[i])) return 0;
        seen = 1;
    }
    return seen;
}

int isValidPhone(const char *s){
    if(strlen(s) != PHONE_LEN) return 0;
    for(int i = 0; s[i]; i++) 
        if(!isdigit((unsigned char)s[i])) return 0;
    return 1;
}

void inputLine(char *buf, int size){
    fgets(buf, size, stdin);
    chomp(buf);
}

int inputPositiveInt(const char *prompt){
    char buf[100];
    while(1){
        printf("%s", prompt);
        inputLine(buf, sizeof(buf));
        int valid = 1;
        for(int i = 0; buf[i]; i++){
            if(!isdigit((unsigned char)buf[i])) valid = 0;
        }
        if(!valid || atoi(buf) <= 0){
            printf("Invalid! Enter positive integer.\n");
            continue;
        }
        return atoi(buf);
    }
}

double inputPositiveFloat(const char *prompt){
    char buf[100];
    while(1){
        printf("%s", prompt);
        inputLine(buf, sizeof(buf));
        int dots = 0, valid = 1;
        for(int i = 0; buf[i]; i++){
            if(buf[i] == '.') dots++;
            else if(!isdigit((unsigned char)buf[i])) valid = 0;
        }
        if(!valid || dots > 1 || atof(buf) <= 0){
            printf("Invalid number.\n");
            continue;
        }
        return atof(buf);
    }
}

void inputItemName(char *out, int size){
    char buf[200];
    while(1){
        printf("Enter item name: ");
        inputLine(buf, sizeof(buf));
        if(isValidLettersOnly(buf)){
            strncpy(out, buf, size);
            return;
        }
        printf("Invalid! Letters and spaces only.\n");
    }
}

void inputCustomerName(char *out, int size){
    char buf[200];
    while(1){
        printf("Enter customer name: ");
        inputLine(buf, sizeof(buf));
        if(isValidLettersOnly(buf)){
            strncpy(out, buf, size);
            return;
        }
        printf("Invalid name.\n");
    }
}

void inputPhone(char *out, int size){
    char buf[50];
    while(1){
        printf("Enter phone number (10 digits): ");
        inputLine(buf, sizeof(buf));
        if(isValidPhone(buf)){
            strncpy(out, buf, size);
            return;
        }
        printf("Invalid phone number.\n");
    }
}

int idExists(int id){
    for(int i = 0; i < itemCount; i++)
        if(cart[i].id == id) return 1;
    return 0;
}

// ------------------- ADD ITEM -----------------------

void addItem(){
    if(itemCount >= MAX_ITEMS){
        printf("Cart full!\n");
        return;
    }

    int id;
    do {
        id = inputPositiveInt("Enter item ID: ");
        if(idExists(id)) printf("ID already exists. Enter unique ID.\n");
    } while(idExists(id));

    char name[MAX_NAME_LEN];
    inputItemName(name, sizeof(name));

    printf("Choose unit:\n");
    printf("1) Kilogram (kg)\n2) Liter (L)\n3) Pieces (pcs)\n");

    int unit;
    while(1){
        unit = inputPositiveInt("Enter choice (1-3): ");
        if(unit >= 1 && unit <= 3) break;
        printf("Invalid choice.\n");
    }

    double qty = inputPositiveFloat("Enter quantity: ");
    double price = inputPositiveFloat(
        (unit == 3) ? "Enter price per piece: " : "Enter price per standard unit (kg or liter): "
    );

    Item it;
    it.id = id;
    strcpy(it.name, name);
    it.unit = unit;
    it.qty_std = qty;
    it.price = price;
    it.total = qty * price;

    cart[itemCount++] = it;
    printf("Item added successfully!\n");
}

// ------------------- DISPLAY CART -----------------------

void displayCart(){
    if(itemCount == 0){
        printf("Cart empty.\n");
        return;
    }
    printf("\n---------------- CURRENT CART ----------------\n");
    printf("%-5s %-20s %-10s %-10s %-10s\n",
           "ID","Name","Qty","Price","Total");
    printf("----------------------------------------------\n");

    for(int i=0;i<itemCount;i++){
        printf("%-5d %-20s %-10.3f %-10.2f %-10.2f\n",
               cart[i].id, cart[i].name, cart[i].qty_std,
               cart[i].price, cart[i].total);
    }
}

// ------------------- UPDATE CART ITEM -----------------------

void updateItem(){
    if(itemCount == 0){
        printf("Cart is empty.\n");
        return;
    }

    int id = inputPositiveInt("Enter item ID to update: ");
    int idx = -1;
    for(int i = 0; i < itemCount; i++){
        if(cart[i].id == id){
            idx = i;
            break;
        }
    }

    if(idx == -1){
        printf("Item ID not found in cart.\n");
        return;
    }

    printf("Updating item: %s\n", cart[idx].name);

    // Update quantity
    double qty = inputPositiveFloat("Enter new quantity: ");
    cart[idx].qty_std = qty;

    // Update price
    double price = inputPositiveFloat("Enter new price: ");
    cart[idx].price = price;

    cart[idx].total = qty * price;
    printf("Item updated successfully!\n");
}

// ------------------- GENERATE BILL -----------------------

void generateBill(){
    if(itemCount == 0){
        printf("Cart empty!\n");
        return;
    }

    char customer[MAX_NAME_LEN];
    char phone[20];
    inputCustomerName(customer, sizeof(customer));
    inputPhone(phone, sizeof(phone));

    char filename[100];
    sprintf(filename, "customer_%s.dat", phone);

    double prevPurchase = 0;
    FILE *fp = fopen(filename, "r");
    if(fp){
        fscanf(fp, "%lf", &prevPurchase);
        fclose(fp);
    }

    double subtotal = 0;
    for(int i = 0; i < itemCount; i++)
        subtotal += cart[i].total;

    double combinedTotal = prevPurchase + subtotal;
    double discRate = 0;

    if(combinedTotal > 20000) discRate = 15;
    else if(combinedTotal > 10000) discRate = 10;
    else if(combinedTotal > 5000) discRate = 5;

    double discount = subtotal * (discRate / 100.0);
    double taxable = subtotal - discount;
    double gst = taxable * 0.18;
    double grand = taxable + gst;

    double newTotal = prevPurchase + grand;

    fp = fopen(filename, "w");
    if(fp){
        fprintf(fp, "%.2f", newTotal);
        fclose(fp);
    }

    time_t t = time(NULL);
    char ts[100];
    strftime(ts, sizeof(ts), "%d-%m-%Y %H:%M:%S", localtime(&t));

    printf("\n================ SUPER MARKET BILL ================\n");
    printf("Time: %s\nCustomer: %s\nPhone: %s\n", ts, customer, phone);

    printf("---------------------------------------------------\n");
    printf("%-5s %-20s %-10s %-10s %-10s\n",
           "ID","Name","Qty","Price","Total");

    for(int i=0;i<itemCount;i++){
        printf("%-5d %-20s %-10.3f %-10.2f %-10.2f\n",
               cart[i].id, cart[i].name, cart[i].qty_std,
               cart[i].price, cart[i].total);
    }

    printf("---------------------------------------------------\n");
    printf("Previous Purchase    : %.2f\n", prevPurchase);
    printf("Current Subtotal     : %.2f\n", subtotal);
    printf("Combined Total       : %.2f\n", combinedTotal);
    printf("Discount (%.0f%%)      : %.2f\n", discRate, discount);
    printf("Taxable Amount       : %.2f\n", taxable);
    printf("GST (18%%)            : %.2f\n", gst);
    printf("Grand Total          : %.2f\n", grand);
    printf("UPDATED TOTAL (Saved): %.2f\n", newTotal);
    printf("===================================================\n");

    // Save bill
    fp = fopen("bill.txt", "w");
    if(fp){
        fprintf(fp, "SUPER MARKET BILL\nTime: %s\nCustomer: %s\nPhone: %s\n\n",
                ts, customer, phone);

        fprintf(fp, "%-5s %-20s %-10s %-10s %-10s\n",
                "ID","Name","Qty","Price","Total");

        for(int i=0;i<itemCount;i++){
            fprintf(fp, "%-5d %-20s %-10.3f %-10.2f %-10.2f\n",
                    cart[i].id, cart[i].name, cart[i].qty_std,
                    cart[i].price, cart[i].total);
        }

        fprintf(fp,
            "\nPrevious Purchase: %.2f\n"
            "Current Subtotal: %.2f\n"
            "Combined Total: %.2f\n"
            "Discount: %.2f\nGST: %.2f\nGrand Total: %.2f\n",
            prevPurchase, subtotal, combinedTotal, discount, gst, grand
        );

        fclose(fp);
        printf("Bill saved to bill.txt\n");
    }
}

// ------------------- MAIN MENU -----------------------

int main(){
    while(1){
        printf("\n=============== MENU ===============\n");
        printf("1. Add Item\n");
        printf("2. Display Cart\n");
        printf("3. Generate Bill\n");
        printf("4. Clear Cart\n");
        printf("5. Exit\n");
        printf("6. Update Cart Item\n");
        printf("Enter choice: ");

        int ch = inputPositiveInt("");
        switch(ch){
            case 1: addItem(); break;
            case 2: displayCart(); break;
            case 3: generateBill(); break;
            case 4: itemCount = 0; printf("Cart cleared.\n"); break;
            case 5: return 0;
            case 6: updateItem(); break;
            default: printf("Invalid choice.\n");
        }
    }
}
