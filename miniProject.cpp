#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <cctype>
using namespace std;

const int MAKS_PINJAM = 2;

// struct data buku
struct Buku {
    string noID;
    string judul;
    string pengarang;
    string penerbit;
    bool tersedia;      // true = available, false = dipinjam
};

// Struct data siswa
struct Siswa {
    string nomor;
    vector<string> pinjaman;   // daftar noID buku yang sedang dipinjam
};

// mencari indeks buku berdasarkan ID, -1 jika tidak ditemukan
int cariBuku(const vector<Buku>& daftar, const string& id) {
    for (size_t i = 0; i < daftar.size(); i++) {
        if (daftar[i].noID == id) return (int)i;
    }
    return -1;
}

// mencari indeks buku di daftar pinjaman siswa, -1 jika tidak ada
int cariPinjaman(const Siswa& s, const string& id) {
    for (size_t i = 0; i < s.pinjaman.size(); i++) {
        if (s.pinjaman[i] == id) return (int)i;
    }
    return -1;
}

void tampilkanMenu() {
    cout << "Pilihan menu:\n";
    cout << "    1. Lihat tabel ('T')\n";
    cout << "    2. Lihat pinjaman saya ('S')\n";
    cout << "    3. Pinjam buku ('P')\n";
    cout << "    4. Kembalikan buku ('K')\n";
    cout << "    5. Keluar ('L')\n";
}

void tampilkanTabel(const vector<Buku>& daftar) {
    cout << left << setw(3) << "ID" << " | " << setw(8) << "JUDUL" << " | "
         << setw(12) << "PENGARANG" << " | " << setw(10) << "PENERBIT"
         << " | TERSEDIA\n";
    cout << "-----------------------------------------------\n";
    for (size_t i = 0; i < daftar.size(); i++) {
        cout << left << setw(3) << daftar[i].noID << " | " << setw(8) << daftar[i].judul
             << " | " << setw(12) << daftar[i].pengarang << " | " << setw(10)
             << daftar[i].penerbit << " | " << (daftar[i].tersedia ? 1 : 0) << "\n";
    }
    cout << "\n";
}

void lihatPinjaman(const Siswa& s) {
    if (s.pinjaman.empty()) {
        cout << "Nomor siswa " << s.nomor << " tidak sedang meminjam buku\n";
        return;
    }
    cout << "Nomor siswa " << s.nomor << " sedang meminjam buku ";
    for (size_t i = 0; i < s.pinjaman.size(); i++) {
        if (i > 0) cout << ", ";
        cout << s.pinjaman[i];
    }
    cout << "\n";
}

void pinjamBuku(vector<Buku>& daftar, Siswa& s) {
    // cek kuota dulu sebelum menanyakan ID buku
    if ((int)s.pinjaman.size() >= MAKS_PINJAM) {
        cout << "Anda sudah meminjam " << MAKS_PINJAM << " buku, tidak bisa meminjam lagi\n";
        return;
    }
    string id;
    cout << "Tulis ID buku yang akan dipinjam:\nYour input: ";
    cin >> id;

    int idx = cariBuku(daftar, id);
    if (idx == -1) {
        cout << "Mohon maaf buku " << id << " tidak ada di dalam daftar\n";
    } else if (!daftar[idx].tersedia) {
        cout << "Mohon maaf buku sedang dipinjam.\n";
    } else {
        daftar[idx].tersedia = false;
        s.pinjaman.push_back(id);
        cout << "Siswa " << s.nomor << " telah berhasil meminjam buku " << id << "\n";
    }
}

void kembalikanBuku(vector<Buku>& daftar, Siswa& s) {
    string id;
    cout << "Tulis ID buku yang akan dikembalikan:\nYour input: ";
    cin >> id;

    int idx = cariBuku(daftar, id);
    int pos = cariPinjaman(s, id);
    if (idx == -1) {
        cout << "Mohon maaf buku " << id << " tidak ada di dalam daftar\n";
    } else if (pos == -1) {
        cout << "Buku " << id << " tidak sedang Anda pinjam\n";
    } else {
        daftar[idx].tersedia = true;
        s.pinjaman.erase(s.pinjaman.begin() + pos);
        cout << "Siswa " << s.nomor << " telah berhasil mengembalikan buku " << id << "\n";
    }
}

int main() {
    // data awal buku (sesuai kondisi awal pada skenario)
    vector<Buku> daftar = {
        {"01", "Atomic Habits                        ", "James Clear          ", "Gramedia Pustaka Utama ", true},
        {"02", "Filosofi Teras                       ", "Henry Manampiring    ", "Penerbit Buku Kompas   ", false},
        {"03", "Sebuah Seni untuk Bersikap Bodo Amat ", "Mark Manson          ", "Grasindo               ", false},
        {"04", "The Psychology of Money              ", "Morgan Housel        ", "Penerbit Baca          ", false}
    };

    // Siswa 007 awalnya meminjam buku 02 dan 04
    Siswa siswa;
    siswa.nomor = "007";
    siswa.pinjaman = {"02", "04"};

    cout << "Selamat datang di perpustakaan sekolah!\n";

    bool jalan = true;
    while (jalan) {
        tampilkanMenu();
        cout << "Your input: ";
        string masukan;
        cin >> masukan;
        cout << "\n";

        char pilihan = (masukan.size() == 1) ? (char)toupper((unsigned char)masukan[0]) : '?';

        switch (pilihan) {
            case 'T': tampilkanTabel(daftar); break;
            case 'S': lihatPinjaman(siswa); cout << "\n"; break;
            case 'P': pinjamBuku(daftar, siswa); cout << "\n"; break;
            case 'K': kembalikanBuku(daftar, siswa); cout << "\n"; break;
            case 'L':
                cout << "Program ditutup\n\nTerima kasih\n";
                jalan = false;
                break;
            default:
                cout << "Input tidak ada di pilihan menu\n\n";
        }
        if (!cin) break;   // hentikan jika input habis
    }
    return 0;
}

