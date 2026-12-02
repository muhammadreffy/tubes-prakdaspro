#include <stdio.h>
#include "panduan.h"
#include "tampilan.h"
#include "utilitas.h"
#include "tipe_data.h"

void tampilkan_skema_poin(void) {
    printf(WARNA_KUNING "\nSkema Poin per Jawaban Benar:\n" WARNA_RESET);
    printf("- Easy   : %d poin\n", POIN_EASY);
    printf("- Medium : %d poin\n", POIN_MEDIUM);
    printf("- Hard   : %d poin\n", POIN_HARD);
}

void tampilkan_panduan_bermain(void) {
    bersihkan_layar();
    tampilkan_garis();
    printf(WARNA_CYAN TEKS_TEBAL "                   HOW TO PLAY                    \n" WARNA_RESET);
    tampilkan_garis();
    printf("1. Pilih Start New Game, lalu tentukan Kategori dan Tingkat Kesulitan.\n");
    printf("2. Setiap sesi terdiri dari %d soal yang tampil berurutan.\n", JUMLAH_SOAL_SESI);
    printf("3. Jawab setiap soal dengan mengetik huruf A, B, C, atau D.\n");
    printf("4. Skor akhir otomatis disimpan ke Leaderboard atas nama akun Anda.\n");
    printf("5. Pilih Logout jika ingin berganti akun.\n");
    tampilkan_skema_poin();
}