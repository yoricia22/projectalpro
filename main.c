
#include <stdio.h>
#include "header.h"

int main() {
    int pilihanUtama;
    int pilihanAkun;

    while (1) {

        // Menampilkan menu utama
        pilihanUtama = dashboardAwal();

        // Jika memilih keluar
        if (pilihanUtama == 0) {
            printf("\nTerima kasih telah menggunakan aplikasi!\n");
            break;
        }

        // Menampilkan pilihan Login atau Register
        pilihanAkun = menuAkun();

        // Jika memilih kembali
        if (pilihanAkun == 0) {
            continue;
        }

        switch (pilihanAkun) {

            case 1:
                printf("\nAnda memilih LOGIN.\n");
                printf("Proses login akan dihubungkan dengan kode teman Anda.\n");
                break;

            case 2:
                printf("\nAnda memilih REGISTER.\n");
                printf("Proses register akan dihubungkan dengan kode teman Anda.\n");
                break;

            default:
                printf("\nPilihan tidak tersedia!\n");
        }
    }

    return 0;
}
