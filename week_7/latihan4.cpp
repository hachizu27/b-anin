#include <bits/stdc++.h>
using namespace std;

// ============================================================================
// STRUKTUR DATA
// ============================================================================
// Membungkus seluruh atribut milik satu pendaftar agar mudah diurutkan bersamaan
struct Kandidat {
    string nim;
    int teori;
    int praktik;
    double skor;
};

// ============================================================================
// FUNGSI KOMPARATOR (ATURAN PENGURUTAN)
// ============================================================================
// Mengatur prioritas urutan 2 objek Kandidat (a dan b) untuk std::sort.
// Mengembalikan 'true' jika kandidat 'a' harus berada di posisi lebih atas dari 'b'.
bool bandingkan(const Kandidat& a, const Kandidat& b) {
    // Kriteria 1: Skor akhir tertinggi berada di atas (descending).
    // Menggunakan abs(a.skor - b.skor) > 1e-9 untuk menghindari error presisi koma pada tipe double.
    if (abs(a.skor - b.skor) > 1e-9) {
        return a.skor > b.skor;
    }
    
    // Kriteria 2: Jika skor sama, nilai praktik tertinggi berada di atas (descending).
    if (a.praktik != b.praktik) {
        return a.praktik > b.praktik;
    }
    
    // Kriteria 3: Jika nilai praktik juga sama, NIM terkecil secara abjad di atas (ascending).
    return a.nim < b.nim;
}

// ============================================================================
// ALUR KERJA UTAMA (MAIN)
// ============================================================================
int main() {
    // Mempercepat proses pembacaan input dan pencetakan output di HackerRank
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Langkah 1: Baca total pendaftar (N)
    int n;
    if (!(cin >> n)) return 0;

    // Wadah khusus menampung kandidat yang memenuhi syarat kelulusan saja
    vector<Kandidat> lolos;

    // Langkah 2: Loop membaca N data pendaftar dan melakukan filtering langsung
    for (int i = 0; i < n; i++) {
        string nim, status;
        int teori, praktik;
        cin >> nim >> teori >> praktik >> status;

        // Syarat wajib lolos: status wawancara "LULUS" DAN nilai praktik minimal 75
        if (status == "LULUS" && praktik >= 75) {
            double skorAkhir = (0.4 * teori) + (0.6 * praktik);
            // Masukkan kandidat lolos ke dalam vector
            lolos.push_back({nim, teori, praktik, skorAkhir});
        }
    }

    // Langkah 3: Urutkan vector 'lolos' menggunakan aturan pada fungsi bandingkan()
    sort(lolos.begin(), lolos.end(), bandingkan);

    // Langkah 4: Cetak jumlah yang lolos dan rincian peringkatnya
    cout << "LOLOS " << lolos.size() << "\n";
    for (int i = 0; i < (int)lolos.size(); i++) {
        // fixed << setprecision(1) memaksa skor dicetak tepat 1 angka di belakang koma (misal: 86.0)
        cout << lolos[i].nim << " " << fixed << setprecision(1) << lolos[i].skor << "\n";
    }

    return 0;
}