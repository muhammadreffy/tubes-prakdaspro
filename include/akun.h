#ifndef AKUN_H
#define AKUN_H

#include <stdbool.h>
#include "tipe_data.h"

bool validasi_kredensial(const char *teks);
bool validasi_username(const char *username);
bool cek_username_ada(const char *username);
bool daftar_akun(void);
bool masuk_akun(Akun *akun_aktif);
void keluar_akun(Akun *akun_aktif);

#endif
