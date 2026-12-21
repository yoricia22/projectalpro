#include <stdio.h>
#include <string.h>

#define USERNAME_ADMIN "admin"
#define PASSWORD_ADMIN "bakso123"

/* mengembalikan 1 jika berhasil, 0 jika gagal 3 kali */
int loginAdmin(void) {
    char username[30], password[30];
    int i;

    for (i = 1; i <= 3; i++) {
        printf("\n=== LOGIN ADMIN ===\n");
        printf("Username: ");
        if (scanf("%29s", username) != 1) return 0;
        printf("Password: ");
        if (scanf("%29s", password) != 1) return 0;

        if (strcmp(username, USERNAME_ADMIN) == 0 &&
            strcmp(password, PASSWORD_ADMIN) == 0) {
            return 1;
        }
        printf("Username atau password salah (%d/3).\n", i);
    }
    return 0;
}

int main(void) {
    if (!loginAdmin()) {
        printf("Akses ditolak.\n");
        return 0;
    }
    printf("Login berhasil. Selamat datang, Admin!\n");
    return 0;
}
