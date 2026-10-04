#include <iostream>
#include <string>
using namespace std;

int main() {
    bool cek = false;
    string pilihan, pilih_menu, Nama_anggota, Member;

    //Judul
    string judul_sistem = "       SISTEM KASIR TEKNOGYM FITNESS       ";
    int panjang_judul = judul_sistem.length();

    //Perulanggan
    while (cek != true){
        cout << string(panjang_judul, '=') << endl;
        cout << judul_sistem << endl;
        cout << string(panjang_judul, '=') << endl;

        // Katalog Pilihan
        cout << "1. Transaksi Baru" << endl;
        cout << "2. Keluar" << endl;

        cout << "Pilih Menu (1-2)             : ";
        cin >> pilih_menu;

        cin.ignore();

        //Transaksi Baru
        if (pilih_menu == "1") {

            // Data Diri
            cout << "\nMasukkan Nama Anggota        : ";
            getline(cin, Nama_anggota);
            cout << "Apakah Anggota Member (Y/T)  : ";
            getline(cin, Member);

            if (Member != "Y" && Member != "T") {
                cout << " " << "\n\n" << endl;
                cout << string(panjang_judul, '-') << endl;
                cout << "Masukkan Sesuai Perintah (Y/T)" << endl;
                cout << string(panjang_judul, '-') << endl;
                cout << " " << endl;
                cout << string(panjang_judul, '=') << endl;
                break;
            }

            //Input Barang
            string nama_item, tambah_item, tambahan;
            int indeks = 1, harga_satuan = 0, jumlah_beli;
            string barang[5] = {};
            char kategori_barang;
            int harga[5] = {};
            int jumlah[5] = {};
            int total[5] = {};
            char kategori[5] = {};

            cout << "\n --- INPUT ITEM BELANJA (MAKS. 5 ITEM) --- " << endl;

            for (int i = 0; i < 5; i++) {
                cout << "[Item ke-" << (i + 1) << "]" << endl;
                cout << "Nama Item                    : ";
                getline(cin, nama_item);
                cout << "Kategori(A/B/C)              : ";
                cin >> kategori_barang;
                kategori[i] = kategori_barang;

                cout << "Harga Satuan                 : ";
                cin >> harga_satuan;
                harga[i] = harga_satuan;
                
                cout<< "Jumlah Beli                  : ";
                cin >> jumlah_beli;
                jumlah[i] = jumlah_beli;
                cout << " " << endl;

                barang[i] = nama_item;

                int total_harga = harga_satuan * jumlah_beli;
                total[i] = total_harga;

                if (indeks == 5) {
                    break;
                }
                
                cout << "Tambah Item Lagi? (Y/T)      : ";
                cin >> tambah_item;

                if (tambah_item != "Y" && tambah_item != "T") {
                    cout << " " << "\n\n" << endl;
                    cout << string(panjang_judul, '-') << endl;
                    cout << "Masukkan Sesuai Perintah (Y/T)" << endl;
                    cout << string(panjang_judul, '-') << endl;
                    cout << " " << endl;
                    cout << string(panjang_judul, '=') << endl;
                    return 0;
                }
                cout << " " << endl;
                cin.ignore();
                
                if (tambah_item == "Y") {
                    indeks ++;
                } else {
                    break;
                }
            }

            //Perhitungan Harga Barang
            int diskon[5] = {};
            int hitung_diskon, nilai_akhir;
            int diskon_hitung[5] = {};
            for (int p = 0; p < indeks; p++) {

                 switch (kategori[p]) {
                    case 'A': {
                        hitung_diskon = (total[p] * 10) / 100;
                        diskon[p] = hitung_diskon;
                        nilai_akhir = total[p] - hitung_diskon;
                        diskon_hitung[p] = nilai_akhir;
                        break;
                    }

                    case 'B': {
                        hitung_diskon = (total[p] * 5) / 100;
                        diskon[p] = hitung_diskon;
                        nilai_akhir = total[p] - hitung_diskon;
                        diskon_hitung[p] = nilai_akhir;
                        break;
                    }

                    case 'C': {
                        hitung_diskon = (total[p] * 0) / 100;
                        diskon[p] = hitung_diskon;
                        nilai_akhir = total[p] - hitung_diskon;
                        diskon_hitung[p] = nilai_akhir;
                        break;
                    }

                    default: {
                        hitung_diskon = (total[p] * 0) / 100;
                        diskon[p] = hitung_diskon;
                        nilai_akhir = total[p] - hitung_diskon;
                        diskon_hitung[p] = nilai_akhir;
                        break;
                    }
            }

            }

            cout << string(panjang_judul, '-') << endl;
            cout << "           STRUK PEMBAYARAN       " << endl;
            cout << string(panjang_judul, '-') << endl;

            cout << "Pelanggan                    : " << Nama_anggota << " (Status: " << Member << ")\n" << endl;

            cout << "RINCIAN BELANJA              : " << endl;

            //Daftar Belanjaan
            for (int j = 0; j < indeks; j++) {
                cout << j + 1 << ". ";
                cout << barang[j] <<  " (" << kategori[j] << ")" << endl;

                cout << "   " << jumlah[j] << " x " << "Rp " << harga[j];
                cout << "               = " << "Rp " << total[j] << " (Disc: Rp " << diskon[j] << ")" << endl;
            }

            cout << string(panjang_judul, '-') << endl;

            //Menghitung Total Harga Kotor
            int total_kotor = 0;
            for (int q = 0; q < indeks; q++) {
                total_kotor += total[q];
            }
            cout << "Total Kotor                  : Rp " << total_kotor << endl;

            //Menghitung Total Diskon
            int total_diskon = 0;
            for (int a = 0; a < indeks; a++) {
                total_diskon += diskon[a];
            }
            cout << "Total Diskon                 : Rp " << total_diskon << endl;

            //Perhitungan Diskon Member
            int perhitungan_diskon_member, diskon_member;
            if (Member == "Y") {
                diskon_member = 5;
                perhitungan_diskon_member = (total_kotor * diskon_member) / 100;
            } else {
                diskon_member = 0;
                perhitungan_diskon_member = (total_kotor * 0) / 100;
            }

            cout << "Diskon Member (" << diskon_member << "%)           : Rp " << perhitungan_diskon_member << endl;

            cout << string(panjang_judul, '-') << endl;

            //Ringkasan Harga
            int total_bayar = 0;
            for (int b = 0; b < indeks; b++) {
                total_bayar += diskon_hitung[b];
            }
            int total_akhir = total_bayar - perhitungan_diskon_member;
            cout << "TOTAL BAYAR                  = Rp " << total_akhir << endl;

            cout << string(panjang_judul, '=') << endl;
        
        //Keluar
        } else if (pilih_menu == "2") {
            cek = true;
            cout << " " << "\n" << endl;
            cout << string(panjang_judul, '-') << endl;
            cout << "              PROGRAM KELUAR      " << endl;
            cout << string(panjang_judul, '-') << endl;
            cout << " " << endl;
            cout << string(panjang_judul, '=') << endl;
            break;
            break;
         //Pilihan Tidak Valid
        }else {
            cout << " " << "\n" << endl;
            cout << string(panjang_judul, '-') << endl;
            cout << "       Masukkan Sesuai Aturan (1-2)       " << endl;
            cout << string(panjang_judul, '-') << endl;
            cout << " " << endl;
            cout << string(panjang_judul, '=') << endl;
            break;
        }

    }

    return 0;
}