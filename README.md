# QuizMaster

Aplikasi kuis berbasis terminal (CLI) dalam bahasa C untuk Tugas Besar Praktikum Dasar Pemrograman.

## Fitur Utama

- **Sistem Akun Sederhana**: Login dan Register dengan penyimpanan teks polos di `data/pengguna.txt`.
- **5 Kategori Kuis**: General Knowledge, Technology, Science, History, dan Mathematics.
- **3 Tingkat Kesulitan**: Easy (10 poin), Medium (20 poin), dan Hard (30 poin).
- **10 Soal Berurutan per Sesi**: Soal dimuat dari file eksternal di folder `data/`.
- **Leaderboard**: Menyimpan skor pemain ke `data/leaderboard.txt` dan menampilkan Top 10 skor tertinggi.
- **How to Play**: Panduan bermain dan rincian skema poin.

## Struktur Folder

```text
├── .gitignore
├── README.md
├── include/
│   ├── akun.h
│   ├── bank_soal.h
│   ├── leaderboard.h
│   ├── panduan.h
│   ├── permainan.h
│   ├── tampilan.h
│   ├── tipe_data.h
│   └── utilitas.h
├── src/
│   ├── akun.c
│   ├── bank_soal.c
│   ├── leaderboard.c
│   ├── main.c
│   ├── panduan.c
│   ├── permainan.c
│   ├── tampilan.c
│   └── utilitas.c
└── data/
    ├── leaderboard.txt
    ├── pengguna.txt
    ├── soal_general_knowledge.txt
    ├── soal_history.txt
    ├── soal_mathematics.txt
    ├── soal_science.txt
    └── soal_technology.txt
```

## Cara Compile

```bash
gcc -Wall -Wextra -Iinclude src/*.c -o quizmaster
```

## Cara Menjalankan

- **macOS / Linux**:
  ```bash
  ./quizmaster
  ```
- **Windows**:
  ```cmd
  quizmaster.exe
  ```
