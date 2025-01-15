#include<iostream>
#include<bits/stdc++.h>
#include "shared.h"
#include<iostream>
using namespace std;

vector<int> hexToBinary(const string& hexStr) {
    vector<int> binaryData;
    for (char c : hexStr) {
        if (isdigit(c)) {
            int value = c - '0';
            for (int i = 3; i >= 0; --i) {
                binaryData.push_back((value >> i) & 1);
            }
        } else if (isalpha(c)) {
            int value = tolower(c) - 'a' + 10;
            for (int i = 3; i >= 0; --i) {
                binaryData.push_back((value >> i) & 1);
            }
        } else {
            cerr << "Invalid hexadecimal character: " << c << endl;
        }
    }
    return binaryData;
}

// Function to compare binary data and eliminate based on MSB
void compareAndEliminate(vector<int>& binaryData, vector<int> dataToCompare) {

    for (size_t i = 0; i < binaryData.size(); ++i) {
        // If MSB is 1, eliminate the data
        
        if (binaryData[i] == 1 && dataToCompare[i] == 1) {
            binaryData.clear();
            return;
        }
        // If MSB is 1, eliminate the data
        else if (binaryData[i] == 1 && dataToCompare[i] == 0) {
            binaryData.erase(binaryData.begin() + i);
            --i; // Adjust index as we removed an element
        }
        // If MSB is 1, eliminate the data
        else if (binaryData[i] == 0 && dataToCompare[i] == 1) {
            dataToCompare.clear();
            return;
        }
        // If MSB is 0, continue
        else {
            continue;
        }
    }
}
string binaryToHex(const vector<int>& binaryData) {
    string hexStr;
    for (size_t i = 0; i < binaryData.size(); i += 4) {
        int decimalValue = 0;
        for (size_t j = i; j < i + 4; ++j) {
            decimalValue = decimalValue * 2 + binaryData[j];
        }
        hexStr += intToHex(decimalValue);
    }
    return hexStr;
}
//decryption
int main(){
    rerun:
        string id;
        std::cout << "Enter the ECU-ID for Authentication: ";
        cin >> id;

        if (verifyId(id)) {
            std::cout<<"\n***********Authentication Successfull************\n" << endl;
            int p,q;
            std::cout<<"ENTER THE SAME 2 PRIME NUMBERS USED IN ENCRYPTION: ";
            cin>>p>>q;
            int n=p*q;
            int phi=(p-1)*(q-1);
            //taking a small exponent for calculation.
            //e is encrypt
            int e=7;
            int d=modInverse(e,phi);

            ifstream decryptFile("transmit.txt");
            std::cout<<"\ndecrypting all data from the file..."<<endl;  
           if (decryptFile.is_open()) {
                int encrypted_data;
                vector<int> finalData;
                bool firstData = true;

                while (decryptFile >> encrypted_data) {
                    int decrypt_data = modexp(encrypted_data, d, n);
                    cout<<"DATA: "<<intToHex(decrypt_data)<<endl;
                    string hexData = intToHex(decrypt_data); 
                    vector<int> binaryData = hexToBinary(hexData);

                    if (firstData) {
                        finalData = binaryData;
                        firstData = false;
                    } else {
                        compareAndEliminate(finalData, binaryData);
                    }
                }

                if (!finalData.empty()) {
                    cout << "\nThe data to be executed first:";
                    cout << binaryToHex(finalData) << endl;
                    std::cout << endl;
                } else {
                    std::cout << "No data to execute." << endl;
                }
                decryptFile.close();
            }
            else {
                std::cout<<"Error opening file for decryption"<<endl;
                return 0;
            }
            std::cout<<"Data Retrived Successfully!!!!!\n"<<endl;
        }
        else{
            std::cout<<"\n**************Invalid ECU-id !!!!************** \n ____(Please enter the correct ECU-ID.)____\n"<<endl;
            goto rerun;
        }

    return 0;
}

