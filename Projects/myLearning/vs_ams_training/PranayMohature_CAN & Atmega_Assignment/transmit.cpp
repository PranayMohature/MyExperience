#include<iostream>
#include<fstream>
#include<string>
#include<math.h> 
#include<sstream>
#include "shared.h"
using namespace std;
std::string encryptMessage(const std::string& message, int e, int n) {
    std::string encryptedMessage;
    for (char c : message) {
        int charData = c;
        int encryptedChar = modexp(charData, e, n);
        encryptedMessage += to_string(encryptedChar) + " ";
    }
    return encryptedMessage;
}


//ENCRYPTION
int main(){
    //assigning id to the ecu.
    cout<<"\n***************ECU->GUI2344*******************\n";
    int m;
    cout<<"\nHow much data you want to transmit: ";
    cin>>m;

    //encryption algorithm RSA algorithm.
    int p,q;
    cout<<"Available Prime Number for Good Encryption\n";
    cout<<"\t\t[23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 73, 79, 83, 89, 97]\n";
    cout<<"\nENTER ANY TWO RELATIVE (PRIME NUMBERS) FOR ENCRYPTION OF DATA: ";
    cin>>p>>q;
    int n=p*q;
    int phi=(p-1)*(q-1);
    //taking a small exponent for calculation.
    //e is encrypt
    int e=7;
    int d=modInverse(e,phi);
    

    ofstream filestream("transmit.txt");
    if(filestream.is_open()){
        for(int i=1;i<=m;i++){
            string hexData;
            string message;
            string eightBytes;

            cout << "Enter the hex data: ";
            cin >> hexData;

            cout << "Enter the message: ";
            cin.ignore(); // Ignore newline character from previous cin
            getline(cin, message);

            cout << "Enter 8 bytes of data: ";
            cin >> eightBytes;

            int data = hexToInt(hexData);
            //encryption process start to data
            int encrypt_data=modexp(data,e,n);
            // cout<<intToHex(encrypt_data)<<endl;
            filestream<<encrypt_data<<" ";
            cout<<endl;

            std::string encryptedMessage = encryptMessage(message, e, n);
            filestream << encryptedMessage << endl;

            stringstream ss(eightBytes);
            for (int j = 0; j < 8; j++) {
                int byteData;
                ss >> byteData;
                int encryptedByte = modexp(byteData, e, n);
                filestream << encryptedByte << " ";
            }
            filestream<<endl;
        }
        cout<<"\nencrypting all data to the file..."<<endl;  
         filestream.close();     
    }
    else{
        cout<<"\nError opening file for encrytion"<<endl;
        return 0;   
    }
    cout<<"\n*********Data Transmitted Successfully!!!!!**********\n"<<endl;
    return 0;
}