#include <stdio.h>
#include <string.h>

struct Product {
    char id[20];
    char name[50];
    float importPrice;
    float sellPrice;
    int quantity;
};

void display(struct Product p) {
    printf("%-10s %-20s %-10.2f %-10.2f %-10d\n",
           p.id, p.name, p.importPrice, p.sellPrice, p.quantity);
}

int findIndex(struct Product products[], int n, char id[]) {
    for (int i = 0; i < n; i++)
        if (strcmp(products[i].id, id) == 0) return i;
    return -1;
}

void sortProducts(struct Product products[], int n, int type) {
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if ((type == 1 && products[i].sellPrice > products[j].sellPrice) ||
                (type == 2 && products[i].sellPrice < products[j].sellPrice)) {
                struct Product t = products[i];
                products[i] = products[j];
                products[j] = t;
            }
}

int main() {
    struct Product products[100];
    int n = 0, choice;
    float revenue = 0;

    while (1) {
        printf("\nMENU\n");
        printf("1. Nhap so luong va thong tin san pham\n");
        printf("2. Hien thi danh sach san pham\n");
        printf("3. Nhap san pham (them so luong)\n");
        printf("4. Cap nhat thong tin san pham\n");
        printf("5. Sap xep san pham theo gia (1:Tang 2:Giam)\n");
        printf("6. Tim kiem san pham\n");
        printf("7. Ban san pham\n");
        printf("8. Doanh thu hien tai\n");
        printf("9. Thoat\n");
        printf("Lua chon: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            printf("Nhap so luong san pham: ");
            scanf("%d", &n);
            getchar();
            for (int i = 0; i < n; i++) {
                printf("Ma: "); fgets(products[i].id, 20, stdin);
                printf("Ten: "); fgets(products[i].name, 50, stdin);
                printf("Gia nhap: "); scanf("%f", &products[i].importPrice);
                printf("Gia ban: "); scanf("%f", &products[i].sellPrice);
                printf("So luong: "); scanf("%d", &products[i].quantity);
                getchar();
                revenue -= products[i].quantity * products[i].importPrice;
            }
        }

        else if (choice == 2) {
            printf("\n%-10s %-20s %-10s %-10s %-10s\n",
                   "Ma", "Ten", "Nhap", "Ban", "SL");
            for (int i = 0; i < n; i++) display(products[i]);
        }

        else if (choice == 3) {
            char id[20];
            int qty;
            float price;
            printf("Nhap ma san pham: ");
            fgets(id, 20, stdin);
            int idx = findIndex(products, n, id);
            printf("Nhap so luong: ");
            scanf("%d", &qty);
            getchar();
            if (idx != -1) {
                revenue -= qty * products[idx].importPrice;
                products[idx].quantity += qty;
            } else {
                printf("Gia nhap: "); scanf("%f", &price);
                getchar();
                strcpy(products[n].id, id);
                printf("Ten: "); fgets(products[n].name, 50, stdin);
                products[n].importPrice = price;
                printf("Gia ban: "); scanf("%f", &products[n].sellPrice);
                printf("So luong: "); scanf("%d", &products[n].quantity);
                getchar();
                revenue -= products[n].quantity * products[n].importPrice;
                n++;
            }
        }

        else if (choice == 4) {
            char id[20];
            printf("Nhap ma san pham can cap nhat: ");
            fgets(id, 20, stdin);
            int idx = findIndex(products, n, id);
            if (idx == -1) printf("Khong tim thay.\n");
            else {
                printf("Ten: "); fgets(products[idx].name, 50, stdin);
                printf("Gia nhap: "); scanf("%f", &products[idx].importPrice);
                printf("Gia ban: "); scanf("%f", &products[idx].sellPrice);
                printf("So luong: "); scanf("%d", &products[idx].quantity);
                getchar();
            }
        }

        else if (choice == 5) {
            int type;
            printf("1. Tang\n2. Giam\nNhap: ");
            scanf("%d", &type);
            getchar();
            sortProducts(products, n, type);
        }

        else if (choice == 6) {
            char id[20];
            printf("Nhap ma san pham: ");
            fgets(id, 20, stdin);
            int idx = findIndex(products, n, id);
            if (idx == -1) printf("Khong tim thay.\n");
            else display(products[idx]);
        }

        else if (choice == 7) {
            char id[20];
            int qty;
            printf("Nhap ma san pham: ");
            fgets(id, 20, stdin);
            int idx = findIndex(products, n, id);
            if (idx == -1) printf("Khong tim thay.\n");
            else {
                if (products[idx].quantity == 0) {
                    printf("Het hang.\n");
                } else {
                    printf("Nhap so luong ban: ");
                    scanf("%d", &qty);
                    getchar();
                    if (qty > products[idx].quantity)
                        printf("Khong con du hang.\n");
                    else {
                        products[idx].quantity -= qty;
                        revenue += qty * products[idx].sellPrice;
                    }
                }
            }
        }

        else if (choice == 8) {
            printf("Doanh thu: %.2f\n", revenue);
        }

        else if (choice == 9) {
            break;
        }
    }
    return 0;
}

