#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRX 1000

// ======================================
// STRUKTUR DATA TRANSAKSI
// ======================================

struct Transaksi {
    int id;
    int tanggal;
    char nama[30];
    char kategori[20];
    int idBooth;
    int nominal;
};

struct Transaksi trx[MAX_TRX];
int jmlTrx = 0;

// ======================================
// DAFTAR MENU DAN KATEGORI
// ======================================

const char *daftarMenu[] = {
    "Bakso Urat",
    "Bakso Campur",
    "Bakso Halus",
    "Cilok",
    "Cilok Campur",
    "Telur Puyuh",
    "Gorengan"
};

const char *daftarKategori[] = {
    "Bakso",
    "Cilok",
    "Additional"
};

// ======================================
// FUNGSI BANTU
// ======================================

void bacaTeks(char teks[], int ukuran) {
    if (fgets(teks, ukuran, stdin) != NULL) {
        teks[strcspn(teks, "\r\n")] = '\0';
    } else {
        teks[0] = '\0';
    }
}

int mintaAngka(const char pesan[], int min, int max) {
    char masukan[50];
    int angka;
    char tambahan;

    while (1) {
        printf("%s", pesan);
        bacaTeks(masukan, sizeof(masukan));

        if (sscanf(masukan, "%d %c",
                   &angka, &tambahan) == 1 &&
            angka >= min && angka <= max) {
            return angka;
        }

        printf("Input tidak valid!\n");
    }
}

// Mengecek tahun kabisat
int tahunKabisat(int tahun) {
    return (tahun % 400 == 0) ||
           (tahun % 4 == 0 && tahun % 100 != 0);
}

// Mengecek tanggal
int tanggalValid(int hari, int bulan, int tahun) {
    int jumlahHari[] = {
        0, 31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    if (tahun < 1 || tahun > 9999 ||
        bulan < 1 || bulan > 12) {
        return 0;
    }

    if (bulan == 2 && tahunKabisat(tahun)) {
        jumlahHari[2] = 29;
    }

    return hari >= 1 && hari <= jumlahHari[bulan];
}

// Input tanggal bebas
int mintaTanggal() {
    char masukan[50];
    int hari, bulan, tahun;
    char tambahan;

    while (1) {
        printf("Tanggal (DD-MM-YYYY): ");
        bacaTeks(masukan, sizeof(masukan));

        if (sscanf(masukan, "%d-%d-%d %c",
                   &hari, &bulan, &tahun,
                   &tambahan) == 3 &&
            tanggalValid(hari, bulan, tahun)) {

            return tahun * 10000 + bulan * 100 + hari;
        }

        printf("Tanggal tidak valid!\n");
    }
}

void cetakTanggal(int tanggal) {
    printf("%02d-%02d-%04d",
           tanggal % 100,
           (tanggal / 100) % 100,
           tanggal / 10000);
}

// ======================================
// MENAMPILKAN DAFTAR MENU
// ======================================

void tampilMenuMakanan() {
    int i;

    printf("\n===== DAFTAR MENU =====\n");

    for (i = 0; i < 7; i++) {
        printf("%d. %s\n", i + 1, daftarMenu[i]);
    }
}

// ======================================
// MENAMPILKAN KATEGORI
// ======================================

void tampilKategori() {
    printf("\n===== KATEGORI =====\n");
    printf("1. Bakso\n");
    printf("2. Cilok\n");
    printf("3. Additional\n");
}

// ======================================
// MEMBACA DATA DARI FILE
// ======================================

void muatTrx() {
    FILE *fp;
    char baris[200];

    fp = fopen("transaksi.txt", "r");

    if (fp == NULL) {
        printf("Belum ada data transaksi.\n");
        return;
    }

    jmlTrx = 0;

    while (fgets(baris, sizeof(baris), fp) != NULL &&
           jmlTrx < MAX_TRX) {

        struct Transaksi temp;
        int validMenu = 0;
        int i;

        if (sscanf(baris,
                   "%d|%d|%29[^|]|%19[^|]|%d|%d",
                   &temp.id,
                   &temp.tanggal,
                   temp.nama,
                   temp.kategori,
                   &temp.idBooth,
                   &temp.nominal) == 6) {

            for (i = 0; i < 7; i++) {
                if (strcmp(temp.nama, daftarMenu[i]) == 0) {
                    validMenu = 1;
                    break;
                }
            }

            if (validMenu) {
                trx[jmlTrx] = temp;
                jmlTrx++;
            }
        }
    }

    fclose(fp);
}

// ======================================
// MENYIMPAN DATA KE FILE
// ======================================

int simpanTrx() {
    FILE *fp;
    int i;

    fp = fopen("transaksi.txt", "w");

    if (fp == NULL) {
        printf("Gagal menyimpan transaksi!\n");
        return 0;
    }

    for (i = 0; i < jmlTrx; i++) {
        fprintf(fp, "%d|%d|%s|%s|%d|%d\n",
                trx[i].id,
                trx[i].tanggal,
                trx[i].nama,
                trx[i].kategori,
                trx[i].idBooth,
                trx[i].nominal);
    }

    fclose(fp);
    return 1;
}

// ======================================
// TAMBAH TRANSAKSI BARU
// ======================================

void tambahTransaksi() {
    int pilihMenu;
    int idBaru = 1;
    int i;

    if (jmlTrx >= MAX_TRX) {
        printf("Data transaksi sudah penuh!\n");
        return;
    }

    printf("\n====================================\n");
    printf("       TAMBAH TRANSAKSI BARU\n");
    printf("====================================\n");

    struct Transaksi baru;

    // Membuat ID baru
    for (i = 0; i < jmlTrx; i++) {
        if (trx[i].id >= idBaru) {
            idBaru = trx[i].id + 1;
        }
    }

    baru.id = idBaru;

    // Input tanggal
    baru.tanggal = mintaTanggal();

    // Input menu
    tampilMenuMakanan();

    pilihMenu = mintaAngka(
        "Pilih menu: ", 1, 7
    );

    strcpy(baru.nama, daftarMenu[pilihMenu - 1]);

    // Menentukan kategori otomatis
    if (pilihMenu >= 1 && pilihMenu <= 3) {
        strcpy(baru.kategori, "Bakso");
    }
    else if (pilihMenu >= 4 && pilihMenu <= 5) {
        strcpy(baru.kategori, "Cilok");
    }
    else {
        strcpy(baru.kategori, "Additional");
    }

    // Input booth
    baru.idBooth = mintaAngka(
        "Masukkan ID Booth: ", 1, 100
    );

    // Input nominal
    baru.nominal = mintaAngka(
        "Masukkan nominal transaksi: ",
        1, 1000000000
    );

    // Menambahkan ke array
    trx[jmlTrx] = baru;
    jmlTrx++;

    // Menyimpan ke file
    if (simpanTrx()) {
        printf("\nTransaksi berhasil ditambahkan!\n");
        printf("Data tersimpan di transaksi.txt\n");
    } else {
        jmlTrx--;
        printf("Transaksi tidak berhasil disimpan.\n");
    }
}

// ======================================
// MENAMPILKAN TRANSAKSI
// ======================================

void judulTrx() {
    printf("\n%-5s %-12s %-7s %-18s %-12s %10s\n",
           "ID", "Tanggal", "Booth",
           "Menu", "Kategori", "Nominal");

    printf("--------------------------------------------------------------------------\n");
}

void cetakTrx(int i) {
    printf("%-5d ", trx[i].id);

    cetakTanggal(trx[i].tanggal);

    printf(" %-7d %-18s %-12s %10d\n",
           trx[i].idBooth,
           trx[i].nama,
           trx[i].kategori,
           trx[i].nominal);
}

// ======================================
// CARI BERDASARKAN TANGGAL
// ======================================

void cariTanggal() {
    int tanggal, i;
    int ketemu = 0;

    printf("\n===== CARI BERDASARKAN TANGGAL =====\n");

    tanggal = mintaTanggal();

    for (i = 0; i < jmlTrx; i++) {
        if (trx[i].tanggal == tanggal) {

            if (ketemu == 0) {
                judulTrx();
            }

            cetakTrx(i);
            ketemu++;
        }
    }

    if (ketemu == 0) {
        printf("\nData tidak ditemukan!\n");
    } else {
        printf("\nDitemukan %d transaksi.\n", ketemu);
    }
}

// ======================================
// CARI BERDASARKAN NAMA MENU
// ======================================

void cariMenu() {
    int pilihan, i;
    int ketemu = 0;

    tampilMenuMakanan();

    pilihan = mintaAngka(
        "Pilih menu yang dicari: ", 1, 7
    );

    for (i = 0; i < jmlTrx; i++) {
        if (strcmp(trx[i].nama,
                   daftarMenu[pilihan - 1]) == 0) {

            if (ketemu == 0) {
                judulTrx();
            }

            cetakTrx(i);
            ketemu++;
        }
    }

    if (ketemu == 0) {
        printf("\nData tidak ditemukan!\n");
    } else {
        printf("\nDitemukan %d transaksi.\n", ketemu);
    }
}

// ======================================
// CARI BERDASARKAN KATEGORI
// ======================================

void cariKategori() {
    int pilihan, i;
    int ketemu = 0;

    tampilKategori();

    pilihan = mintaAngka(
        "Pilih kategori: ", 1, 3
    );

    for (i = 0; i < jmlTrx; i++) {
        if (strcmp(trx[i].kategori,
                   daftarKategori[pilihan - 1]) == 0) {

            if (ketemu == 0) {
                judulTrx();
            }

            cetakTrx(i);
            ketemu++;
        }
    }

    if (ketemu == 0) {
        printf("\nData tidak ditemukan!\n");
    } else {
        printf("\nDitemukan %d transaksi.\n", ketemu);
    }
}

// ======================================
// TAMPILKAN SEMUA TRANSAKSI
// ======================================

void tampilSemua() {
    int i;

    if (jmlTrx == 0) {
        printf("\nBelum ada transaksi!\n");
        return;
    }

    judulTrx();

    for (i = 0; i < jmlTrx; i++) {
        cetakTrx(i);
    }

    printf("\nTotal %d transaksi.\n", jmlTrx);
}

// ======================================
// PROGRAM UTAMA
// ======================================

int main() {
    int pilihan;

    // Membaca data transaksi
    muatTrx();

    do {
        printf("\n====================================\n");
        printf("    SISTEM KEUANGAN BAKSO BINUS\n");
        printf("====================================\n");

        printf("1. Tambah transaksi baru\n");
        printf("2. Cari berdasarkan tanggal\n");
        printf("3. Cari berdasarkan nama menu\n");
        printf("4. Cari berdasarkan kategori\n");
        printf("5. Tampilkan semua transaksi\n");
        printf("0. Keluar\n");

        pilihan = mintaAngka(
            "Pilih menu: ", 0, 5
        );

        switch (pilihan) {
            case 1:
                tambahTransaksi();
                break;

            case 2:
                cariTanggal();
                break;

            case 3:
                cariMenu();
                break;

            case 4:
                cariKategori();
                break;

            case 5:
                tampilSemua();
                break;

            case 0:
                printf("\nTerima kasih!\n");
                break;
        }

    } while (pilihan != 0);

    return 0;
}
   