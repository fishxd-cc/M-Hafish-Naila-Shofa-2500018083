#include <iostream>
#include <vector>
using namespace std;

class Penyewa {
public:
    string id, nama, jenisPS;
    int lamaSewa;
    int harga, total, diskon, bayar;
    string bonus;
};

int hitungHarga(string jenisPS) {
    if (jenisPS == "PS3")
        return 10000;
    else if (jenisPS == "PS4")
        return 15000;
    else
        return 20000;
}

int hitungDiskon(int total) {
    if (total >= 200000)
        return total * 0.20;
    else if (total >= 100000)
        return total * 0.10;
    else
        return 0;
}

string hitungBonus(int lamaSewa) {
    if (lamaSewa >= 8)
        return "Gratis Mie + Minuman";
    else if (lamaSewa >= 5)
        return "Gratis Minuman";
    else
        return "Tidak Ada";
}

int totalPendapatan(vector<Penyewa> data, int n) {
    if (n == 0)
        return 0;

    return data[n - 1].bayar +
           totalPendapatan(data, n - 1);
}

int totalJam(vector<Penyewa> data, int n) {
    if (n == 0)
        return 0;

    return data[n - 1].lamaSewa +
           totalJam(data, n - 1);
}

int main() {
    vector<Penyewa> data;
    int pilih;

    do {
        cout << "\n=== RENTAL PLAYSTATION ===\n";
        cout << "1. Tambah Data\n";
        cout << "2. Tampilkan Data\n";
        cout << "3. Cari ID\n";
        cout << "4. Biaya Tertinggi\n";
        cout << "5. Biaya Terendah\n";
        cout << "6. Total Pendapatan\n";
        cout << "7. Total Jam Sewa\n";
        cout << "8. Keluar\n";
        cout << "Pilih : ";
        cin >> pilih;

        if (pilih == 1) {
            Penyewa p;

            cout << "ID Penyewa : ";
            cin >> p.id;

            cout << "Nama Penyewa : ";
            cin >> p.nama;

            cout << "Jenis PS (PS3/PS4/PS5) : ";
            cin >> p.jenisPS;

            cout << "Lama Sewa : ";
            cin >> p.lamaSewa;

            p.harga = hitungHarga(p.jenisPS);
            p.total = p.harga * p.lamaSewa;
            p.diskon = hitungDiskon(p.total);
            p.bayar = p.total - p.diskon;
            p.bonus = hitungBonus(p.lamaSewa);

            data.push_back(p);

            cout << "Data berhasil disimpan\n";
        }

        else if (pilih == 2) {
            for (int i = 0; i < data.size(); i++) {
                cout << "\nID : " << data[i].id << endl;
                cout << "Nama : " << data[i].nama << endl;
                cout << "PS : " << data[i].jenisPS << endl;
                cout << "Lama : " << data[i].lamaSewa << endl;
                cout << "Total : " << data[i].total << endl;
                cout << "Diskon : " << data[i].diskon << endl;
                cout << "Bayar : " << data[i].bayar << endl;
                cout << "Bonus : " << data[i].bonus << endl;
            }
        }

        else if (pilih == 3) {
            string cari;
            bool ketemu = false;

            cout << "Masukkan ID : ";
            cin >> cari;

            for (int i = 0; i < data.size(); i++) {
                if (data[i].id == cari) {
                    cout << "Nama : " << data[i].nama << endl;
                    cout << "Total Bayar : " << data[i].bayar << endl;
                    ketemu = true;
                }
            }

            if (!ketemu)
                cout << "Data tidak ditemukan\n";
        }

        else if (pilih == 4) {
            int max = 0;

            for (int i = 1; i < data.size(); i++) {
                if (data[i].bayar > data[max].bayar)
                    max = i;
            }

            cout << "Biaya Tertinggi : "
                 << data[max].nama << " = "
                 << data[max].bayar << endl;
        }

        else if (pilih == 5) {
            int min = 0;

            for (int i = 1; i < data.size(); i++) {
                if (data[i].bayar < data[min].bayar)
                    min = i;
            }

            cout << "Biaya Terendah : "
                 << data[min].nama << " = "
                 << data[min].bayar << endl;
        }

        else if (pilih == 6) {
            cout << "Total Pendapatan : "
                 << totalPendapatan(data, data.size())
                 << endl;
        }

        else if (pilih == 7) {
            cout << "Total Jam Sewa : "
                 << totalJam(data, data.size())
                 << endl;
        }

    } while (pilih != 8);

    return 0;
}
