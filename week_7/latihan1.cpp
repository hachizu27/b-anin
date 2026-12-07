#include <bits/stdc++.h>
using namespace std;

struct Pinjaman {
    string idBuku;
    int hariPinjam;
};

struct buku {
    string idBuku;
    int stock;
    string Judul;
    vector<string> antrean; // Menyimpan NIM yang mengantre buku ini
};

struct mahasewa {
    string id;
    string nama;
    int denda = 0;
    vector<Pinjaman> daftarPinjaman; // Menyimpan buku yang sedang dipinjam mhs ini
};

vector<buku> daftarBuku(int n) {
    vector<buku> daftar(n); // Alokasikan ukuran n
    for (int i = 0; i < n; i++) {
        cin >> daftar[i].idBuku >> daftar[i].stock >> daftar[i].Judul;
    }
    return daftar;
}

vector<mahasewa> dataMahasiswa(int m) {
    vector<mahasewa> daftarMahasewa(m); // Alokasikan ukuran m
    for (int i = 0; i < m; i++) {       // Batas loop pakai m
        cin >> daftarMahasewa[i].id >> daftarMahasewa[i].nama;
    }
    return daftarMahasewa;
}

// Helper untuk mencari indeks mahasiswa (-1 jika tidak ketemu)
int cariMhs(const vector<mahasewa>& dataSiswa, string nim) {
    for (int i = 0; i < (int)dataSiswa.size(); i++) {
        if (dataSiswa[i].id == nim) return i;
    }
    return -1;
}

// Helper untuk mencari indeks buku (-1 jika tidak ketemu)
int cariBuku(const vector<buku>& dataBuku, string idBuku) {
    for (int i = 0; i < (int)dataBuku.size(); i++) {
        if (dataBuku[i].idBuku == idBuku) return i;
    }
    return -1;
}

// Perhatikan tanda '&' dan parameter hariKe
void peminjaman(vector<buku>& dataBuku, vector<mahasewa>& dataSiswa, int hariKe) {
    string nim, idBuku;
    cin >> nim >> idBuku;

    int idxMhs = cariMhs(dataSiswa, nim);
    int idxBuku = cariBuku(dataBuku, idBuku);

    // 1. Cek validitas NIM dan ID Buku
    if (idxMhs == -1 || idxBuku == -1) {
        cout << "DATA_TIDAK_VALID\n";
        return;
    }

    // 2. Cek apakah punya denda
    if (dataSiswa[idxMhs].denda > 0) {
        cout << "GAGAL_DENDA\n";
        return;
    }

    // 3. Cek kuota maksimal 3 buku
    if (dataSiswa[idxMhs].daftarPinjaman.size() >= 3) {
        cout << "GAGAL_KUOTA\n";
        return;
    }

    // 4. Cek duplikat (apakah sedang meminjam buku yang sama)
    for (const auto& p : dataSiswa[idxMhs].daftarPinjaman) {
        if (p.idBuku == idBuku) {
            cout << "GAGAL_DUPLIKAT\n";
            return;
        }
    }

    // 5. Cek stok buku: jika ada -> pinjam, jika habis -> masuk antrean
    if (dataBuku[idxBuku].stock > 0) {
        dataBuku[idxBuku].stock--;
        dataSiswa[idxMhs].daftarPinjaman.push_back({idBuku, hariKe});
        cout << "BERHASIL_PINJAM\n";
    } else {
        // Cek apakah NIM sudah ada di antrean buku ini
        for (const string& nimAntre : dataBuku[idxBuku].antrean) {
            if (nimAntre == nim) {
                cout << "SUDAH_ANTRE\n";
                return;
            }
        }
        dataBuku[idxBuku].antrean.push_back(nim);
        cout << "MASUK_ANTREAN " << dataBuku[idxBuku].antrean.size() << "\n";
    }
}

int main() {
    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<buku> dataBuku = daftarBuku(n);
    vector<mahasewa> dataSiswa = dataMahasiswa(m);

    int q, hariKe = 1;
    cin >> q;
    while (q--) {
        string perintah;
        cin >> perintah;
        if (perintah == "PINJAM") {
            peminjaman(dataBuku, dataSiswa, hariKe);
        }
        // Lanjutkan else if untuk KEMBALI, NEXT_DAY, BAYAR, dan TABEL di sini
    }
    return 0;
}