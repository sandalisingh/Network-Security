// Run command: g++ Caeser_cipher.cpp -o Caeser_cipher & ./Caeser_cipher
#include<iostream>
#include<string>
using namespace std;

string caeserCipher(const string &text, int shift) {
    string result = "";
    shift = shift % 26; // Ensure shift is within 0-25

    for (char c : text) {
        if (isalpha(c)) {
            char base = islower(c) ? 'a' : 'A';
            char shiftedChar = (c - base + shift + 26) % 26 + base; // +26 to handle negative shifts
            result += shiftedChar;
        } else {
            result += c; // Non-alphabetic characters remain unchanged
        }
    }
    return result;
}

int main() {
    string text;
    int shift;

    cout << "Enter text: ";
    getline(cin, text);
    
    cout << "Enter shift value: ";
    cin >> shift;

    string cipherText = caeserCipher(text, shift);
    cout << "Encrypted text: " << cipherText << endl;

    string decryptedText = caeserCipher(cipherText, -shift);
    cout << "Decrypted text: " << decryptedText << endl;
    return 0;
}