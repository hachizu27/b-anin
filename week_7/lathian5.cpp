#include <bits/stdc++.h>
using namespace std;

// ============================================================================
// STRUKTUR DATA
// ============================================================================
struct Alat {
    string id;
    int stok;
    vector<string> antrean; // Menyimpan daftar NIM pengantre secara FIFO (depan ke belakang)
};

struct Praktikan {
    string nim;
    string nama;
    vector<string> pinjaman; // Menyimpan daftar ID alat yang sedang dipinjam (maksimal 2 item)
};

// ============================================================================
// FUNGSI PENCARIAN (HELPER FUNCTIONS)
// ============================================================================
// Mencari posisi indeks alat di dalam vector daftarAlat berdasarkan idAlat.
// Menggunakan 'const &' agar hemat memori dan tidak mengubah data asli.
// Return: indeks (0 .. size-1) jika ditemukan, atau -1 jika tidak ditemukan.
int cariAlat(const vector<Alat>& daftarAlat, const string& idAlat) {
    for (int i = 0; i < (int)daftarAlat.size(); i++) {
        if (daftarAlat[i].id == idAlat) return i;
    }
    return -1;
}

// Mencari posisi indeks praktikan di dalam vector daftarMhs berdasarkan NIM.
// Return: indeks (0 .. size-1) jika ditemukan, atau -1 jika tidak ditemukan.
int cariPraktikan(const vector<Praktikan>& daftarMhs, const string& nim) {
    for (int i = 0; i < (int)daftarMhs.size(); i++) {
        if (daftarMhs[i].nim == nim) return i;
    }
    return -1;
}

// ============================================================================
// FUNGSI TRANSAKSI 1: PEMINJAMAN ALAT (PINJAM)
// ============================================================================
// Menggunakan referensi '&' pada daftarAlat dan daftarMhs agar perubahan stok,
// antrean, dan daftar pinjaman tersimpan permanen ke variabel milik main().
void prosesPinjam(vector<Alat>& daftarAlat, vector<Praktikan>& daftarMhs) {
    string nim, idAlat;
    cin >> nim >> idAlat;

    // Langkah 1: Cari lokasi indeks praktikan dan alat
    int idxMhs = cariPraktikan(daftarMhs, nim);
    int idxAlat = cariAlat(daftarAlat, idAlat);

    // Langkah 2: Validasi keberadaan data
    if (idxMhs == -1 || idxAlat == -1) {
        cout << "NOT_FOUND\n";
        return; // Hentikan fungsi lebih awal (Early Return)
    }

    // Langkah 3: Validasi kuota maksimal peminjaman (maksimal 2 alat per orang)
    if (daftarMhs[idxMhs].pinjaman.size() >= 2) {
        cout << "FULL_QUOTA\n";
        return;
    }

    // Langkah 4: Validasi anti-duplikat (tidak boleh pinjam 2 unit alat yang sama)
    for (const string& item : daftarMhs[idxMhs].pinjaman) {
        if (item == idAlat) {
            cout << "DUPLICATE\n";
            return;
        }
    }

    // Langkah 5: Eksekusi peminjaman atau masuk daftar tunggu (antrean)
    if (daftarAlat[idxAlat].stok > 0) {
        // Jika stok tersedia: kurangi stok dan catat ID alat ke profil praktikan
        daftarAlat[idxAlat].stok--;
        daftarMhs[idxMhs].pinjaman.push_back(idAlat);
        cout << "BORROWED\n";
    } else {
        // Jika stok habis (0): cek apakah NIM sudah terdaftar di antrean alat ini
        for (const string& nimAntre : daftarAlat[idxAlat].antrean) {
            if (nimAntre == nim) {
                cout << "ALREADY_QUEUED\n";
                return;
            }
        }
        // Tambahkan NIM ke urutan paling belakang antrean
        daftarAlat[idxAlat].antrean.push_back(nim);
        cout << "QUEUED " << daftarAlat[idxAlat].antrean.size() << "\n";
    }
}

// ============================================================================
// FUNGSI TRANSAKSI 2: PENGEMBALIAN & AUTO-ASSIGN ANTREAN (KEMBALI)
// ============================================================================
void prosesKembali(vector<Alat>& daftarAlat, vector<Praktikan>& daftarMhs) {
    string nim, idAlat;
    cin >> nim >> idAlat;

    // Langkah 1: Validasi keberadaan NIM dan ID Alat
    int idxMhs = cariPraktikan(daftarMhs, nim);
    int idxAlat = cariAlat(daftarAlat, idAlat);

    if (idxMhs == -1 || idxAlat == -1) {
        cout << "INVALID_RETURN\n";
        return;
    }

    // Langkah 2: Pastikan praktikan tersebut memang sedang meminjam idAlat ini
    int idxPinjam = -1;
    for (int i = 0; i < (int)daftarMhs[idxMhs].pinjaman.size(); i++) {
        if (daftarMhs[idxMhs].pinjaman[i] == idAlat) {
            idxPinjam = i; // Simpan posisi indeks alat di dalam vector pinjaman user
            break;
        }
    }

    // Jika tidak ditemukan di daftar pinjaman user, tolak pengembalian
    if (idxPinjam == -1) {
        cout << "INVALID_RETURN\n";
        return;
    }

    // Langkah 3: Hapus alat dari daftar pinjaman aktif praktikan
    daftarMhs[idxMhs].pinjaman.erase(daftarMhs[idxMhs].pinjaman.begin() + idxPinjam);

    // Langkah 4: Distribusi otomatis ke antrean terdepan (Auto-Assign)
    bool berhasilAssign = false;
    while (!daftarAlat[idxAlat].antrean.empty()) {
        // Ambil NIM di posisi paling depan (indeks 0)
        string nimTarget = daftarAlat[idxAlat].antrean[0];
        // Keluarkan NIM tersebut dari antrean (pengantre di belakangnya otomatis maju)
        daftarAlat[idxAlat].antrean.erase(daftarAlat[idxAlat].antrean.begin());

        // Cek apakah pengantre terdepan masih memenuhi syarat (kuota pinjaman < 2)
        int idxTarget = cariPraktikan(daftarMhs, nimTarget);
        if (idxTarget != -1 && daftarMhs[idxTarget].pinjaman.size() < 2) {
            // Langsung catat sebagai pinjaman baru milik nimTarget (stok tetap 0)
            daftarMhs[idxTarget].pinjaman.push_back(idAlat);
            cout << "RETURNED_ASSIGN " << nimTarget << "\n";
            berhasilAssign = true;
            break; // Keluar dari while karena alat sudah diserahkan ke 1 orang
        }
        // Jika kuota nimTarget sudah penuh (== 2), loop berlanjut mengecek pengantre berikutnya
    }

    // Langkah 5: Jika antrean kosong atau tidak ada pengantre yang memenuhi syarat,
    // kembalikan stok alat ke rak (+1)
    if (!berhasilAssign) {
        daftarAlat[idxAlat].stok++;
        cout << "RETURNED_STOCK\n";
    }
}

// ============================================================================
// FUNGSI TRANSAKSI 3: CEK STATUS ALAT (STATUS)
// ============================================================================
void prosesStatus(const vector<Alat>& daftarAlat) {
    string idAlat;
    cin >> idAlat;

    int idxAlat = cariAlat(daftarAlat, idAlat);
    if (idxAlat == -1) {
        cout << "NOT_FOUND\n";
        return;
    }

    // Cetak sisa stok dan jumlah pengantre saat ini
    cout << daftarAlat[idxAlat].id 
         << " STOK:" << daftarAlat[idxAlat].stok 
         << " ANTRE:" << daftarAlat[idxAlat].antrean.size() << "\n";
}

// ============================================================================
// ALUR KERJA UTAMA (MAIN)
// ============================================================================
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Tahap 1: Baca jumlah jenis alat (N) dan jumlah praktikan (M)
    int n, m;
    if (!(cin >> n >> m)) return 0;

    // Tahap 2: Inisialisasi data awal alat ke dalam vector
    vector<Alat> daftarAlat(n);
    for (int i = 0; i < n; i++) {
        cin >> daftarAlat[i].id >> daftarAlat[i].stok;
    }

    // Tahap 3: Inisialisasi data awal praktikan ke dalam vector
    vector<Praktikan> daftarMhs(m);
    for (int i = 0; i < m; i++) {
        cin >> daftarMhs[i].nim >> daftarMhs[i].nama;
    }

    // Tahap 4: Baca jumlah transaksi (Q) dan jalankan setiap perintah sesuai kata kuncinya
    int q;
    cin >> q;
    while (q--) {
        string perintah;
        cin >> perintah;

        if (perintah == "PINJAM") {
            prosesPinjam(daftarAlat, daftarMhs);
        } else if (perintah == "KEMBALI") {
            prosesKembali(daftarAlat, daftarMhs);
        } else if (perintah == "STATUS") {
            prosesStatus(daftarAlat);
        }
    }

    return 0;
}