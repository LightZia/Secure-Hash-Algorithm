#include <functional>
#include <bitset>
#include <string>
#include <cstdint>
#include <iostream>
#include <sstream>
using namespace std;

class sha1 {
private:
    // Function to convert a string into 8 bit Binary
    string text8BitBin(string text) {
        string numString = "";
        for (unsigned char i : text) {
            numString = numString + bitset<8>(i).to_string();
        }
        return numString;
    }
    // Function to convert the 8 bit binary into 64 bit binary
    string num64BitBin(int num) {
        string numString = bitset<64>(num).to_string();
        return numString;
    }

    // Function to append '0's to the converted text until its mod with 512 does not qual to 448
    string bit448Appender(string text) {
        while (text.length() % 512 != 448) {
            text += '0';
        }
        return text;
    }

    // Bitwise Operations
    string xOrOpr(string a, string b) {
        return ((bitset<32>(a) ^ bitset<32>(b)).to_string());
    }
    // Rotate Left Operation
    string ROTL(string text, int n) {
        return text.substr(n) + text.substr(0, n);
    }
    string andOpr(string a, string b) {
        return (bitset<32>(a) & bitset<32>(b)).to_string();
    }
    string orOpr(string a, string b) {
        return (bitset<32>(a) | bitset<32>(b)).to_string();
    }
    string notOpr(string a) {
        return (~bitset<32>(a)).to_string();
    }
    string addOpr(string a, string b) {
        uint32_t numA = bitset<32>(a).to_ulong();
        uint32_t numB = bitset<32>(b).to_ulong();

        uint32_t result = numA + numB;
        return bitset<32>(result).to_string();
    }

    // Function to convert Binary to Hexadecimal
    string binToDec(string bin) {
        stringstream ss;
        for (int i = 0; i < bin.length(); i+=4) {
            ss << hex << stoi(bin.substr(i, 4), nullptr, 2);
        }
        return ss.str();
    }

public:
    string hash(string text) {

        // Converting and storing each character of the input text to 8 bit binary
        string strNum = text8BitBin(text);
        // Adding '1' before appending it with zeroes until mod512 = 448
        string appStrNum = strNum + '1';

        // Appending zeroes until mod512 = 448
        string converted = bit448Appender(appStrNum);

        // Converting the initial 8 bit data into 64 bit
        string strLen = num64BitBin(strNum.length());

        // Final 512 bit binary (32bits * 16)
        string finalAppend = converted + strLen;

        string strArr[80];
        // Breaking in chunks and storing as substrings in an array
        for (int i = 0; i < 16; i++) {
            strArr[i] = finalAppend.substr(i * 32, 32);
        }

        // Adding further 64 chunks to the array under the following operation
        for (int i = 16; i <= 79; i++) {
            string wordA = strArr[i - 3];
            string wordB = strArr[i - 8];
            string wordC = strArr[i - 14];
            string wordD = strArr[i - 16];

            string xorA = xOrOpr(wordA, wordB);
            string xorB = xOrOpr(xorA, wordC);
            string xorC = xOrOpr(xorB, wordD);

            strArr[i] = ROTL(xorC, 1);
        }

        // Initializing constants
        string h0 = bitset<32>(0x67452301).to_string();
        string h1 = bitset<32>(0xEFCDAB89).to_string();
        string h2 = notOpr(h0);
        string h3 = notOpr(h1);
        string h4 = bitset<32>(0xC3D2E1F0).to_string();

        string a = h0;
        string b = h1;
        string c = h2;
        string d = h3;
        string e = h4;

        for (int i = 0; i < 80; i++) {
            string f, k;
            if (i < 20) {
                f = orOpr(andOpr(b, c), andOpr(notOpr(b), d));
                k = bitset<32>(0x5A827999).to_string();
            }
            else if (i < 40) {
                f = xOrOpr(xOrOpr(b, c), d);
                k = bitset<32>(0x6ED9EBA1).to_string();
            }
            else if (i < 60) {
                f = orOpr(orOpr(andOpr(b, c), andOpr(b, d)), andOpr(c, d));
                k = bitset<32>(0x8F1BBCDC).to_string();
            }
            else {
                f = xOrOpr(xOrOpr(b, c), d);
                k = bitset<32>(0xCA62C1D6).to_string();
            }

            string tempA = addOpr(ROTL(a, 5), f);
            string tempB = addOpr(tempA, e);
            string tempC = addOpr(tempB, k);
            string temp = addOpr(tempC, strArr[i]);

            e = d;
            d = c;
            c = ROTL(b, 30);
            b = a;
            a = temp;

        }

        // Reassigning Constants
        h0 = addOpr(h0, a);
        h1 = addOpr(h1, b);
        h2 = addOpr(h2, c);
        h3 = addOpr(h3, d);
        h4 = addOpr(h4, e);

        string hash = h0 + h1 + h2 + h3 + h4;
        return binToDec(hash);
    }
};

int main() {
    sha1 Sha1;
    string hash;
    cout << "Enter your text > ";
    cin >> hash;
    cout << "Hash Value > " << Sha1.hash(hash) << endl;
}

// Chances of Collision is 1 in 649,528,307,311,683,839,151,960,207,360,000
// i.e., Six Hundred Forty Nine Nonillion, Five Hundred Twenty Eight Octillion, Three Hundred Seven Septillion, Three Hundred Eleven Sextillion, Six Hundred Eighty Three Quintillion, Eight Hundred Thirty Nine Quadrillion, One Hundred Fifty One Trillion, Nine Hundred Sixty Billion, Two Hundred Seven Million, Three Hundred Sixty Thousand
// i.e., 10^32