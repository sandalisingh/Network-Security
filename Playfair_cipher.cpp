// Run command -
// g++ Playfair_cipher.cpp -o Playfair_cipher
// ./Playfair_cipher

#include<iostream>
#include<string>
#include<cctype>
using namespace std;

char BOGUS_CHAR = 'X';

char KEY[5][5] = {
    {'m', 'o', 'n', 'a', 'r'},
    {'c', 'h', 'y', 'b', 'd'},
    {'e', 'f', 'g', 'i', 'k'},
    {'l', 'p', 'q', 's', 't'},
    {'u', 'v', 'w', 'x', 'z'}
};

void findPosition(char ch, int &row, int &col) {
    for(int i = 0; i < 5; i++) {
        for(int j = 0; j < 5; j++) {
            if(KEY[i][j] == ch) {
                row = i;
                col = j;
                return;
            }
        }
    }
}

string preprocess(string input) {
    string temp = "";

    for(int i = 0; i < input.length(); ) {
        char first = tolower(input[i]);

        if(first == 'j')
            first = 'i';

        char second = '\0';
        if(i + 1 < input.length()) {
            second = tolower(input[i + 1]);
            if(second == 'j')
                second = 'i';
        }

        temp += first;

        if(i + 1 < input.length()) {
            if(first == second) {
                temp += BOGUS_CHAR;
                i = i + 1;
            } else {
                temp += second;
                i = i + 2;
            }
        } else {
            i = i + 1;
        }
    }

    // If length is odd, append a bogus character at the end
    if(temp.length() % 2 != 0) {
        temp += BOGUS_CHAR;
    }

    cout << "\nProcessed String = " << temp << endl;
    return temp;
}

string encryption(string input) {
    string cipher_text = "";

    input = preprocess(input);

    for(int i = 0; i < input.length(); i += 2) {
        // Taking two chars at a time (pairing)
        char a = input[i];
        char b = input[i + 1];

        int r1, c1, r2, c2;
        findPosition(a, r1, c1);
        findPosition(b, r2, c2);

        // Same row
        if(r1 == r2) {
            // Circular shift right
            cipher_text += KEY[r1][(c1 + 1) % 5];
            cipher_text += KEY[r2][(c2 + 1) % 5];
        }
        // Same column
        else if(c1 == c2) {
            // Circular shift down
            cipher_text += KEY[(r1 + 1) % 5][c1];
            cipher_text += KEY[(r2 + 1) % 5][c2];
        }
        // When no same row or column
        else {
            // Take the intersection
            cipher_text += KEY[r1][c2];
            cipher_text += KEY[r2][c1];
        }
    }

    return cipher_text;
}

string decryption(string input) {
    string plain_text = "";

    for(int i = 0; i < input.length(); i += 2) {
        // Taking two chars at a time (pairing)
        char a = input[i];
        char b = input[i + 1];

        int r1, c1, r2, c2;
        findPosition(a, r1, c1);
        findPosition(b, r2, c2);

        // Same row
        if(r1 == r2) {
            // Circular shift left
            plain_text += KEY[r1][(c1 + 4) % 5];
            plain_text += KEY[r2][(c2 + 4) % 5];
        }
        // Same column
        else if(c1 == c2) {
            // Circular shift up
            plain_text += KEY[(r1 + 4) % 5][c1];
            plain_text += KEY[(r2 + 4) % 5][c2];
        }
        // When no same row or column
        else {
            // Take the intersection
            plain_text += KEY[r1][c2];
            plain_text += KEY[r2][c1];
        }
    }

    return plain_text;
}

int main() {
    string plain_text = "";

    cout << "\nEnter plain text = ";
    cin >> plain_text;

    string cypher_text = encryption(plain_text);
    cout << "\nCypher text = " << cypher_text << endl;

    string decrypted_text = decryption(cypher_text);
    cout << "\nDecrypted text = " << decrypted_text << "\n\n";
    
    return 0;
}