// Run command -
// g++ Monoalphabetic_cipher.cpp -o Monoalphabetic_cipher
// ./Monoalphabetic_cipher
#include<iostream>
#include<string>
#include<cctype>
using namespace std;

string encryption_key = "QWERTYUIOPASDFGHJKLZXCVBNM";

string encrypt(string input) {
    string ans = "";

    for(char ch : input) {
        if(isalpha(ch)) {
            char base = islower(ch) ? 'a' : 'A';
            char substitute = encryption_key[ch - base];
            if(islower(ch))
                substitute = tolower(substitute);
            ans += substitute;
        } else {
            ans += ch;
        }
    }
    return ans;
}

string decrypt(string input) {
    string ans = "";

    for(char ch : input) {
        if(isalpha(ch)) {
            char upper = toupper(ch);

            // find index in encryption key
            int index = encryption_key.find(upper);

            char original = 'A' + index;
            if(islower(ch))
                original = tolower(original);

            ans += original;
        } else {
            ans += ch;
        }
    }
    return ans;
}

int main() {
    string text;
    cout << "Plain text: ";
    getline(cin, text);

    string cipherText = encrypt(text);
    cout << "Encrypted text: " << cipherText << endl;

    string decryptedText = decrypt(cipherText);
    cout << "Decrypted text: " << decryptedText << endl;

    return 0;
}
