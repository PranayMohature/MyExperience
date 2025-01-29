#include "shared.h"
#include<sstream>
#include<string>
#include<iostream>

bool verifyId(const std::string& id){
    return id == "GUI2344"; 
}


long long modexp(long long base, long long exp, long long mod){
    long long result = 1;
    while(exp>0){
        if(exp%2==1){
            result = (result*base)%mod;
        }
        base = (base*base)%mod;
        exp = exp/2;
    }
    return result;
}
int modInverse(int e,int phi){
    int d=1;
    while((d*e)%phi!=1){
        d++;
    }
    return d;
}
//hex to int
int hexToInt(std::string hexStr){
    std::stringstream ss;
    ss<<hexStr;
    int intValue;
    ss>>std::hex>>intValue;
    return intValue;
}
//int to hex
std::string intToHex(int intValue){
    std::stringstream ss;
    ss << std::hex << intValue;
    return ss.str();
}