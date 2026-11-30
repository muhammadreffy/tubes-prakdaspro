#ifndef BANK_SOAL_H
#define BANK_SOAL_H

#include "tipe_data.h"

const char *dapatkan_path_soal(Kategori kategori);
int muat_soal(Kategori kategori, Kesulitan kesulitan, Soal daftar_soal[], int maks_soal);

#endif
