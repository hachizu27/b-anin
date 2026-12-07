#include<bits/stdc++.h>
using namespace std;


void paildromcek(string kat){

    vector<char> kata1;
   for (int i = 0; i < kat.size(); i++)
   {
    kata1.push_back(kat[i]);
   }
   
    vector<char> kata2;
for (int i = kata1.size()-1; i>=0; i--)
{
    kata2.push_back(kata1[i]);
}

if (kata1==kata2){
    cout<<"itu kalimat palidrom";
}
else{cout<<"bukan coy";}
    

}

int main(){
string kata;
getline(cin,kata);
paildromcek(kata);
}