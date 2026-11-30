#include "bank_soal.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

const char *dapatkan_path_soal(Kategori kategori) {
  switch (kategori) {
  case KATEGORI_GENERAL_KNOWLEDGE:
    return "data/soal_general_knowledge.txt";
  case KATEGORI_TECHNOLOGY:
    return "data/soal_technology.txt";
  case KATEGORI_SCIENCE:
    return "data/soal_science.txt";
  case KATEGORI_HISTORY:
    return "data/soal_history.txt";
  case KATEGORI_MATHEMATICS:
    return "data/soal_mathematics.txt";
  default:
    return "";
  }
}

static Kesulitan konversi_kesulitan(const char *teks) {
  if (strcmp(teks, "EASY") == 0)
    return KESULITAN_EASY;
  if (strcmp(teks, "MEDIUM") == 0)
    return KESULITAN_MEDIUM;
  if (strcmp(teks, "HARD") == 0)
    return KESULITAN_HARD;
  return 0;
}

int muat_soal(Kategori kategori, Kesulitan kesulitan, Soal daftar_soal[],
              int maks_soal) {
  const char *path = dapatkan_path_soal(kategori);
  FILE *file = fopen(path, "r");
  if (file == NULL) {
    return -1;
  }

  char baris[600];
  int jumlah = 0;

  while (fgets(baris, sizeof(baris), file) != NULL && jumlah < maks_soal) {
    baris[strcspn(baris, "\r\n")] = '\0';
    if (baris[0] == '\0') {
      continue;
    }

    char level_teks[16];
    Soal soal_temp;
    char kunci_teks[8];

    // parsing 7 kolom yang dipisah karakter '|'
    if (sscanf(baris,
               "%15[^|]|%255[^|]|%127[^|]|%127[^|]|%127[^|]|%127[^|]|%7s",
               level_teks, soal_temp.pertanyaan, soal_temp.opsi_a,
               soal_temp.opsi_b, soal_temp.opsi_c, soal_temp.opsi_d,
               kunci_teks) == 7) {
      Kesulitan level_soal = konversi_kesulitan(level_teks);
      if (level_soal == kesulitan) {
        soal_temp.kesulitan = level_soal;
        soal_temp.kunci = (char)toupper((unsigned char)kunci_teks[0]);
        daftar_soal[jumlah] = soal_temp;
        jumlah++;
      }
    }
  }

  fclose(file);
  return jumlah;
}
