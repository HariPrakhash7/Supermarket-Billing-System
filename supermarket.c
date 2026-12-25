#include <stdio.h>

#define FILE_NAME "products.dat"

struct Product {
    int id;
    char name[30];
    float price;
    int stock;
};

/* Discard the rest of a line after bad input */
static void clearInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* Find a product by ID; pos receives its place in the file */
int findProduct(FILE *fp, int id, struct Product *p, long *pos) {
    rewind(fp);
    while ((*pos = ftell(fp)), fread(p, sizeof *p, 1, fp) == 1)
        if (p->id == id) return 1;
    return 0;
}

/* Add a new product to the file */
void addProduct(void) {
    struct Product p, old;
    long pos;
    FILE *fp = fopen(FILE_NAME, "ab+");
    if (!fp) { printf("Cannot open file.\n"); return; }
    printf("Enter ID, name (no spaces), price, stock: ");
    if (scanf("%d %29s %f %d", &p.id, p.name, &p.price, &p.stock) != 4
        || p.price <= 0 || p.stock < 0) {
        printf("Invalid details.\n");
        clearInput();
    } else if (findProduct(fp, p.id, &old, &pos)) {
        printf("ID already exists.\n");
    } else {
        fseek(fp, 0, SEEK_END);
        fwrite(&p, sizeof p, 1, fp);
        printf("Product saved.\n");
    }
    fclose(fp);
}

/* Display every product */
void showProducts(void) {
    struct Product p;
    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) { printf("No products yet.\n"); return; }
    printf("\nID    Name           Price   Stock\n");
    while (fread(&p, sizeof p, 1, fp) == 1)
        printf("%-5d %-12s %8.2f %6d\n", p.id, p.name, p.price, p.stock);
    fclose(fp);
}

/* Bill several items and reduce stock */
void makeBill(void) {
    struct Product p;
    long pos;
    int id, qty;
    float total = 0;
    FILE *fp = fopen(FILE_NAME, "rb+");
    if (!fp) { printf("No products yet.\n"); return; }
    while (1) {
        printf("Product ID (0 to finish): ");
        if (scanf("%d", &id) != 1) { clearInput(); break; }
        if (id == 0) break;
        if (!findProduct(fp, id, &p, &pos)) {
            printf("Product not found.\n");
            continue;
        }
        printf("Quantity: ");
        if (scanf("%d", &qty) != 1) { clearInput(); break; }
        if (qty <= 0 || qty > p.stock) {
            printf("Invalid quantity. Stock: %d\n", p.stock);
            continue;
        }
        p.stock -= qty;
        fseek(fp, pos, SEEK_SET);
        fwrite(&p, sizeof p, 1, fp);
        fflush(fp);
        total += qty * p.price;
        printf("%s x %d = %.2f\n", p.name, qty, qty * p.price);
    }
    fclose(fp);
    printf("TOTAL AMOUNT: Rs. %.2f\n", total);
}

int main(void) {
    int choice;
    do {
        printf("\n== SUPERMARKET BILLING ==\n");
        printf("1.Add 2.View 3.Bill 4.Exit\nChoice: ");
        if (scanf("%d", &choice) != 1) {
            if (feof(stdin)) break;
            clearInput();
            choice = 0;
        }
        switch (choice) {
            case 1: addProduct(); break;
            case 2: showProducts(); break;
            case 3: makeBill(); break;
            case 4: printf("Thank you.\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 4);
    return 0;
}
