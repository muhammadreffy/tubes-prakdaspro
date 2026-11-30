#ifndef PERMAINAN_H
#define PERMAINAN_H

#include "tipe_data.h"

int poin_per_kesulitan(Kesulitan kesulitan);
int hitung_skor_rekursif(const int status_jawaban[], int indeks, int jumlah_soal, int poin_per_soal);
void tampilkan_hasil_permainan(const HasilPermainan *hasil);
void mulai_permainan(const Akun *akun_aktif);

#endif
