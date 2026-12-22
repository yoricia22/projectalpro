// ======================================================
//  DATA TRANSAKSI - Sistem Keuangan Bakso Kantin BINUS (Admin)
// ======================================================
//  Menampilkan seluruh transaksi dari semua booth, lalu
//  ringkasan total per booth.
//
//  Data dibaca dari dua file di folder yang sama dengan program:
//    transaksi.txt  ->  id|tanggal|nama menu|kategori|idBooth|nominal
//    booth.txt      ->  id|nama booth|lokasi
//  Tanggal disimpan berbentuk YYYYMMDD, contoh 21 Des 2026 = 20261221.
//  Kalau transaksi.txt belum ada, program membuat file contoh otomatis.
// ======================================================
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOTH 50
#define MAX_TRX 1000

struct Booth {
    int id;
    char nama[30];
    char lokasi[30];
};

struct Transaksi {
    int id;
    int tanggal;
    char nama[30];
    char kategori[20];
    int idBooth;
    int nominal;
};

struct Booth booth[MAX_BOOTH];
struct Transaksi trx[MAX_TRX];
int jmlBooth = 0;
int jmlTrx = 0;

// ---------- Fungsi bantu ----------

// Menampilkan angka YYYYMMDD sebagai DD-MM-YYYY
void cetakTanggal(int t) {
    printf("%02d-%02d-%04d", t % 100, (t / 100) % 100, t / 10000);
}

// Mencari booth berdasarkan ID. Hasil: nomor urut di array, atau -1 kalau tidak ada
int cariBooth(int id) {
    int i;
    for (i = 0; i < jmlBooth; i++) {
        if (booth[i].id == id) return i;
    }
    return -1;
}

// Mengisi 'hasil' dengan nama booth. Kalau booth tidak ada di data, pakai "Booth <id>"
void ambilNamaBooth(int id, char hasil[]) {
    int idx = cariBooth(id);
    if (idx == -1) {
        sprintf(hasil, "Booth %d", id);
    } else {
        strcpy(hasil, booth[idx].nama);
    }
}

// ---------- Data contoh (dipakai kalau file belum ada) ----------

void tambahBoothContoh(char nama[], char lokasi[]) {
    booth[jmlBooth].id = jmlBooth + 1;
    strcpy(booth[jmlBooth].nama, nama);
    strcpy(booth[jmlBooth].lokasi, lokasi);
    jmlBooth++;
}

void tambahTrxContoh(int tgl, char nama[], char kategori[], int idBooth, int nominal) {
    trx[jmlTrx].id = jmlTrx + 1;
    trx[jmlTrx].tanggal = tgl;
    strcpy(trx[jmlTrx].nama, nama);
    strcpy(trx[jmlTrx].kategori, kategori);
    trx[jmlTrx].idBooth = idBooth;
    trx[jmlTrx].nominal = nominal;
    jmlTrx++;
}

void buatDataContoh() {
    FILE *fp;
    int i;

    tambahBoothContoh("Bakso Booth A", "Kantin Lantai 1");
    tambahBoothContoh("Bakso Booth B", "Kantin Lantai 2");

    tambahTrxContoh(20261214, "Bakso Urat", "Bakso", 1, 150000);
    tambahTrxContoh(20261214, "Es Teh", "Minuman", 2, 45000);
    tambahTrxContoh(20261215, "Bakso Campur", "Bakso", 2, 210000);
    tambahTrxContoh(20261216, "Bakso Urat", "Bakso", 1, 175000);
    tambahTrxContoh(20261216, "Es Jeruk", "Minuman", 1, 60000);
    tambahTrxContoh(20261217, "Bakso Telur", "Bakso", 2, 130000);
    tambahTrxContoh(20261218, "Kerupuk", "Tambahan", 1, 25000);
    tambahTrxContoh(20261219, "Bakso Campur", "Bakso", 1, 240000);
    tambahTrxContoh(20261220, "Es Teh", "Minuman", 2, 55000);
    tambahTrxContoh(20261220, "Bakso Urat", "Bakso", 2, 190000);
    tambahTrxContoh(20261221, "Bakso Telur", "Bakso", 1, 160000);

    fp = fopen("booth.txt", "w");
    if (fp != NULL) {
        for (i = 0; i < jmlBooth; i++) {
            fprintf(fp, "%d|%s|%s\n", booth[i].id, booth[i].nama, booth[i].lokasi);
        }
        fclose(fp);
    }

    fp = fopen("transaksi.txt", "w");
    if (fp != NULL) {
        for (i = 0; i < jmlTrx; i++) {
            fprintf(fp, "%d|%d|%s|%s|%d|%d\n", trx[i].id, trx[i].tanggal, trx[i].nama,
                    trx[i].kategori, trx[i].idBooth, trx[i].nominal);
        }
        fclose(fp);
    }
}

// ---------- Membaca file ----------

void muatBooth() {
    FILE *fp = fopen("booth.txt", "r");
    char baris[200];
    if (fp == NULL) return;                       // tidak apa-apa kalau file booth tidak ada
    while (fgets(baris, sizeof(baris), fp) != NULL && jmlBooth < MAX_BOOTH) {
        if (sscanf(baris, "%d|%29[^|]|%29[^|\n]", &booth[jmlBooth].id,
                   booth[jmlBooth].nama, booth[jmlBooth].lokasi) == 3) {
            jmlBooth++;
        }
    }
    fclose(fp);
}

// Hasil 1 kalau file transaksi ada, 0 kalau belum ada
int muatTrx() {
    FILE *fp = fopen("transaksi.txt", "r");
    char baris[200];
    if (fp == NULL) return 0;
    while (fgets(baris, sizeof(baris), fp) != NULL && jmlTrx < MAX_TRX) {
        if (sscanf(baris, "%d|%d|%29[^|]|%19[^|]|%d|%d", &trx[jmlTrx].id,
                   &trx[jmlTrx].tanggal, trx[jmlTrx].nama, trx[jmlTrx].kategori,
                   &trx[jmlTrx].idBooth, &trx[jmlTrx].nominal) == 6) {
            jmlTrx++;
        }
    }
    fclose(fp);
    return 1;
}

// ======================================================
//  DATA TRANSAKSI
// ======================================================
void tampilSemuaTransaksi() {
    int i;
    long total = 0;
    char namaBooth[40];

    if (jmlTrx == 0) {
        printf("\nBelum ada transaksi\n\n");
        return;
    }

    printf("\n%-5s %-11s %-15s %-18s %-10s %10s\n", "ID", "Tanggal", "Booth", "Menu", "Kategori", "Nominal");
    printf("------------------------------------------------------------------------\n");
    for (i = 0; i < jmlTrx; i++) {
        ambilNamaBooth(trx[i].idBooth, namaBooth);
        printf("%-5d ", trx[i].id);
        cetakTanggal(trx[i].tanggal);
        printf(" %-15s %-18s %-10s %10d\n", namaBooth, trx[i].nama, trx[i].kategori, trx[i].nominal);
        total = total + trx[i].nominal;
    }
    printf("------------------------------------------------------------------------\n");
    printf("Total %d transaksi: Rp %ld\n\n", jmlTrx, total);
}

// Ringkasan: berapa transaksi dan berapa pemasukan tiap booth
void tampilRingkasanPerBooth() {
    int i, j, jumlah;
    long total;

    printf("===== RINGKASAN PER BOOTH =====\n");
    printf("%-20s %-12s %15s\n", "Booth", "Transaksi", "Pemasukan");
    printf("-------------------------------------------------\n");
    for (i = 0; i < jmlBooth; i++) {
        jumlah = 0;
        total = 0;
        for (j = 0; j < jmlTrx; j++) {
            if (trx[j].idBooth == booth[i].id) {
                jumlah++;
                total = total + trx[j].nominal;
            }
        }
        printf("%-20s %-12d Rp %12ld\n", booth[i].nama, jumlah, total);
    }
    printf("\n");
}

int main() {
    muatBooth();
    if (muatTrx() == 0) {
        // file belum ada: buat data contoh lalu pakai
        jmlBooth = 0;
        jmlTrx = 0;
        buatDataContoh();
    }

    printf("===== DATA TRANSAKSI (SEMUA BOOTH) =====\n");
    tampilSemuaTransaksi();
    if (jmlBooth > 0) {
        tampilRingkasanPerBooth();
    }
    return 0;
}