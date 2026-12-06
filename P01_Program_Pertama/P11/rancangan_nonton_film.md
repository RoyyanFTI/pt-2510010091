# Rancangan Top-Down: Loket Tiket Nonton

Rancangan ini ditulis SEBELUM `tiket_nonton.cpp` dibuat; kode hanya mengikuti apa yang sudah diputuskan di sini.

## 1. Masalah dan pengguna

Petugas loket melayani pembeli tiket bioskop satu per satu: pembeli memilih nomor kursi yang kosong dan memasukkan nama pemesan, petugas mencetak bukti pesan, dan kursi menjadi terisi. Petugas juga bisa membatalkan tiket yang sudah dipesan, melihat denah kursi, serta mengecek rekap kursi terisi dan pendapatan. Pengguna: satu petugas loket, di satu komputer, lewat terminal.

## 2. Data yang disimpan (larik sejajar, indeks yang sama = satu kursi)

| Larik / Variabel | Tipe | Isi | Berubah selama program? |
|---|---|---|---|
| `nomor_kursi[MAKS_KURSI]` | `int` | nomor kursi (`1..10`) | tidak |
| `terisi[MAKS_KURSI]` | `bool` | status kursi (`false` kosong, `true` terisi) | ya, saat pesan/batal |
| `nama_pemesan[MAKS_KURSI]` | `string` | nama pembeli pada kursi | ya, saat pesan/batal |
| `jumlah_kursi` | `int` | banyaknya kursi terpakai (10 dari daya tampung 10) | tidak |
| `HARGA_TIKET` | `int` | harga tiket per kursi (rupiah, misal 35000) | tidak |

## 3. Bagan hierarki

main
|- bacaBulat            (tingkat 2, dipakai juga oleh pesanTiket dan batalkanTiket)
|- tampilkanDenah       (tingkat 1)
|- pesanTiket           (tingkat 1)
|    |- bacaBulat
|    |- cariIndeksKursi  (tingkat 2)
|- batalkanTiket        (tingkat 1)
|    |- bacaBulat
|    |- cariIndeksKursi
|- cetakRekap           (tingkat 1)
|- hitungPendapatan (tingkat 2)

## 4. Tabel fungsi

| Fungsi | Tugas (satu kalimat) | Parameter | Mengembalikan | Tahap |
|---|---|---|---|---|
| `main` | Menu utama berulang: lihat denah, pesan, batal, rekap, selesai | - | 0 | 1 |
| `bacaBulat(label, bawah, atas)` | Membaca bilangan bulat dalam rentang sampai sah | label, batas bawah, batas atas | `int` yang sah | 2 |
| `tampilkanDenah(nomor, terisi, pemesan, jumlah)` | Mencetak daftar kursi beserta status dan nama pemesan | tiga larik `const` dan jumlah | `void` | 2 |
| `cariIndeksKursi(nomor, jumlah, target)` | Mencari indeks larik berdasarkan nomor kursi | larik `const`, jumlah, target | `int` indeks (`-1` jika tak ada) | 2 |
| `hitungPendapatan(terisi, jumlah, harga, jmlTerisi)` | Menghitung jumlah kursi terisi dan total pendapatan | larik `const`, jumlah, harga, ref `jmlTerisi` | `int` pendapatan | 2 |
| `cetakRekap(terisi, jumlah, harga)` | Mencetak rekap kursi terisi, sisa kursi, dan pendapatan | larik `const`, jumlah, harga | `void` | 2 |
| `pesanTiket(nomor, terisi, pemesan, jumlah)` | Memilih kursi kosong, mencatat pemesan, dan menandai terisi | `nomor` `const`; `terisi` & `pemesan` diubah | `void` | 3 |
| `batalkanTiket(nomor, terisi, pemesan, jumlah)` | Membatalkan kursi terisi dan mengosongkan nama pemesan | `nomor` `const`; `terisi` & `pemesan` diubah | `void` | 3 |

## 5. Rencana tahap

1. Tahap 1 (kerangka): `main` lengkap, semua fungsi stub. Dibangun, dijalankan, menu bisa dipilih.
2. Tahap 2: `bacaBulat`, `tampilkanDenah`, `cariIndeksKursi`, `hitungPendapatan`, `cetakRekap`. Menu 1 dan 4 sudah benar.
3. Tahap 3: `pesanTiket` dan `batalkanTiket`. Semua menu bekerja; uji seluruh skenario.

## 6. Uji yang direncanakan

- Pesan kursi nomor 3 atas nama `Budi`: kursi 3 terisi atas nama `Budi`.