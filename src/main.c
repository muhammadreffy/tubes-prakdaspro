#include "akun.h"
#include "leaderboard.h"
#include "panduan.h"
#include "permainan.h"
#include "tampilan.h"
#include "tipe_data.h"
#include "utilitas.h"
#include <stdio.h>

int main(void) {
  Akun akun_aktif = {"", "", false};
  int pilihan;
  bool berjalan = true;

  while (berjalan) {
    bersihkan_layar();
    tampilkan_banner();

    if (!akun_aktif.sudah_login) {
      tampilkan_menu_awal();
      pilihan = baca_pilihan_angka(1, 3);

      switch (pilihan) {
      case 1:
        masuk_akun(&akun_aktif);
        jeda_layar();
        break;
      case 2:
        daftar_akun();
        jeda_layar();
        break;
      case 3:
        berjalan = false;
        break;
      }
    } else {
      int skor_terbaik = dapatkan_skor_tertinggi_pengguna(akun_aktif.username);
      tampilkan_menu_utama(&akun_aktif, skor_terbaik);
      pilihan = baca_pilihan_angka(1, 5);

      switch (pilihan) {
      case 1:
        mulai_permainan(&akun_aktif);
        jeda_layar();
        break;
      case 2:
        tampilkan_leaderboard();
        jeda_layar();
        break;
      case 3:
        tampilkan_panduan_bermain();
        jeda_layar();
        break;
      case 4:
        keluar_akun(&akun_aktif);
        jeda_layar();
        break;
      case 5:
        berjalan = false;
        break;
      }
    }
  }

  printf(WARNA_CYAN
         "\nTerima kasih telah menggunakan QuizMaster!\n" WARNA_RESET);
  return 0;
}
