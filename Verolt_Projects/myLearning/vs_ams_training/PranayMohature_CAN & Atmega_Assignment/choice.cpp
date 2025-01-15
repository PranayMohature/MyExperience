#include<iostream>
#include<bits/stdc++.h>
using namespace std;
int main(){
    //switch case
    int choice;
    rerun:
        cout<<"\n**************ECU OPERATIONS****************\n";
        cout<<"1.Transmit\n";
        cout<<"2.Recieve\n";
        cout<<"3.Exit\n";
        cout<<"Enter your choice: ";
        cin>>choice;
        
        switch(choice){
            case 1:
                system("transmit.exe");
                break;
            case 2:
                system("recieve.exe");
                break;
            case 3:
                cout<<"\n\t\tTHANKS FOR WORKING!!!\n____Rerun the command(./choice) for working again._____\n "<<endl;
                exit(0);
                break;
            default:
                cout<<"\n!!!Invalid Input!!!";
                break;
        }
        goto rerun;
    return 0;

}