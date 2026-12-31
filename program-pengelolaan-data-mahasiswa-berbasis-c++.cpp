#include <iostream>   // Library untuk input/output (cin, cout)
#include <string>     // Library untuk tipe data string
#include <iomanip>    // Library untuk manipulasi format output
#include <vector>     // Library untuk array dinamis (vector)

using namespace std;

// ============================================================
// BAGIAN 1: KONSTANTA GLOBAL
// ============================================================
const size_t MAX_MAHASISWA = 100;  // Kapasitas maksimum data mahasiswa

// ============================================================
// BAGIAN 2: CLASS & OBJECT - PEWARISAN SIFAT (INHERITANCE)
// ============================================================

// --- CLASS INDUK (PARENT CLASS): Orang ---
// Class ini menjadi dasar (base class) bagi class Mahasiswa
class Orang {
protected:
    // Properti yang dapat diakses oleh class turunan
    string nama;     // Tipe data string untuk nama
    int umur;        // Tipe data integer untuk umur

public:
    // Constructor default
    Orang() {
        nama = "";
        umur = 0;
    }

    // Constructor berparameter
    Orang(string n, int u) {
        nama = n;
        umur = u;
    }

    // Method untuk menampilkan informasi dasar
    void tampilkanInfoDasar() {
        cout << "Nama : " << nama << endl;
        cout << "Umur : " << umur << " tahun" << endl;
    }

    // Getter & Setter
    string getNama() { return nama; }
    void setNama(string n) { nama = n; }
    int getUmur() { return umur; }
    void setUmur(int u) { umur = u; }

    // Destructor virtual (praktik baik untuk pewarisan)
    virtual ~Orang() {}
};

// --- CLASS TURUNAN (CHILD CLASS): Mahasiswa ---
// Class Mahasiswa mewarisi sifat dari class Orang (Inheritance)
class Mahasiswa : public Orang {
private:
    string nim;        // Nomor Induk Mahasiswa (string)
    string jurusan;    // Jurusan mahasiswa (string)
    float ipk;         // Indeks Prestasi Kumulatif (float)

public:
    // Constructor default
    Mahasiswa() : Orang() {
        nim = "";
        jurusan = "";
        ipk = 0.0f;
    }

    // Constructor berparameter (memanggil constructor class induk)
    Mahasiswa(string n, int u, string nm, string j, float i)
        : Orang(n, u) {
        nim = nm;
        jurusan = j;
        ipk = i;
    }

    // Method untuk menampilkan data lengkap mahasiswa
    void tampilkanData() {
        cout << left << setw(12) << nim
             << setw(20) << nama
             << setw(8)  << umur
             << setw(20) << jurusan
             << setw(8)  << fixed << setprecision(2) << ipk
             << endl;
    }

    // Getter
    string getNim() { return nim; }
    string getJurusan() { return jurusan; }
    float getIpk() { return ipk; }

    // Setter
    void setNim(string nm) { nim = nm; }
    void setJurusan(string j) { jurusan = j; }
    void setIpk(float i) { ipk = i; }
};

// ============================================================
// BAGIAN 3: FUNCTION (FUNGSI) & MANAJEMEN DATA
// ============================================================

// Fungsi untuk menampilkan header tabel
void tampilkanHeader() {
    cout << "\n==========================================================" << endl;
    cout << "                   DATA MAHASISWA" << endl;
    cout << "==========================================================" << endl;
    cout << left << setw(12) << "NIM"
         << setw(20) << "NAMA"
         << setw(8)  << "UMUR"
         << setw(20) << "JURUSAN"
         << setw(8)  << "IPK" << endl;
    cout << "----------------------------------------------------------" << endl;
}

// Fungsi untuk menambahkan data mahasiswa ke dalam array
// Menggunakan ARRAY (vector) sebagai parameter
void tambahMahasiswa(vector<Mahasiswa>& daftar) {
    // Cek apakah kapasitas masih cukup
    if (daftar.size() >= MAX_MAHASISWA) {
        cout << "[!] Data mahasiswa sudah penuh!" << endl;
        return;
    }

    string nama, nim, jurusan;
    int umur;
    float ipk;

    cout << "\n--- TAMBAH DATA MAHASISWA ---" << endl;
    cout << "Masukkan NIM     : ";
    cin >> nim;
    cout << "Masukkan Nama    : ";
    cin.ignore();                // Membersihkan buffer newline
    getline(cin, nama);
    cout << "Masukkan Umur    : ";
    cin >> umur;
    cout << "Masukkan Jurusan : ";
    cin.ignore();
    getline(cin, jurusan);
    cout << "Masukkan IPK     : ";
    cin >> ipk;

    // Membuat object Mahasiswa baru dan memasukkannya ke vector
    Mahasiswa mhs(nama, umur, nim, jurusan, ipk);
    daftar.push_back(mhs);

    cout << "[v] Data mahasiswa berhasil ditambahkan!" << endl;
}

// Fungsi untuk menampilkan semua data mahasiswa
void tampilkanSemuaMahasiswa(vector<Mahasiswa>& daftar) {
    tampilkanHeader();

    // PERCABANGAN: cek apakah data kosong
    if (daftar.empty()) {
        cout << "    (Belum ada data mahasiswa)" << endl;
    } else {
        // PENGULANGAN: iterasi seluruh data dalam array/vector
        for (size_t i = 0; i < daftar.size(); i++) {
            daftar[i].tampilkanData();
        }
    }
    cout << "----------------------------------------------------------" << endl;
    cout << "Total Mahasiswa: " << daftar.size() << endl;
}

// Fungsi untuk mencari mahasiswa berdasarkan NIM (Linear Search)
int cariMahasiswa(vector<Mahasiswa>& daftar, string nimCari) {
    // PENGULANGAN untuk mencari
    for (size_t i = 0; i < daftar.size(); i++) {
        // PERCABANGAN: jika NIM cocok
        if (daftar[i].getNim() == nimCari) {
            return i;  // Mengembalikan indeks jika ditemukan
        }
    }
    return -1;  // -1 menandakan tidak ditemukan
}

// Fungsi untuk mengubah data mahasiswa
void ubahMahasiswa(vector<Mahasiswa>& daftar) {
    string nimCari;
    cout << "\n--- UBAH DATA MAHASISWA ---" << endl;
    cout << "Masukkan NIM yang akan diubah: ";
    cin >> nimCari;

    int index = cariMahasiswa(daftar, nimCari);

    // PERCABANGAN: cek hasil pencarian
    if (index == -1) {
        cout << "[!] Mahasiswa dengan NIM " << nimCari << " tidak ditemukan!" << endl;
    } else {
        string nama, jurusan;
        int umur;
        float ipk;

        cout << "Data ditemukan. Masukkan data baru:" << endl;
        cout << "Nama baru    : ";
        cin.ignore();
        getline(cin, nama);
        cout << "Umur baru    : ";
        cin >> umur;
        cout << "Jurusan baru : ";
        cin.ignore();
        getline(cin, jurusan);
        cout << "IPK baru     : ";
        cin >> ipk;

        // Mengubah data menggunakan setter
        daftar[index].setNama(nama);
        daftar[index].setUmur(umur);
        daftar[index].setJurusan(jurusan);
        daftar[index].setIpk(ipk);

        cout << "[v] Data mahasiswa berhasil diubah!" << endl;
    }
}

// Fungsi untuk menghapus data mahasiswa
void hapusMahasiswa(vector<Mahasiswa>& daftar) {
    string nimCari;
    cout << "\n--- HAPUS DATA MAHASISWA ---" << endl;
    cout << "Masukkan NIM yang akan dihapus: ";
    cin >> nimCari;

    int index = cariMahasiswa(daftar, nimCari);

    if (index == -1) {
        cout << "[!] Mahasiswa dengan NIM " << nimCari << " tidak ditemukan!" << endl;
    } else {
        // Menghapus elemen pada indeks tertentu
        daftar.erase(daftar.begin() + index);
        cout << "[v] Data mahasiswa berhasil dihapus!" << endl;
    }
}

// Fungsi untuk menampilkan statistik data (menggunakan OPERATOR aritmatika)
void tampilkanStatistik(vector<Mahasiswa>& daftar) {
    cout << "\n--- STATISTIK DATA MAHASISWA ---" << endl;

    if (daftar.empty()) {
        cout << "Belum ada data untuk dihitung." << endl;
        return;
    }

    float totalIpk = 0.0f;
    float ipkTertinggi = daftar[0].getIpk();
    float ipkTerendah  = daftar[0].getIpk();

    // PENGULANGAN untuk menghitung statistik
    for (size_t i = 0; i < daftar.size(); i++) {
        totalIpk = totalIpk + daftar[i].getIpk();  // OPERATOR +

        if (daftar[i].getIpk() > ipkTertinggi) {   // OPERATOR >
            ipkTertinggi = daftar[i].getIpk();
        }
        if (daftar[i].getIpk() < ipkTerendah) {    // OPERATOR <
            ipkTerendah = daftar[i].getIpk();
        }
    }

    float rataRata = totalIpk / daftar.size();     // OPERATOR /

    cout << "Jumlah Mahasiswa : " << daftar.size() << endl;
    cout << "IPK Tertinggi    : " << fixed << setprecision(2) << ipkTertinggi << endl;
    cout << "IPK Terendah     : " << fixed << setprecision(2) << ipkTerendah << endl;
    cout << "IPK Rata-rata    : " << fixed << setprecision(2) << rataRata << endl;
}

// ============================================================
// BAGIAN 4: FUNGSI UTAMA (MAIN)
// ============================================================
int main() {
    // ARRAY (vector) untuk menyimpan data mahasiswa
    vector<Mahasiswa> daftarMahasiswa;

    int pilihan;  // Variabel untuk menyimpan pilihan menu

    // PENGULANGAN: do-while untuk menu utama
    do {
        cout << "\n============================================" << endl;
        cout << "   SISTEM PENGELOLAAN DATA MAHASISWA" << endl;
        cout << "============================================" << endl;
        cout << " 1. Tambah Data Mahasiswa" << endl;
        cout << " 2. Tampilkan Semua Data" << endl;
        cout << " 3. Cari Data Mahasiswa" << endl;
        cout << " 4. Ubah Data Mahasiswa" << endl;
        cout << " 5. Hapus Data Mahasiswa" << endl;
        cout << " 6. Tampilkan Statistik" << endl;
        cout << " 0. Keluar" << endl;
        cout << "--------------------------------------------" << endl;
        cout << "Pilih menu [0-6]: ";
        cin >> pilihan;

        // PERCABANGAN: switch-case untuk memproses pilihan
        switch (pilihan) {
            case 1:
                tambahMahasiswa(daftarMahasiswa);
                break;

            case 2:
                tampilkanSemuaMahasiswa(daftarMahasiswa);
                break;

            case 3: {
                string nimCari;
                cout << "\n--- CARI DATA MAHASISWA ---" << endl;
                cout << "Masukkan NIM yang dicari: ";
                cin >> nimCari;

                int index = cariMahasiswa(daftarMahasiswa, nimCari);

                if (index == -1) {
                    cout << "[!] Mahasiswa dengan NIM " << nimCari << " tidak ditemukan!" << endl;
                } else {
                    cout << "[v] Data ditemukan pada indeks " << index << ":" << endl;
                    tampilkanHeader();
                    daftarMahasiswa[index].tampilkanData();
                }
                break;
            }

            case 4:
                ubahMahasiswa(daftarMahasiswa);
                break;

            case 5:
                hapusMahasiswa(daftarMahasiswa);
                break;

            case 6:
                tampilkanStatistik(daftarMahasiswa);
                break;

            case 0:
                cout << "\nTerima kasih telah menggunakan program ini!" << endl;
                break;

            default:
                cout << "[!] Pilihan tidak valid! Silakan pilih 0-6." << endl;
                break;
        }

    } while (pilihan != 0);  // OPERATOR != (tidak sama dengan)

    return 0;
}