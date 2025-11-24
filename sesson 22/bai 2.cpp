#include <stdio.h>
#include <string.h>

struct Contact {
    char name[50];
    char phoneNumber[15];
    char email[50];
};

int main() {
    struct Contact contacts[100];
    int count = 0;
    int choice;

    do {
        printf("\n---------- MENU ----------\n");
        printf("1. Them lien he moi\n");
        printf("2. Hien thi tat ca lien he\n");
        printf("3. Tim kiem theo ten\n");
        printf("4. Xoa lien he theo ten\n");
        printf("5. Thoat\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: { 
                getchar(); 
                printf("Nhap ten: ");
                fgets(contacts[count].name, sizeof(contacts[count].name), stdin);

                printf("Nhap so dien thoai: ");
                fgets(contacts[count].phoneNumber, sizeof(contacts[count].phoneNumber), stdin);

                printf("Nhap email: ");
                fgets(contacts[count].email, sizeof(contacts[count].email), stdin);

                count++;
                printf("Da them lien he!\n");
                break;
            }

            case 2: { 
                if (count == 0) {
                    printf("Danh sach rong!\n");
                } else {
                    printf("\n--- Danh sach lien he ---\n");
                    for (int i = 0; i < count; i++) {
                        printf("Lien he %d:\n", i + 1);
                        printf("  Ten: %s", contacts[i].name);
                        printf("  SDT: %s", contacts[i].phoneNumber);
                        printf("  Email: %s", contacts[i].email);
                    }
                }
                break;
            }

            case 3: { 
                getchar();
                char keyword[50];
                printf("Nhap ten can tim: ");
                fgets(keyword, sizeof(keyword), stdin);

                int found = 0;
                for (int i = 0; i < count; i++) {
                    if (strstr(contacts[i].name, keyword) != NULL) {
                        printf("\nTim thay:\n");
                        printf("  Ten: %s", contacts[i].name);
                        printf("  SDT: %s", contacts[i].phoneNumber);
                        printf("  Email: %s", contacts[i].email);
                        found = 1;
                    }
                }

                if (!found) {
                    printf("Khong tim thay lien he!\n");
                }
                break;
            }

            case 4: { 
                getchar();
                char target[50];
                printf("Nhap ten can xoa: ");
                fgets(target, sizeof(target), stdin);

                int found = 0;
                for (int i = 0; i < count; i++) {
                    if (strstr(contacts[i].name, target) != NULL) {
                        // D?ch các ph?n t? phía sau lên
                        for (int j = i; j < count - 1; j++) {
                            contacts[j] = contacts[j + 1];
                        }
                        count--;
                        found = 1;
                        printf("Da xoa lien he!\n");
                        break;
                    }
                }

                if (!found) {
                    printf("Khong tim thay lien he de xoa!\n");
                }
                break;
            }

            case 5:
                printf("Thoat chuong trinh!\n");
                break;

            default:
                printf("Lua chon khong hop le!\n");
        }

    } while (choice != 5);

    return 0;
}

