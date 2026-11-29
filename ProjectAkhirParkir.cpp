#include <iostream>
using namespace std;

int main() {
    // Siapkan array dinamis
    int kapasitas = 2;
    int jumlah = 0;
    int* riwayat = new int[kapasitas];

    char lagi;
    do {
        // Input data
        int jenis, jamMasuk, jamKeluar, selisihHari;
        char karyawan;

        cout << "\nJenis kendaraan (1 = Motor, 2 = Mobil): ";
        cin >> jenis;
        cout << "Jam masuk (0-23): ";
        cin >> jamMasuk;
        cout << "Jam keluar (0-23): ";
        cin >> jamKeluar;
        cout << "Selisih hari: ";
        cin >> selisihHari;
        cout << "Karyawan mall? (y/n): ";
        cin >> karyawan;

        // Hitung durasi
        int durasi = (jamKeluar - jamMasuk + 24) % 24;
        if (durasi == 0) {
            durasi = 1; // minimal 1 jam
        }

        int biaya = 0;
        int maks = 0;

        if (karyawan == 'y' || karyawan == 'Y') {
            biaya = 0;
        } else {
            if (jenis == 1) {
                biaya = 3000 + (durasi - 1) * 2000;
                maks = 20000;
            } else {
                biaya = 5000 + (durasi - 1) * 3000;
                maks = 30000;
            }

            if (selisihHari > 0) {
                // Denda menginap
                int hari = selisihHari + 1;
                biaya = maks * hari;
            } else if (biaya > maks) {
                biaya = maks;
            }
        }

        // Cek array penuh
        if (jumlah == kapasitas) {
            int kapasitasBaru = kapasitas * 2;
            int* baru = new int[kapasitasBaru];
            for (int i = 0; i < jumlah; i++) {
                baru[i] = riwayat[i];
            }
            delete[] riwayat;
            riwayat = baru;
            kapasitas = kapasitasBaru;
        }

        // Simpan riwayat
        riwayat[jumlah++] = biaya;

        // Tampilkan biaya
        cout << "Biaya parkir: Rp " << biaya << endl;

        cout << "Ada kendaraan lain? (y/n): ";
        cin >> lagi;
    } while (lagi == 'y' || lagi == 'Y');

    // Tampilkan riwayat & total
    int total = 0;
    cout << "\n=== Riwayat Parkir ===" << endl;
    for (int i = 0; i < jumlah; i++) {
        cout << "Kendaraan " << i + 1 << ": Rp " << riwayat[i] << endl;
        total += riwayat[i];
    }
    cout << "Total: Rp " << total << endl;

    // Bebaskan memori
    delete[] riwayat;

    return 0;
}
