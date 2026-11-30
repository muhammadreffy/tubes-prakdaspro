#ifndef TAMPILAN_H
#define TAMPILAN_H

#include "tipe_data.h"

void tampilkan_banner(void);
void tampilkan_garis(void);
void tampilkan_menu_awal(void);
void tampilkan_menu_utama(const Akun *akun_aktif, int skor_terbaik);
void tampilkan_menu_kategori(void);
void tampilkan_menu_kesulitan(void);
const char *nama_kategori(Kategori kategori);
const char *nama_kesulitan(Kesulitan kesulitan);

#endif