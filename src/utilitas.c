#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "utilitas.h"
#include "tipe_data.h"

void bersihkan_layar(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void bersihkan_buffer_input(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

void baca_teks(char *tujuan, int ukuran) {
    if (fgets(tujuan, ukuran, stdin) == NULL) {
        tujuan[0] = '\0';
        return;
    }

    // buang karakter enter (\n) sisa fgets, atau bersihkan buffer kalau input kepanjangan
    if (strchr(tujuan, '\n') != NULL) {
        tujuan[strcspn(tujuan, "\n")] = '\0';
    } else {
        bersihkan_buffer_input();
    }
}

int baca_pilihan_angka(int min, int max) {
    char buffer[32];
    int angka;
    char sisa;

    while (1) {
        printf("Pilih (%d-%d): ", min, max);
        baca_teks(buffer, sizeof(buffer));

        if (sscanf(buffer, " %d %c", &angka, &sisa) == 1 && angka >= min && angka <= max) {
            return angka;
        }
        printf(WARNA_MERAH "Input tidak valid. Masukkan angka antara %d sampai %d.\n" WARNA_RESET, min, max);
    }
}

char baca_jawaban_abcd(void) {
    char buffer[32];
    char huruf;
    char sisa;

    while (1) {
        printf("Jawaban Anda (A/B/C/D): ");
        baca_teks(buffer, sizeof(buffer));

        if (sscanf(buffer, " %c %c", &huruf, &sisa) == 1) {
            // ubah ke huruf besar biar input 'a' tetap dianggap 'A'
            huruf = (char)toupper((unsigned char)huruf);
            if (huruf >= 'A' && huruf <= 'D') {
                return huruf;
            }
        }
        printf(WARNA_MERAH "Pilihan tidak valid. Masukkan huruf A, B, C, atau D.\n" WARNA_RESET);
    }
}

void jeda_layar(void) {
    printf("\nTekan Enter untuk melanjutkan...");
    bersihkan_buffer_input();
}