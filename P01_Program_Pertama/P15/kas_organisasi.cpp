// kas_organisasi.cpp: kerangka tahap 1 tugas besar, tema Kas Organisasi Mahasiswa.
// Ganti stub satu per satu sesuai rancangan.md; peringatan unused parameter
// akan hilang saat fungsi dirinci. Pertemuan 15-16 Pemrograman Terstruktur.
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS = 100;                           // daya tampung larik
const string BERKAS = "kas.txt";                // berkas penyimpanan transaksi

// TODO rancangan bagian 2: satu kotak per transaksi.
struct Transaksi {
    string tanggal;
    string jenis;
    double jumlah;
    string keterangan;
};

// Pembantu umum (dipakai dari banyak tempat)
int bacaBulat(string label, int bawah, int atas);

// TODO rancangan bagian 3 dan 4: satu prototipe per kotak pada bagan hierarki
void tambahTransaksi(Transaksi daftar[], int& jumlah);
void tampilkanSemua(const Transaksi daftar[], int jumlah);
int cariTransaksi(const Transaksi daftar[], int jumlah, string dicari);
void cetakRekap(const Transaksi daftar[], int jumlah);

// Berkas (Pertemuan 14): wajib ada di Pertemuan 16
int muatDaftar(Transaksi daftar[], string nama_berkas);
bool simpanDaftar(const Transaksi daftar[], int jumlah, string nama_berkas);

int main() {
    Transaksi daftar[MAKS];
    int jumlah = muatDaftar(daftar, BERKAS);
    cout << "=== Kas Organisasi Mahasiswa ===\n";
    if (jumlah > 0) {
        cout << "Dimuat " << jumlah << " transaksi dari " << BERKAS << ".\n";
    } else {
        cout << BERKAS << " belum ada; mulai dari daftar kosong.\n";
    }

    int pilihan = 0;
    do {
        cout << "\n1. Catat transaksi\n";
        cout << "2. Daftar transaksi\n";
        cout << "3. Cari transaksi\n";
        cout << "4. Rekap kas\n";
        cout << "0. Simpan dan selesai\n";
        pilihan = bacaBulat("Pilihan", 0, 4);

        switch (pilihan) {
            case 1:
                tambahTransaksi(daftar, jumlah);
                break;
            case 2:
                tampilkanSemua(daftar, jumlah);
                break;
            case 3: {
                string dicari;
                cout << "Tanggal atau keterangan yang dicari: ";
                getline(cin, dicari);
                int p = cariTransaksi(daftar, jumlah, dicari);
                if (p == -1) {
                    cout << "Tidak ditemukan.\n";
                } else {
                    cout << "Ditemukan di nomor " << p + 1 << ".\n";
                }
                break;
            }
            case 4:
                cetakRekap(daftar, jumlah);
                break;
            default:
                if (simpanDaftar(daftar, jumlah, BERKAS)) {
                    cout << "Tersimpan " << jumlah << " transaksi ke " << BERKAS
                         << ". Sampai jumpa.\n";
                } else {
                    cout << "Gagal menyimpan ke " << BERKAS << ".\n";
                }
        }
    } while (pilihan != 0);
    return 0;
}

// Pola Pertemuan 7 dan 11: bilangan bulat dalam rentang sampai sah, buang sisa baris.
int bacaBulat(string label, int bawah, int atas) {
    int nilai = 0;
    cout << label << " (" << bawah << " sampai " << atas << "): ";
    cin >> nilai;
    while (cin.fail() || nilai < bawah || nilai > atas) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus bilangan bulat " << bawah << " sampai " << atas
             << ". Coba lagi: ";
        cin >> nilai;
    }
    cin.ignore(1000, '\n');
    return nilai;
}

// ---------- Stub: ganti satu per satu sesuai rencana tahap ----------

void tambahTransaksi(Transaksi daftar[], int& jumlah) {
    if (jumlah >= MAKS) {
        cout << "Daftar transaksi penuh.\n";
        return;
    }

    Transaksi t;
    cout << "Tanggal: ";
    cin >> t.tanggal;

    cout << "Jenis (MASUK/KELUAR): ";
    cin >> t.jenis;
    while (t.jenis != "MASUK" && t.jenis != "KELUAR") {
        cout << "Harus MASUK atau KELUAR: ";
        cin >> t.jenis;
    }

    cout << "Jumlah: ";
    cin >> t.jumlah;
    while (cin.fail() || t.jumlah <= 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus angka lebih dari 0. Coba lagi: ";
        cin >> t.jumlah;
    }

    cin.ignore(1000, '\n');
    cout << "Keterangan: ";
    getline(cin, t.keterangan);

    daftar[jumlah] = t;
    jumlah++;
}

void tampilkanSemua(const Transaksi daftar[], int jumlah) {
    if (jumlah == 0) {
        cout << "Belum ada transaksi.\n";
        return;
    }

    cout << left << setw(4) << "No"
         << setw(12) << "Tanggal"
         << setw(8) << "Jenis"
         << right << setw(12) << "Jumlah"
         << "  " << left << "Keterangan\n";

    for (int i = 0; i < jumlah; i++) {
        cout << left << setw(4) << (i + 1)
             << setw(12) << daftar[i].tanggal
             << setw(8) << daftar[i].jenis
             << right << setw(12) << fixed << setprecision(2) << daftar[i].jumlah
             << "  " << left << daftar[i].keterangan << '\n';
    }
}

int cariTransaksi(const Transaksi daftar[], int jumlah, string dicari) {
    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].tanggal.find(dicari) != string::npos ||
            daftar[i].keterangan.find(dicari) != string::npos) {
            return i;
        }
    }
    return -1;
}

void cetakRekap(const Transaksi daftar[], int jumlah) {
    double totalMasuk = 0;
    double totalKeluar = 0;

    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].jenis == "MASUK") {
            totalMasuk += daftar[i].jumlah;
        } else if (daftar[i].jenis == "KELUAR") {
            totalKeluar += daftar[i].jumlah;
        }
    }

    double saldo = totalMasuk - totalKeluar;
    cout << "Jumlah transaksi : " << jumlah << '\n';
    cout << fixed << setprecision(2);
    cout << "Total MASUK      : " << totalMasuk << '\n';
    cout << "Total KELUAR     : " << totalKeluar << '\n';
    cout << "Saldo            : " << saldo << '\n';
}

int muatDaftar(Transaksi daftar[], string nama_berkas) {
    ifstream berkas(nama_berkas);
    if (!berkas.is_open()) {
        return 0;
    }

    int jumlah = 0;
    string baris;
    while (jumlah < MAKS && getline(berkas, baris)) {
        size_t p1 = baris.find('|');
        size_t p2 = baris.find('|', p1 == string::npos ? 0 : p1 + 1);
        size_t p3 = baris.find('|', p2 == string::npos ? 0 : p2 + 1);
        if (p1 == string::npos || p2 == string::npos || p3 == string::npos) {
            continue;
        }

        Transaksi t;
        t.tanggal = baris.substr(0, p1);
        t.jenis = baris.substr(p1 + 1, p2 - p1 - 1);
        string s_jumlah = baris.substr(p2 + 1, p3 - p2 - 1);
        t.keterangan = baris.substr(p3 + 1);

        try {
            t.jumlah = stod(s_jumlah);
        } catch (...) {
            continue;
        }

        daftar[jumlah] = t;
        jumlah++;
    }

    berkas.close();
    return jumlah;
}

bool simpanDaftar(const Transaksi daftar[], int jumlah, string nama_berkas) {
    ofstream berkas(nama_berkas);
    if (!berkas.is_open()) {
        return false;
    }

    for (int i = 0; i < jumlah; i++) {
        berkas << daftar[i].tanggal << '|'
               << daftar[i].jenis << '|'
               << daftar[i].jumlah << '|'
               << daftar[i].keterangan << '\n';
    }

    berkas.close();
    return true;
}