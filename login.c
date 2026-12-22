#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define USERNAME_ADMIN "admin"
#define PASSWORD_ADMIN "bakso123"

/* Membandingkan teks tanpa membedakan huruf besar/kecil */
int samaTeks(const char *a, const char *b) {
    while (*a && *b &&
           tolower((unsigned char)*a) == tolower((unsigned char)*b)) {
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

int main(void) {
    char userBaru[30] = "";
    char passBaru[30] = "";
    char user[30], pass[30];

    int pilihan;
    int i;
    int sudahRegistrasi = 0;
    int loginBerhasil;

    do {
        printf("\n=================================\n");
        printf("      SISTEM PEMESANAN BAKSO     \n");
        printf("=================================\n");
        printf("1. Registrasi\n");
        printf("2. Login\n");
        printf("3. Keluar\n");
        printf("=================================\n");
        printf("Pilih menu (1-3): ");

        if (scanf("%d", &pilihan) != 1) {
            printf("Input tidak valid!\n");
            return 0;
        }

        switch (pilihan) {

            case 1:
                printf("\n=================================\n");
                printf("       REGISTRASI PENGGUNA       \n");
                printf("=================================\n");

                printf("Masukkan Username: ");
                if (scanf("%29s", user) != 1) return 0;

                printf("Masukkan Password: ");
                if (scanf("%29s", pass) != 1) return 0;

                if (samaTeks(user, USERNAME_ADMIN) ||
                    strcmp(pass, PASSWORD_ADMIN) == 0) {

                    printf("\nRegistrasi ditolak!\n");
                    printf("Username atau password tidak boleh sama dengan admin.\n");

                } else {
                    strcpy(userBaru, user);
                    strcpy(passBaru, pass);
                    sudahRegistrasi = 1;

                    printf("\nRegistrasi berhasil!\n");
                    printf("Silakan login menggunakan akun Anda.\n");
                }
                break;

            case 2:
                printf("\n=================================\n");
                printf("          LOGIN PENGGUNA        \n");
                printf("=================================\n");

                if (sudahRegistrasi == 0) {
                    printf("Anda belum memiliki akun!\n");
                    printf("Silakan registrasi terlebih dahulu.\n");
                    break;
                }

                loginBerhasil = 0;

                for (i = 1; i <= 3; i++) {
                    printf("\nPercobaan login %d/3\n", i);

                    printf("Masukkan Username: ");
                    if (scanf("%29s", user) != 1) return 0;

                    printf("Masukkan Password: ");
                    if (scanf("%29s", pass) != 1) return 0;

                    if (strcmp(user, userBaru) == 0 &&
                        strcmp(pass, passBaru) == 0) {

                        printf("\n=================================\n");
                        printf("          LOGIN BERHASIL        \n");
                        printf("=================================\n");
                        printf("Selamat datang, %s!\n", user);

                        loginBerhasil = 1;
                        break;

                    } else {
                        printf("Username atau password salah!\n");
                    }
                }

                if (loginBerhasil == 0) {
                    printf("\nAkses ditolak!\n");
                    printf("Anda telah gagal login 3 kali.\n");
                }
                break;

            case 3:
                printf("\n=================================\n");
                printf(" Terima kasih telah menggunakan\n");
                printf("     SISTEM PEMESANAN BAKSO\n");
                printf("=================================\n");
                printf("Program selesai.\n");
                break;

            default:
                printf("\nPilihan tidak valid!\n");
                printf("Silakan pilih menu 1-3.\n");
        }

    } while (pilihan != 3);

    return 0;
}
