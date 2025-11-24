#include <stdio.h>
#include <string.h>

struct Date {
    int ngay;
    int thang;
    int nam;
};

struct Order {
    char maDon[20];
    char tenKhach[50];
    struct Date ngayDat;
    double tongTien;
    char trangThai[20]; 
};

void nhap1Don(struct Order *o) {
    getchar(); // clear buffer

    printf("Nhap ma don hang: ");
    fgets(o->maDon, sizeof(o->maDon), stdin);

    printf("Nhap ten khach hang: ");
    fgets(o->tenKhach, sizeof(o->tenKhach), stdin);

    printf("Nhap ngay dat (ngay thang nam): ");
    scanf("%d %d %d", &o->ngayDat.ngay, &o->ngayDat.thang, &o->ngayDat.nam);
    getchar();

    printf("Nhap tong tien: ");
    scanf("%lf", &o->tongTien);
    getchar();

    printf("Nhap trang thai (Dang xu ly / Da giao / Huy): ");
    fgets(o->trangThai, sizeof(o->trangThai), stdin);
}

void hien1Don(struct Order o) {
    printf("\n===== DON HANG =====\n");
    printf("Ma don: %s", o.maDon);
    printf("Ten khach: %s", o.tenKhach);
    printf("Ngay dat: %02d/%02d/%04d\n", o.ngayDat.ngay, o.ngayDat.thang, o.ngayDat.nam);
    printf("Tong tien: %.2lf\n", o.tongTien);
    printf("Trang thai: %s", o.trangThai);
}

int main() {
    struct Order ds[100];
    int n = 0;
    int choice;

    do {
        printf("\n========== MENU ==========\n");
        printf("1. Nhap thong tin don hang\n");
        printf("2. Hien thi tat ca don hang\n");
        printf("3. Cap nhat trang thai don hang\n");
        printf("4. Xoa don hang theo ma\n");
        printf("5. Sap xep don hang theo tong tien\n");
        printf("6. Tim kiem don hang theo ma\n");
        printf("7. Thoat\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                printf("\n--- Nhap don hang moi ---\n");
                nhap1Don(&ds[n]);
                n++;
                printf("Da them don hang!\n");
                break;
            }

            case 2: { 
                if (n == 0) {
                    printf("Danh sach don hang rong!\n");
                } else {
                    for (int i = 0; i < n; i++) {
                        hien1Don(ds[i]);
                    }
                }
                break;
            }

            case 3: { 
                getchar();
                char ma[20];
                printf("Nhap ma don hang can cap nhat: ");
                fgets(ma, sizeof(ma), stdin);

                int found = 0;
                for (int i = 0; i < n; i++) {
                    if (strcmp(ds[i].maDon, ma) == 0) {
                        printf("Nhap trang thai moi (Dang xu ly / Da giao / Huy): ");
                        fgets(ds[i].trangThai, sizeof(ds[i].trangThai), stdin);
                        printf("Da cap nhat trang thai!\n");
                        found = 1;
                        break;
                    }
                }

                if (!found) printf("Khong tim thay don hang!\n");
                break;
            }

            case 4: { 
                getchar();
                char ma[20];
                printf("Nhap ma don hang can xoa: ");
                fgets(ma, sizeof(ma), stdin);

                int found = 0;
                for (int i = 0; i < n; i++) {
                    if (strcmp(ds[i].maDon, ma) == 0) {
                        for (int j = i; j < n - 1; j++)
                            ds[j] = ds[j + 1];
                        n--;
                        printf("Da xoa don hang!\n");
                        found = 1;
                        break;
                    }
                }

                if (!found) printf("Khong tim thay don hang!\n");
                break;
            }

            case 5: { 
                for (int i = 0; i < n - 1; i++) {
                    for (int j = i + 1; j < n; j++) {
                        if (ds[i].tongTien > ds[j].tongTien) {
                            struct Order temp = ds[i];
                            ds[i] = ds[j];
                            ds[j] = temp;
                        }
                    }
                }
                printf("Da sap xep don hang theo tong tien!\n");
                break;
            }

            case 6: {
                getchar();
                char ma[20];
                printf("Nhap ma don hang can tim: ");
                fgets(ma, sizeof(ma), stdin);

                int found = 0;
                for (int i = 0; i < n; i++) {
                    if (strcmp(ds[i].maDon, ma) == 0) {
                        hien1Don(ds[i]);
                        found = 1;
                        break;
                    }
                }

                if (!found) printf("Khong tim thay don hang!\n");
                break;
            }

            case 7:
                printf("Thoat chuong trinh!\n");
                break;

            default:
                printf("Lua chon khong hop le!\n");
        }

    } while (choice != 7);

    return 0;
}

