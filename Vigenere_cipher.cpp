// Run command -
// g++ Vigenere_cipher.cpp -o Vigenere_cipher
// ./Vigenere_cipher
#include<iostream>
#include<string>
using namespace std;

string encryption(string text, string key) {
    string cipher_text;
    for (int i = 0; i < text.length(); i++) {
        char c = text[i];
        if (isalpha(c)) {
            char k = key[i % key.length()];
            if (isupper(c)) {
                c = (c - 'A' + toupper(k) - 'A') % 26 + 'A';
            } else {
                c = (c - 'a' + tolower(k) - 'a') % 26 + 'a';
            }
        } 
        cipher_text += c;
    }
    return cipher_text;
}

string decryption(string cipher_text, string key) {
    string plain_text;
    for (int i = 0; i < cipher_text.length(); i++) {
        char c = cipher_text[i];
        if (isalpha(c)) {
            char k = key[i % key.length()];
            if (isupper(c)) {
                c = (c - 'A' - (toupper(k) - 'A') + 26) % 26 + 'A';
            } else {
                c = (c - 'a' - (tolower(k) - 'a') + 26) % 26 + 'a';
            }
        } 
        plain_text += c;
    }
    return plain_text;
}

int main() {
    string plain_text, key;
    cout << "\nEnter plain text = ";
    getline(cin, plain_text);

    cout << "\nEnter key = ";
    getline(cin, key);

    string cypher_text = encryption(plain_text, key);
    cout << "\nCypher text = " << cypher_text << endl;

    string decrypted_text = decryption(cypher_text, key);
    cout << "\nDecrypted text = " << decrypted_text << endl;

    return 0;
}