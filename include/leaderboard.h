#ifndef LEADERBOARD_H
#define LEADERBOARD_H

#include "tipe_data.h"

void simpan_skor_leaderboard(const char *username, int skor);
int muat_leaderboard(DataLeaderboard daftar[], int *jumlah_data);
void urutkan_leaderboard(DataLeaderboard daftar[], int jumlah_data);
void tampilkan_leaderboard(void);
int dapatkan_skor_tertinggi_pengguna(const char *username);

#endif