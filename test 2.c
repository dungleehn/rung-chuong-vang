#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CAU_HOI 100
#define SO_CAU_CHOI 10
#define MAX_TOP 5
#define MAT_KHAU_ADMIN "admin123"

typedef struct {
    char noiDung[200];
    char phuongAn[4][100]; 
    char dapAn;            
    int mucDo;             
} CauHoi;

typedef struct {
    char ten[30];
    int diem;
    int soCauDung;
} NguoiChoi;

void xoaBoDem(void);
void nhapDongChuoi(char str[], int kichThuoc);
char vietHoaChuCai(char c);

void khoiTaoCauHoi(CauHoi ds[], int *soLuong);
void xemDanhSachCauHoi(const CauHoi ds[], int soLuong);
void nhapMotCauHoi(CauHoi *ch);
void themCauHoi(CauHoi ds[], int *soLuong);
void suaCauHoi(CauHoi ds[], int soLuong);
void xoaCauHoi(CauHoi ds[], int *soLuong);
void cheDoQuanTri(CauHoi ds[], int *soLuong);

void chon10Cau(int soLuongCauHoi, int danhSach[]);
void troGiup5050(const CauHoi *ch, int an[4]);
void hienThiCauHoi(const CauHoi *ch, const int an[4]);
void choiGame(const CauHoi ds[], int soLuongCauHoi, NguoiChoi top[], int *soNguoiTop);

int tinhDiemCauHoi(const CauHoi *ch, char traLoi);
void capNhatTop(NguoiChoi top[], int *soNguoi, NguoiChoi moi);
void hienThiBangXepHang(const NguoiChoi top[], int soNguoi);

void xoaBoDem(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void nhapDongChuoi(char str[], int kichThuoc) {
    int i = 0;
    if (fgets(str, kichThuoc, stdin) != NULL) {
        while (str[i] != '\0') {
            if (str[i] == '\n') {
                str[i] = '\0';
                break;
            }
            i++;
        }
    } else {
        str[0] = '\0';
    }
}

char vietHoaChuCai(char c) {
    if (c >= 'a' && c <= 'z') {
        return c - 'a' + 'A';
    }
    return c;
}

void khoiTaoCauHoi(CauHoi ds[], int *soLuong) {
    CauHoi mau[20] = {
        {"Ngon ngu lap trinh C duoc phat trien boi ai?",
         {"Dennis Ritchie", "Bjarne Stroustrup", "James Gosling", "Guido van Rossum"}, 'A', 1},
        {"Kieu du lieu nao luu so nguyen trong C?",
         {"float", "char", "int", "double"}, 'C', 1},
        {"Ham nao dung de in ra man hinh trong C?",
         {"scanf()", "printf()", "gets()", "puts()"}, 'B', 1},
        {"Dau ket thuc mot cau lenh trong C la gi?",
         {":", ".", ",", ";"}, 'D', 1},
        {"Thu vien nao can khai bao de dung printf() va scanf()?",
         {"<math.h>", "<string.h>", "<stdio.h>", "<stdlib.h>"}, 'C', 1},
        {"Toan tu nao dung de lay dia chi cua mot bien?",
         {"*", "&", "#", "@"}, 'B', 1},
        {"Vong lap nao luon chay it nhat 1 lan?",
         {"for", "while", "do-while", "if-else"}, 'C', 1},

        {"Kich thuoc kieu int tren may 64-bit thuong la bao nhieu byte?",
         {"1 byte", "2 bytes", "4 bytes", "8 bytes"}, 'C', 2},
        {"Ham nao dung de sao chep chuoi trong <string.h>?",
         {"strcat()", "strlen()", "strcmp()", "strcpy()"}, 'D', 2},
        {"Phep chia nguyen 7 / 2 trong C cho ket qua may?",
         {"3.5", "3", "4", "3.0"}, 'B', 2},
        {"Chi so phan tu dau tien cua mang trong C bat dau tu so may?",
         {"0", "1", "-1", "Tuy y"}, 'A', 2},
        {"Lenh nao dung de thoat khoi vong lap ngay lap tuc?",
         {"continue", "return", "break", "exit"}, 'C', 2},
        {"Ky tu ket thuc chuoi trong C la gi?",
         {"\\n", "\\t", "\\0", "EOF"}, 'C', 2},
        {"Ham rand() nam trong thu vien nao?",
         {"<time.h>", "<stdlib.h>", "<math.h>", "<ctype.h>"}, 'B', 2},

        {"Con tro NULL thuong co gia tri la gi?",
         {"0", "-1", "Dia chi ngau nhien", "Khong xac dinh"}, 'A', 3},
        {"Ham nao cap phat bo nho dong va gan toan bo bit bang 0?",
         {"malloc()", "realloc()", "free()", "calloc()"}, 'D', 3},
        {"Tu khoa static cho bien cuc bo co tac dung gi?",
         {"Bien thanh hang", "Giu gia tri sau khi ham ket thuc", "Tang toc do", "Dung o file khac"}, 'B', 3},
        {"Do phuc tap thoi gian trung binh cua QuickSort la gi?",
         {"O(n)", "O(n^2)", "O(n log n)", "O(log n)"}, 'C', 3},
        {"Diem khac nhau chinh giua struct va union la gi?",
         {"Union khong co mang", "Cac thanh vien union dung chung bo nho", "Struct khong co con tro", "Khong khac gi"}, 'B', 3},
        {"Lenh free(ptr) dung de lam gi?",
         {"Gan ptr bang 0", "Giai phong vung nho dong", "Khoa con tro", "Tang kich thuoc mang"}, 'B', 3}
    };

    int i;
    *soLuong = 20;
    for (i = 0; i < *soLuong; i++) {
        ds[i] = mau[i];
    }
}

void xemDanhSachCauHoi(const CauHoi ds[], int soLuong) {
    int i;
    printf("\n=== DANH SACH CAU HOI (%d CAU) ===\n", soLuong);
    if (soLuong == 0) {
        printf("Hien chua co cau hoi nao.\n");
        return;
    }

    for (i = 0; i < soLuong; i++) {
        printf("\nCau %d (Muc do %d): %s\n", i + 1, ds[i].mucDo, ds[i].noiDung);
        printf("  A. %s\n", ds[i].phuongAn[0]);
        printf("  B. %s\n", ds[i].phuongAn[1]);
        printf("  C. %s\n", ds[i].phuongAn[2]);
        printf("  D. %s\n", ds[i].phuongAn[3]);
        printf("  -> Dap an dung: %c\n", ds[i].dapAn);
    }
}

void nhapMotCauHoi(CauHoi *ch) {
    int i;

    do {
        printf("Nhap noi dung cau hoi: ");
        nhapDongChuoi(ch->noiDung, sizeof(ch->noiDung));
        if (strlen(ch->noiDung) == 0) {
            printf("Noi dung khong duoc de trong! Nhap lai.\n");
        }
    } while (strlen(ch->noiDung) == 0);

    for (i = 0; i < 4; i++) {
        do {
            printf("Nhap phuong an %c: ", 'A' + i);
            nhapDongChuoi(ch->phuongAn[i], sizeof(ch->phuongAn[i]));
            if (strlen(ch->phuongAn[i]) == 0) {
                printf("Phuong an khong duoc de trong! Nhap lai.\n");
            }
        } while (strlen(ch->phuongAn[i]) == 0);
    }

    do {
        printf("Nhap dap an dung (A/B/C/D): ");
        scanf(" %c", &ch->dapAn);
        xoaBoDem();
        ch->dapAn = vietHoaChuCai(ch->dapAn);
        if (ch->dapAn < 'A' || ch->dapAn > 'D') {
            printf("Chi duoc nhap A, B, C hoac D!\n");
        }
    } while (ch->dapAn < 'A' || ch->dapAn > 'D');

    do {
        printf("Nhap muc do (1: De, 2: Trung binh, 3: Kho): ");
        if (scanf("%d", &ch->mucDo) != 1) {
            printf("Vui long nhap so!\n");
            xoaBoDem();
            ch->mucDo = 0;
            continue;
        }
        xoaBoDem();
        if (ch->mucDo < 1 || ch->mucDo > 3) {
            printf("Muc do chi duoc chon 1, 2 hoac 3!\n");
        }
    } while (ch->mucDo < 1 || ch->mucDo > 3);
}

void themCauHoi(CauHoi ds[], int *soLuong) {
    if (*soLuong >= MAX_CAU_HOI) {
        printf("Ngan hang cau hoi da day!\n");
        return;
    }
    printf("\n--- THEM CAU HOI MOI ---\n");
    nhapMotCauHoi(&ds[*soLuong]);
    (*soLuong)++;
    printf("Da them cau hoi thanh cong!\n");
}

void suaCauHoi(CauHoi ds[], int soLuong) {
    int stt;
    if (soLuong == 0) {
        printf("Khong co cau hoi de sua!\n");
        return;
    }

    printf("\nNhap so thu tu cau hoi muon sua (1 - %d): ", soLuong);
    if (scanf("%d", &stt) != 1) {
        printf("Nhap sai dinh dang so!\n");
        xoaBoDem();
        return;
    }
    xoaBoDem();

    if (stt < 1 || stt > soLuong) {
        printf("So thu tu khong hop le!\n");
        return;
    }

    printf("Cau hoi cu: %s\n", ds[stt - 1].noiDung);
    nhapMotCauHoi(&ds[stt - 1]);
    printf("Da sua cau hoi thanh cong!\n");
}

void xoaCauHoi(CauHoi ds[], int *soLuong) {
    int stt, i;
    if (*soLuong == 0) {
        printf("Khong co cau hoi de xoa!\n");
        return;
    }

    printf("\nNhap so thu tu cau hoi muon xoa (1 - %d): ", soLuong);
    if (scanf("%d", &stt) != 1) {
        printf("Nhap sai dinh dang so!\n");
        xoaBoDem();
        return;
    }
    xoaBoDem();

    if (stt < 1 || stt > *soLuong) {
        printf("So thu tu khong hop le!\n");
        return;
    }

    for (i = stt - 1; i < *soLuong - 1; i++) {
        ds[i] = ds[i + 1];
    }
    (*soLuong)--;
    printf("Da xoa cau hoi thanh cong!\n");
}

void cheDoQuanTri(CauHoi ds[], int *soLuong) {
    char mk[30];
    int soLanSai = 0;
    int daDangNhap = 0;
    int chon;

    printf("\n--- DANG NHAP QUAN TRI ---\n");
    while (soLanSai < 3) {
        printf("Nhap mat khau (goi y: %s): ", MAT_KHAU_ADMIN);
        nhapDongChuoi(mk, sizeof(mk));
        if (strcmp(mk, MAT_KHAU_ADMIN) == 0) {
            daDangNhap = 1;
            break;
        } else {
            soLanSai++;
            printf("Sai mat khau! Con %d lan thu.\n", 3 - soLanSai);
        }
    }

    if (daDangNhap == 0) {
        printf("Nhap sai qua 3 lan. Quay lai menu chinh!\n");
        return;
    }

    do {
        printf("\n--- MENU QUAN TRI ---\n");
        printf("1. Xem danh sach cau hoi\n");
        printf("2. Them cau hoi\n");
        printf("3. Sua cau hoi\n");
        printf("4. Xoa cau hoi\n");
        printf("0. Thoat che do quan tri\n");
        printf("Chon: ");

        if (scanf("%d", &chon) != 1) {
            printf("Vui long nhap so!\n");
            xoaBoDem();
            chon = -1;
            continue;
        }
        xoaBoDem();

        switch (chon) {
            case 1:
                xemDanhSachCauHoi(ds, *soLuong);
                break;
            case 2:
                themCauHoi(ds, soLuong);
                break;
            case 3:
                suaCauHoi(ds, soLuong);
                break;
            case 4:
                xoaCauHoi(ds, soLuong);
                break;
            case 0:
                printf("Thoat che do quan tri.\n");
                break;
            default:
                printf("Lua chon khong hop le!\n");
                break;
        }
    } while (chon != 0);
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

void troGiup5050(const CauHoi *ch, int an[4]) {
    int sai[3];
    int soSai = 0;
    int i, idx1, idx2;
    char dapAnDung = vietHoaChuCai(ch->dapAn);

    for (i = 0; i < 4; i++) {
        an[i] = 0;
        if (('A' + i) != dapAnDung) {
            sai[soSai] = i;
            soSai++;
        }
    }

    idx1 = rand() % 3;
    do {
        idx2 = rand() % 3;
    } while (idx2 == idx1);

    an[sai[idx1]] = 1;
    an[sai[idx2]] = 1;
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

void choiGame(const CauHoi ds[], int soLuongCauHoi, NguoiChoi top[], int *soNguoiTop) {
    NguoiChoi nguoiChoi;
    int danhSachCau[SO_CAU_CHOI];
    int an[4];
    int daDung5050 = 0;
    char chon5050;
    char traLoi;
    int i, j, diemCong;

    if (soLuongCauHoi < SO_CAU_CHOI) {
        printf("Can it nhat %d cau hoi de choi! Hien co %d cau.\n", SO_CAU_CHOI, soLuongCauHoi);
        return;
    }

    nguoiChoi.diem = 0;
    nguoiChoi.soCauDung = 0;

    printf("\n=== BAT DAU CHOI RUNG CHUONG VANG ===\n");
    do {
        printf("Nhap ten nguoi choi: ");
        nhapDongChuoi(nguoiChoi.ten, sizeof(nguoiChoi.ten));
        if (strlen(nguoiChoi.ten) == 0) {
            printf("Ten khong duoc de trong!\n");
        }
    } while (strlen(nguoiChoi.ten) == 0);

    chon10Cau(soLuongCauHoi, danhSachCau);

    for (i = 0; i < SO_CAU_CHOI; i++) {
        const CauHoi *ch = &ds[danhSachCau[i]];

        for (j = 0; j < 4; j++) {
            an[j] = 0;
        }

        printf("\n--- Cau %d/%d (Muc do %d) ---\n", i + 1, SO_CAU_CHOI, ch->mucDo);
        hienThiCauHoi(ch, an);

        if (daDung5050 == 0) {
            do {
                printf("Ban co muon dung 50/50? (Y/N): ");
                scanf(" %c", &chon5050);
                xoaBoDem();
                chon5050 = vietHoaChuCai(chon5050);
                if (chon5050 != 'Y' && chon5050 != 'N') {
                    printf("Chi nhap Y hoac N!\n");
                }
            } while (chon5050 != 'Y' && chon5050 != 'N');

            if (chon5050 == 'Y') {
                troGiup5050(ch, an);
                daDung5050 = 1;
                printf("Da loai 2 dap an sai! Cac dap an con lai:\n");
                hienThiCauHoi(ch, an);
            }
        }

        do {
            printf("Nhap dap an cua ban (A/B/C/D): ");
            scanf(" %c", &traLoi);
            xoaBoDem();
            traLoi = vietHoaChuCai(traLoi);

            if (traLoi < 'A' || traLoi > 'D') {
                printf("Dap an khong hop le! Nhap lai.\n");
            } else if (an[traLoi - 'A'] == 1) {
                printf("Dap an nay da bi loai boi 50/50! Chon dap an khac.\n");
            }
        } while (traLoi < 'A' || traLoi > 'D' || an[traLoi - 'A'] == 1);

        diemCong = tinhDiemCauHoi(ch, traLoi);
        printf("Dap an dung la: %c\n", ch->dapAn);
        if (diemCong > 0) {
            printf("Chinh xac! Ban duoc +%d diem.\n", diemCong);
            nguoiChoi.diem += diemCong;
            nguoiChoi.soCauDung++;
        } else {
            printf("Rat tiec, ban tra loi sai!\n");
        }
        printf("Tong diem hien tai: %d\n", nguoiChoi.diem);
    }

    printf("\n=== KET THUC LUOT CHOI ===\n");
    printf("Nguoi choi: %s\n", nguoiChoi.ten);
    printf("So cau dung: %d/%d\n", nguoiChoi.soCauDung, SO_CAU_CHOI);
    printf("Tong diem: %d\n", nguoiChoi.diem);

    capNhatTop(top, soNguoiTop, nguoiChoi);
    hienThiBangXepHang(top, *soNguoiTop);
}
int tinhDiemCauHoi(const CauHoi *ch, char traLoi) {
    char dapAnDung = vietHoaChuCai(ch->dapAn);
    char nguoiChon = vietHoaChuCai(traLoi);

    if (nguoiChon == dapAnDung) {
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
    int i, j;
    NguoiChoi tam;

    if (*soNguoi < MAX_TOP) {
        top[*soNguoi] = moi;
        (*soNguoi)++;
    } else {
        if (moi.diem > top[MAX_TOP - 1].diem ||
            (moi.diem == top[MAX_TOP - 1].diem && moi.soCauDung > top[MAX_TOP - 1].soCauDung)) {
            top[MAX_TOP - 1] = moi;
        } else {
            return;
        }
    }

    for (i = 0; i < *soNguoi - 1; i++) {
        for (j = 0; j < *soNguoi - 1 - i; j++) {
            if (top[j].diem < top[j + 1].diem ||
                (top[j].diem == top[j + 1].diem && top[j].soCauDung < top[j + 1].soCauDung)) {
                tam = top[j];
                top[j] = top[j + 1];
                top[j + 1] = tam;
            }
        }
    }
}

void hienThiBangXepHang(const NguoiChoi top[], int soNguoi) {
    int i;
    printf("\n=== BANG XEP HANG TOP 5 ===\n");
    if (soNguoi == 0) {
        printf("Chua co du lieu xep hang.\n");
        return;
    }

    for (i = 0; i < soNguoi; i++) {
        printf("Hang %d: %-20s | Diem: %2d | So cau dung: %d\n",
               i + 1, top[i].ten, top[i].diem, top[i].soCauDung);
    }
}

int main(void) {
    CauHoi nganHang[MAX_CAU_HOI];
    int soLuongCauHoi = 0;
    NguoiChoi top5[MAX_TOP];
    int soNguoiTop = 0;
    int chon;

    srand((unsigned int)time(NULL));
    khoiTaoCauHoi(nganHang, &soLuongCauHoi);

    do {
        printf("\n========== RUNG CHUONG VANG ==========\n");
        printf("1. Che do quan tri cau hoi\n");
        printf("2. Choi game (10 cau hoi)\n");
        printf("3. Xem bang xep hang Top 5\n");
        printf("0. Thoat chuong trinh\n");
        printf("Nhap lua chon: ");

        if (scanf("%d", &chon) != 1) {
            printf("Vui long nhap so!\n");
            xoaBoDem();
            chon = -1;
            continue;
        }
        xoaBoDem();

        switch (chon) {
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
                printf("Tam biet!\n");
                break;
            default:
                printf("Lua chon khong hop le!\n");
                break;
        }
    } while (chon != 0);

    return 0;
}
