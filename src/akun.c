#include "akun.h"
#include "utilitas.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

bool validasi_kredensial(const char *teks) {
  if (teks[0] == '\0') {
    return false;
  }

  for (int i = 0; teks[i] != '\0'; i++) {
    if (isspace((unsigned char)teks[i]) || teks[i] == '|') {
      return false;
    }
  }
  return true;
}

bool validasi_username(const char *username) {
  if (username[0] == '\0') {
    return false;
  }

  for (int i = 0; username[i] != '\0'; i++) {
    if (!isalnum((unsigned char)username[i]) && username[i] != '_') {
      return false;
    }
  }
  return true;
}

bool cek_username_ada(const char *username) {
  FILE *file = fopen(FILE_PENGGUNA, "r");
  if (file == NULL) {
    return false;
  }

  char baris[128];
  char user_file[MAKS_USERNAME];
  char pass_file[MAKS_PASSWORD];

  while (fgets(baris, sizeof(baris), file) != NULL) {
    baris[strcspn(baris, "\r\n")] = '\0';
    if (sscanf(baris, "%31[^|]|%31s", user_file, pass_file) == 2) {
      if (strcmp(user_file, username) == 0) {
        fclose(file);
        return true;
      }
    }
  }

  fclose(file);
  return false;
}

bool daftar_akun(void) {
  char username[MAKS_USERNAME];
  char password[MAKS_PASSWORD];

  printf("\n--- REGISTER AKUN ---\n");
  printf("Username (huruf, angka, '_'): ");
  baca_teks(username, sizeof(username));

  if (!validasi_username(username)) {
    printf(WARNA_MERAH "Username hanya boleh berisi huruf, angka, dan "
                       "underscore (_).\n" WARNA_RESET);
    return false;
  }

  if (cek_username_ada(username)) {
    printf(WARNA_MERAH "Username '%s' sudah terdaftar.\n" WARNA_RESET,
           username);
    return false;
  }

  printf("Password (tanpa spasi & '|'): ");
  baca_teks(password, sizeof(password));

  if (!validasi_kredensial(password)) {
    printf(WARNA_MERAH "Password tidak valid! Tidak boleh kosong, mengandung "
                       "spasi, atau '|'.\n" WARNA_RESET);
    return false;
  }

  FILE *file = fopen(FILE_PENGGUNA, "a");
  if (file == NULL) {
    printf(WARNA_MERAH "Gagal membuka file data pengguna.\n" WARNA_RESET);
    return false;
  }

  fprintf(file, "%s|%s\n", username, password);
  fclose(file);
  printf(WARNA_HIJAU
         "Registrasi berhasil! Silakan login dengan akun '%s'.\n" WARNA_RESET,
         username);
  return true;
}

bool masuk_akun(Akun *akun_aktif) {
  char username[MAKS_USERNAME];
  char password[MAKS_PASSWORD];

  printf("\n--- LOGIN ---\n");
  printf("Username: ");
  baca_teks(username, sizeof(username));
  printf("Password: ");
  baca_teks(password, sizeof(password));

  FILE *file = fopen(FILE_PENGGUNA, "r");
  if (file == NULL) {
    printf(WARNA_MERAH "Belum ada data pengguna terdaftar.\n" WARNA_RESET);
    return false;
  }

  char baris[128];
  char user_file[MAKS_USERNAME];
  char pass_file[MAKS_PASSWORD];

  while (fgets(baris, sizeof(baris), file) != NULL) {
    baris[strcspn(baris, "\r\n")] = '\0';
    if (sscanf(baris, "%31[^|]|%31s", user_file, pass_file) == 2) {
      if (strcmp(user_file, username) == 0 &&
          strcmp(pass_file, password) == 0) {
        strcpy(akun_aktif->username, user_file);
        strcpy(akun_aktif->password, pass_file);
        akun_aktif->sudah_login = true;
        fclose(file);
        printf(WARNA_HIJAU "Login berhasil! Selamat datang, %s.\n" WARNA_RESET,
               akun_aktif->username);
        return true;
      }
    }
  }

  fclose(file);
  printf(WARNA_MERAH
         "Login gagal! Username atau password salah.\n" WARNA_RESET);
  return false;
}

void keluar_akun(Akun *akun_aktif) {
  akun_aktif->username[0] = '\0';
  akun_aktif->password[0] = '\0';
  akun_aktif->sudah_login = false;
  printf(WARNA_HIJAU "\nBerhasil logout.\n" WARNA_RESET);
}
