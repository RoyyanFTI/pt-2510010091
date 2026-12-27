# Rancangan Top-Down: Kas Organisasi Mahasiswa

Nama / NPM: Muhammad Royyan Permana / 2510010091
Tema: Kas Organisasi Mahasiswa

## 1. Masalah dan pengguna
Bendahara atau pengurus organisasi mahasiswa sering kesulitan merekap pemasukan dan pengeluaran kas secara konsisten karena catatan mudah hilang atau lupa dijumlahkan antar sesi. Program konsol ini dipakai oleh bendahara organisasi untuk mencatat transaksi, melihat daftar transaksi, mengecek saldo, melihat rekap per jenis, serta menyimpan dan memuat data dari berkas teks. Program dianggap selesai jika semua fitur inti dan penyimpanan berkas berjalan tanpa error maupun warning, serta lolos empat uji (normal, salah tipe, batas, dan berkas).

## 2. Data yang disimpan
Satu kotak struct per catatan, disimpan dalam larik `daftar[MAKS]` dengan `jumlah` terpakai (`MAKS = 100`, berkas `kas.txt`).

| Ruang struct | Tipe | Isi | Berubah selama program? |
| :--- | :--- | :--- | :--- |
| `tanggal` | `string` | Tanggal transaksi tanpa spasi (misal `2026-12-27`) | tidak |
| `jenis` | `string` | `MASUK` atau `KELUAR` | tidak |
| `jumlah` | `double` | Nominal transaksi (> 0) | tidak |
| `keterangan` | `string` | Uraian transaksi (boleh berspasi) | tidak |

Format satu baris di berkas teks (ruang yang boleh berspasi paling akhir):
`tanggal jenis jumlah keterangan`
Contoh: `2026-12-27 MASUK 150000 Iuran anggota awal`

## 3. Bagan hierarki
- `main`
  - `muatDaftar`
  - `bacaBulat`
  - `tambahTransaksi` -> `bacaBulat`
  - `tampilkanSemua`
  - `cariTransaksi`
  - `cetakRekap`
  - `cariTransaksi` (fitur tambahan P16: cari berdasarkan tanggal atau keterangan)
  - `simpanDaftar`

## 4. Tabel fungsi
| Fungsi | Parameter | Kembalian | Tugas singkat |
| :--- | :--- | :--- | :--- |
| `bacaBulat` | `string label, int bawah, int atas` | `int` | Validasi input bilangan bulat dalam rentang |
| `tambahTransaksi` | `Transaksi daftar[], int& jumlah` | `void` | Tambah satu transaksi dengan cek `MAKS` dan validasi |
| `tampilkanSemua` | `const Transaksi daftar[], int jumlah` | `void` | Cetak seluruh transaksi yang tersimpan |
| `cariTransaksi` | `const Transaksi daftar[], int jumlah, string dicari` | `int` | Cari indeks transaksi berdasarkan tanggal/keterangan (`-1` jika tidak ada) |
| `cetakRekap` | `const Transaksi daftar[], int jumlah` | `void` | Hitung total masuk, total keluar, saldo, dan jumlah transaksi |
| `muatDaftar` | `Transaksi daftar[], string nama_berkas` | `int` | Muat data dari berkas teks; `0` jika belum ada |
| `simpanDaftar` | `const Transaksi daftar[], int jumlah, string nama_berkas` | `bool` | Simpan seluruh larik ke berkas teks |

## 5. Rencana tahap
1. Tahap 1 (P15): Kerangka menu `do-while` + `switch` dengan fungsi stub.
2. Tahap 2 (P15): Rinci `tambahTransaksi`, `tampilkanSemua`, `cariTransaksi`, dan `cetakRekap`.
3. Tahap 3 (P16): Lengkapi `muatDaftar` dan `simpanDaftar`, tambah fitur pencarian/filter, lalu uji kasus batas.

## 6. Empat uji
1. Normal: Tambah transaksi `MASUK` dan `KELUAR`, cek daftar, saldo, dan rekap.
2. Salah tipe: Ketik `abc` pada menu/angka, pastikan ditolak tanpa loop tak hingga.
3. Batas: Daftar kosong (`0` data), `jumlah == MAKS` (penuh), dan pilihan `0`.
4. Berkas: Hapus `kas.txt` (harus mulai kosong tanpa error), simpan saat keluar, lalu buka lagi untuk memastikan data bertahan.