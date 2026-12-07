#include <iostream>
#include <string>
using namespace std;

// Fungsi menu utama
int menuUtama() {
    int pilihan;

    cout << endl;
    cout << "==================================" << endl;
    cout << "       PROGRAM PEMESANAN BUS      " << endl;
    cout << "==================================" << endl;
    cout << "1. Pesan Tiket" << endl;
    cout << "2. Daftar Pemesanan" << endl;
    cout << "3. Rekap Transaksi" << endl;
    cout << "4. Keluar" << endl;
    cout << "==================================" << endl;
    cout << "Pilih menu : ";
    cin >> pilihan;

    return pilihan;
}

// Fungsi menampilkan daftar tiket
int menuTiket() {
    cout << endl;
    cout << "========== DAFTAR TIKET ==========" << endl;
    cout << "1. Malang - Surabaya" << endl;
    cout << "   Harga : Rp 35000" << endl;
    cout << "2. Malang - Pasuruan" << endl;
    cout << "   Harga : Rp 20000" << endl;
    cout << "3. Malang - Jombang" << endl;
    cout << "   Harga : Rp 25000" << endl;
    cout << "==================================" << endl;

    return 0;
}

// Fungsi menentukan harga berdasarkan umur
int hargaUmur(int harga, int umur) {
    if (umur < 5 || umur > 50) {
        return harga / 2;
    } else {
        return harga;
    }
}

// Fungsi menghitung total harga tiket
int hitungTotal(int harga, int umur) {
    return hargaUmur(harga, umur);
}

// Fungsi menghitung diskon 1%
int hitungDiskon(int total) {
    if (total >= 100000) {
        return total / 100;
    } else {
        return 0;
    }
}

int main() {
    const int MAKS = 100;

    int pilihan, tujuan, jumlah;
    int harga, total, diskon, bayar;
    int jumlahTransaksi = 0;
    int totalPendapatan = 0;

    string daftarTujuan[3] = {
        "Malang - Surabaya",
        "Malang - Pasuruan",
        "Malang - Jombang"
    };

    int daftarHarga[3] = {
        35000, 20000, 25000
    };

    // Array riwayat pemesanan
    string riwayatNama[MAKS][MAKS];
    int riwayatUmur[MAKS][MAKS];
    int riwayatTujuan[MAKS];
    int riwayatJumlah[MAKS];
    int riwayatTotal[MAKS];
    int riwayatDiskon[MAKS];
    int riwayatBayar[MAKS];

    // Menu utama
    do {
        pilihan = menuUtama();

        // Pilihan 1: Pesan tiket
        if (pilihan == 1) {

            if (jumlahTransaksi >= MAKS) {
                cout << "Batas transaksi tercapai!" << endl;
            } else {

                menuTiket();

                cout << "Pilih tujuan (1-3) : ";
                cin >> tujuan;

                if (tujuan < 1 || tujuan > 3) {
                    cout << "Tujuan tidak tersedia!" << endl;
                } else {

                    cout << "Jumlah penumpang : ";
                    cin >> jumlah;

                    if (jumlah <= 0 || jumlah > MAKS) {
                        cout << "Jumlah penumpang tidak valid!" << endl;
                    } else {

                        harga = daftarHarga[tujuan - 1];
                        total = 0;

                        // Memasukkan data setiap penumpang
                        for (int i = 0; i < jumlah; i++) {

                            cout << endl;
                            cout << "Penumpang ke-" << i + 1 << endl;

                            cout << "Nama penumpang : ";
                            cin.ignore();
                            getline(cin, riwayatNama[jumlahTransaksi][i]);

                            cout << "Umur penumpang : ";
                            cin >> riwayatUmur[jumlahTransaksi][i];

                            if (riwayatUmur[jumlahTransaksi][i] < 0) {
                                cout << "Umur tidak valid!" << endl;
                                jumlah = 0;
                                break;
                            }

                            total += hitungTotal(
                                harga,
                                riwayatUmur[jumlahTransaksi][i]
                            );
                        }

                        if (jumlah > 0) {

                            diskon = hitungDiskon(total);
                            bayar = total - diskon;

                            // Menyimpan transaksi
                            riwayatTujuan[jumlahTransaksi] = tujuan - 1;
                            riwayatJumlah[jumlahTransaksi] = jumlah;
                            riwayatTotal[jumlahTransaksi] = total;
                            riwayatDiskon[jumlahTransaksi] = diskon;
                            riwayatBayar[jumlahTransaksi] = bayar;

                            jumlahTransaksi++;
                            totalPendapatan += bayar;

                            // Menampilkan struk
                            cout << endl;
                            cout << "========== STRUK TIKET ==========" << endl;
                            cout << "Tujuan : " << daftarTujuan[tujuan - 1] << endl;

                            for (int i = 0; i < jumlah; i++) {
                                cout << endl;
                                cout << "Penumpang ke-" << i + 1 << endl;
                                cout << "Nama : " << riwayatNama[jumlahTransaksi - 1][i] << endl;
                                cout << "Umur : " << riwayatUmur[jumlahTransaksi - 1][i] << " tahun" << endl;

                                cout << "Harga tiket : Rp "
                                     << hargaUmur(harga, riwayatUmur[jumlahTransaksi - 1][i])
                                     << endl;
                            }

                            cout << "----------------------------------" << endl;
                            cout << "Total pembelian : Rp " << total << endl;
                            cout << "Diskon 1%       : Rp " << diskon << endl;
                            cout << "Total bayar     : Rp " << bayar << endl;
                            cout << "==================================" << endl;
                        }
                    }
                }
            }
        }

        // Pilihan 2: Daftar pemesanan
        else if (pilihan == 2) {

            cout << endl;
            cout << "========= DAFTAR PEMESANAN =========" << endl;

            if (jumlahTransaksi == 0) {
                cout << "Belum ada pemesanan!" << endl;
            }

            for (int i = 0; i < jumlahTransaksi; i++) {

                cout << endl;
                cout << "Pemesanan ke-" << i + 1 << endl;
                cout << "Tujuan : " << daftarTujuan[riwayatTujuan[i]] << endl;

                for (int j = 0; j < riwayatJumlah[i]; j++) {
                    cout << "Nama : " << riwayatNama[i][j] << endl;
                    cout << "Umur : " << riwayatUmur[i][j] << " tahun" << endl;
                }

                cout << "Jumlah penumpang : " << riwayatJumlah[i] << endl;
                cout << "Total pembelian  : Rp " << riwayatTotal[i] << endl;
                cout << "Diskon           : Rp " << riwayatDiskon[i] << endl;
                cout << "Total pembayaran : Rp " << riwayatBayar[i] << endl;
                cout << "------------------------------------" << endl;
            }
        }

        // Pilihan 3: Rekap transaksi
        else if (pilihan == 3) {

            cout << endl;
            cout << "========= REKAP TRANSAKSI =========" << endl;
            cout << "Jumlah transaksi : " << jumlahTransaksi << endl;
            cout << "Total pendapatan : Rp " << totalPendapatan << endl;
            cout << "===================================" << endl;
        }

        // Pilihan 4: Keluar
        else if (pilihan == 4) {
            cout << endl;
            cout << "Terima kasih telah memesan tiket!" << endl;
        }

        else {
            cout << "Pilihan tidak tersedia!" << endl;
        }

    } while (pilihan != 4);

    return 0;
}
