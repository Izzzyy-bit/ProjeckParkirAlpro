#include <iostream>
using namespace std;

int main() {
    // Siapkan array dinamis
    int kapasitas = 2;                  // awalnya cuma muat 2 data dulu
    int jumlah = 0;                    // dan sekarang baru keisi 0 data
    int* riwayat = new int[kapasitas];  // pointer yang nunjuk ke array di memori heap

    char lagi;                          // buat nyimpan jawaban "ada kendaraan lain?"
     string nama;
    // ===== Looping utama: 1 putaran = 1 kendaraan =====
    do {
        // Input data
        int jenis, jamMasuk, jamKeluar, selisihHari;
        char karyawan;
        
        while (true) {
            cout << "\nJenis kendaraan (1 = Motor, 2 = Mobil): ";
            cin >> jenis;

            if (jenis == 1 || jenis == 2) {
                break; // valid, keluar dari loop jenis dan lanjut ke pertanyaan berikutnya
            }

            cout << "Jenis kendaraan tidak valid! Masukkan 1 atau 2." << endl;
        }
        cout << "Jam masuk (0-23): ";
        cin >> jamMasuk;
        cout << "Jam keluar (0-23): ";
        cin >> jamKeluar;
        cout << "Selisih hari: ";        // 0 = keluar di hari yang sama, 1 = besoknya, dst
        cin >> selisihHari;
        cout << "Karyawan mall? (y/n): ";
        cin >> karyawan;

       
        // Hitung durasi
        // +24 terus cari sisa baginya dngn 24 biar parkir yang lewat tengah malam tetap benar
        int durasi = (jamKeluar - jamMasuk + 24) % 24;

        // Durasi = 0?
        if (durasi == 0) {
            durasi = 1; // minimal 1 jam
        }

        int biaya = 0;                  // biaya akhir buat kendaraan ini
        int maks = 0;     
                    // batas biaya paling mahal (diisi sesuai jenis kendaraan)

        // ----- Karyawan mall? -----
        if (karyawan == 'y' || karyawan == 'Y') {
            biaya = 0;                  // karyawan mah gratis
        } else if (karyawan == 'n' || karyawan == 'N') {
            // ----- Jenis kendaraan? -----
            if (jenis == 1) {
                // Motor: jam pertama 3.000, tiap jam berikutnya nambah 2.000, mentok di 20.000
                biaya = 3000 + (durasi - 1) * 2000;
                maks = 20000;
                nama = "Motor";
            } else  {
                // Mobil: jam pertama 5.000, tiap jam berikutnya nambah 3.000, mentok di 30.000
                biaya = 5000 + (durasi - 1) * 3000;
                maks = 30000;
                nama = "Mobil";
            }
            // ----- Selisih hari > 0? -----
            if (selisihHari > 0) {
                // Denda menginap
                int hari = selisihHari + 1;
                biaya = maks * hari;
            } else if (biaya > maks) {
                biaya = maks;
            }
        }else {
            cout << "Data karyawan tidak valid!" << endl;
            continue;                   // langsung ke putaran berikutnya
        }

        // ----- Array penuh? -----
        if (jumlah == kapasitas) {
            int kapasitasBaru = kapasitas * 2;
            int* baru = new int[kapasitasBaru];     // bikin array baru yang 2x lebih besar
            for (int i = 0; i < jumlah; i++) {
                baru[i] = riwayat[i];               // pindahin isi array lama ke yang baru
            }
            delete[] riwayat;                       // array lama dibuang
            riwayat = baru;                        // sekarang pakai array yang baru
            kapasitas = kapasitasBaru;
        }

        // Simpan riwayat
        riwayat[jumlah++] = biaya;      // simpan di urutan ke-jumlah, lalu jumlah nambah 1

        // Tampilkan biaya
        cout << "Biaya parkir: Rp " << biaya << endl;

        cout << "Ada kendaraan lain? (y/n): ";
        cin >> lagi;
    } while (lagi == 'y' || lagi == 'Y');

    // Tampilkan riwayat & total
    int total = 0;
    cout << "\n=== Riwayat Parkir ===" << endl;
    for (int i = 0; i < jumlah; i++) {
        cout << nama << " " << i + 1 << ": Rp " << riwayat[i] << endl;
        total += riwayat[i];            // tambahin semua biaya ke total
    }
    cout << "Total: Rp " << total << endl;

    // Bebaskan memori
    delete[] riwayat;

    return 0;
}
