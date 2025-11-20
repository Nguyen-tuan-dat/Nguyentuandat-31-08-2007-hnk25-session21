#include <stdio.h>

struct Product {
    char name[50];
    float price;
    int quantity;
};

int main() {
    struct Product products[5];
    float totalValue = 0;
 
    for(int i = 0; i < 5; i++) {
        printf("Nhap ten san pham %d: ", i + 1);
        fgets(products[i].name, sizeof(products[i].name), stdin);

        printf("Nhap gia san pham %d: ", i + 1);
        scanf("%f", &products[i].price);

        printf("Nhap so luong san pham %d: ", i + 1);
        scanf("%d", &products[i].quantity);
        getchar(); 
        printf("\n");
    }
    for(int i = 0; i < 5; i++) {
        totalValue += products[i].price * products[i].quantity;
    }
    printf("Tong gia tri tat ca san pham: %.2f\n", totalValue);

    return 0;
};
