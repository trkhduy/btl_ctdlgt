#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define FILE_KHOA "khoa.txt"
#define FILE_GIAOVIEN "giaovien.txt"
#define FILE_BANGLUONG "bangluong.txt"

#define MAX_ID 20
#define MAX_NAME 80
#define MAX_TEXT 60
#define MAX_LINE 512

typedef struct {
    char maKhoa[MAX_ID];
    char tenKhoa[MAX_NAME];
    char truongKhoa[MAX_NAME];
} KhoaPhong;

typedef struct NodeKhoa {
    KhoaPhong data;
    struct NodeKhoa *next;
} NodeKhoa;

typedef struct {
    char maGV[MAX_ID];
    char hoTen[MAX_NAME];
    char maKhoa[MAX_ID];
    char chucVu[MAX_TEXT];
    char trinhDo[MAX_TEXT];
    double heSoLuong;
    double phuCap;
} GiaoVien;

typedef struct NodeGV {
    GiaoVien data;
    struct NodeGV *next;
} NodeGV;

typedef struct {
    char maBangLuong[MAX_ID];
    char maGV[MAX_ID];
    char thangNam[8];
    double luongCoBan;
    int soTietDay;
    double donGiaTiet;
    double tongLuong;
} BangLuong;

typedef struct NodeBL {
    BangLuong data;
    struct NodeBL *next;
} NodeBL;

void trimNewline(char *s);
void readLine(const char *prompt, char *buffer, int size);
void readLineOptional(const char *prompt, char *buffer, int size);
int readInt(const char *prompt, int minValue);
double readDouble(const char *prompt, double minValue);
int containsIgnoreCase(const char *text, const char *key);
int compareIgnoreCase(const char *a, const char *b);
int parseMonthYear(const char *s);
void pauseScreen(void);

NodeKhoa *findKhoa(NodeKhoa *head, const char *maKhoa);
NodeGV *findGV(NodeGV *head, const char *maGV);
NodeBL *findBangLuong(NodeBL *head, const char *maBangLuong);
int existsBangLuongByGVThang(NodeBL *head, const char *maGV, const char *thangNam, const char *ignoreMaBL);
int countKhoa(NodeKhoa *head);
int countGV(NodeGV *head);
int countBangLuong(NodeBL *head);
void freeKhoa(NodeKhoa **head);
void freeGV(NodeGV **head);
void freeBangLuong(NodeBL **head);

int addKhoa(NodeKhoa **head, KhoaPhong data);
int addGV(NodeGV **head, GiaoVien data);
int addBangLuong(NodeBL **head, BangLuong data);
KhoaPhong inputKhoa(void);
GiaoVien inputGV(NodeKhoa *dsKhoa, NodeGV *dsGV);
BangLuong inputBangLuong(NodeGV *dsGV, NodeBL *dsBL);
void inputManyKhoa(NodeKhoa **dsKhoa);
void inputManyGV(NodeKhoa *dsKhoa, NodeGV **dsGV);
void inputManyBangLuong(NodeGV *dsGV, NodeBL **dsBL);
void printKhoaList(NodeKhoa *head);
void printGVList(NodeGV *head);
void printBangLuongList(NodeBL *head, NodeGV *dsGV);
void editKhoa(NodeKhoa *dsKhoa);
void editGV(NodeKhoa *dsKhoa, NodeGV *dsGV, NodeBL *dsBL);
void editBangLuong(NodeGV *dsGV, NodeBL *dsBL);
void deleteKhoa(NodeKhoa **dsKhoa, NodeGV *dsGV);
void deleteGV(NodeGV **dsGV, NodeBL *dsBL);
void deleteBangLuong(NodeBL **dsBL);

double calcTongLuong(BangLuong bl, NodeGV *dsGV);
void updateAllSalary(NodeBL *dsBL, NodeGV *dsGV);
const char *getTenGV(NodeGV *dsGV, const char *maGV);
int hasBangLuong(NodeBL *dsBL, const char *maGV);

void saveKhoaToFile(NodeKhoa *head, const char *filename);
void saveGVToFile(NodeGV *head, const char *filename);
void saveBangLuongToFile(NodeBL *head, NodeGV *dsGV, const char *filename);
void loadKhoaFromFile(NodeKhoa **head, const char *filename);
void loadGVFromFile(NodeGV **head, const char *filename);
void loadBangLuongFromFile(NodeBL **head, const char *filename);
void loadAllFiles(NodeKhoa **dsKhoa, NodeGV **dsGV, NodeBL **dsBL);
void saveAllFiles(NodeKhoa *dsKhoa, NodeGV *dsGV, NodeBL *dsBL);

void searchMenu(NodeKhoa *dsKhoa, NodeGV *dsGV, NodeBL *dsBL);
void sortMenu(NodeGV *dsGV, NodeBL *dsBL, NodeGV *dsGVForBL);
void maxMinMenu(NodeGV *dsGV, NodeBL *dsBL);
void summaryMenu(NodeKhoa *dsKhoa, NodeGV *dsGV, NodeBL *dsBL);
void conditionStatsMenu(NodeKhoa *dsKhoa, NodeGV *dsGV, NodeBL *dsBL);
void menuKhoa(NodeKhoa **dsKhoa, NodeGV *dsGV);
void menuGV(NodeKhoa *dsKhoa, NodeGV **dsGV, NodeBL *dsBL);
void menuBangLuong(NodeGV *dsGV, NodeBL **dsBL);
void mainMenu(NodeKhoa **dsKhoa, NodeGV **dsGV, NodeBL **dsBL);

void trimNewline(char *s) {
    size_t len;
    if (s == NULL) {
        return;
    }
    len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[len - 1] = '\0';
        len--;
    }
}

void readLine(const char *prompt, char *buffer, int size) {
    do {
        printf("%s", prompt);
        if (fgets(buffer, size, stdin) == NULL) {
            buffer[0] = '\0';
            return;
        }
        trimNewline(buffer);
        if (strlen(buffer) == 0) {
            printf("Khong duoc de trong. Vui long nhap lai.\n");
        }
    } while (strlen(buffer) == 0);
}

void readLineOptional(const char *prompt, char *buffer, int size) {
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    trimNewline(buffer);
}

int readInt(const char *prompt, int minValue) {
    char buffer[64];
    int value;
    int ok;
    do {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return minValue;
        }
        ok = sscanf(buffer, "%d", &value);
        if (ok != 1 || value < minValue) {
            printf("Gia tri khong hop le. Vui long nhap so nguyen >= %d.\n", minValue);
        }
    } while (ok != 1 || value < minValue);
    return value;
}

double readDouble(const char *prompt, double minValue) {
    char buffer[64];
    double value;
    int ok;
    do {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return minValue;
        }
        ok = sscanf(buffer, "%lf", &value);
        if (ok != 1 || value < minValue) {
            printf("Gia tri khong hop le. Vui long nhap so >= %.2f.\n", minValue);
        }
    } while (ok != 1 || value < minValue);
    return value;
}

int compareIgnoreCase(const char *a, const char *b) {
    unsigned char ca;
    unsigned char cb;
    while (*a != '\0' && *b != '\0') {
        ca = (unsigned char)tolower((unsigned char)*a);
        cb = (unsigned char)tolower((unsigned char)*b);
        if (ca != cb) {
            return (int)ca - (int)cb;
        }
        a++;
        b++;
    }
    return (int)tolower((unsigned char)*a) - (int)tolower((unsigned char)*b);
}

int containsIgnoreCase(const char *text, const char *key) {
    int i;
    int j;
    int textLen;
    int keyLen;
    if (text == NULL || key == NULL) {
        return 0;
    }
    textLen = (int)strlen(text);
    keyLen = (int)strlen(key);
    if (keyLen == 0) {
        return 1;
    }
    if (keyLen > textLen) {
        return 0;
    }
    for (i = 0; i <= textLen - keyLen; i++) {
        for (j = 0; j < keyLen; j++) {
            if (tolower((unsigned char)text[i + j]) != tolower((unsigned char)key[j])) {
                break;
            }
        }
        if (j == keyLen) {
            return 1;
        }
    }
    return 0;
}

int parseMonthYear(const char *s) {
    int month;
    int year;
    int i;
    if (strlen(s) != 7 || s[2] != '/') {
        return 0;
    }
    for (i = 0; i < 7; i++) {
        if (i == 2) {
            continue;
        }
        if (!isdigit((unsigned char)s[i])) {
            return 0;
        }
    }
    if (sscanf(s, "%d/%d", &month, &year) != 2) {
        return 0;
    }
    if (month < 1 || month > 12 || year < 1900) {
        return 0;
    }
    return year * 100 + month;
}

void pauseScreen(void) {
    char buffer[8];
    printf("\nNhan Enter de tiep tuc...");
    fgets(buffer, sizeof(buffer), stdin);
}

NodeKhoa *findKhoa(NodeKhoa *head, const char *maKhoa) {
    while (head != NULL) {
        if (strcmp(head->data.maKhoa, maKhoa) == 0) {
            return head;
        }
        head = head->next;
    }
    return NULL;
}

NodeGV *findGV(NodeGV *head, const char *maGV) {
    while (head != NULL) {
        if (strcmp(head->data.maGV, maGV) == 0) {
            return head;
        }
        head = head->next;
    }
    return NULL;
}

NodeBL *findBangLuong(NodeBL *head, const char *maBangLuong) {
    while (head != NULL) {
        if (strcmp(head->data.maBangLuong, maBangLuong) == 0) {
            return head;
        }
        head = head->next;
    }
    return NULL;
}

int existsBangLuongByGVThang(NodeBL *head, const char *maGV, const char *thangNam, const char *ignoreMaBL) {
    while (head != NULL) {
        if (strcmp(head->data.maGV, maGV) == 0 &&
            strcmp(head->data.thangNam, thangNam) == 0 &&
            (ignoreMaBL == NULL || strcmp(head->data.maBangLuong, ignoreMaBL) != 0)) {
            return 1;
        }
        head = head->next;
    }
    return 0;
}

int countKhoa(NodeKhoa *head) {
    int count = 0;
    while (head != NULL) {
        count++;
        head = head->next;
    }
    return count;
}

int countGV(NodeGV *head) {
    int count = 0;
    while (head != NULL) {
        count++;
        head = head->next;
    }
    return count;
}

int countBangLuong(NodeBL *head) {
    int count = 0;
    while (head != NULL) {
        count++;
        head = head->next;
    }
    return count;
}

void freeKhoa(NodeKhoa **head) {
    NodeKhoa *tmp;
    while (*head != NULL) {
        tmp = *head;
        *head = (*head)->next;
        free(tmp);
    }
}

void freeGV(NodeGV **head) {
    NodeGV *tmp;
    while (*head != NULL) {
        tmp = *head;
        *head = (*head)->next;
        free(tmp);
    }
}

void freeBangLuong(NodeBL **head) {
    NodeBL *tmp;
    while (*head != NULL) {
        tmp = *head;
        *head = (*head)->next;
        free(tmp);
    }
}

int addKhoa(NodeKhoa **head, KhoaPhong data) {
    NodeKhoa *node;
    NodeKhoa *p;
    if (findKhoa(*head, data.maKhoa) != NULL) {
        return 0;
    }
    node = (NodeKhoa *)malloc(sizeof(NodeKhoa));
    if (node == NULL) {
        printf("Khong du bo nho.\n");
        return 0;
    }
    node->data = data;
    node->next = NULL;
    if (*head == NULL) {
        *head = node;
    } else {
        p = *head;
        while (p->next != NULL) {
            p = p->next;
        }
        p->next = node;
    }
    return 1;
}

int addGV(NodeGV **head, GiaoVien data) {
    NodeGV *node;
    NodeGV *p;
    if (findGV(*head, data.maGV) != NULL) {
        return 0;
    }
    node = (NodeGV *)malloc(sizeof(NodeGV));
    if (node == NULL) {
        printf("Khong du bo nho.\n");
        return 0;
    }
    node->data = data;
    node->next = NULL;
    if (*head == NULL) {
        *head = node;
    } else {
        p = *head;
        while (p->next != NULL) {
            p = p->next;
        }
        p->next = node;
    }
    return 1;
}

int addBangLuong(NodeBL **head, BangLuong data) {
    NodeBL *node;
    NodeBL *p;
    if (findBangLuong(*head, data.maBangLuong) != NULL) {
        return 0;
    }
    node = (NodeBL *)malloc(sizeof(NodeBL));
    if (node == NULL) {
        printf("Khong du bo nho.\n");
        return 0;
    }
    node->data = data;
    node->next = NULL;
    if (*head == NULL) {
        *head = node;
    } else {
        p = *head;
        while (p->next != NULL) {
            p = p->next;
        }
        p->next = node;
    }
    return 1;
}

KhoaPhong inputKhoa(void) {
    KhoaPhong k;
    readLine("Nhap ma khoa: ", k.maKhoa, sizeof(k.maKhoa));
    readLine("Nhap ten khoa: ", k.tenKhoa, sizeof(k.tenKhoa));
    readLine("Nhap truong khoa: ", k.truongKhoa, sizeof(k.truongKhoa));
    return k;
}

GiaoVien inputGV(NodeKhoa *dsKhoa, NodeGV *dsGV) {
    GiaoVien gv;
    do {
        readLine("Nhap ma giao vien: ", gv.maGV, sizeof(gv.maGV));
        if (findGV(dsGV, gv.maGV) != NULL) {
            printf("Ma giao vien da ton tai. Nhap lai.\n");
        }
    } while (findGV(dsGV, gv.maGV) != NULL);

    readLine("Nhap ho ten: ", gv.hoTen, sizeof(gv.hoTen));
    do {
        readLine("Nhap ma khoa: ", gv.maKhoa, sizeof(gv.maKhoa));
        if (findKhoa(dsKhoa, gv.maKhoa) == NULL) {
            printf("Ma khoa khong ton tai. Hay them khoa truoc.\n");
        }
    } while (findKhoa(dsKhoa, gv.maKhoa) == NULL);
    readLine("Nhap chuc vu: ", gv.chucVu, sizeof(gv.chucVu));
    readLine("Nhap trinh do: ", gv.trinhDo, sizeof(gv.trinhDo));
    gv.heSoLuong = readDouble("Nhap he so luong: ", 0.0);
    gv.phuCap = readDouble("Nhap phu cap: ", 0.0);
    return gv;
}

BangLuong inputBangLuong(NodeGV *dsGV, NodeBL *dsBL) {
    BangLuong bl;
    char thangNam[16];
    do {
        readLine("Nhap ma bang luong: ", bl.maBangLuong, sizeof(bl.maBangLuong));
        if (findBangLuong(dsBL, bl.maBangLuong) != NULL) {
            printf("Ma bang luong da ton tai. Nhap lai.\n");
        }
    } while (findBangLuong(dsBL, bl.maBangLuong) != NULL);

    do {
        readLine("Nhap ma giao vien: ", bl.maGV, sizeof(bl.maGV));
        if (findGV(dsGV, bl.maGV) == NULL) {
            printf("Ma giao vien khong ton tai. Hay them giao vien truoc.\n");
        }
    } while (findGV(dsGV, bl.maGV) == NULL);

    do {
        readLine("Nhap thang/nam (MM/YYYY): ", thangNam, sizeof(thangNam));
        if (parseMonthYear(thangNam) == 0) {
            printf("Dinh dang thang nam khong hop le.\n");
        } else if (existsBangLuongByGVThang(dsBL, bl.maGV, thangNam, NULL)) {
            printf("Giao vien nay da co bang luong trong thang %s.\n", thangNam);
        }
    } while (parseMonthYear(thangNam) == 0 || existsBangLuongByGVThang(dsBL, bl.maGV, thangNam, NULL));
    strcpy(bl.thangNam, thangNam);

    bl.luongCoBan = readDouble("Nhap luong co ban: ", 0.0);
    bl.soTietDay = readInt("Nhap so tiet day: ", 0);
    bl.donGiaTiet = readDouble("Nhap don gia tiet day: ", 0.0);
    bl.tongLuong = calcTongLuong(bl, dsGV);
    return bl;
}

void inputManyKhoa(NodeKhoa **dsKhoa) {
    int n;
    int i;
    KhoaPhong k;
    n = readInt("Nhap so khoa can them: ", 1);
    for (i = 0; i < n; i++) {
        printf("\n-- Khoa thu %d --\n", i + 1);
        k = inputKhoa();
        if (addKhoa(dsKhoa, k)) {
            printf("Da them khoa.\n");
        } else {
            printf("Khong them duoc do trung ma khoa.\n");
        }
    }
}

void inputManyGV(NodeKhoa *dsKhoa, NodeGV **dsGV) {
    int n;
    int i;
    GiaoVien gv;
    if (dsKhoa == NULL) {
        printf("Chua co khoa. Can them khoa truoc.\n");
        return;
    }
    n = readInt("Nhap so giao vien can them: ", 1);
    for (i = 0; i < n; i++) {
        printf("\n-- Giao vien thu %d --\n", i + 1);
        gv = inputGV(dsKhoa, *dsGV);
        if (addGV(dsGV, gv)) {
            printf("Da them giao vien.\n");
        } else {
            printf("Khong them duoc giao vien.\n");
        }
    }
}

void inputManyBangLuong(NodeGV *dsGV, NodeBL **dsBL) {
    int n;
    int i;
    BangLuong bl;
    if (dsGV == NULL) {
        printf("Chua co giao vien. Can them giao vien truoc.\n");
        return;
    }
    n = readInt("Nhap so bang luong can them: ", 1);
    for (i = 0; i < n; i++) {
        printf("\n-- Bang luong thu %d --\n", i + 1);
        bl = inputBangLuong(dsGV, *dsBL);
        if (addBangLuong(dsBL, bl)) {
            printf("Da them bang luong.\n");
        } else {
            printf("Khong them duoc bang luong.\n");
        }
    }
}

void printKhoaList(NodeKhoa *head) {
    printf("\n%-12s %-35s %-30s\n", "Ma khoa", "Ten khoa", "Truong khoa");
    printf("-------------------------------------------------------------------------------\n");
    if (head == NULL) {
        printf("Danh sach rong.\n");
        return;
    }
    while (head != NULL) {
        printf("%-12s %-35s %-30s\n", head->data.maKhoa, head->data.tenKhoa, head->data.truongKhoa);
        head = head->next;
    }
}

void printGVList(NodeGV *head) {
    printf("\n%-10s %-25s %-10s %-15s %-12s %10s %14s\n",
           "Ma GV", "Ho ten", "Ma khoa", "Chuc vu", "Trinh do", "He so", "Phu cap");
    printf("---------------------------------------------------------------------------------------------------\n");
    if (head == NULL) {
        printf("Danh sach rong.\n");
        return;
    }
    while (head != NULL) {
        printf("%-10s %-25s %-10s %-15s %-12s %10.2f %14.0f\n",
               head->data.maGV, head->data.hoTen, head->data.maKhoa,
               head->data.chucVu, head->data.trinhDo,
               head->data.heSoLuong, head->data.phuCap);
        head = head->next;
    }
}

void printBangLuongList(NodeBL *head, NodeGV *dsGV) {
    updateAllSalary(head, dsGV);
    printf("\n%-8s %-8s %-22s %-8s %12s %8s %12s %14s\n",
           "Ma BL", "Ma GV", "Ho ten", "Thang", "Luong CB", "So tiet", "Don gia", "Tong luong");
    printf("----------------------------------------------------------------------------------------------------------\n");
    if (head == NULL) {
        printf("Danh sach rong.\n");
        return;
    }
    while (head != NULL) {
        printf("%-8s %-8s %-22s %-8s %12.0f %8d %12.0f %14.0f\n",
               head->data.maBangLuong, head->data.maGV, getTenGV(dsGV, head->data.maGV),
               head->data.thangNam, head->data.luongCoBan, head->data.soTietDay,
               head->data.donGiaTiet, head->data.tongLuong);
        head = head->next;
    }
}

void editKhoa(NodeKhoa *dsKhoa) {
    char ma[MAX_ID];
    char buffer[MAX_NAME];
    NodeKhoa *node;
    readLine("Nhap ma khoa can sua: ", ma, sizeof(ma));
    node = findKhoa(dsKhoa, ma);
    if (node == NULL) {
        printf("Khong tim thay khoa.\n");
        return;
    }
    printf("Nhap thong tin moi, bo trong neu muon giu nguyen.\n");
    readLineOptional("Ten khoa moi: ", buffer, sizeof(buffer));
    if (strlen(buffer) > 0) {
        strcpy(node->data.tenKhoa, buffer);
    }
    readLineOptional("Truong khoa moi: ", buffer, sizeof(buffer));
    if (strlen(buffer) > 0) {
        strcpy(node->data.truongKhoa, buffer);
    }
    printf("Da cap nhat khoa.\n");
}

void editGV(NodeKhoa *dsKhoa, NodeGV *dsGV, NodeBL *dsBL) {
    char ma[MAX_ID];
    char buffer[MAX_NAME];
    NodeGV *node;
    double d;
    readLine("Nhap ma giao vien can sua: ", ma, sizeof(ma));
    node = findGV(dsGV, ma);
    if (node == NULL) {
        printf("Khong tim thay giao vien.\n");
        return;
    }
    printf("Nhap thong tin moi, bo trong neu muon giu nguyen.\n");
    readLineOptional("Ho ten moi: ", buffer, sizeof(buffer));
    if (strlen(buffer) > 0) {
        strcpy(node->data.hoTen, buffer);
    }
    readLineOptional("Ma khoa moi: ", buffer, sizeof(buffer));
    if (strlen(buffer) > 0) {
        if (findKhoa(dsKhoa, buffer) != NULL) {
            strcpy(node->data.maKhoa, buffer);
        } else {
            printf("Ma khoa khong ton tai, giu nguyen ma khoa cu.\n");
        }
    }
    readLineOptional("Chuc vu moi: ", buffer, sizeof(buffer));
    if (strlen(buffer) > 0) {
        strcpy(node->data.chucVu, buffer);
    }
    readLineOptional("Trinh do moi: ", buffer, sizeof(buffer));
    if (strlen(buffer) > 0) {
        strcpy(node->data.trinhDo, buffer);
    }
    readLineOptional("He so luong moi: ", buffer, sizeof(buffer));
    if (strlen(buffer) > 0 && sscanf(buffer, "%lf", &d) == 1 && d >= 0) {
        node->data.heSoLuong = d;
    }
    readLineOptional("Phu cap moi: ", buffer, sizeof(buffer));
    if (strlen(buffer) > 0 && sscanf(buffer, "%lf", &d) == 1 && d >= 0) {
        node->data.phuCap = d;
    }
    updateAllSalary(dsBL, dsGV);
    printf("Da cap nhat giao vien.\n");
}

void editBangLuong(NodeGV *dsGV, NodeBL *dsBL) {
    char ma[MAX_ID];
    char buffer[MAX_NAME];
    NodeBL *node;
    double d;
    int x;
    readLine("Nhap ma bang luong can sua: ", ma, sizeof(ma));
    node = findBangLuong(dsBL, ma);
    if (node == NULL) {
        printf("Khong tim thay bang luong.\n");
        return;
    }
    printf("Nhap thong tin moi, bo trong neu muon giu nguyen.\n");
    readLineOptional("Ma giao vien moi: ", buffer, sizeof(buffer));
    if (strlen(buffer) > 0) {
        if (findGV(dsGV, buffer) != NULL) {
            if (!existsBangLuongByGVThang(dsBL, buffer, node->data.thangNam, node->data.maBangLuong)) {
                strcpy(node->data.maGV, buffer);
            } else {
                printf("Trung bang luong theo giao vien va thang, giu nguyen ma GV cu.\n");
            }
        } else {
            printf("Ma giao vien khong ton tai, giu nguyen ma GV cu.\n");
        }
    }
    readLineOptional("Thang/nam moi (MM/YYYY): ", buffer, sizeof(buffer));
    if (strlen(buffer) > 0) {
        if (parseMonthYear(buffer) != 0 && !existsBangLuongByGVThang(dsBL, node->data.maGV, buffer, node->data.maBangLuong)) {
            strcpy(node->data.thangNam, buffer);
        } else {
            printf("Thang nam khong hop le hoac bi trung, giu nguyen.\n");
        }
    }
    readLineOptional("Luong co ban moi: ", buffer, sizeof(buffer));
    if (strlen(buffer) > 0 && sscanf(buffer, "%lf", &d) == 1 && d >= 0) {
        node->data.luongCoBan = d;
    }
    readLineOptional("So tiet day moi: ", buffer, sizeof(buffer));
    if (strlen(buffer) > 0 && sscanf(buffer, "%d", &x) == 1 && x >= 0) {
        node->data.soTietDay = x;
    }
    readLineOptional("Don gia tiet day moi: ", buffer, sizeof(buffer));
    if (strlen(buffer) > 0 && sscanf(buffer, "%lf", &d) == 1 && d >= 0) {
        node->data.donGiaTiet = d;
    }
    node->data.tongLuong = calcTongLuong(node->data, dsGV);
    printf("Da cap nhat bang luong.\n");
}

void deleteKhoa(NodeKhoa **dsKhoa, NodeGV *dsGV) {
    char ma[MAX_ID];
    NodeKhoa *p;
    NodeKhoa *prev;
    NodeGV *gv;
    readLine("Nhap ma khoa can xoa: ", ma, sizeof(ma));
    gv = dsGV;
    while (gv != NULL) {
        if (strcmp(gv->data.maKhoa, ma) == 0) {
            printf("Khong the xoa khoa dang co giao vien.\n");
            return;
        }
        gv = gv->next;
    }
    p = *dsKhoa;
    prev = NULL;
    while (p != NULL && strcmp(p->data.maKhoa, ma) != 0) {
        prev = p;
        p = p->next;
    }
    if (p == NULL) {
        printf("Khong tim thay khoa.\n");
        return;
    }
    if (prev == NULL) {
        *dsKhoa = p->next;
    } else {
        prev->next = p->next;
    }
    free(p);
    printf("Da xoa khoa.\n");
}

void deleteGV(NodeGV **dsGV, NodeBL *dsBL) {
    char ma[MAX_ID];
    NodeGV *p;
    NodeGV *prev;
    NodeBL *bl;
    readLine("Nhap ma giao vien can xoa: ", ma, sizeof(ma));
    bl = dsBL;
    while (bl != NULL) {
        if (strcmp(bl->data.maGV, ma) == 0) {
            printf("Khong the xoa giao vien dang co bang luong.\n");
            return;
        }
        bl = bl->next;
    }
    p = *dsGV;
    prev = NULL;
    while (p != NULL && strcmp(p->data.maGV, ma) != 0) {
        prev = p;
        p = p->next;
    }
    if (p == NULL) {
        printf("Khong tim thay giao vien.\n");
        return;
    }
    if (prev == NULL) {
        *dsGV = p->next;
    } else {
        prev->next = p->next;
    }
    free(p);
    printf("Da xoa giao vien.\n");
}

void deleteBangLuong(NodeBL **dsBL) {
    char ma[MAX_ID];
    NodeBL *p;
    NodeBL *prev;
    readLine("Nhap ma bang luong can xoa: ", ma, sizeof(ma));
    p = *dsBL;
    prev = NULL;
    while (p != NULL && strcmp(p->data.maBangLuong, ma) != 0) {
        prev = p;
        p = p->next;
    }
    if (p == NULL) {
        printf("Khong tim thay bang luong.\n");
        return;
    }
    if (prev == NULL) {
        *dsBL = p->next;
    } else {
        prev->next = p->next;
    }
    free(p);
    printf("Da xoa bang luong.\n");
}

double calcTongLuong(BangLuong bl, NodeGV *dsGV) {
    NodeGV *gv;
    gv = findGV(dsGV, bl.maGV);
    if (gv == NULL) {
        return bl.tongLuong;
    }
    return bl.luongCoBan * gv->data.heSoLuong + gv->data.phuCap + bl.soTietDay * bl.donGiaTiet;
}

void updateAllSalary(NodeBL *dsBL, NodeGV *dsGV) {
    while (dsBL != NULL) {
        dsBL->data.tongLuong = calcTongLuong(dsBL->data, dsGV);
        dsBL = dsBL->next;
    }
}

const char *getTenGV(NodeGV *dsGV, const char *maGV) {
    NodeGV *gv;
    gv = findGV(dsGV, maGV);
    if (gv == NULL) {
        return "Khong ro";
    }
    return gv->data.hoTen;
}

int hasBangLuong(NodeBL *dsBL, const char *maGV) {
    while (dsBL != NULL) {
        if (strcmp(dsBL->data.maGV, maGV) == 0) {
            return 1;
        }
        dsBL = dsBL->next;
    }
    return 0;
}

void saveKhoaToFile(NodeKhoa *head, const char *filename) {
    FILE *f;
    f = fopen(filename, "w");
    if (f == NULL) {
        printf("Khong mo duoc file %s de ghi.\n", filename);
        return;
    }
    while (head != NULL) {
        fprintf(f, "%s|%s|%s\n", head->data.maKhoa, head->data.tenKhoa, head->data.truongKhoa);
        head = head->next;
    }
    fclose(f);
    printf("Da luu %s.\n", filename);
}

void saveGVToFile(NodeGV *head, const char *filename) {
    FILE *f;
    f = fopen(filename, "w");
    if (f == NULL) {
        printf("Khong mo duoc file %s de ghi.\n", filename);
        return;
    }
    while (head != NULL) {
        fprintf(f, "%s|%s|%s|%s|%s|%.2f|%.0f\n",
                head->data.maGV, head->data.hoTen, head->data.maKhoa,
                head->data.chucVu, head->data.trinhDo,
                head->data.heSoLuong, head->data.phuCap);
        head = head->next;
    }
    fclose(f);
    printf("Da luu %s.\n", filename);
}

void saveBangLuongToFile(NodeBL *head, NodeGV *dsGV, const char *filename) {
    FILE *f;
    updateAllSalary(head, dsGV);
    f = fopen(filename, "w");
    if (f == NULL) {
        printf("Khong mo duoc file %s de ghi.\n", filename);
        return;
    }
    while (head != NULL) {
        fprintf(f, "%s|%s|%s|%.0f|%d|%.0f|%.0f\n",
                head->data.maBangLuong, head->data.maGV, head->data.thangNam,
                head->data.luongCoBan, head->data.soTietDay,
                head->data.donGiaTiet, head->data.tongLuong);
        head = head->next;
    }
    fclose(f);
    printf("Da luu %s.\n", filename);
}

void loadKhoaFromFile(NodeKhoa **head, const char *filename) {
    FILE *f;
    char line[MAX_LINE];
    char *token;
    KhoaPhong k;
    int count = 0;
    f = fopen(filename, "r");
    if (f == NULL) {
        printf("Khong tim thay file %s.\n", filename);
        return;
    }
    freeKhoa(head);
    while (fgets(line, sizeof(line), f) != NULL) {
        trimNewline(line);
        token = strtok(line, "|");
        if (token == NULL) {
            continue;
        }
        strcpy(k.maKhoa, token);
        token = strtok(NULL, "|");
        if (token == NULL) {
            continue;
        }
        strcpy(k.tenKhoa, token);
        token = strtok(NULL, "|");
        if (token == NULL) {
            continue;
        }
        strcpy(k.truongKhoa, token);
        if (addKhoa(head, k)) {
            count++;
        }
    }
    fclose(f);
    printf("Da doc %d khoa tu %s.\n", count, filename);
}

void loadGVFromFile(NodeGV **head, const char *filename) {
    FILE *f;
    char line[MAX_LINE];
    char *token;
    GiaoVien gv;
    int count = 0;
    f = fopen(filename, "r");
    if (f == NULL) {
        printf("Khong tim thay file %s.\n", filename);
        return;
    }
    freeGV(head);
    while (fgets(line, sizeof(line), f) != NULL) {
        trimNewline(line);
        token = strtok(line, "|");
        if (token == NULL) {
            continue;
        }
        strcpy(gv.maGV, token);
        token = strtok(NULL, "|");
        if (token == NULL) {
            continue;
        }
        strcpy(gv.hoTen, token);
        token = strtok(NULL, "|");
        if (token == NULL) {
            continue;
        }
        strcpy(gv.maKhoa, token);
        token = strtok(NULL, "|");
        if (token == NULL) {
            continue;
        }
        strcpy(gv.chucVu, token);
        token = strtok(NULL, "|");
        if (token == NULL) {
            continue;
        }
        strcpy(gv.trinhDo, token);
        token = strtok(NULL, "|");
        if (token == NULL) {
            continue;
        }
        gv.heSoLuong = atof(token);
        token = strtok(NULL, "|");
        if (token == NULL) {
            continue;
        }
        gv.phuCap = atof(token);
        if (addGV(head, gv)) {
            count++;
        }
    }
    fclose(f);
    printf("Da doc %d giao vien tu %s.\n", count, filename);
}

void loadBangLuongFromFile(NodeBL **head, const char *filename) {
    FILE *f;
    char line[MAX_LINE];
    char *token;
    BangLuong bl;
    int count = 0;
    f = fopen(filename, "r");
    if (f == NULL) {
        printf("Khong tim thay file %s.\n", filename);
        return;
    }
    freeBangLuong(head);
    while (fgets(line, sizeof(line), f) != NULL) {
        trimNewline(line);
        token = strtok(line, "|");
        if (token == NULL) {
            continue;
        }
        strcpy(bl.maBangLuong, token);
        token = strtok(NULL, "|");
        if (token == NULL) {
            continue;
        }
        strcpy(bl.maGV, token);
        token = strtok(NULL, "|");
        if (token == NULL) {
            continue;
        }
        strcpy(bl.thangNam, token);
        token = strtok(NULL, "|");
        if (token == NULL) {
            continue;
        }
        bl.luongCoBan = atof(token);
        token = strtok(NULL, "|");
        if (token == NULL) {
            continue;
        }
        bl.soTietDay = atoi(token);
        token = strtok(NULL, "|");
        if (token == NULL) {
            continue;
        }
        bl.donGiaTiet = atof(token);
        token = strtok(NULL, "|");
        if (token == NULL) {
            bl.tongLuong = 0;
        } else {
            bl.tongLuong = atof(token);
        }
        if (addBangLuong(head, bl)) {
            count++;
        }
    }
    fclose(f);
    printf("Da doc %d bang luong tu %s.\n", count, filename);
}

void loadAllFiles(NodeKhoa **dsKhoa, NodeGV **dsGV, NodeBL **dsBL) {
    loadKhoaFromFile(dsKhoa, FILE_KHOA);
    loadGVFromFile(dsGV, FILE_GIAOVIEN);
    loadBangLuongFromFile(dsBL, FILE_BANGLUONG);
    updateAllSalary(*dsBL, *dsGV);
}

void saveAllFiles(NodeKhoa *dsKhoa, NodeGV *dsGV, NodeBL *dsBL) {
    saveKhoaToFile(dsKhoa, FILE_KHOA);
    saveGVToFile(dsGV, FILE_GIAOVIEN);
    saveBangLuongToFile(dsBL, dsGV, FILE_BANGLUONG);
}

void searchMenu(NodeKhoa *dsKhoa, NodeGV *dsGV, NodeBL *dsBL) {
    int choice;
    char key[MAX_NAME];
    NodeGV *gv;
    NodeBL *bl;
    do {
        printf("\n===== TIM KIEM =====\n");
        printf("1. Tim giao vien theo ma\n");
        printf("2. Tim giao vien theo ten\n");
        printf("3. Tim giao vien theo ma khoa\n");
        printf("4. Tim bang luong theo thang\n");
        printf("0. Quay lai\n");
        choice = readInt("Chon: ", 0);
        switch (choice) {
        case 1:
            readLine("Nhap ma GV: ", key, sizeof(key));
            gv = findGV(dsGV, key);
            if (gv != NULL) {
                printf("%-10s %-25s %-10s %-15s %-12s %10s %14s\n",
                       "Ma GV", "Ho ten", "Ma khoa", "Chuc vu", "Trinh do", "He so", "Phu cap");
                printf("%-10s %-25s %-10s %-15s %-12s %10.2f %14.0f\n",
                       gv->data.maGV, gv->data.hoTen, gv->data.maKhoa,
                       gv->data.chucVu, gv->data.trinhDo,
                       gv->data.heSoLuong, gv->data.phuCap);
            } else {
                printf("Khong tim thay.\n");
            }
            break;
        case 2:
            readLine("Nhap ten can tim: ", key, sizeof(key));
            printf("\nKet qua tim theo ten:\n");
            printf("%-10s %-25s %-10s %-15s %-12s %10s %14s\n",
                   "Ma GV", "Ho ten", "Ma khoa", "Chuc vu", "Trinh do", "He so", "Phu cap");
            gv = dsGV;
            while (gv != NULL) {
                if (containsIgnoreCase(gv->data.hoTen, key)) {
                    printf("%-10s %-25s %-10s %-15s %-12s %10.2f %14.0f\n",
                           gv->data.maGV, gv->data.hoTen, gv->data.maKhoa,
                           gv->data.chucVu, gv->data.trinhDo,
                           gv->data.heSoLuong, gv->data.phuCap);
                }
                gv = gv->next;
            }
            break;
        case 3:
            readLine("Nhap ma khoa: ", key, sizeof(key));
            if (findKhoa(dsKhoa, key) == NULL) {
                printf("Ma khoa khong ton tai.\n");
            }
            printf("\nDanh sach giao vien thuoc khoa %s:\n", key);
            gv = dsGV;
            while (gv != NULL) {
                if (strcmp(gv->data.maKhoa, key) == 0) {
                    printf("%-10s %-25s %-15s %-12s\n",
                           gv->data.maGV, gv->data.hoTen, gv->data.chucVu, gv->data.trinhDo);
                }
                gv = gv->next;
            }
            break;
        case 4:
            readLine("Nhap thang/nam (MM/YYYY): ", key, sizeof(key));
            updateAllSalary(dsBL, dsGV);
            printf("\nBang luong thang %s:\n", key);
            bl = dsBL;
            while (bl != NULL) {
                if (strcmp(bl->data.thangNam, key) == 0) {
                    printf("%-8s %-8s %-25s %14.0f\n",
                           bl->data.maBangLuong, bl->data.maGV, getTenGV(dsGV, bl->data.maGV), bl->data.tongLuong);
                }
                bl = bl->next;
            }
            break;
        case 0:
            break;
        default:
            printf("Lua chon khong hop le.\n");
        }
    } while (choice != 0);
}

void sortGVByName(NodeGV *head) {
    NodeGV *i;
    NodeGV *j;
    GiaoVien tmp;
    for (i = head; i != NULL; i = i->next) {
        for (j = i->next; j != NULL; j = j->next) {
            if (compareIgnoreCase(i->data.hoTen, j->data.hoTen) > 0) {
                tmp = i->data;
                i->data = j->data;
                j->data = tmp;
            }
        }
    }
}

void sortGVByHeSo(NodeGV *head) {
    NodeGV *i;
    NodeGV *j;
    GiaoVien tmp;
    for (i = head; i != NULL; i = i->next) {
        for (j = i->next; j != NULL; j = j->next) {
            if (i->data.heSoLuong < j->data.heSoLuong) {
                tmp = i->data;
                i->data = j->data;
                j->data = tmp;
            }
        }
    }
}

void sortBangLuongByTong(NodeBL *head) {
    NodeBL *i;
    NodeBL *j;
    BangLuong tmp;
    for (i = head; i != NULL; i = i->next) {
        for (j = i->next; j != NULL; j = j->next) {
            if (i->data.tongLuong < j->data.tongLuong) {
                tmp = i->data;
                i->data = j->data;
                j->data = tmp;
            }
        }
    }
}

void sortBangLuongByThang(NodeBL *head) {
    NodeBL *i;
    NodeBL *j;
    BangLuong tmp;
    for (i = head; i != NULL; i = i->next) {
        for (j = i->next; j != NULL; j = j->next) {
            if (parseMonthYear(i->data.thangNam) > parseMonthYear(j->data.thangNam)) {
                tmp = i->data;
                i->data = j->data;
                j->data = tmp;
            }
        }
    }
}

void sortMenu(NodeGV *dsGV, NodeBL *dsBL, NodeGV *dsGVForBL) {
    int choice;
    do {
        printf("\n===== SAP XEP =====\n");
        printf("1. Sap xep giao vien theo ten tang dan\n");
        printf("2. Sap xep giao vien theo he so luong giam dan\n");
        printf("3. Sap xep bang luong theo tong luong giam dan\n");
        printf("4. Sap xep bang luong theo thang tang dan\n");
        printf("0. Quay lai\n");
        choice = readInt("Chon: ", 0);
        updateAllSalary(dsBL, dsGVForBL);
        switch (choice) {
        case 1:
            sortGVByName(dsGV);
            printGVList(dsGV);
            break;
        case 2:
            sortGVByHeSo(dsGV);
            printGVList(dsGV);
            break;
        case 3:
            sortBangLuongByTong(dsBL);
            printBangLuongList(dsBL, dsGVForBL);
            break;
        case 4:
            sortBangLuongByThang(dsBL);
            printBangLuongList(dsBL, dsGVForBL);
            break;
        case 0:
            break;
        default:
            printf("Lua chon khong hop le.\n");
        }
    } while (choice != 0);
}

void maxMinMenu(NodeGV *dsGV, NodeBL *dsBL) {
    int choice;
    NodeGV *gv;
    NodeGV *bestGV;
    NodeBL *bl;
    NodeBL *bestBL;
    do {
        printf("\n===== LON NHAT - NHO NHAT =====\n");
        printf("1. Bang luong co tong luong cao nhat\n");
        printf("2. Bang luong co tong luong thap nhat\n");
        printf("3. Giao vien co he so luong cao nhat\n");
        printf("4. Giao vien co he so luong thap nhat\n");
        printf("0. Quay lai\n");
        choice = readInt("Chon: ", 0);
        switch (choice) {
        case 1:
            if (dsBL == NULL) {
                printf("Danh sach bang luong rong.\n");
                break;
            }
            bestBL = dsBL;
            bl = dsBL->next;
            while (bl != NULL) {
                if (bl->data.tongLuong > bestBL->data.tongLuong) {
                    bestBL = bl;
                }
                bl = bl->next;
            }
            printf("Cao nhat: %s - %s - %.0f\n", bestBL->data.maBangLuong, getTenGV(dsGV, bestBL->data.maGV), bestBL->data.tongLuong);
            break;
        case 2:
            if (dsBL == NULL) {
                printf("Danh sach bang luong rong.\n");
                break;
            }
            bestBL = dsBL;
            bl = dsBL->next;
            while (bl != NULL) {
                if (bl->data.tongLuong < bestBL->data.tongLuong) {
                    bestBL = bl;
                }
                bl = bl->next;
            }
            printf("Thap nhat: %s - %s - %.0f\n", bestBL->data.maBangLuong, getTenGV(dsGV, bestBL->data.maGV), bestBL->data.tongLuong);
            break;
        case 3:
            if (dsGV == NULL) {
                printf("Danh sach giao vien rong.\n");
                break;
            }
            bestGV = dsGV;
            gv = dsGV->next;
            while (gv != NULL) {
                if (gv->data.heSoLuong > bestGV->data.heSoLuong) {
                    bestGV = gv;
                }
                gv = gv->next;
            }
            printf("He so cao nhat: %s - %s - %.2f\n", bestGV->data.maGV, bestGV->data.hoTen, bestGV->data.heSoLuong);
            break;
        case 4:
            if (dsGV == NULL) {
                printf("Danh sach giao vien rong.\n");
                break;
            }
            bestGV = dsGV;
            gv = dsGV->next;
            while (gv != NULL) {
                if (gv->data.heSoLuong < bestGV->data.heSoLuong) {
                    bestGV = gv;
                }
                gv = gv->next;
            }
            printf("He so thap nhat: %s - %s - %.2f\n", bestGV->data.maGV, bestGV->data.hoTen, bestGV->data.heSoLuong);
            break;
        case 0:
            break;
        default:
            printf("Lua chon khong hop le.\n");
        }
    } while (choice != 0);
}

void summaryMenu(NodeKhoa *dsKhoa, NodeGV *dsGV, NodeBL *dsBL) {
    double total = 0;
    int count = 0;
    NodeBL *bl;
    updateAllSalary(dsBL, dsGV);
    bl = dsBL;
    while (bl != NULL) {
        total += bl->data.tongLuong;
        count++;
        bl = bl->next;
    }
    printf("\n===== TONG - TRUNG BINH - DEM =====\n");
    printf("1. Tong quy luong: %.0f\n", total);
    printf("2. Luong trung binh: %.0f\n", count > 0 ? total / count : 0);
    printf("3. So giao vien: %d\n", countGV(dsGV));
    printf("4. So khoa phong: %d\n", countKhoa(dsKhoa));
    printf("5. So bang luong: %d\n", countBangLuong(dsBL));
}

void conditionStatsMenu(NodeKhoa *dsKhoa, NodeGV *dsGV, NodeBL *dsBL) {
    int choice;
    char key[MAX_NAME];
    double threshold;
    NodeKhoa *khoa;
    NodeGV *gv;
    NodeBL *bl;
    double total;
    do {
        printf("\n===== THONG KE THEO DIEU KIEN =====\n");
        printf("1. Thong ke giao vien va quy luong theo khoa\n");
        printf("2. Thong ke giao vien theo chuc vu\n");
        printf("3. Thong ke bang luong co tong luong tren nguong\n");
        printf("4. Thong ke bang luong theo thang\n");
        printf("5. Danh sach giao vien chua co bang luong\n");
        printf("0. Quay lai\n");
        choice = readInt("Chon: ", 0);
        updateAllSalary(dsBL, dsGV);
        switch (choice) {
        case 1:
            khoa = dsKhoa;
            while (khoa != NULL) {
                total = 0;
                printf("\nKhoa %s - %s\n", khoa->data.maKhoa, khoa->data.tenKhoa);
                gv = dsGV;
                while (gv != NULL) {
                    if (strcmp(gv->data.maKhoa, khoa->data.maKhoa) == 0) {
                        printf("  %-10s %-25s\n", gv->data.maGV, gv->data.hoTen);
                        bl = dsBL;
                        while (bl != NULL) {
                            if (strcmp(bl->data.maGV, gv->data.maGV) == 0) {
                                total += bl->data.tongLuong;
                            }
                            bl = bl->next;
                        }
                    }
                    gv = gv->next;
                }
                printf("  Tong quy luong khoa: %.0f\n", total);
                khoa = khoa->next;
            }
            break;
        case 2:
            readLine("Nhap chuc vu can thong ke: ", key, sizeof(key));
            gv = dsGV;
            while (gv != NULL) {
                if (containsIgnoreCase(gv->data.chucVu, key)) {
                    printf("%-10s %-25s %-10s %-15s\n", gv->data.maGV, gv->data.hoTen, gv->data.maKhoa, gv->data.chucVu);
                }
                gv = gv->next;
            }
            break;
        case 3:
            threshold = readDouble("Nhap nguong tong luong: ", 0.0);
            bl = dsBL;
            while (bl != NULL) {
                if (bl->data.tongLuong > threshold) {
                    printf("%-8s %-8s %-25s %-8s %14.0f\n",
                           bl->data.maBangLuong, bl->data.maGV, getTenGV(dsGV, bl->data.maGV),
                           bl->data.thangNam, bl->data.tongLuong);
                }
                bl = bl->next;
            }
            break;
        case 4:
            readLine("Nhap thang/nam (MM/YYYY): ", key, sizeof(key));
            bl = dsBL;
            total = 0;
            while (bl != NULL) {
                if (strcmp(bl->data.thangNam, key) == 0) {
                    printf("%-8s %-8s %-25s %14.0f\n",
                           bl->data.maBangLuong, bl->data.maGV, getTenGV(dsGV, bl->data.maGV), bl->data.tongLuong);
                    total += bl->data.tongLuong;
                }
                bl = bl->next;
            }
            printf("Tong luong thang %s: %.0f\n", key, total);
            break;
        case 5:
            gv = dsGV;
            while (gv != NULL) {
                if (!hasBangLuong(dsBL, gv->data.maGV)) {
                    printf("%-10s %-25s %-10s\n", gv->data.maGV, gv->data.hoTen, gv->data.maKhoa);
                }
                gv = gv->next;
            }
            break;
        case 0:
            break;
        default:
            printf("Lua chon khong hop le.\n");
        }
    } while (choice != 0);
}

void menuKhoa(NodeKhoa **dsKhoa, NodeGV *dsGV) {
    int choice;
    KhoaPhong k;
    do {
        printf("\n===== QUAN LY KHOA PHONG =====\n");
        printf("1. Nhap danh sach khoa\n");
        printf("2. In danh sach khoa\n");
        printf("3. Them mot khoa\n");
        printf("4. Sua khoa\n");
        printf("5. Xoa khoa\n");
        printf("6. Doc file khoa\n");
        printf("7. Luu file khoa\n");
        printf("0. Quay lai\n");
        choice = readInt("Chon: ", 0);
        switch (choice) {
        case 1:
            inputManyKhoa(dsKhoa);
            break;
        case 2:
            printKhoaList(*dsKhoa);
            break;
        case 3:
            k = inputKhoa();
            if (addKhoa(dsKhoa, k)) {
                printf("Da them khoa.\n");
            } else {
                printf("Trung ma khoa.\n");
            }
            break;
        case 4:
            editKhoa(*dsKhoa);
            break;
        case 5:
            deleteKhoa(dsKhoa, dsGV);
            break;
        case 6:
            loadKhoaFromFile(dsKhoa, FILE_KHOA);
            break;
        case 7:
            saveKhoaToFile(*dsKhoa, FILE_KHOA);
            break;
        case 0:
            break;
        default:
            printf("Lua chon khong hop le.\n");
        }
    } while (choice != 0);
}

void menuGV(NodeKhoa *dsKhoa, NodeGV **dsGV, NodeBL *dsBL) {
    int choice;
    GiaoVien gv;
    do {
        printf("\n===== QUAN LY GIAO VIEN =====\n");
        printf("1. Nhap danh sach giao vien\n");
        printf("2. In danh sach giao vien\n");
        printf("3. Them mot giao vien\n");
        printf("4. Sua giao vien\n");
        printf("5. Xoa giao vien\n");
        printf("6. Doc file giao vien\n");
        printf("7. Luu file giao vien\n");
        printf("0. Quay lai\n");
        choice = readInt("Chon: ", 0);
        switch (choice) {
        case 1:
            inputManyGV(dsKhoa, dsGV);
            break;
        case 2:
            printGVList(*dsGV);
            break;
        case 3:
            if (dsKhoa == NULL) {
                printf("Chua co khoa. Can them khoa truoc.\n");
            } else {
                gv = inputGV(dsKhoa, *dsGV);
                if (addGV(dsGV, gv)) {
                    printf("Da them giao vien.\n");
                } else {
                    printf("Trung ma giao vien.\n");
                }
            }
            break;
        case 4:
            editGV(dsKhoa, *dsGV, dsBL);
            break;
        case 5:
            deleteGV(dsGV, dsBL);
            break;
        case 6:
            loadGVFromFile(dsGV, FILE_GIAOVIEN);
            updateAllSalary(dsBL, *dsGV);
            break;
        case 7:
            saveGVToFile(*dsGV, FILE_GIAOVIEN);
            break;
        case 0:
            break;
        default:
            printf("Lua chon khong hop le.\n");
        }
    } while (choice != 0);
}

void menuBangLuong(NodeGV *dsGV, NodeBL **dsBL) {
    int choice;
    BangLuong bl;
    do {
        printf("\n===== QUAN LY BANG LUONG =====\n");
        printf("1. Nhap danh sach bang luong\n");
        printf("2. In danh sach bang luong\n");
        printf("3. Them mot bang luong\n");
        printf("4. Sua bang luong\n");
        printf("5. Xoa bang luong\n");
        printf("6. Doc file bang luong\n");
        printf("7. Luu file bang luong\n");
        printf("0. Quay lai\n");
        choice = readInt("Chon: ", 0);
        switch (choice) {
        case 1:
            inputManyBangLuong(dsGV, dsBL);
            break;
        case 2:
            printBangLuongList(*dsBL, dsGV);
            break;
        case 3:
            if (dsGV == NULL) {
                printf("Chua co giao vien. Can them giao vien truoc.\n");
            } else {
                bl = inputBangLuong(dsGV, *dsBL);
                if (addBangLuong(dsBL, bl)) {
                    printf("Da them bang luong.\n");
                } else {
                    printf("Trung ma bang luong.\n");
                }
            }
            break;
        case 4:
            editBangLuong(dsGV, *dsBL);
            break;
        case 5:
            deleteBangLuong(dsBL);
            break;
        case 6:
            loadBangLuongFromFile(dsBL, FILE_BANGLUONG);
            updateAllSalary(*dsBL, dsGV);
            break;
        case 7:
            saveBangLuongToFile(*dsBL, dsGV, FILE_BANGLUONG);
            break;
        case 0:
            break;
        default:
            printf("Lua chon khong hop le.\n");
        }
    } while (choice != 0);
}

void mainMenu(NodeKhoa **dsKhoa, NodeGV **dsGV, NodeBL **dsBL) {
    int choice;
    do {
        printf("\n========== CHUONG TRINH QUAN LY LUONG GIAO VIEN ==========\n");
        printf("1. Quan ly khoa phong\n");
        printf("2. Quan ly giao vien\n");
        printf("3. Quan ly bang luong\n");
        printf("4. Tim kiem\n");
        printf("5. Sap xep\n");
        printf("6. Tim lon nhat - nho nhat\n");
        printf("7. Tong - trung binh - dem\n");
        printf("8. Thong ke theo dieu kien\n");
        printf("9. Doc tat ca file\n");
        printf("10. Luu tat ca file\n");
        printf("0. Thoat\n");
        choice = readInt("Chon: ", 0);
        switch (choice) {
        case 1:
            menuKhoa(dsKhoa, *dsGV);
            break;
        case 2:
            menuGV(*dsKhoa, dsGV, *dsBL);
            break;
        case 3:
            menuBangLuong(*dsGV, dsBL);
            break;
        case 4:
            searchMenu(*dsKhoa, *dsGV, *dsBL);
            break;
        case 5:
            sortMenu(*dsGV, *dsBL, *dsGV);
            break;
        case 6:
            updateAllSalary(*dsBL, *dsGV);
            maxMinMenu(*dsGV, *dsBL);
            break;
        case 7:
            summaryMenu(*dsKhoa, *dsGV, *dsBL);
            break;
        case 8:
            conditionStatsMenu(*dsKhoa, *dsGV, *dsBL);
            break;
        case 9:
            loadAllFiles(dsKhoa, dsGV, dsBL);
            break;
        case 10:
            saveAllFiles(*dsKhoa, *dsGV, *dsBL);
            break;
        case 0:
            printf("Ket thuc chuong trinh.\n");
            break;
        default:
            printf("Lua chon khong hop le.\n");
        }
    } while (choice != 0);
}

int main(void) {
    NodeKhoa *dsKhoa = NULL;
    NodeGV *dsGV = NULL;
    NodeBL *dsBL = NULL;

    printf("Dang doc du lieu mau neu co...\n");
    loadAllFiles(&dsKhoa, &dsGV, &dsBL);
    mainMenu(&dsKhoa, &dsGV, &dsBL);

    freeBangLuong(&dsBL);
    freeGV(&dsGV);
    freeKhoa(&dsKhoa);
    return 0;
}
