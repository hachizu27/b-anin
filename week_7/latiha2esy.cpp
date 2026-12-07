#include<bits/stdc++.h>
using namespace std;

int main(){

    int n,t,masuk=0,jumlahTelat=0,menitTelat=0;
    double rata=0,semua=0;
    cin >>n;
    vector<int> waktu;
    for (int i=0; i<n; i++){
        cin>>t;
        waktu.push_back(t);
    }

    
    for ( int i = 0; i < waktu.size(); i++)
    {
        if(waktu[i]<=0){
            masuk++;
        }
        else if(waktu[i]>=1 && waktu[i]<=15){

            masuk++;
            jumlahTelat++;
            menitTelat+= waktu[i];        }

        else{rata=0.00;}
    }
    

    
 rata=(double)menitTelat/jumlahTelat;   

 cout<< rata;

}