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
        printf("\n=== PET ADOPTION MANAGEMENT SYSTEM ===\n");
        printf("1. Registrasi\n");
        printf("2. Login\n");
        printf("3. Keluar\n");
        printf("======================================\n");
        printf("Pilih menu: ");

        if (scanf("%d", &pilihan) != 1) {
            printf("Input tidak valid!\n");
            return 0;
        }

        switch (pilihan) {

            case 1:
                printf("\n=== REGISTRASI PENGGUNA ===\n");

                printf("Username: ");
                scanf("%29s", userBaru);

                printf("Password: ");
                scanf("%29s", passBaru);

                if (samaTeks(userBaru, USERNAME_ADMIN) ||
                    strcmp(passBaru, PASSWORD_ADMIN) == 0) {

                    printf("Registrasi ditolak!\n");
                    printf("Username atau password tidak boleh sama dengan admin.\n");

                    sudahRegistrasi = 0;
                    userBaru[0] = '\0';
                    passBaru[0] = '\0';

                } else {
                    sudahRegistrasi = 1;
                    printf("\nRegistrasi berhasil!\n");
                    printf("Silakan login menggunakan akun Anda.\n");
                }
                break;

            case 2:
                printf("\n=== LOGIN PENGGUNA ===\n");

                if (sudahRegistrasi == 0) {
                    printf("Anda belum memiliki akun!\n");
                    printf("Silakan registrasi terlebih dahulu.\n");
                    break;
                }

                loginBerhasil = 0;

                for (i = 1; i <= 3; i++) {
                    printf("\nPercobaan login %d/3\n", i);

                    printf("Username: ");
                    scanf("%29s", user);

                    printf("Password: ");
                    scanf("%29s", pass);

                    if (strcmp(user, userBaru) == 0 &&
                        strcmp(pass, passBaru) == 0) {

                        printf("\nLogin berhasil!\n");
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
                printf("\nTerima kasih telah menggunakan program!\n");
                printf("Program selesai.\n");
                break;

            default:
                printf("\nPilihan tidak valid!\n");
                printf("Silakan pilih menu 1-3.\n");
        }

    } while (pilihan != 3);

    return 0;
}