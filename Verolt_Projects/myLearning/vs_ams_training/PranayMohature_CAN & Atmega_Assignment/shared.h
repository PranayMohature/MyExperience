#ifndef RSA_H
#define RSA_H
#include <string>
long long modexp(long long base, long long exp,long long mod);
int modInverse(int e,int phi);
int hexToInt(std::string hexStr);
std::string intToHex(int intValue);
bool verifyId(const std::string& Id1);

#endif // RSA_H

