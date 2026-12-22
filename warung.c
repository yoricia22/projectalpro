/* SISTEM KEUANGAN WARUNG BAKSO & CILOK */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_MENU   100
#define MAX_TRANS  1000
#define FILE_MENU  "menu.txt"
#define FILE_TRANS "transaksi.txt"
#define FILE_AKUN  "akun.txt"
#define MAX_AKUN   100
#define OWNER_USER "owner"
#define OWNER_PASS "bakso123"

/* ================= STRUCT & ARRAY OF STRUCT ================= */
typedef struct {
    int id;
    char nama[50];
    int harga;
    int stok;
} Menu;

typedef struct {
    int id;
    char tanggal[11];      /* dd-mm-yyyy */
    char jenis[8];         /* MASUK / KELUAR */
    char keterangan[50];
    int idMenu;            /* 0 kalau pengeluaran */
    int jumlah;
    int total;
    char user[30];         /* siapa yang mencatat */
} Transaksi;

typedef struct {
    char user[30];
    char pass[30];
    char nama[50];
} Akun;

Menu menu[MAX_MENU];
Transaksi trans[MAX_TRANS];
Akun akun[MAX_AKUN];
int nMenu = 0, nTrans = 0, nAkun = 0;

/* ======================== INPUT ======================== */
void bacaTeks(const char *pesan, char *hasil, int ukuran) {
    int i, c;

    do {
        printf("%s", pesan);
        if (fgets(hasil, ukuran, stdin) == NULL) exit(0);

        if (strchr(hasil, '\n') == NULL) {   /* buang sisa input */
            while ((c = getchar()) != '\n' && c != EOF)
                ;
        }

        hasil[strcspn(hasil, "\r\n")] = '\0';
        for (i = 0; hasil[i]; i++) {
            if (hasil[i] == '|') hasil[i] = '/';  /* '|' dipakai pemisah file */
        }
    } while (hasil[0] == '\0');
}

int bacaAngka(const char *pesan, int min, int max) {
    char buf[32], sisa;
    int x;

    while (1) {
        bacaTeks(pesan, buf, sizeof buf);
        if (sscanf(buf, "%d %c", &x, &sisa) == 1 && x >= min && x <= max)
            return x;
        printf("  Input harus angka %d sampai %d.\n", min, max);
    }
}

/* ==================== FILE PROCESSING ==================== */
void muatData(void) {
    FILE *f;

    f = fopen(FILE_MENU, "r");
    if (f) {
        Menu m;
        while (nMenu < MAX_MENU &&
              fscanf(f, " %d|%49[^|]|%d|%d", &m.id, m.nama, &m.harga, &m.stok) == 4)
            menu[nMenu++] = m;
        fclose(f);
    }

    f = fopen(FILE_TRANS, "r");
    if (f) {
        Transaksi t;
        while (nTrans < MAX_TRANS &&
               fscanf(f, " %d|%10[^|]|%7[^|]|%49[^|]|%d|%d|%d|%29[^\n]",
               &t.id, t.tanggal, t.jenis, t.keterangan,
               &t.idMenu, &t.jumlah, &t.total, t.user) == 8)
            trans[nTrans++] = t;
        fclose(f);
    }

    f = fopen(FILE_AKUN, "r");
    if (f) {
        Akun a;
        while (nAkun < MAX_AKUN &&
               fscanf(f, " %29[^|]|%29[^|]|%49[^\n]",
                a.user, a.pass, a.nama) == 3)
          akun[nAkun++] = a;
        fclose(f);
    }
}

void simpanMenu(void) {
    FILE *f;
    int i;

    f = fopen(FILE_MENU, "w");
    if (!f) {
        printf("Gagal menyimpan menu!\n");
        return;
    }

    for (i = 0; i < nMenu; i++)
        fprintf(f, "%d|%s|%d|%d\n", menu[i].id, menu[i].nama, menu[i].harga, menu[i].stok);
    fclose(f);
}

void simpanTrans(void) {
    FILE *f;
    int i;

    f = fopen(FILE_TRANS, "w");
    if (!f) {
        printf("Gagal menyimpan transaksi!\n");
        return;
    }

    for (i = 0; i < nTrans; i++)
        fprintf(f, "%d|%s|%s|%s|%d|%d|%d|%s\n", trans[i].id, trans[i].tanggal, trans[i].jenis,
                trans[i].keterangan, trans[i].idMenu, trans[i].jumlah, trans[i].total,
                trans[i].user);
    fclose(f);
}

void simpanAkun(void) {
    FILE *f;
    int i;

    f = fopen(FILE_AKUN, "w");
    if (!f) {
        printf("Gagal menyimpan akun!\n");
        return;
    }

    for (i = 0; i < nAkun; i++)
        fprintf(f, "%s|%s|%s\n", akun[i].user, akun[i].pass, akun[i].nama);
    fclose(f);
}

/* ======================= SEARCHING ======================= */
/* Linear search berdasarkan ID, hasilnya index (-1 kalau tidak ada) */
int cariMenu(int id) {
    int i;

    for (i = 0; i < nMenu; i++) {
        if (menu[i].id == id) return i;
    }
    return -1;
}

void kecilkan(const char *asal, char *hasil) {
    int i;

    for (i = 0; asal[i]; i++) hasil[i] = (char)tolower((unsigned char)asal[i]);
    hasil[i] = '\0';
}

void headerMenu(void) {
    printf("\n%-4s %-30s %10s %6s\n", "ID", "Nama Menu", "Harga", "Stok");
    printf("------------------------------------------------------\n");
}

void barisMenu(Menu m) {
    printf("%-4d %-30s %10d %6d\n", m.id, m.nama, m.harga, m.stok);
}

/* Linear search berdasarkan sebagian nama */
void cariNama(void) {
    char kata[50], a[50], b[50];
    int ketemu = 0;
    int i;

    bacaTeks("Nama yang dicari: ", kata, sizeof kata);
    kecilkan(kata, a);
    headerMenu();
    for (i = 0; i < nMenu; i++) {
        kecilkan(menu[i].nama, b);
        if (strstr(b, a)) {
            barisMenu(menu[i]);
            ketemu = 1;
        }
    }
    if (!ketemu) printf("Menu tidak ditemukan.\n");
}

/* ======================= CRUD MENU ======================= */
void lihatMenu(void) {
    int i;

    if (nMenu == 0) {
        printf("\nBelum ada menu.\n");
        return;
    }

    headerMenu();
    for (i = 0; i < nMenu; i++) barisMenu(menu[i]);
}

void tambahMenu(void) {
    Menu m;
    int i;

    if (nMenu == MAX_MENU) {
        printf("Menu penuh.\n");
        return;
    }

    m.id = 1;
    for (i = 0; i < nMenu; i++) {
        if (menu[i].id >= m.id) m.id = menu[i].id + 1;
    }

    bacaTeks("Nama menu : ", m.nama, sizeof m.nama);
    m.harga = bacaAngka("Harga     : ", 1, 1000000);
    m.stok = bacaAngka("Stok      : ", 0, 10000);
    menu[nMenu++] = m;
    simpanMenu();
    printf("Menu ditambahkan.\n");
}

void ubahMenu(void) {
    int i;

    lihatMenu();
    if (nMenu == 0) return;

    i = cariMenu(bacaAngka("ID yang diubah: ", 1, 100000));
    if (i < 0) {
        printf("ID tidak ditemukan.\n");
        return;
    }

    bacaTeks("Nama baru : ", menu[i].nama, sizeof menu[i].nama);
    menu[i].harga = bacaAngka("Harga baru: ", 1, 1000000);
    menu[i].stok = bacaAngka("Stok baru : ", 0, 10000);
    simpanMenu();
    printf("Menu diubah.\n");
}

void hapusMenu(void) {
    int i;

    lihatMenu();
    if (nMenu == 0) return;

    i = cariMenu(bacaAngka("ID yang dihapus: ", 1, 100000));
    if (i < 0) {
        printf("ID tidak ditemukan.\n");
        return;
    }

    if (bacaAngka("Yakin? (1=ya, 0=batal): ", 0, 1) == 0) return;
    for (; i < nMenu - 1; i++) menu[i] = menu[i + 1];
    nMenu--;
    simpanMenu();
    printf("Menu dihapus.\n");
}

/* ======================== SORTING ======================== */
/* Bubble sort pada salinan array, data asli tidak berubah */
void urutkanMenu(void) {
    int pilih, i, j, tukar;
    Menu s[MAX_MENU], t;

    if (nMenu == 0) {
        printf("\nBelum ada menu.\n");
        return;
    }

    printf("\n1. Harga termurah\n2. Stok paling sedikit\n");
    pilih = bacaAngka("Pilih: ", 1, 2);
    memcpy(s, menu, sizeof(Menu) * nMenu);

    for (i = 0; i < nMenu - 1; i++) {
        for (j = 0; j < nMenu - 1 - i; j++) {
            tukar = (pilih == 1) ? s[j].harga > s[j + 1].harga
                                 : s[j].stok > s[j + 1].stok;
            if (tukar) {
                t = s[j];
                s[j] = s[j + 1];
                s[j + 1] = t;
            }
        }
    }

    headerMenu();
    for (i = 0; i < nMenu; i++) barisMenu(s[i]);
}

/* ====================== TRANSAKSI ====================== */
int idTransBaru(void) {
    int id, i;

    id = 1;
    for (i = 0; i < nTrans; i++) {
        if (trans[i].id >= id) id = trans[i].id + 1;
    }
    return id;
}

void tanggalHariIni(char *hasil) {
    time_t now;

    now = time(NULL);
    strftime(hasil, 11, "%d-%m-%Y", localtime(&now));

}

void jual(const char *user) {
    int i, bayar;
    Transaksi t;

    if (nTrans == MAX_TRANS) {
        printf("Catatan penuh.\n");
        return;
    }

    lihatMenu();
    if (nMenu == 0) return;

    i = cariMenu(bacaAngka("ID menu yang dibeli: ", 1, 100000));
    if (i < 0) {
        printf("ID tidak ditemukan.\n");
        return;
    }
    if (menu[i].stok == 0) {
        printf("Stok habis.\n");
        return;
    }

    t.id = idTransBaru();
    tanggalHariIni(t.tanggal);
    strcpy(t.jenis, "MASUK");
    strcpy(t.keterangan, menu[i].nama);
    t.idMenu = menu[i].id;
    t.jumlah = bacaAngka("Jumlah: ", 1, menu[i].stok);
    t.total = t.jumlah * menu[i].harga;
    strcpy(t.user, user);

    printf("Total: Rp%d\n", t.total);
    bayar = bacaAngka("Uang bayar: ", t.total, 100000000);

    menu[i].stok -= t.jumlah;
    trans[nTrans++] = t;
    simpanMenu();
    simpanTrans();

    printf("\n===== STRUK WARUNG =====\n");
    printf("Tanggal : %s\n%s x%d\n", t.tanggal, t.keterangan, t.jumlah);
    printf("Total   : Rp%d\nBayar   : Rp%d\nKembali : Rp%d\n", t.total, bayar, bayar - t.total);
    printf("========================\n");
}

void pengeluaran(const char *user) {
    Transaksi t;

    if (nTrans == MAX_TRANS) {
        printf("Catatan penuh.\n");
        return;
    }

    t.id = idTransBaru();
    tanggalHariIni(t.tanggal);
    strcpy(t.jenis, "KELUAR");
    bacaTeks("Beli apa / keperluan: ", t.keterangan, sizeof t.keterangan);
    t.idMenu = 0;
    strcpy(t.user, user);
    t.jumlah = 1;
    t.total = bacaAngka("Total biaya: ", 1, 100000000);
    trans[nTrans++] = t;
    simpanTrans();
    printf("Pengeluaran dicatat.\n");
}

void headerTrans(void) {
    printf("\n%-4s %-11s %-7s %-25s %4s %10s %-12s\n",
           "No", "Tanggal", "Jenis", "Keterangan", "Jml", "Total", "Pencatat");
    printf("-------------------------------------------------------------------------------\n");
}

void barisTrans(Transaksi t) {
    printf("%-4d %-11s %-7s %-25s %4d %10d %-12s\n", t.id, t.tanggal, t.jenis,
           t.keterangan, t.jumlah, t.total, t.user);
}

/* tanggal atau user diisi NULL kalau tidak mau disaring */
void laporan(const char *tanggal, const char *user) {
    long masuk = 0, keluar = 0;
    int i;

    headerTrans();
    for (i = 0; i < nTrans; i++) {
        if (tanggal && strcmp(trans[i].tanggal, tanggal) != 0) continue;
        if (user && strcmp(trans[i].user, user) != 0) continue;
        barisTrans(trans[i]);
        if (strcmp(trans[i].jenis, "MASUK") == 0) masuk += trans[i].total;
        else keluar += trans[i].total;
    }

    printf("\nPemasukan  : Rp%ld\nPengeluaran: Rp%ld\nSelisih    : Rp%ld\n",
           masuk, keluar, masuk - keluar);
}

/* user diisi NULL untuk owner (boleh hapus semua) */
void hapusTrans(const char *user) {
    char hariIni[11];
    int i, id, m;

    tanggalHariIni(hariIni);
    laporan(user ? hariIni : NULL, user);
    if (nTrans == 0) return;

    id = bacaAngka("No catatan yang dihapus (0=kembali): ", 0, 100000);
    i = 0;
    while (i < nTrans && trans[i].id != id) i++;
    if (i == nTrans ||
        (user && (strcmp(trans[i].user, user) != 0 || strcmp(trans[i].tanggal, hariIni) != 0))) {
        if (id != 0) printf("Catatan tidak ditemukan.\n");
        return;
    }
    if (bacaAngka("Yakin? (1=ya, 0=batal): ", 0, 1) == 0) return;

    m = cariMenu(trans[i].idMenu);
    if (m >= 0 && strcmp(menu[m].nama, trans[i].keterangan) == 0) {
        menu[m].stok += trans[i].jumlah;   /* stok dikembalikan */
        simpanMenu();
    }
    for (; i < nTrans - 1; i++) trans[i] = trans[i + 1];
    nTrans--;
    simpanTrans();
    printf("Catatan dihapus.\n");
}

void laporanOwner(void) {
    char teks[30];
    int pilih;

    pilih = bacaAngka("\n1. Semua\n2. Per tanggal\n3. Per penjaga\nPilih: ", 1, 3);
    if (pilih == 1) {
        laporan(NULL, NULL);
    } else if (pilih == 2) {
        bacaTeks("Tanggal (dd-mm-yyyy): ", teks, sizeof teks);
        laporan(teks, NULL);
    } else {
        bacaTeks("Username penjaga: ", teks, sizeof teks);
        laporan(NULL, teks);
    }
}

/* ======================= AKUN PENJAGA ======================= */
int cariAkun(const char *user) {
    int i;

    for (i = 0; i < nAkun; i++) {
        if (strcmp(akun[i].user, user) == 0) return i;
    }
    return -1;
}

void lihatAkun(void) {
    int i;

    if (nAkun == 0) {
        printf("Belum ada akun penjaga.\n");
        return;
    }
    printf("\n%-15s %-30s\n", "Username", "Nama");
    for (i = 0; i < nAkun; i++) printf("%-15s %-30s\n", akun[i].user, akun[i].nama);
}

void tambahAkun(void) {
    Akun a;

    if (nAkun == MAX_AKUN) {
        printf("Akun penuh.\n");
        return;
    }
    bacaTeks("Username baru: ", a.user, sizeof a.user);
    if (cariAkun(a.user) >= 0 || strcmp(a.user, OWNER_USER) == 0) {
        printf("Username sudah dipakai.\n");
        return;
    }
    bacaTeks("Password     : ", a.pass, sizeof a.pass);
    bacaTeks("Nama lengkap : ", a.nama, sizeof a.nama);
    akun[nAkun++] = a;
    simpanAkun();
    printf("Akun penjaga dibuat.\n");
}

void ubahAtauHapusAkun(void) {
    char user[30];
    int i;

    lihatAkun();
    if (nAkun == 0) return;
    bacaTeks("Username: ", user, sizeof user);
    i = cariAkun(user);
    if (i < 0) {
        printf("Akun tidak ditemukan.\n");
        return;
    }

    if (bacaAngka("1. Ganti nama & password\n2. Hapus akun\nPilih: ", 1, 2) == 1) {
        bacaTeks("Password baru: ", akun[i].pass, sizeof akun[i].pass);
        bacaTeks("Nama baru    : ", akun[i].nama, sizeof akun[i].nama);
    } else {
        for (; i < nAkun - 1; i++) akun[i] = akun[i + 1];
        nAkun--;
    }
    simpanAkun();
    printf("Data akun diperbarui.\n");
}

/* ========================= DASHBOARD ========================= */
void tambahStok(void) {
    int i, tambahan;

    lihatMenu();
    if (nMenu == 0) return;

    i = cariMenu(bacaAngka("ID menu: ", 1, 100000));

    if (i < 0) {
        printf("ID tidak ditemukan.\n");
        return;
    }

    printf("Nama menu: %s\n", menu[i].nama);
    printf("Stok awal: %d\n", menu[i].stok);

    tambahan = bacaAngka("Tambah stok: ", 1, 10000);

    if (menu[i].stok + tambahan > 10000) {
        printf("Stok maksimal 10000.\n");
        return;
    }

    menu[i].stok += tambahan;
    simpanMenu();

    printf("Stok sekarang: %d\n", menu[i].stok);
}

void rekapHariIni(void) {
    char hariIni[11];

    tanggalHariIni(hariIni);

    printf("\n===== REKAP KEUANGAN HARI INI =====\n");
    printf("Tanggal: %s\n", hariIni);

    laporan(hariIni, NULL);
}


void dashboardOwner(void) {
    int pilih;

    do {
        printf("\n========== DASHBOARD OWNER ==========\n");
        printf("1. Lihat menu\n2. Tambah menu\n3. Ubah menu\n4. Hapus menu\n");
        printf("5. Cari menu\n6. Urutkan menu\n");
        printf("7. Laporan keuangan\n8. Hapus catatan\n");
        printf("9. Lihat akun penjaga\n10. Tambah akun penjaga\n");
        printf("11. Ubah/hapus akun penjaga\n12. Tambah stok\n");
        printf("13. Rekap keuangan hari ini\n0. Logout\n");
        pilih = bacaAngka("Pilih: ", 0, 13);
        switch (pilih) {
            case 1:  lihatMenu();          break;
            case 2:  tambahMenu();         break;
            case 3:  ubahMenu();           break;
            case 4:  hapusMenu();          break;
            case 5:  cariNama();           break;
            case 6:  urutkanMenu();        break;
            case 7:  laporanOwner();       break;
            case 8:  hapusTrans(NULL);     break;
            case 9:  lihatAkun();          break;
            case 10: tambahAkun();         break;
            case 11: ubahAtauHapusAkun();  break;
            case 12: tambahStok();         break;
            case 13: rekapHariIni();       break;

        }
    } while (pilih != 0);
}

void dashboardPenjaga(int a) {
    char hariIni[11];
    int pilih;

    do {
        printf("\n===== DASHBOARD PENJAGA BOOTH (%s) =====\n", akun[a].nama);
        printf("1. Lihat menu & stok\n2. Cari menu\n3. Rekap penjualan\n4. Rekap pengeluaran\n");
        printf("5. Rekap saya hari ini\n6. Hapus catatan yang salah\n0. Logout\n");
        pilih = bacaAngka("Pilih: ", 0, 6);
        switch (pilih) {
            case 1: lihatMenu();               break;
            case 2: cariNama();                break;
            case 3: jual(akun[a].user);        break;
            case 4: pengeluaran(akun[a].user); break;
            case 5: tanggalHariIni(hariIni);
                    laporan(hariIni, akun[a].user); break;
            case 6: hapusTrans(akun[a].user);  break;
        }
    } while (pilih != 0);
}

/* =========================== LOGIN =========================== */
void loginPenjaga(void) {
    char user[30], pass[30];
    int a;

    bacaTeks("Username: ", user, sizeof user);
    bacaTeks("Password: ", pass, sizeof pass);
    a = cariAkun(user);
    if (a >= 0 && strcmp(akun[a].pass, pass) == 0) dashboardPenjaga(a);
    else printf("Username atau password salah.\n");
}

void loginOwner(void) {
    char user[30], pass[30];

    bacaTeks("Username: ", user, sizeof user);
    bacaTeks("Password: ", pass, sizeof pass);
    if (strcmp(user, OWNER_USER) == 0 && strcmp(pass, OWNER_PASS) == 0) dashboardOwner();
    else printf("Username atau password salah.\n");
}

/* ========================= MAIN ========================= */
int main(void) {
    int pilih;

    muatData();
    do {
        printf("\n====== WARUNG BAKSO & CILOK ======\n");
        printf("1. Masuk sebagai penjaga booth\n2. Masuk sebagai owner\n0. Keluar\n");
        pilih = bacaAngka("Pilih: ", 0, 2);
        if (pilih == 1) loginPenjaga();
        else if (pilih == 2) loginOwner();
    } while (pilih != 0);

    printf("Terima kasih!\n");
    return 0;
}