// Loket Tiket Nonton - Tahap 3 (lengkap)
#include <iostream>
#include <limits>
#include <string>

using namespace std;

const int MAKS_KURSI = 10;
const int HARGA_TIKET = 35000;

// Tingkat 1
void tampilkanDenah(const int nomor[], const bool terisi[], const string pemesan[], int jumlah);
void pesanTiket(const int nomor[], bool terisi[], string pemesan[], int jumlah);
void batalkanTiket(const int nomor[], bool terisi[], string pemesan[], int jumlah);
void cetakRekap(const bool terisi[], int jumlah, int harga);

// Tingkat 2
int bacaBulat(const string& label, int bawah, int atas);
int cariIndeksKursi(const int nomor[], int jumlah, int target);
int hitungPendapatan(const bool terisi[], int jumlah, int harga, int& jmlTerisi);

int main() {
    int nomor_kursi[MAKS_KURSI] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    bool terisi[MAKS_KURSI] = {};
    string nama_pemesan[MAKS_KURSI] = {};
    int jumlah_kursi = 10;

    int pilihan = 0;
    do {
        cout << "\n=== Loket Tiket Nonton ===\n";
        cout << "1. Lihat denah kursi\n";
        cout << "2. Pesan tiket\n";
        cout << "3. Batalkan tiket\n";
        cout << "4. Rekap pendapatan\n";
        cout << "0. Selesai\n";
        pilihan = bacaBulat("Pilihan", 0, 4);

        switch (pilihan) {
            case 1:
                tampilkanDenah(nomor_kursi, terisi, nama_pemesan, jumlah_kursi);
                break;
            case 2:
                pesanTiket(nomor_kursi, terisi, nama_pemesan, jumlah_kursi);
                break;
            case 3:
                batalkanTiket(nomor_kursi, terisi, nama_pemesan, jumlah_kursi);
                break;
            case 4:
                cetakRekap(terisi, jumlah_kursi, HARGA_TIKET);
                break;
            case 0:
                cout << "Loket ditutup. Terima kasih.\n";
                break;
            default:
                cout << "Pilihan tidak valid.\n";
                break;
        }
    } while (pilihan != 0);

    return 0;
}

void tampilkanDenah(const int nomor[], const bool terisi[], const string pemesan[], int jumlah) {
    cout << "\n--- Denah Kursi ---\n";
    for (int i = 0; i < jumlah; i++) {
        cout << "Kursi " << nomor[i] << " : ";
        if (terisi[i]) {
            cout << "Terisi (" << pemesan[i] << ")\n";
        } else {
            cout << "Kosong\n";
        }
    }
}

void pesanTiket(const int nomor[], bool terisi[], string pemesan[], int jumlah) {
    tampilkanDenah(nomor, terisi, pemesan, jumlah);

    int noKursi = bacaBulat("Nomor kursi yang dipesan", nomor[0], nomor[jumlah - 1]);
    int idx = cariIndeksKursi(nomor, jumlah, noKursi);

    if (idx < 0) {
        cout << "Nomor kursi tidak ditemukan.\n";
        return;
    }

    if (terisi[idx]) {
        cout << "Kursi nomor " << nomor[idx] << " sudah terisi atas nama " << pemesan[idx] << ".\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string nama;
    cout << "Nama pemesan: ";
    getline(cin, nama);
    if (nama.empty()) {
        nama = "Pembeli";
    }

    terisi[idx] = true;
    pemesan[idx] = nama;

    cout << "\n--- Bukti Pemesanan ---\n";
    cout << "Kursi nomor : " << nomor[idx] << "\n";
    cout << "Pemesan     : " << pemesan[idx] << "\n";
    cout << "Harga       : Rp" << HARGA_TIKET << "\n";
}

void batalkanTiket(const int nomor[], bool terisi[], string pemesan[], int jumlah) {
    int noKursi = bacaBulat("Nomor kursi yang dibatalkan", nomor[0], nomor[jumlah - 1]);
    int idx = cariIndeksKursi(nomor, jumlah, noKursi);

    if (idx < 0) {
        cout << "Nomor kursi tidak ditemukan.\n";
        return;
    }

    if (!terisi[idx]) {
        cout << "Kursi nomor " << nomor[idx] << " masih kosong.\n";
        return;
    }

    cout << "Pesanan kursi nomor " << nomor[idx] << " atas nama " << pemesan[idx] << " dibatalkan.\n";
    terisi[idx] = false;
    pemesan[idx] = "";
}

void cetakRekap(const bool terisi[], int jumlah, int harga) {
    int jumlahTerisi = 0;
    int totalPendapatan = hitungPendapatan(terisi, jumlah, harga, jumlahTerisi);
    int sisaKosong = jumlah - jumlahTerisi;

    cout << "\n--- Rekap Pendapatan ---\n";
    cout << "Kursi terisi    : " << jumlahTerisi << " dari " << jumlah << "\n";
    cout << "Kursi kosong    : " << sisaKosong << "\n";
    cout << "Total pendapatan: Rp" << totalPendapatan << "\n";
}

int bacaBulat(const string& label, int bawah, int atas) {
    int nilai = 0;
    while (true) {
        cout << label << " (" << bawah << ".." << atas << "): ";
        if (cin >> nilai && nilai >= bawah && nilai <= atas) {
            return nilai;
        }
        cout << "Masukan harus bilangan bulat antara " << bawah << " sampai " << atas << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int cariIndeksKursi(const int nomor[], int jumlah, int target) {
    for (int i = 0; i < jumlah; i++) {
        if (nomor[i] == target) {
            return i;
        }
    }
    return -1;
}

int hitungPendapatan(const bool terisi[], int jumlah, int harga, int& jmlTerisi) {
    jmlTerisi = 0;
    for (int i = 0; i < jumlah; i++) {
        if (terisi[i]) {
            jmlTerisi++;
        }
    }
    return jmlTerisi * harga;
}