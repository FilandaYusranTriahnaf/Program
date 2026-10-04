// Toko TeknoMart
#include <iostream>
#include <string>
using namespace std;

int main () {
    string nama_pelanggan, nama_barang;
    int jumlah_barang, harga_satuan, total_awal, diskon, total_akhir, hitung_diskon;
    char kategori_barang, status_member;
    bool kelayakan_diskon_tambahan;

    // Judul Nota
    string judul_nota = "       SISTEM KASIR TEKNOMART       ";
    int panjang_judul_nota = judul_nota.length();

    cout << " " << endl;
    cout << string(panjang_judul_nota, '=') << endl;
    cout << judul_nota << endl;
    cout << string(panjang_judul_nota, '=') << endl;
    cout << " " << endl;

    //Penginputan
    cout << "Masukkan Nama Pembeli       : ";
    getline(cin, nama_pelanggan);
    cout << "Masukkan Nama Barang        : ";
    getline(cin, nama_barang);
    cout << "Masukkan Kategori (A/B/C)   : ";
    cin >> kategori_barang;
    cout << "Masukkan Jumlah Beli        : ";
    cin >> jumlah_barang;
    cout << "Masukkan Harga Satuan Barang: ";
    cin >> harga_satuan;

    harga_satuan = harga_satuan * jumlah_barang;
    
    cout << "Apakah Member (Y/T)         : ";
    cin >> status_member;
    
    if (status_member == 'Y') {
        kelayakan_diskon_tambahan = true;
    } else {
        kelayakan_diskon_tambahan = false;
    }
    
    // Judul Struk
    string judul_Struk = "       RINGKASAN STRUCK       ";
    
    cout << " " << endl;
    cout << string(panjang_judul_nota, '-') << endl;
    cout << judul_Struk << endl;
    cout << string(panjang_judul_nota, '-') << endl;
    cout << " " << endl;

    cout << "Nama Pembeli                : " << nama_pelanggan << endl;
    cout << "Nama Barang                 : " << nama_barang << " (Kategori " << kategori_barang << ")" << endl;

    // Diskon
    switch (kategori_barang) {
        case 'A': {
        hitung_diskon = (harga_satuan * 10) / 100;
        total_awal = harga_satuan - hitung_diskon;

        cout << "Total sebelum diskon        : Rp " << harga_satuan << endl;
        cout << "Diskon Kategori (10%)       : Rp " << hitung_diskon << endl; 
        break;
        }

        case 'B': {
        hitung_diskon = (harga_satuan * 5) / 100;
        total_awal = harga_satuan - hitung_diskon;

        cout << "Total sebelum diskon        : Rp " << harga_satuan << endl;
        cout << "Diskon Kategori (5%)        : Rp " << hitung_diskon << endl; 
        break;
        }

        case 'C':{
        hitung_diskon = (harga_satuan * 0) / 100;
        total_awal = harga_satuan - hitung_diskon;

        cout << "Total sebelum diskon        : Rp " << harga_satuan << endl;
        cout << "Diskon Kategori (0%)        : Rp " << hitung_diskon << endl; 
        break;
        }

        default:
        hitung_diskon = (harga_satuan * 0) / 100;
        cout << "\"KATEGORI\" tidak valid, diskon = 0";

    }
    

    //Diskon tambahan
    if (kelayakan_diskon_tambahan == true and total_awal > 100000) {
        int perhitungan_member  = (harga_satuan * 5) / 100; 
        total_akhir = harga_satuan - hitung_diskon - perhitungan_member;
        cout << "Diskon member (5%)          : Rp " << perhitungan_member << endl;

        cout << string(panjang_judul_nota, '-') << endl;
        cout << "Total Pembayaran            : Rp " << total_akhir << endl;
    } else {
        total_akhir = harga_satuan - hitung_diskon;
        cout << "Total Pembayaran            : Rp " << total_akhir << endl;
    }

    cout << string(panjang_judul_nota, '=') << endl;


    return 0;
}