#include<bits/stdc++.h>
using namespace std;
char Pilihan;

struct buku
{
    int id;
    string judul;
    string penerbit;;
    int stock;
};


  vector<buku>daftarBuku{

        {

            1,
            "Ragnamok vol 1",
            "Tiran Reza",
            2
        },
        {
            2,
            "Ragnamok vol 2",
            "Tiran Reza",
            2
        },

        {

             3,
            "Ragnamok vol 3",
            "Tiran Reza",
            1
        },
        
        {
             4,
            "Ragnamok vol 4",
            "Tiran Reza",
            0
        }
    };

    vector<buku> daftarPinjam;




int menu(){

    cout<< endl << "Pilihan Menu yang Tersedia"<<endl;
    cout<<"1. Lihat Tabel(T)"<<endl;
    cout<<"2. Lihat pinjaman(S)"<<endl;
    cout<<"3. Pinjam Buku(P)"<< endl;
    cout<<"4. Kembalikan buku(K)"<<endl;
    cout<<"5. Keluar (L)"<<endl;
    cout<<"masukan menu ";

    cin >> Pilihan;

    return Pilihan;

}


void Tabel_Buku(){

  
cout<<"ID \t|  Peenerbit \t| Judul \t | \t stock"<<endl;
cout<<"---------------------------------------------------------"<<endl;

for (int i = 0; i < daftarBuku.size(); i++)
{
    cout<< daftarBuku[i].id<< "\t"<<daftarBuku[i].penerbit<<"\t"<<daftarBuku[i].judul<< "\t"<<"\t" <<daftarBuku[i].stock<< endl; 
}



}

void peminjaman(){

    int idpinjam;
    cout<< "Masukkan id buku yang ingin kamu pinjam";
    cin>>idpinjam;

    bool ketemu=false;

   if (daftarPinjam.size() >= 2) {
    cout << "Kamu sudah meminjam 2 buku tidak boleh meminjam lagi" << endl;
    return;
}

    for (int i = 0; i < daftarBuku.size(); i++)
    {
    

       
            if (idpinjam ==daftarBuku[i].id){
                ketemu=true;

                if(daftarBuku[i].stock>0){

                    cout<<"kamu meminjam buku "<< daftarBuku[i].judul<<endl;
                    daftarBuku[i].stock--;
                    daftarPinjam.push_back(daftarBuku[i]);
                }

                else{
                    cout<<"stock habis";
                }
                
            }

            
            
            
        }
       if (!ketemu) {
        cout << "Nomor Id tidak di temukan" << endl;
    }

}

void daftarPinjamBuku() {

    cout<<"Brian sedang meminjam buku dengan id ";
    for (int i = 0; i < daftarPinjam.size(); i++)
    {
        cout<< daftarPinjam[i].id<<", ";
    }
    
}

void pengembalianBuku(){

cout<< "masukan ID yang ingin di keambalikan";
int idkembali;
cin>>idkembali;

for (int i = 0; i < daftarPinjam.size(); i++)
{
    if(idkembali==daftarPinjam[i].id){

        daftarPinjam.erase(daftarPinjam.begin() + i);

    }
    for (int j = 0; j < daftarBuku.size(); i++)
    {
        if(idkembali==daftarBuku[i].id){

            daftarBuku[i].stock++;
            cout << "Berhasil mengembalikan " << daftarBuku[j].judul << endl;
                    break;
        }
    }
    

}



}

int main(){

    
while (Pilihan != 'L')
{
    
    switch (menu())
    {
    case 'T':
        Tabel_Buku();
        break;

    case 'S':
        daftarPinjamBuku();
        break;

    case 'P':
        peminjaman();
        break;

    case 'K':
        pengembalianBuku();
        break;
    
    case 'L':
    cout<<" Progam keluar Terimkasih";
    break;

    default:
        break;
    }
}

}
