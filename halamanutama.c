
#include <stdio.h>
#include "header.h"

// Fungsi untuk membaca pilihan menu
int bacaPilihan(int batasMaks) {
    int pilihan;
    
    while (1) {
        printf("Masukkan pilihan: ");

        if (scanf("%d", &pilihan) == 1) {
            if (pilihan >= 0 && pilihan <= batasMaks) {
                return pilihan;
            }
        }

        // Membersihkan input yang salah
        int karakter;
        while ((karakter = getchar()) != '\n' && karakter != EOF);

        printf("Pilihan tidak valid! Silakan coba lagi.\n\n");
    }
}

// Tampilan menu utama
int dashboardAwal() {
    printf("\n");
    printf("========================================\n");
    printf("       SISTEM PENGELOLAAN KEUANGAN\n");
    printf("========================================\n");
    printf("               MENU UTAMA\n");
    printf("----------------------------------------\n");
    printf("  1. Masuk\n");
    printf("  0. Keluar Aplikasi\n");
    printf("----------------------------------------\n");

    return bacaPilihan(1);
}

// Tampilan pilihan akun
int menuAkun() {
    printf("\n");
    printf("========================================\n");
    printf("                MENU AKUN\n");
    printf("========================================\n");
    printf("  1. Sudah Punya Akun (Login)\n");
    printf("  2. Belum Punya Akun (Register)\n");
    printf("  0. Kembali\n");
    printf("----------------------------------------\n");

    return bacaPilihan(2);
}
