#include <iostream>
#include <array>
#include <vector>
#include <exception>
#include <iomanip>

using namespace std;

struct siswa
{
    int nomorSiswa;
    array<int, 2> bukuDipinjam;
};


struct buku{
    int id;
    string judul;
    string pengarang;
    string penerbit;
    bool tersedia;
};

void tampilkanMenu(){
    char input;
    cout << "Pilihan menu: " << endl;
    cout << "\t1. Lihat tabel ('T')" << endl;
    cout << "\t2. Lihat pinjaman saya ('S')" << endl;
    cout << "\t3. Pinjam buku ('P')" << endl;
    cout << "\t4. Kembalikan buku ('K')" << endl;
    cout << "\t5. Keluar ('L')" << endl;
    cout << "Your input: ";
}

void tampilkanTabel(vector<buku> daftar){
    cout << setw(2) << right <<  "ID" << " | ";
    cout << setw(6) << left << "JUDUL" << " | ";
    cout << setw(10) << left << "PENGARANG" << " | ";
    cout << setw(9) << left << "PENERBIT" << " | ";
    cout << setw(8) << left << "TERSEDIA" << endl;

    cout << setw(47) << left << setfill('-') << "" << endl;

    for(const auto& x: daftar){
        cout << setw(2) << right << setfill('0') << x.id << " | ";
        cout << setw(6) << left << setfill(' ') << x.judul << " | ";
        cout << setw(10) << left << x.pengarang << " | ";
        cout << setw(9) << left << x.penerbit << " | ";
        cout << setw(8) << left << x.tersedia << endl;
    }
}

vector<siswa> identitas {
    {1, {0, 0}},
    {2, {0, 0}},
    {3, {0, 0}},
    {4, {0, 0}},
    {5, {0, 0}},
    {6, {0, 0}},
    {7, {2, 4}}
};

vector<buku> daftar{
    {1, "judul1", "pengarang1", "penerbit1", true},
    {2, "judul2", "pengarang2", "penerbit2", false},
    {3, "judul3", "pengarang3", "penerbit3", false},
    {4, "judul4", "pengarang4", "penerbit4", false}
};

int main(){
    bool programBerjalan = true;
    char input;
    int pengguna = 6;

    cout << "Selamat datang di perpustakaan sekolah!" << endl;
    while(programBerjalan){
        tampilkanMenu();
        cin >> input;

        try
        {
            if(input != 'T' && input != 'S' && input != 'P' && input != 'K' && input != 'L'){
                throw invalid_argument("Input tidak ada di pilihan menu");
            }

            if(input == 'T'){
                tampilkanTabel(daftar);
            }
            if(input == 'S'){
                cout << "Nomor siswa ";
                cout << setw(3) << right << setfill('0') << identitas.at(pengguna).nomorSiswa;
                cout << " sedang meminjam buku ";
                cout << setw(2) << right << identitas.at(pengguna).bukuDipinjam.at(0) << ", ";
                cout << setw(2) << right << identitas.at(pengguna).bukuDipinjam.at(1) << endl;
            }
            if(input == 'P'){
                int idBukuDipinjam;
                bool notfound = true;
                if(identitas.at(pengguna).bukuDipinjam.at(0) != 0 && identitas.at(pengguna).bukuDipinjam.at(1) != 0) throw out_of_range("Anda sudah meminjam 2 buku, tidak bisa meminjam lagi");
                cout << "Tulis ID buku yang akan dipinjam: ";
                cin >> idBukuDipinjam;
                if(idBukuDipinjam > daftar.size()) throw out_of_range("Mohon maaf buku " + to_string(idBukuDipinjam) + " tidak ada di dalam daftar");
                for(int i = 0; i < daftar.size(); i++){
                    if(idBukuDipinjam == daftar.at(i).id && daftar.at(i).tersedia){
                        daftar.at(i).tersedia = false;
                        notfound = false;
                        if(identitas.at(pengguna).bukuDipinjam.at(0) == 0){
                            identitas.at(pengguna).bukuDipinjam.at(0) = idBukuDipinjam;
                        }
                        notfound = false;
                        if(identitas.at(pengguna).bukuDipinjam.at(1) == 0){
                            identitas.at(pengguna).bukuDipinjam.at(1) = idBukuDipinjam;
                        }
                        cout << "Siswa " << setw(3) << right << setfill('0') << identitas.at(pengguna).nomorSiswa;
                        cout << " berhasil meminjam buku " << setw(2) << right << idBukuDipinjam << endl;
                    }
                }
                if(notfound) throw invalid_argument("Mohon maaf buku sedang dipinjam.");
            }
            if(input == 'K'){
                int idKembali;
                cout << "Tulis ID buku yang akan dikembalikan: ";
                cin >> idKembali;
                    if(identitas.at(pengguna).bukuDipinjam.at(0) == idKembali){
                        cout << "Siswa " << identitas.at(pengguna).nomorSiswa << " berhasil mengembalikan buku " << setw(2) << setfill('0') << right << identitas.at(pengguna).bukuDipinjam.at(0) << endl; 
                        identitas.at(pengguna).bukuDipinjam.at(0) = 0;
                        daftar.at(idKembali - 1).tersedia = true;
                    }
                    if(identitas.at(pengguna).bukuDipinjam.at(1) == idKembali) {
                        cout << "Siswa " << identitas.at(pengguna).nomorSiswa << " berhasil mengembalikan buku " << setw(2) << setfill('0') << right << identitas.at(pengguna).bukuDipinjam.at(1) << endl;
                        identitas.at(pengguna).bukuDipinjam.at(1) = 0;
                        daftar.at(idKembali - 1).tersedia = true;
                    }
                
            }
            if(input == 'L'){
                cout << "Program ditutup" << endl << endl <<"Terima kasih";
                programBerjalan = false;
            }
        }
        catch(const std::exception& e)
        {
            std::cerr << e.what() << '\n';
        }
    }
}