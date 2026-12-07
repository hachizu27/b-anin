#include <bits/stdc++.h>
using namespace std;

// ============================================================================
// 1. STRUKTUR DATA (STRUCT)
// ============================================================================
struct Alat {
    string id;
    int stok;
    queue<string> daftarAntre; // Struktur data FIFO (First-In, First-Out) untuk antrean NIM
};

struct Praktikan {
    string nim;
    string nama;
    vector<string> alatDipinjam; // Menyimpan daftar ID alat yang sedang dipinjam (maksimal 2)
};

// ============================================================================
// 2. FUNGSI PENCARI POSISI (INDEX)
// ============================================================================
int cariPosisiAlat(const vector<Alat>& semuaAlat, const string& idDicari) {
    for (int i = 0; i < (int)semuaAlat.size(); i++) {
        if (semuaAlat[i].id == idDicari) {
            return i;
        }
    }
    return -1;
}

int cariPosisiMhs(const vector<Praktikan>& semuaMhs, const string& nimDicari) {
    for (int i = 0; i < (int)semuaMhs.size(); i++) {
        if (semuaMhs[i].nim == nimDicari) {
            return i;
        }
    }
    return -1;
}

// ============================================================================
// 3. FUNGSI BANTUAN KHUSUS QUEUE
// ============================================================================
// Mengecek apakah nimDicari sudah berada di dalam antrean.
// Parameter 'queue<string> q' dikirim tanpa tanda '&' (pass-by-value),
// sehingga C++ membuat salinan sementara dan antrean asli tetap aman tidak terhapus.
bool sudahAdaDiAntrean(queue<string> q, const string& nimDicari) {
    while (!q.empty()) {
        if (q.front() == nimDicari) {
            return true;
        }
        q.pop(); // Keluarkan elemen paling depan dari salinan sementara
    }
    return false;
}

// Mengambil 1 pengantre terdepan yang kuota pinjamannya masih < 2 saat alat dikembalikan.
// Mengembalikan NIM penerima jika ada yang valid, atau "" jika antrean kosong/tidak memenuhi syarat.
string cariPenerimaDariAntrean(Alat& alat, vector<Praktikan>& semuaMhs) {
    while (!alat.daftarAntre.empty()) {
        // Ambil NIM orang paling depan di antrean
        string nimTerdepan = alat.daftarAntre.front();
        // Keluarkan dia dari antrean asli
        alat.daftarAntre.pop();

        // Cek apakah kuota pinjaman dia masih tersedia (< 2 alat)
        int posMhs = cariPosisiMhs(semuaMhs, nimTerdepan);
        if (posMhs != -1 && semuaMhs[posMhs].alatDipinjam.size() < 2) {
            semuaMhs[posMhs].alatDipinjam.push_back(alat.id);
            return nimTerdepan;
        }
        // Jika kuotanya sudah penuh (== 2), loop otomatis lanjut ke pengantre berikutnya
    }
    return "";
}

// ============================================================================
// 4. FITUR UTAMA 1: PINJAM ALAT
// ============================================================================
void menuPinjam(vector<Alat>& semuaAlat, vector<Praktikan>& semuaMhs) {
    string nim, idAlat;
    cin >> nim >> idAlat;

    int posMhs = cariPosisiMhs(semuaMhs, nim);
    int posAlat = cariPosisiAlat(semuaAlat, idAlat);

    // Validasi 1: NIM dan ID Alat harus terdaftar
    if (posMhs == -1 || posAlat == -1) {
        cout << "NOT_FOUND\n";
        return;
    }

    // Validasi 2: Kuota maksimal 2 alat per praktikan
    if (semuaMhs[posMhs].alatDipinjam.size() >= 2) {
        cout << "FULL_QUOTA\n";
        return;
    }

    // Validasi 3: Tidak boleh meminjam alat yang sama dua kali
    for (int i = 0; i < (int)semuaMhs[posMhs].alatDipinjam.size(); i++) {
        if (semuaMhs[posMhs].alatDipinjam[i] == idAlat) {
            cout << "DUPLICATE\n";
            return;
        }
    }

    // Eksekusi: Jika stok tersedia -> pinjam; jika habis -> masuk queue
    if (semuaAlat[posAlat].stok > 0) {
        semuaAlat[posAlat].stok--;
        semuaMhs[posMhs].alatDipinjam.push_back(idAlat);
        cout << "BORROWED\n";
    } else {
        if (sudahAdaDiAntrean(semuaAlat[posAlat].daftarAntre, nim)) {
            cout << "ALREADY_QUEUED\n";
            return;
        }
        semuaAlat[posAlat].daftarAntre.push(nim); // Masukkan NIM ke belakang antrean
        cout << "QUEUED " << semuaAlat[posAlat].daftarAntre.size() << "\n";
    }
}

// ============================================================================
// 5. FITUR UTAMA 2: KEMBALIKAN ALAT
// ============================================================================
void menuKembali(vector<Alat>& semuaAlat, vector<Praktikan>& semuaMhs) {
    string nim, idAlat;
    cin >> nim >> idAlat;

    int posMhs = cariPosisiMhs(semuaMhs, nim);
    int posAlat = cariPosisiAlat(semuaAlat, idAlat);

    // Validasi 1: NIM dan ID Alat harus terdaftar
    if (posMhs == -1 || posAlat == -1) {
        cout << "INVALID_RETURN\n";
        return;
    }

    // Validasi 2: Pastikan praktikan sedang meminjam alat tersebut
    int posisiDiPinjaman = -1;
    for (int i = 0; i < (int)semuaMhs[posMhs].alatDipinjam.size(); i++) {
        if (semuaMhs[posMhs].alatDipinjam[i] == idAlat) {
            posisiDiPinjaman = i;
            break;
        }
    }

    if (posisiDiPinjaman == -1) {
        cout << "INVALID_RETURN\n";
        return;
    }

    // Hapus alat dari daftar pinjaman praktikan
    semuaMhs[posMhs].alatDipinjam.erase(semuaMhs[posMhs].alatDipinjam.begin() + posisiDiPinjaman);

    // Cek antrean: berikan ke pengantre terdepan jika ada, atau kembalikan ke stok rak
    string penerimaBaru = cariPenerimaDariAntrean(semuaAlat[posAlat], semuaMhs);

    if (penerimaBaru != "") {
        cout << "RETURNED_ASSIGN " << penerimaBaru << "\n";
    } else {
        semuaAlat[posAlat].stok++;
        cout << "RETURNED_STOCK\n";
    }
}

// ============================================================================
// 6. FITUR UTAMA 3: CEK STATUS ALAT
// ============================================================================
void menuStatus(const vector<Alat>& semuaAlat) {
    string idAlat;
    cin >> idAlat;

    int posAlat = cariPosisiAlat(semuaAlat, idAlat);
    if (posAlat == -1) {
        cout << "NOT_FOUND\n";
        return;
    }

    cout << semuaAlat[posAlat].id 
         << " STOK:" << semuaAlat[posAlat].stok 
         << " ANTRE:" << semuaAlat[posAlat].daftarAntre.size() << "\n";
}

// ============================================================================
// 7. PROGRAM UTAMA (MAIN)
// ============================================================================
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<Alat> semuaAlat(n);
    for (int i = 0; i < n; i++) {
        cin >> semuaAlat[i].id >> semuaAlat[i].stok;
    }

    vector<Praktikan> semuaMhs(m);
    for (int i = 0; i < m; i++) {
        cin >> semuaMhs[i].nim >> semuaMhs[i].nama;
    }

    int q;
    cin >> q;
    while (q--) {
        string perintah;
        cin >> perintah;

        if (perintah == "PINJAM") {
            menuPinjam(semuaAlat, semuaMhs);
        } else if (perintah == "KEMBALI") {
            menuKembali(semuaAlat, semuaMhs);
        } else if (perintah == "STATUS") {
            menuStatus(semuaAlat);
        }
    }

    return 0;
}
