#include <stdio.h>
#include <string.h>
#include "leaderboard.h"
#include "tampilan.h"
#include "utilitas.h"

void simpan_skor_leaderboard(const char *username, int skor) {
    FILE *file = fopen(FILE_LEADERBOARD, "a");
    if (file == NULL) {
        printf(WARNA_MERAH "Gagal menyimpan skor ke leaderboard.\n" WARNA_RESET);
        return;
    }

    fprintf(file, "%s|%d\n", username, skor);
    fclose(file);
    printf(WARNA_HIJAU "Skor berhasil disimpan ke leaderboard.\n" WARNA_RESET);
}

int muat_leaderboard(DataLeaderboard daftar[], int *jumlah_data) {
    *jumlah_data = 0;
    FILE *file = fopen(FILE_LEADERBOARD, "r");
    if (file == NULL) {
        return 0;
    }

    char baris[128];
    while (fgets(baris, sizeof(baris), file) != NULL && *jumlah_data < MAKS_LEADERBOARD) {
        baris[strcspn(baris, "\r\n")] = '\0';
        if (sscanf(baris, "%31[^|]|%d", daftar[*jumlah_data].username, &daftar[*jumlah_data].skor) == 2) {
            (*jumlah_data)++;
        }
    }

    fclose(file);
    return *jumlah_data;
}

void urutkan_leaderboard(DataLeaderboard daftar[], int jumlah_data) {
    // urutkan skor dari paling tinggi ke rendah pakai bubble sort
    for (int i = 0; i < jumlah_data - 1; i++) {
        for (int j = 0; j < jumlah_data - i - 1; j++) {
            if (daftar[j].skor < daftar[j + 1].skor) {
                DataLeaderboard sementara = daftar[j];
                daftar[j] = daftar[j + 1];
                daftar[j + 1] = sementara;
            }
        }
    }
}

void tampilkan_leaderboard(void) {
    DataLeaderboard daftar[MAKS_LEADERBOARD];
    int jumlah_data = 0;

    bersihkan_layar();
    tampilkan_garis();
    printf(WARNA_CYAN TEKS_TEBAL "                TOP 10 LEADERBOARD                \n" WARNA_RESET);
    tampilkan_garis();

    muat_leaderboard(daftar, &jumlah_data);
    if (jumlah_data == 0) {
        printf(WARNA_KUNING "\nBelum ada data skor di leaderboard.\n" WARNA_RESET);
        return;
    }

    urutkan_leaderboard(daftar, jumlah_data);

    int batas = (jumlah_data < 10) ? jumlah_data : 10;
    printf("\n%-5s %-25s %s\n", "No.", "Username", "Skor");
    printf("----------------------------------------\n");
    for (int i = 0; i < batas; i++) {
        printf("%-5d %-25s %d\n", i + 1, daftar[i].username, daftar[i].skor);
    }
}

int dapatkan_skor_tertinggi_pengguna(const char *username) {
    DataLeaderboard daftar[MAKS_LEADERBOARD];
    int jumlah_data = 0;
    int skor_tertinggi = 0;

    muat_leaderboard(daftar, &jumlah_data);
    for (int i = 0; i < jumlah_data; i++) {
        if (strcmp(daftar[i].username, username) == 0 && daftar[i].skor > skor_tertinggi) {
            skor_tertinggi = daftar[i].skor;
        }
    }

    return skor_tertinggi;
}