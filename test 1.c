#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_CAU_HOI 100
#define SO_CAU_CHOI 10
#define MAX_TOP 5
#define MAT_KHAU_ADMIN "admin123"

typedef struct {
    char noiDung[256];
    char phuongAn[4][128]; 
    char dapAn;            
    int mucDo;             
} CauHoi;

typedef struct {
    char ten[30];
    int diem;
    int soCauDung;
} NguoiChoi;

void xoaBoDemDong(void);
void nhapChuoi(char *str, int size);

void khoiTaoNganHangCauHoi(CauHoi ds[], int *soLuong);
void xemDanhSachCauHoi(const CauHoi ds[], int soLuong);
void nhapThongTinCauHoi(CauHoi *ch);
void themCauHoi(CauHoi ds[], int *soLuong);
void suaCauHoi(CauHoi ds[], int soLuong);
void xoaCauHoi(CauHoi ds[], int *soLuong);
void cheDoQuanTri(CauHoi ds[], int *soLuong);

void troGiup5050(const CauHoi *ch, int an[4]);
void hienThiCauHoi(const CauHoi *ch, const int an[4]);
void chon10Cau(int soLuongCauHoi, int danhSach[]);
void choiGame(const CauHoi ds[], int soLuongCauHoi, NguoiChoi top[], int *soNguoiTop);

int tinhDiemCauHoi(const CauHoi *ch, char traLoi);
void capNhatTop(NguoiChoi top[], int *soNguoi, NguoiChoi moi);
const NguoiChoi* timNguoiChoiTheoTen(const NguoiChoi top[], int soNguoi, const char *tenCanTim);
void hienThiBangXepHang(const NguoiChoi top[], int soNguoi);

void xoaBoDemDong(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void nhapChuoi(char *str, int size) {
    if (str == NULL || size <= 0) {
        return;
    }
    if (fgets(str, size, stdin) != NULL) {
        str[strcspn(str, "\n")] = '\0';
    } else {
        str[0] = '\0';
    }
}

void khoiTaoNganHangCauHoi(CauHoi ds[], int *soLuong) {
    CauHoi duLieuMau[20] = {
        {"Ngon ngu lap trinh C duoc phat trien boi ai?",
         {"Dennis Ritchie", "Bjarne Stroustrup", "James Gosling", "Guido van Rossum"}, 'A', 1},
        {"Kieu du lieu nao dung de luu tru so nguyen trong C?",
         {"float", "char", "int", "double"}, 'C', 1},
        {"Ham nao dung de in du lieu ra man hinh trong C?",
         {"scanf()", "printf()", "gets()", "puts()"}, 'B', 1},
        {"Ky tu ket thuc mot cau lenh trong C la gi?",
         {":", ".", ",", ";"}, 'D', 1},
        {"Thu vien chuan nao can khai bao de su dung ham printf() va scanf()?",
         {"<math.h>", "<string.h>", "<stdio.h>", "<stdlib.h>"}, 'C', 1},
        {"Toan tu nao dung de lay dia chi cua mot bien trong C?",
         {"*", "&", "#", "@"}, 'B', 1},
        {"Vong lap nao luon thuc hien it nhat mot lan du dieu kien sai?",
         {"for", "while", "do-while", "if-else"}, 'C', 1},

        /* --- MUC DO TRUNG BINH (mucDo = 2) --- */
        {"Kich thuoc cua kieu du lieu 'int' tren he thong 64-bit thuong la bao nhieu?",
         {"1 byte", "2 bytes", "4 bytes", "8 bytes"}, 'C', 2},
        {"Ham nao dung de sao chep chuoi trong thu vien <string.h>?",
         {"strcat()", "strlen()", "strcmp()", "strcpy()"}, 'D', 2},
        {"Ket qua cua phep chia nguyen 7 / 2 trong C la bao nhieu?",
         {"3.5", "3", "4", "3.0"}, 'B', 2},
        {"Chi so (index) phan tu dau tien cua mot mang trong C bat dau tu so may?",
         {"0", "1", "-1", "Tuy y"}, 'A', 2},
        {"Lenh nao dung de thoat khoi vong lap ngay lap tuc?",
         {"continue", "return", "break", "exit"}, 'C', 2},
        {"Ky tu ket thuc cua mot chuoi (string) trong C la gi?",
         {"\\n", "\\t", "\\0", "EOF"}, 'C', 2},
        {"Ham rand() nam trong thu vien chuan nao cua C?",
         {"<time.h>", "<stdlib.h>", "<math.h>", "<ctype.h>"}, 'B', 2},

        {"Con tro NULL trong C co gia tri la gi?",
         {"0", "-1", "Dia chi ngau nhien", "Khong xac dinh"}, 'A', 3},
        {"Ham nao dung de cap phat bo nho dong va khoi tao tat ca bit bang 0?",
         {"malloc()", "realloc()", "free()", "calloc()"}, 'D', 3},
        {"Tu khoa 'static' khi khai bao bien cuc bo trong ham co tac dung gi?",
         {"Bien thanh hang so", "Giu lai gia tri sau khi ham ket thuc", "Tang toc do xu ly", "Cho phep file khac truy cap"}, 'B', 3},
        {"Do phuc tap thoi gian trung binh cua thuat toan QuickSort la gi?",
         {"O(n)", "O(n^2)", "O(n log n)", "O(log n)"}, 'C', 3},
        {"Su khac biet chinh giua 'struct' va 'union' trong C la gi?",
         {"Union khong chua duoc mang", "Cac thanh vien union dung chung vung nho", "Struct khong chua duoc con tro", "Khong co su khac biet"}, 'B', 3},
        {"Lenh 'free(ptr)' trong C dung de lam gi?",
         {"Xoa gia tri bien ptr ve 0", "Giai phong vung nho dong ma ptr tro toi", "Khoa con tro ptr", "Tang kich thuoc mang"}, 'B', 3}
    };

    int i;
    *soLuong = 20;
    for (i = 0; i < *soLuong; i++) {
        ds[i] = duLieuMau[i];
    }
}

void xemDanhSachCauHoi(const CauHoi ds[], int soLuong) {
    int i;
    printf("\n================ DANH SACH CAU HOI (%d CAU) ================\n", soLuong);
    if (soLuong == 0) {
        printf("Ngan hang cau hoi hien dang trong!\n");
        return;
    }
    for (i = 0; i < soLuong; i++) {
        const char *mucDoStr = (ds[i].mucDo == 1) ? "De (1d)" :
                               (ds[i].mucDo == 2) ? "Trung binh (2d)" : "Kho (3d)";
        printf("\nCau %d [%s]: %s\n", i + 1, mucDoStr, ds[i].noiDung);
        printf("   A. %-28s B. %s\n", ds[i].phuongAn[0], ds[i].phuongAn[1]);
        printf("   C. %-28s D. %s\n", ds[i].phuongAn[2], ds[i].phuongAn[3]);
        printf("   -> Dap an dung: %c\n", ds[i].dapAn);
    }
    printf("============================================================\n");
}

void nhapThongTinCauHoi(CauHoi *ch) {
    int i;
    do {
        printf("Nhap noi dung cau hoi: ");
        nhapChuoi(ch->noiDung, sizeof(ch->noiDung));
        if (strlen(ch->noiDung) == 0) {
            printf("Noi dung khong duoc de trong!\n");
        }
    } while (strlen(ch->noiDung) == 0);

    for (i = 0; i < 4; i++) {
        do {
            printf("Nhap dap an %c: ", 'A' + i);
            nhapChuoi(ch->phuongAn[i], sizeof(ch->phuongAn[i]));
            if (strlen(ch->phuongAn[i]) == 0) {
                printf("Phuong an khong duoc de trong!\n");
            }
        } while (strlen(ch->phuongAn[i]) == 0);
    }

    do {
        printf("Nhap dap an dung (A, B, C hoac D): ");
        if (scanf(" %c", &ch->dapAn) != 1) {
            xoaBoDemDong();
            ch->dapAn = ' ';
            continue;
        }
        xoaBoDemDong();
        ch->dapAn = (char)toupper((unsigned char)ch->dapAn);
        if (ch->dapAn < 'A' || ch->dapAn > 'D') {
            printf("Loi! Chi duoc nhap A, B, C hoac D.\n");
        }
    } while (ch->dapAn < 'A' || ch->dapAn > 'D');

    do {
        printf("Nhap do kho (1: De, 2: Trung binh, 3: Kho): ");
        if (scanf("%d", &ch->mucDo) != 1) {
            printf("Loi! Vui long nhap so 1, 2 hoac 3.\n");
            xoaBoDemDong();
            ch->mucDo = 0;
            continue;
        }
        xoaBoDemDong();
        if (ch->mucDo < 1 || ch->mucDo > 3) {
            printf("Loi! Chi duoc nhap 1, 2 hoac 3.\n");
        }
    } while (ch->mucDo < 1 || ch->mucDo > 3);
}

void themCauHoi(CauHoi ds[], int *soLuong) {
    if (*soLuong >= MAX_CAU_HOI) {
        printf("\nNgan hang cau hoi da day (toi da %d cau)!\n", MAX_CAU_HOI);
        return;
    }
    printf("\n--- THEM CAU HOI MOI (Cau so %d) ---\n", *soLuong + 1);
    nhapThongTinCauHoi(&ds[*soLuong]);
    (*soLuong)++;
    printf(">> Da them cau hoi thanh cong!\n");
}

void suaCauHoi(CauHoi ds[], int soLuong) {
    int stt;
    if (soLuong == 0) {
        printf("\nKhong co cau hoi nao de sua!\n");
        return;
    }
    printf("\nNhap so thu tu cau hoi muon sua (1 - %d): ", soLuong);
    if (scanf("%d", &stt) != 1) {
        printf("So thu tu khong hop le!\n");
        xoaBoDemDong();
        return;
    }
    xoaBoDemDong();
    if (stt < 1 || stt > soLuong) {
        printf("So thu tu khong hop le!\n");
        return;
    }
    printf("\n--- SUA CAU HOI SO %d ---\n", stt);
    printf("Noi dung cu: %s\n", ds[stt - 1].noiDung);
    nhapThongTinCauHoi(&ds[stt - 1]);
    printf(">> Da cap nhat cau hoi so %d thanh cong!\n", stt);
}

void xoaCauHoi(CauHoi ds[], int *soLuong) {
    int stt, i;
    if (*soLuong == 0) {
        printf("\nKhong co cau hoi nao de xoa!\n");
        return;
    }
    printf("\nNhap so thu tu cau hoi muon xoa (1 - %d): ", *soLuong);
    if (scanf("%d", &stt) != 1) {
        printf("So thu tu khong hop le!\n");
        xoaBoDemDong();
        return;
    }
    xoaBoDemDong();
    if (stt < 1 || stt > *soLuong) {
        printf("So thu tu khong hop le!\n");
        return;
    }
    for (i = stt - 1; i < *soLuong - 1; i++) {
        ds[i] = ds[i + 1];
    }
    (*soLuong)--;
    printf(">> Da xoa cau hoi so %d thanh cong!\n", stt);
}

void cheDoQuanTri(CauHoi ds[], int *soLuong) {
    char matKhau[50];
    int soLanThu = 0;
    int dangNhapThanhCong = 0;
    int chon;

    printf("\n--- DANG NHAP QUAN TRI VIEN ---\n");
    while (soLanThu < 3) {
        printf("Nhap mat khau (Mac dinh: admin123): ");
        nhapChuoi(matKhau, sizeof(matKhau));
        if (strcmp(matKhau, MAT_KHAU_ADMIN) == 0) {
            dangNhapThanhCong = 1;
            break;
        } else {
            soLanThu++;
            printf("Sai mat khau! Ban con %d lan thu.\n", 3 - soLanThu);
        }
    }

    if (!dangNhapThanhCong) {
        printf("Ban da nhap sai qua 3 lan. Quay lai menu chinh!\n");
        return;
    }

    do {
        printf("\n========= MENU QUAN TRI NGAN HANG CAU HOI =========\n");
        printf("1. Xem danh sach cau hoi\n");
        printf("2. Them cau hoi moi\n");
        printf("3. Sua cau hoi\n");
        printf("4. Xoa cau hoi\n");
        printf("0. Thoat che do quan tri\n");
        printf("Chon chuc nang: ");

        if (scanf("%d", &chon) != 1) {
            printf("Vui long nhap so!\n");
            xoaBoDemDong();
            chon = -1;
            continue;
        }
        xoaBoDemDong();

        switch (chon) {
            case 1:
                xemDanhSachCauHoi(ds, *soLuong);
                break;
            case 2:
                themCauHoi(ds, soLuong);
                break;
            case 3:
                suaCauHoi(ds, *soLuong);
                break;
            case 4:
                xoaCauHoi(ds, soLuong);
                break;
            case 0:
                printf("Dang thoat che do quan tri...\n");
                break;
            default:
                printf("Lua chon khong hop le, vui long chon lai!\n");
                break;
        }
    } while (chon != 0);
}

void troGiup5050(const CauHoi *ch, int an[4]) {
    int viTriSai[3];
    int dem = 0;
    int i, j, temp;
    char dapAnChuan = (char)toupper((unsigned char)ch->dapAn);

    for (i = 0; i < 4; i++) {
        if ((char)('A' + i) != dapAnChuan) {
            viTriSai[dem++] = i;
        }
    }

    for (i = 0; i < dem - 1; i++) {
        j = i + rand() % (dem - i);
        temp = viTriSai[i];
        viTriSai[i] = viTriSai[j];
        viTriSai[j] = temp;
    }

    for (i = 0; i < 4; i++) {
        an[i] = 0;
    }

    if (dem >= 2) {
        an[viTriSai[0]] = 1;
        an[viTriSai[1]] = 1;
    }
}

void hienThiCauHoi(const CauHoi *ch, const int an[4]) {
    int i;
    printf("\n%s\n", ch->noiDung);
    for (i = 0; i < 4; i++) {
        if (an[i] == 0) {
            printf("  %c. %s\n", 'A' + i, ch->phuongAn[i]);
        }
    }
}

void chon10Cau(int soLuongCauHoi, int danhSach[]) {
    int daChon[MAX_CAU_HOI] = {0};
    int i, viTri;

    for (i = 0; i < SO_CAU_CHOI; i++) {
        do {
            viTri = rand() % soLuongCauHoi;
        } while (daChon[viTri] == 1);

        danhSach[i] = viTri;
        daChon[viTri] = 1;
    }
}

int tinhDiemCauHoi(const CauHoi *ch, char traLoi) {
    char dapAnChuan;
    char traLoiChuan;

    if (ch == NULL) {
        return 0;
    }

    dapAnChuan = (char)toupper((unsigned char)ch->dapAn);
    traLoiChuan = (char)toupper((unsigned char)traLoi);

    if (traLoiChuan == dapAnChuan) {
        if (ch->mucDo == 1) {
            return 1;
        } else if (ch->mucDo == 2) {
            return 2;
        } else if (ch->mucDo == 3) {
            return 3;
        }
    }
    return 0;
}

void capNhatTop(NguoiChoi top[], int *soNguoi, NguoiChoi moi) {
    NguoiChoi tam[MAX_TOP + 1];
    int n = *soNguoi;
    int i, j;

    if (n > MAX_TOP) {
        n = MAX_TOP;
    }
    if (n < 0) {
        n = 0;
    }

    for (i = 0; i < n; i++) {
        tam[i] = top[i];
    }

    tam[n] = moi;
    n++;

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            int doiCho = 0;
            if (tam[j].diem > tam[i].diem) {
                doiCho = 1;
            } else if (tam[j].diem == tam[i].diem && tam[j].soCauDung > tam[i].soCauDung) {
                doiCho = 1;
            }

            if (doiCho) {
                NguoiChoi giuTam = tam[i];
                tam[i] = tam[j];
                tam[j] = giuTam;
            }
        }
    }

    if (n > MAX_TOP) {
        n = MAX_TOP;
    }

    for (i = 0; i < n; i++) {
        top[i] = tam[i];
    }
    *soNguoi = n;
}

const NguoiChoi* timNguoiChoiTheoTen(const NguoiChoi top[], int soNguoi, const char *tenCanTim) {
    int i;
    if (top == NULL || tenCanTim == NULL) {
        return NULL;
    }
    for (i = 0; i < soNguoi; i++) {
        if (strcmp(top[i].ten, tenCanTim) == 0) {
            return &top[i];
        }
    }
    return NULL;
}

void hienThiBangXepHang(const NguoiChoi top[], int soNguoi) {
    int i;
    printf("\n=== BANG XEP HANG TOP 5 ===\n");
    if (soNguoi <= 0) {
        printf("Chua co nguoi choi nao trong bang xep hang.\n");
        return;
    }
    for (i = 0; i < soNguoi; i++) {
        printf("Hang %d: %s | Diem: %d | So cau dung: %d\n",
               i + 1, top[i].ten, top[i].diem, top[i].soCauDung);
    }
}

void choiGame(const CauHoi ds[], int soLuongCauHoi, NguoiChoi top[], int *soNguoiTop) {
    NguoiChoi nguoiMoi;
    char traLoi;
    char luaChonTroGiup;
    int daDungTroGiup = 0;
    int danhSach[SO_CAU_CHOI];
    int an[4];
    int i, j;

    if (soLuongCauHoi < SO_CAU_CHOI) {
        printf("\nKhong du cau hoi de bat dau luot choi (can toi thieu %d cau, hien co %d cau).\n",
               SO_CAU_CHOI, soLuongCauHoi);
        return;
    }

    nguoiMoi.diem = 0;
    nguoiMoi.soCauDung = 0;

    printf("\n====================================\n");
    printf("       TRO CHOI RUNG CHUONG VANG\n");
    printf("====================================\n");

    do {
        printf("Nhap ten nguoi choi: ");
        nhapChuoi(nguoiMoi.ten, sizeof(nguoiMoi.ten));
        if (strlen(nguoiMoi.ten) == 0) {
            printf("Ten khong duoc de trong! Vui long nhap lai.\n");
        }
    } while (strlen(nguoiMoi.ten) == 0);

    chon10Cau(soLuongCauHoi, danhSach);

    for (i = 0; i < SO_CAU_CHOI; i++) {
        const CauHoi *ch = &ds[danhSach[i]];
        int diemCau = 0;

        for (j = 0; j < 4; j++) {
            an[j] = 0;
        }

        printf("\n------------------------------------\n");
        printf("           CAU HOI %d/%d\n", i + 1, SO_CAU_CHOI);
        printf("------------------------------------\n");

        if (ch->mucDo == 1) {
            printf("Muc do: DE - 1 diem\n");
        } else if (ch->mucDo == 2) {
            printf("Muc do: TRUNG BINH - 2 diem\n");
        } else {
            printf("Muc do: KHO - 3 diem\n");
        }

        hienThiCauHoi(ch, an);

        if (daDungTroGiup == 0) {
            do {
                printf("\nBan co muon dung tro giup 50/50? (Y/N): ");
                scanf(" %c", &luaChonTroGiup);
                xoaBoDemDong();
                luaChonTroGiup = (char)toupper((unsigned char)luaChonTroGiup);
                if (luaChonTroGiup != 'Y' && luaChonTroGiup != 'N') {
                    printf("Chi nhap 'Y' hoac 'N'!\n");
                }
            } while (luaChonTroGiup != 'Y' && luaChonTroGiup != 'N');

            if (luaChonTroGiup == 'Y') {
                troGiup5050(ch, an);
                daDungTroGiup = 1;
                printf("\n--- DA SU DUNG TRO GIUP 50/50 ---\n");
                hienThiCauHoi(ch, an);
            }
        }

        printf("\nNhap dap an (A/B/C/D): ");
        scanf(" %c", &traLoi);
        xoaBoDemDong();
        traLoi = (char)toupper((unsigned char)traLoi);

        while (traLoi < 'A' || traLoi > 'D' || an[traLoi - 'A'] == 1) {
            printf("Dap an khong hop le hoac da bi loai. Nhap lai: ");
            scanf(" %c", &traLoi);
            xoaBoDemDong();
            traLoi = (char)toupper((unsigned char)traLoi);
        }

        diemCau = tinhDiemCauHoi(ch, traLoi);
        printf("\nDap an dung: %c\n", ch->dapAn);
        if (diemCau > 0) {
            printf("CHINH XAC! +%d diem\n", diemCau);
            nguoiMoi.diem += diemCau;
            nguoiMoi.soCauDung++;
        } else {
            printf("RAT TIEC! Ban da tra loi sai.\n");
        }
        printf("Tong diem hien tai: %d\n", nguoiMoi.diem);
    }

    printf("\n====================================\n");
    printf("             KET QUA\n");
    printf("====================================\n");
    printf("Nguoi choi: %s\n", nguoiMoi.ten);
    printf("So cau dung: %d/%d\n", nguoiMoi.soCauDung, SO_CAU_CHOI);
    printf("Tong diem: %d\n", nguoiMoi.diem);
    printf("====================================\n");

    capNhatTop(top, soNguoiTop, nguoiMoi);
    hienThiBangXepHang(top, *soNguoiTop);
}

int main(void) {
    CauHoi nganHang[MAX_CAU_HOI];
    int soLuongCauHoi = 0;
    NguoiChoi top5[MAX_TOP];
    int soNguoiTop = 0;
    int luaChon;

    srand((unsigned int)time(NULL));
    khoiTaoNganHangCauHoi(nganHang, &soLuongCauHoi);

    do {
        printf("\n--- MENU RUNG CHUONG VANG ---\n");
        printf("1. Che do quan tri cau hoi\n");
        printf("2. Choi game (10 cau hoi)\n");
        printf("3. Xem bang xep hang Top 5\n");
        printf("0. Thoat\n");
        printf("Nhap lua chon: ");

        if (scanf("%d", &luaChon) != 1) {
            printf("Ban phai nhap so! Vui long nhap lai.\n");
            xoaBoDemDong();
            luaChon = -1;
            continue;
        }
        xoaBoDemDong();

        switch (luaChon) {
            case 1:
                cheDoQuanTri(nganHang, &soLuongCauHoi);
                break;
            case 2:
                choiGame(nganHang, soLuongCauHoi, top5, &soNguoiTop);
                break;
            case 3:
                hienThiBangXepHang(top5, soNguoiTop);
                break;
            case 0:
                printf("Thoat chuong trinh.\n");
                break;
            default:
                printf("Lua chon khong hop le! Vui long chon lai.\n");
                break;
        }
    } while (luaChon != 0);

    return 0;
}
