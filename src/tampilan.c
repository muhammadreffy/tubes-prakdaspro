#include <stdio.h>
#include "tampilan.h"

void tampilkan_garis(void) {
    printf(WARNA_CYAN "==================================================\n" WARNA_RESET);
}

void tampilkan_banner(void) {
    tampilkan_garis();
    printf(WARNA_CYAN TEKS_TEBAL "             QUIZMASTER - TERMINAL QUIZ           \n" WARNA_RESET);
    tampilkan_garis();
}

void tampilkan_menu_awal(void) {
    printf("\nMenu Awal:\n");
    printf("1. Login\n");
    printf("2. Register\n");
    printf("3. Exit\n");
}

void tampilkan_menu_utama(const Akun *akun_aktif, int skor_terbaik) {
    printf(WARNA_CYAN "\nHalo, %s! " WARNA_RESET, akun_aktif->username);
    printf(WARNA_KUNING "(Best Score: %d)\n" WARNA_RESET, skor_terbaik);
    printf("\nMain Menu:\n");
    printf("1. Start New Game\n");
    printf("2. Leaderboard\n");
    printf("3. How to Play\n");
    printf("4. Logout\n");
    printf("5. Exit\n");
}

void tampilkan_menu_kategori(void) {
    printf("\nPilih Kategori:\n");
    printf("1. General Knowledge\n");
    printf("2. Technology\n");
    printf("3. Science\n");
    printf("4. History\n");
    printf("5. Mathematics\n");
}

void tampilkan_menu_kesulitan(void) {
    printf("\nPilih Tingkat Kesulitan:\n");
    printf("1. Easy   (%d poin/soal)\n", POIN_EASY);
    printf("2. Medium (%d poin/soal)\n", POIN_MEDIUM);
    printf("3. Hard   (%d poin/soal)\n", POIN_HARD);
}

const char *nama_kategori(Kategori kategori) {
    switch (kategori) {
        case KATEGORI_GENERAL_KNOWLEDGE: return "General Knowledge";
        case KATEGORI_TECHNOLOGY:        return "Technology";
        case KATEGORI_SCIENCE:           return "Science";
        case KATEGORI_HISTORY:           return "History";
        case KATEGORI_MATHEMATICS:       return "Mathematics";
        default:                         return "Tidak Diketahui";
    }
}

const char *nama_kesulitan(Kesulitan kesulitan) {
    switch (kesulitan) {
        case KESULITAN_EASY:   return "Easy";
        case KESULITAN_MEDIUM: return "Medium";
        case KESULITAN_HARD:   return "Hard";
        default:               return "Tidak Diketahui";
    }
}