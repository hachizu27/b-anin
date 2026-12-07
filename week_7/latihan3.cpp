#include <bits/stdc++.h>
using namespace std;

vector<char> huruf;
vector<int> angka;

void angkaDanhuruf(){
for (char c='A';c<='Z';++c){

    huruf.push_back(c);
}

    for(int i=0; i<=9;i++){

        angka.push_back(i);

    }



}

int main (){
angkaDanhuruf();

    int n,valid=0,invalid=0;
    cin>>n;

    string krs;
    getline(cin, krs);

    if (krs.size()>7 && krs.size()<7){

        invalid++;

    }
    
    for (int i = 0; i <4; i++)
    {
        for (int k = 0; k < huruf.size(); k++)
        {
            if(krs[i]==huruf[k]){

                valid++;
            }
        }
        
    }

    for (int i = 4; i <7; i++)
    {
        for (int k = 0; k < angka.size(); k++)
        {
            if(krs[i]==angka[k]){

                valid++;
            }

        
        }
        
    }

        if(krs[5]==angka[0]&&krs[6]==angka[0]&&krs[7]==angka[0]){

                valid--;
            }
    
    cout<< valid;
    
}