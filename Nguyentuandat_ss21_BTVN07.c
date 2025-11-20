#include <stdio.h>
#include <string.h>

#define MAX 100

struct Book {
    char maSach[20];
    char tenSach[50];
    char tacGia[50];
    float giaTien;
    char theLoai[30];
};

void printBook(struct Book b) {
    printf("\nMa sach: %s", b.maSach);
    printf("\nTen sach: %s", b.tenSach);
    printf("\nTac gia : %s", b.tacGia);
    printf("\nGia tien: %.2f", b.giaTien);
    printf("\nThe loai: %s\n", b.theLoai);
}

void nhapSach(struct Book books[], int *n) {
    printf("Nhap so luong sach: ");
    scanf("%d", n);
    getchar(); 

    for (int i = 0; i < *n; i++) {
        printf("\n=== Nhap thong tin sach thu %d ===\n", i + 1);

        printf("Ma sach: ");
        fgets(books[i].maSach, 20, stdin); books[i].maSach[strcspn(books[i].maSach, "\n")] = 0;

        printf("Ten sach: ");
        fgets(books[i].tenSach, 50, stdin); books[i].tenSach[strcspn(books[i].tenSach, "\n")] = 0;

        printf("Tac gia: ");
        fgets(books[i].tacGia, 50, stdin); books[i].tacGia[strcspn(books[i].tacGia, "\n")] = 0;

        printf("Gia tien: ");
        scanf("%f", &books[i].giaTien);
        getchar();

        printf("The loai: ");
        fgets(books[i].theLoai, 30, stdin); books[i].theLoai[strcspn(books[i].theLoai, "\n")] = 0;
    }
}

void hienThi(struct Book books[], int n) {
    if (n == 0) {
        printf("\nDanh sach rong!\n");
        return;
    }
    printf("\n======= DANH SACH SACH =======\n");
    for (int i = 0; i < n; i++) {
        printf("\n--- Sach thu %d ---\n", i + 1);
        printBook(books[i]);
    }
}

void themSach(struct Book books[], int *n) {
    if (*n >= MAX) {
        printf("Danh sach day, khong the them!\n");
        return;
    }

    int pos;
    printf("Nhap vi tri can them (0 -> %d): ", *n);
    scanf("%d", &pos); getchar();

    if (pos < 0 || pos > *n) {
        printf("Vi tri khong hop le!\n");
        return;
    }

    // Don phan tu
    for (int i = *n; i > pos; i--) {
        books[i] = books[i - 1];
    }

    // Nhap sach moi
    printf("=== Nhap thong tin sach moi ===\n");

    printf("Ma sach: ");
    fgets(books[pos].maSach, 20, stdin); books[pos].maSach[strcspn(books[pos].maSach, "\n")] = 0;

    printf("Ten sach: ");
    fgets(books[pos].tenSach, 50, stdin); books[pos].tenSach[strcspn(books[pos].tenSach, "\n")] = 0;

    printf("Tac gia: ");
    fgets(books[pos].tacGia, 50, stdin); books[pos].tacGia[strcspn(books[pos].tacGia, "\n")] = 0;

    printf("Gia tien: ");
    scanf("%f", &books[pos].giaTien); getchar();

    printf("The loai: ");
    fgets(books[pos].theLoai, 30, stdin); books[pos].theLoai[strcspn(books[pos].theLoai, "\n")] = 0;

    (*n)++;
}

void xoaSach(struct Book books[], int *n) {
    if (*n == 0) {
        printf("\nDanh sach rong!\n");
        return;
    }

    char ma[20];
    getchar();
    printf("Nhap ma sach can xoa: ");
    fgets(ma, 20, stdin); ma[strcspn(ma, "\n")] = 0;

    int found = -1;
    for (int i = 0; i < *n; i++) {
        if (strcmp(books[i].maSach, ma) == 0) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Khong tim thay sach!\n");
        return;
    }

    for (int i = found; i < *n - 1; i++)
        books[i] = books[i + 1];

    (*n)--;
    printf("Xoa thanh cong!\n");
}

void capNhat(struct Book books[], int n) {
    char ma[20];
    getchar();
    printf("Nhap ma sach can cap nhat: ");
    fgets(ma, 20, stdin); ma[strcspn(ma, "\n")] = 0;

    for (int i = 0; i < n; i++) {
        if (strcmp(books[i].maSach, ma) == 0) {
            printf("Nhap ten sach moi: ");
            fgets(books[i].tenSach, 50, stdin);
            books[i].tenSach[strcspn(books[i].tenSach, "\n")] = 0;

            printf("Nhap tac gia moi: ");
            fgets(books[i].tacGia, 50, stdin);
            books[i].tacGia[strcspn(books[i].tacGia, "\n")] = 0;

            printf("Nhap gia tien moi: ");
            scanf("%f", &books[i].giaTien); getchar();

            printf("Nhap the loai moi: ");
            fgets(books[i].theLoai, 30, stdin);
            books[i].theLoai[strcspn(books[i].theLoai, "\n")] = 0;

            printf("Cap nhat thanh cong!\n");
            return;
        }
    }

    printf("Khong tim thay sach!\n");
}

void sapXep(struct Book books[], int n, int tang) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if ((tang && books[i].giaTien > books[j].giaTien) ||
                (!tang && books[i].giaTien < books[j].giaTien)) {
                struct Book tmp = books[i];
                books[i] = books[j];
                books[j] = tmp;
            }
        }
    }
    printf("Sap xep thanh cong!\n");
}

void timKiem(struct Book books[], int n) {
    char ten[50];
    getchar();
    printf("Nhap ten sach can tim: ");
    fgets(ten, 50, stdin); ten[strcspn(ten, "\n")] = 0;

    printf("\nKET QUA TIM KIEM:\n");
    int found = 0;

    for (int i = 0; i < n; i++) {
        if (strstr(books[i].tenSach, ten) != NULL) {
            printBook(books[i]);
            found = 1;
        }
    }
    if (!found)
        printf("Khong tim thay sach!\n");
}

int main() {
    struct Book books[MAX];
    int n = 0;
    int choice;

    do {
        printf("\n================= MENU =================\n");
        printf("1. Nhap so luong va thong tin sach\n");
        printf("2. Hien thi thong tin sach\n");
        printf("3. Them sach vao vi tri\n");
        printf("4. Xoa sach theo ma\n");
        printf("5. Cap nhat sach theo ma\n");
        printf("6. Sap xep sach theo gia (1: tang, 0: giam)\n");
        printf("7. Tim kiem sach theo ten\n");
        printf("8. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: nhapSach(books, &n); break;
            case 2: hienThi(books, n); break;
            case 3: themSach(books, &n); break;
            case 4: xoaSach(books, &n); break;
            case 5: capNhat(books, n); break;
            case 6: {
                int t;
                printf("Nhap 1 (tang) hoac 0 (giam): ");
                scanf("%d", &t);
                sapXep(books, n, t);
                break;
            }
            case 7: timKiem(books, n); break;
            case 8: printf("Thoat chuong trinh!\n"); break;
            default: printf("Lua chon khong hop le!\n");
        }

    } while (choice != 8);

    return 0;
}

