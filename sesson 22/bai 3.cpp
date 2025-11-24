#include <stdio.h>
#include <string.h>

struct Date {
    int ngay;
    int thang;
    int nam;
};

struct SinhVien {
    char maSV[20];
    char hoTen[50];
    struct Date ngaySinh;
    char diaChi[100];
    char dienThoai[20];
};

void nhap1SV(struct SinhVien *sv) {
    getchar(); // clear buffer

    printf("Nhap ma sinh vien: ");
    fgets(sv->maSV, sizeof(sv->maSV), stdin);

    printf("Nhap ho va ten: ");
    fgets(sv->hoTen, sizeof(sv->hoTen), stdin);

    printf("Nhap ngay sinh (ngay thang nam): ");
    scanf("%d %d %d", &sv->ngaySinh.ngay, &sv->ngaySinh.thang, &sv->ngaySinh.nam);
    getchar();

    printf("Nhap dia chi: ");
    fgets(sv->diaChi, sizeof(sv->diaChi), stdin);

    printf("Nhap dien thoai: ");
    fgets(sv->dienThoai, sizeof(sv->dienThoai), stdin);
}

void hien1SV(struct SinhVien sv) {
    printf("Ma SV: %s", sv.maSV);
    printf("Ho Ten: %s", sv.hoTen);
    printf("Ngay sinh: %02d/%02d/%04d\n", sv.ngaySinh.ngay, sv.ngaySinh.thang, sv.ngaySinh.nam);
    printf("Dia chi: %s", sv.diaChi);
    printf("Dien thoai: %s", sv.dienThoai);
}

int main() {
    struct SinhVien ds[100];
    int n = 0, choice;

    do {
        printf("\n========== MENU ==========\n");
        printf("1. Nhap thong tin sinh vien\n");
        printf("2. Hien thi thong tin sinh vien\n");
        printf("3. Them sinh vien vao cuoi danh sach\n");
        printf("4. Xoa sinh vien theo ma\n");
        printf("5. Cap nhat thong tin theo ma\n");
        printf("6. Sap xep sinh vien theo ho ten (A-Z)\n");
        printf("7. Tim kiem sinh vien theo ma\n");
        printf("8. Thoat\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1: { 
                printf("Nhap so luong sinh vien: ");
                scanf("%d", &n);

                for (int i = 0; i < n; i++) {
                    printf("\n--- Sinh vien %d ---\n", i + 1);
                    nhap1SV(&ds[i]);
                }
                break;
            }

            case 2: {
                if (n == 0) {
                    printf("Danh sach rong!\n");
                }
                else {
                    for (int i = 0; i < n; i++) {
                        printf("\n--- Sinh vien %d ---\n", i + 1);
                        hien1SV(ds[i]);
                    }
                }
                break;
            }

            case 3: { 
                printf("\n--- Them sinh vien moi ---\n");
                nhap1SV(&ds[n]);
                n++;
                printf("Da them!\n");
                break;
            }

            case 4: { 
                getchar();
                char ma[20];
                printf("Nhap ma sinh vien can xoa: ");
                fgets(ma, sizeof(ma), stdin);

                int found = 0;
                for (int i = 0; i < n; i++) {
                    if (strcmp(ds[i].maSV, ma) == 0) {
                        // d?ch trái
                        for (int j = i; j < n - 1; j++) {
                            ds[j] = ds[j + 1];
                        }
                        n--;
                        found = 1;
                        printf("Da xoa sinh vien!\n");
                        break;
                    }
                }
                if (!found) printf("Khong tim thay ma sinh vien!\n");
                break;
            }

            case 5: { 
                getchar();
                char ma[20];
                printf("Nhap ma sinh vien can cap nhat: ");
                fgets(ma, sizeof(ma), stdin);

                int found = 0;
                for (int i = 0; i < n; i++) {
                    if (strcmp(ds[i].maSV, ma) == 0) {
                        printf("\n--- Nhap thong tin moi ---\n");
                        nhap1SV(&ds[i]);
                        found = 1;
                        printf("Da cap nhat!\n");
                        break;
                    }
                }
                if (!found) printf("Khong tim thay sinh vien!\n");
                break;
            }

            case 6: { 
                for (int i = 0; i < n - 1; i++) {
                    for (int j = i + 1; j < n; j++) {
                        if (strcmp(ds[i].hoTen, ds[j].hoTen) > 0) {
                            struct SinhVien temp = ds[i];
                            ds[i] = ds[j];
                            ds[j] = temp;
                        }
                    }
                }
                printf("Da sap xep xong!\n");
                break;
            }

            case 7: { 
                getchar();
                char ma[20];
                printf("Nhap ma sinh vien can tim: ");
                fgets(ma, sizeof(ma), stdin);

                int found = 0;
                for (int i = 0; i < n; i++) {
                    if (strcmp(ds[i].maSV, ma) == 0) {
                        printf("\n--- Thong tin sinh vien ---\n");
                        hien1SV(ds[i]);
                        found = 1;
                        break;
                    }
                }
                if (!found) printf("Khong tim thay sinh vien!\n");
                break;
            }

            case 8:
                printf("Thoat chuong trinh!\n");
                break;

            default:
                printf("Lua chon khong hop le!\n");
        }

    } while (choice != 8);

    return 0;
}

