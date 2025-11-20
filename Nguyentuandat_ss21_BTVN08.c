#include <stdio.h>
#include <string.h>

#define MAX 100

// ================== STRUCT SAN PHAM ==================
struct Product {
    char maSP[20];
    char tenSP[50];
    float giaNhap;
    float giaBan;
    int soLuong;
};

// ================== TIM KIEM THEO MA SP ==================
int findByID(struct Product a[], int n, char id[]) {
    for (int i = 0; i < n; i++)
        if (strcmp(a[i].maSP, id) == 0) return i;
    return -1;
}

// ================== HIEN THI 1 SAN PHAM ==================
void printProduct(struct Product p) {
    printf("\nMa SP     : %s", p.maSP);
    printf("\nTen SP    : %s", p.tenSP);
    printf("\nGia nhap  : %.2f", p.giaNhap);
    printf("\nGia ban   : %.2f", p.giaBan);
    printf("\nSo luong  : %d\n", p.soLuong);
}

// ================== NHAP DANH SACH BAN DAU ==================
void nhapDanhSach(struct Product a[], int *n, float *doanhThu) {
    printf("Nhap so luong san pham: ");
    scanf("%d", n);
    getchar();

    for (int i = 0; i < *n; i++) {
        printf("\n=== Nhap san pham thu %d ===\n", i + 1);

        printf("Ma SP: "); fgets(a[i].maSP, 20, stdin); a[i].maSP[strcspn(a[i].maSP, "\n")] = 0;
        printf("Ten SP: "); fgets(a[i].tenSP, 50, stdin); a[i].tenSP[strcspn(a[i].tenSP, "\n")] = 0;

        printf("Gia nhap: "); scanf("%f", &a[i].giaNhap);
        printf("Gia ban : "); scanf("%f", &a[i].giaBan);
        printf("So luong: "); scanf("%d", &a[i].soLuong);
        getchar();

        (*doanhThu) -= a[i].giaNhap * a[i].soLuong;
    }
    printf("\n=> Da tru tien nhap hang vao doanh thu!\n");
}

// ================== HIEN THI DANH SACH SAN PHAM ==================
void hienThi(struct Product a[], int n) {
    if (n == 0) {
        printf("\nDanh sach rong!\n");
        return;
    }

    printf("\n======= DANH SACH SAN PHAM =======\n");
    for (int i = 0; i < n; i++) {
        printf("\n--- SP %d ---\n", i + 1);
        printProduct(a[i]);
    }
}

// ================== NHAP THEM SAN PHAM ==================
void nhapSanPham(struct Product a[], int *n, float *doanhThu) {
    char id[20];
    getchar();
    printf("Nhap ma san pham: ");
    fgets(id, 20, stdin);
    id[strcspn(id, "\n")] = 0;

    int pos = findByID(a, *n, id);

    if (pos != -1) {
        int sl;
        printf("San pham da co, nhap so luong muon them: ");
        scanf("%d", &sl);

        a[pos].soLuong += sl;
        (*doanhThu) -= sl * a[pos].giaNhap;

        printf("=> Da nhap them hang! Doanh thu giam %.2f\n", sl * a[pos].giaNhap);
        return;
    }

    printf("Ten SP: "); fgets(a[*n].tenSP, 50, stdin); a[*n].tenSP[strcspn(a[*n].tenSP, "\n")] = 0;
    strcpy(a[*n].maSP, id);

    printf("Gia nhap: "); scanf("%f", &a[*n].giaNhap);
    printf("Gia ban : "); scanf("%f", &a[*n].giaBan);
    printf("So luong: "); scanf("%d", &a[*n].soLuong);
    getchar();

    (*doanhThu) -= a[*n].giaNhap * a[*n].soLuong;

    (*n)++;
    printf("=> Them san pham moi thanh cong!\n");
}

// ================== CAP NHAT SAN PHAM ==================
void capNhat(struct Product a[], int n) {
    char id[20];
    getchar();
    printf("Nhap ma SP can cap nhat: ");
    fgets(id, 20, stdin); id[strcspn(id, "\n")] = 0;

    int pos = findByID(a, n, id);
    if (pos == -1) {
        printf("Khong tim thay san pham!\n");
        return;
    }

    printf("Nhap ten moi: ");
    fgets(a[pos].tenSP, 50, stdin);
    a[pos].tenSP[strcspn(a[pos].tenSP, "\n")] = 0;

    printf("Gia nhap moi: ");
    scanf("%f", &a[pos].giaNhap);

    printf("Gia ban moi: ");
    scanf("%f", &a[pos].giaBan);

    printf("So luong moi: ");
    scanf("%d", &a[pos].soLuong);

    getchar();

    printf("Cap nhat thanh cong!\n");
}

// ================== SAP XEP ==================
void sapXep(struct Product a[], int n, int tang) {
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if ((tang && a[i].giaBan > a[j].giaBan) ||
                (!tang && a[i].giaBan < a[j].giaBan)) {
                struct Product tmp = a[i];
                a[i] = a[j];
                a[j] = tmp;
            }

    printf("Sap xep thanh cong!\n");
}

// ================== TIM KIEM ==================
void timKiem(struct Product a[], int n) {
    char name[50];
    getchar();
    printf("Nhap ten SP can tim: ");
    fgets(name, 50, stdin); name[strcspn(name, "\n")] = 0;

    int found = 0;
    for (int i = 0; i < n; i++)
        if (strstr(a[i].tenSP, name)) {
            printProduct(a[i]);
            found = 1;
        }

    if (!found) printf("Khong tim thay san pham!\n");
}

// ================== BAN SAN PHAM ==================
void banSanPham(struct Product a[], int n, float *doanhThu) {
    char id[20];
    getchar();
    printf("Nhap ma SP muon ban: ");
    fgets(id, 20, stdin); id[strcspn(id, "\n")] = 0;

    int pos = findByID(a, n, id);
    if (pos == -1) {
        printf("San pham khong ton tai!\n");
        return;
    }

    if (a[pos].soLuong == 0) {
        printf("Het hang!\n");
        return;
    }

    int sl;
    printf("Nhap so luong muon ban: ");
    scanf("%d", &sl);

    if (sl > a[pos].soLuong) {
        printf("Khong con du hang!\n");
        return;
    }

    a[pos].soLuong -= sl;
    (*doanhThu) += sl * a[pos].giaBan;

    printf("Ban thanh cong! Doanh thu tang: %.2f\n", sl * a[pos].giaBan);
}

// ================== HAM MAIN ==================
int main() {
    struct Product ds[MAX];
    int n = 0;
    float doanhThu = 0;
    int choice;

    do {
        printf("\n================= MENU =================\n");
        printf("1. Nhap danh sach san pham ban dau\n");
        printf("2. Hien thi danh sach san pham\n");
        printf("3. Nhap san pham (them hoac tang so luong)\n");
        printf("4. Cap nhat san pham\n");
        printf("5. Sap xep san pham theo gia ban (1:tang, 0:giam)\n");
        printf("6. Tim kiem san pham theo ten\n");
        printf("7. Ban san pham\n");
        printf("8. Xem doanh thu hien tai\n");
        printf("9. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: nhapDanhSach(ds, &n, &doanhThu); break;
            case 2: hienThi(ds, n); break;
            case 3: nhapSanPham(ds, &n, &doanhThu); break;
            case 4: capNhat(ds, n); break;
            case 5: {
                int t;
                printf("Nhap 1 (tang) hoac 0 (giam): ");
                scanf("%d", &t);
                sapXep(ds, n, t);
                break;
            }
            case 6: timKiem(ds, n); break;
            case 7: banSanPham(ds, n, &doanhThu); break;
            case 8: printf("Doanh thu hien tai: %.2f\n", doanhThu); break;
            case 9: printf("Thoat chuong trinh!\n"); break;
            default: printf("Lua chon khong hop le!\n");
        }

    } while (choice != 9);

    return 0;
}

