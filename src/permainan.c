#include "permainan.h"
#include "bank_soal.h"
#include "leaderboard.h"
#include "tampilan.h"
#include "utilitas.h"
#include <stdio.h>
#include <string.h>

int poin_per_kesulitan(Kesulitan kesulitan) {
  switch (kesulitan) {
  case KESULITAN_EASY:
    return POIN_EASY;
  case KESULITAN_MEDIUM:
    return POIN_MEDIUM;
  case KESULITAN_HARD:
    return POIN_HARD;
  default:
    return 0;
  }
}

int hitung_skor_rekursif(const int status_jawaban[], int indeks,
                         int jumlah_soal, int poin_per_soal) {
  // base case rekursi: berhenti kalau sudah lewat soal terakhir
  if (indeks >= jumlah_soal) {
    return 0;
  }
  int poin_soal_ini = status_jawaban[indeks] ? poin_per_soal : 0;
  return poin_soal_ini + hitung_skor_rekursif(status_jawaban, indeks + 1,
                                              jumlah_soal, poin_per_soal);
}

void tampilkan_hasil_permainan(const HasilPermainan *hasil) {
  bersihkan_layar();
  tampilkan_garis();
  printf(WARNA_CYAN TEKS_TEBAL
         "                   GAME RESULT                    \n" WARNA_RESET);
  tampilkan_garis();
  printf("Username          : %s\n", hasil->username);
  printf("Kategori          : %s\n", nama_kategori(hasil->kategori));
  printf("Tingkat Kesulitan : %s\n", nama_kesulitan(hasil->kesulitan));
  printf("Jumlah Pertanyaan : %d\n", JUMLAH_SOAL_SESI);
  printf(WARNA_HIJAU "Jumlah Benar      : %d\n" WARNA_RESET,
         hasil->jumlah_benar);
  printf(WARNA_MERAH "Jumlah Salah      : %d\n" WARNA_RESET,
         hasil->jumlah_salah);
  printf("Akurasi           : %.1f%%\n", hasil->akurasi);
  printf(WARNA_KUNING "Total Skor        : %d\n" WARNA_RESET,
         hasil->total_skor);
  tampilkan_garis();
}

void mulai_permainan(const Akun *akun_aktif) {
  bersihkan_layar();
  tampilkan_banner();
  tampilkan_menu_kategori();
  Kategori kategori = (Kategori)baca_pilihan_angka(1, 5);

  bersihkan_layar();
  tampilkan_banner();
  tampilkan_menu_kesulitan();
  Kesulitan kesulitan = (Kesulitan)baca_pilihan_angka(1, 3);

  Soal daftar_soal[JUMLAH_SOAL_SESI];
  int jumlah_dimuat =
      muat_soal(kategori, kesulitan, daftar_soal, JUMLAH_SOAL_SESI);

  if (jumlah_dimuat < 0) {
    printf(WARNA_MERAH
           "\nGagal membuka file bank soal untuk kategori %s.\n" WARNA_RESET,
           nama_kategori(kategori));
    return;
  }

  if (jumlah_dimuat < JUMLAH_SOAL_SESI) {
    printf(
        WARNA_MERAH
        "\nJumlah soal tidak mencukupi (%d/%d soal ditemukan).\n" WARNA_RESET,
        jumlah_dimuat, JUMLAH_SOAL_SESI);
    return;
  }

  int status_jawaban[JUMLAH_SOAL_SESI];
  int jumlah_benar = 0;

  for (int i = 0; i < JUMLAH_SOAL_SESI; i++) {
    bersihkan_layar();
    tampilkan_garis();
    printf(WARNA_KUNING "Soal %d/%d | %s | %s\n" WARNA_RESET, i + 1,
           JUMLAH_SOAL_SESI, nama_kategori(kategori),
           nama_kesulitan(kesulitan));
    tampilkan_garis();

    printf("\n%s\n\n", daftar_soal[i].pertanyaan);
    printf("A. %s\n", daftar_soal[i].opsi_a);
    printf("B. %s\n", daftar_soal[i].opsi_b);
    printf("C. %s\n", daftar_soal[i].opsi_c);
    printf("D. %s\n\n", daftar_soal[i].opsi_d);

    char jawaban = baca_jawaban_abcd();
    if (jawaban == daftar_soal[i].kunci) {
      status_jawaban[i] = 1;
      jumlah_benar++;
      printf(WARNA_HIJAU "\nBenar! (+%d poin)\n" WARNA_RESET,
             poin_per_kesulitan(kesulitan));
    } else {
      status_jawaban[i] = 0;
      printf(WARNA_MERAH "\nSalah! Kunci jawaban yang benar: %c\n" WARNA_RESET,
             daftar_soal[i].kunci);
    }
    jeda_layar();
  }

  HasilPermainan hasil;
  strcpy(hasil.username, akun_aktif->username);
  hasil.kategori = kategori;
  hasil.kesulitan = kesulitan;
  hasil.jumlah_benar = jumlah_benar;
  hasil.jumlah_salah = JUMLAH_SOAL_SESI - jumlah_benar;
  hasil.akurasi = ((float)jumlah_benar / JUMLAH_SOAL_SESI) * 100.0f;
  hasil.total_skor = hitung_skor_rekursif(status_jawaban, 0, JUMLAH_SOAL_SESI,
                                          poin_per_kesulitan(kesulitan));

  tampilkan_hasil_permainan(&hasil);
  simpan_skor_leaderboard(hasil.username, hasil.total_skor);
}
