#ifndef TIPE_DATA_H
#define TIPE_DATA_H

#include <stdbool.h>

#define WARNA_RESET   "\033[0m"
#define TEKS_TEBAL    "\033[1m"
#define WARNA_MERAH   "\033[31m"
#define WARNA_HIJAU   "\033[32m"
#define WARNA_KUNING  "\033[33m"
#define WARNA_CYAN    "\033[36m"

#define MAKS_USERNAME 32
#define MAKS_PASSWORD 32
#define MAKS_TEKS_SOAL 256
#define MAKS_OPSI 128
#define JUMLAH_SOAL_SESI 10
#define MAKS_LEADERBOARD 100

#define POIN_EASY 10
#define POIN_MEDIUM 20
#define POIN_HARD 30

#define FILE_PENGGUNA "data/pengguna.txt"
#define FILE_LEADERBOARD "data/leaderboard.txt"

typedef enum {
    KATEGORI_GENERAL_KNOWLEDGE = 1,
    KATEGORI_TECHNOLOGY,
    KATEGORI_SCIENCE,
    KATEGORI_HISTORY,
    KATEGORI_MATHEMATICS
} Kategori;

typedef enum {
    KESULITAN_EASY = 1,
    KESULITAN_MEDIUM,
    KESULITAN_HARD
} Kesulitan;

typedef struct {
    char username[MAKS_USERNAME];
    char password[MAKS_PASSWORD];
    bool sudah_login;
} Akun;

typedef struct {
    Kesulitan kesulitan;
    char pertanyaan[MAKS_TEKS_SOAL];
    char opsi_a[MAKS_OPSI];
    char opsi_b[MAKS_OPSI];
    char opsi_c[MAKS_OPSI];
    char opsi_d[MAKS_OPSI];
    char kunci;
} Soal;

typedef struct {
    char username[MAKS_USERNAME];
    Kategori kategori;
    Kesulitan kesulitan;
    int jumlah_benar;
    int jumlah_salah;
    float akurasi;
    int total_skor;
} HasilPermainan;

typedef struct {
    char username[MAKS_USERNAME];
    int skor;
} DataLeaderboard;

#endif
