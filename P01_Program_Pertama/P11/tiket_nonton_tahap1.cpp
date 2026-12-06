// Loket Tiket Nonton - Tahap 1 (kerangka)
#include <iostream>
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

// Stub tingkat 1
void tampilkanDenah(const int nomor[], const bool terisi[], const string pemesan[], int jumlah) {
    cout << "[belum dirinci] tampilkanDenah\n";
}

void pesanTiket(const int nomor[], bool terisi[], string pemesan[], int jumlah) {
    cout << "[belum dirinci] pesanTiket\n";
}

void batalkanTiket(const int nomor[], bool terisi[], string pemesan[], int jumlah) {
    cout << "[belum dirinci] batalkanTiket\n";
}

void cetakRekap(const bool terisi[], int jumlah, int harga) {
    cout << "[belum dirinci] cetakRekap\n";
}

// Stub tingkat 2 (validasi dirinci di Tahap 2)
int bacaBulat(const string& label, int bawah, int atas) {
    cout << "[belum dirinci] bacaBulat\n";
    int n = 0;
    cout << label << ": ";
    cin >> n;
    return n;
}

int cariIndeksKursi(const int nomor[], int jumlah, int target) {
    cout << "[belum dirinci] cariIndeksKursi\n";
    return -1;
}

int hitungPendapatan(const bool terisi[], int jumlah, int harga, int& jmlTerisi) {
    cout << "[belum dirinci] hitungPendapatan\n";
    jmlTerisi = 0;
    return 0;
}