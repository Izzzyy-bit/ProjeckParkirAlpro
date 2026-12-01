#include <iostream>
#include <string>
using namespace std;

int main() {
    // Siapkan array dinamis
    int kapasitas = 2;                  // awalnya cuma muat 2 data dulu
    int jumlah = 0;                    // dan sekarang baru keisi 0 data
    int *riwayat = new int[kapasitas];       // pointer yang nunjuk ke array di memori heap
    int *riwayatJenis = new int[kapasitas];
    int *riwayatDurasi = new int[kapasitas]; 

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

        int durasiTotal = durasi;
        if (selisihHari > 0)
        {
            durasiTotal = selisihHari * 24 + (jamKeluar - jamMasuk);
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
            int* baru = new int[kapasitasBaru];
            int *baruJenis = new int[kapasitasBaru];
            int *baruDurasi = new int[kapasitasBaru]; // bikin array baru yang 2x lebih besar
            for (int i = 0; i < jumlah; i++) {
                baru[i] = riwayat[i];
                baruJenis[i] = riwayatJenis[i];
                baruDurasi[i] = riwayatDurasi[i];
            }
            delete[] riwayat;
            delete[] riwayatJenis;
            delete[] riwayatDurasi; // array lama dibuang
            riwayat = baru;
            riwayatJenis = baruJenis;              // sekarang pakai array yang baru
            kapasitas = kapasitasBaru;
            riwayatDurasi = baruDurasi;
        }

        // Simpan riwayat
        riwayat[jumlah] = biaya;
        riwayatJenis[jumlah] = jenis;
        riwayatDurasi[jumlah] = durasiTotal; // simpan di urutan ke-jumlah, lalu jumlah nambah 1
        jumlah++;

        // Tampilkan biaya
        cout << "Biaya parkir: Rp " << biaya << endl;
        cout << "Durasi Parkir : " << durasiTotal << " jam" << endl;

        cout << "Ada kendaraan lain? (y/n): ";
        cin >> lagi;
    } while (lagi == 'y' || lagi == 'Y');

    // Tampilkan riwayat & total
    int total = 0;
    cout << "\n=== Riwayat Parkir ===" << endl;
    for (int i = 0; i < jumlah; i++)
    {
        string label = (riwayatJenis[i] == 1) ? "Motor" : "Mobil";
        cout << "Kendaraan " << i + 1 << " " << label
             << ": Rp " << riwayat[i]
             << " durasi parkir " << riwayatDurasi[i] << " jam" << endl;
        total += riwayat[i];
    }
    cout << "Total: Rp " << total << endl;
    // Bebaskan memori
    delete[] riwayat;
    delete[] riwayatJenis;
    delete[] riwayatDurasi;
    return 0;
}
