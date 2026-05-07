// Run command -
// g++ Triple_DES.cpp -o Triple_DES
// ./Triple_DES

#include <iostream>
#include <vector>
#include <string>
#include <bitset>
#include <algorithm>

using namespace std;

// ------------
// STANDARD DES LOOKUP TABLES (These tables are constant and defined by the DES standard)

// Initial Permutation (IP): Shuffles the 64-bit input block first.
int IP[64] = {
    58, 50, 42, 34, 26, 18, 10, 2, 60, 52, 44, 36, 28, 20, 12, 4,
    62, 54, 46, 38, 30, 22, 14, 6, 64, 56, 48, 40, 32, 24, 16, 8,
    57, 49, 41, 33, 25, 17, 9, 1, 59, 51, 43, 35, 27, 19, 11, 3,
    61, 53, 45, 37, 29, 21, 13, 5, 63, 55, 47, 39, 31, 23, 15, 7
};

// Final Permutation (FP or IP^-1): The inverse of IP, applied at the very end.
int FP[64] = {
    40, 8, 48, 16, 56, 24, 64, 32, 39, 7, 47, 15, 55, 23, 63, 31,
    38, 6, 46, 14, 54, 22, 62, 30, 37, 5, 45, 13, 53, 21, 61, 29,
    36, 4, 44, 12, 52, 20, 60, 28, 35, 3, 43, 11, 51, 19, 59, 27,
    34, 2, 42, 10, 50, 18, 58, 26, 33, 1, 41, 9, 49, 17, 57, 25
};

// Expansion Table (E): Expands the 32-bit Right half to 48 bits.
// This allows it to be XORed with the 48-bit subkey.
int E[48] = {
    32, 1, 2, 3, 4, 5, 4, 5, 6, 7, 8, 9,
    8, 9, 10, 11, 12, 13, 12, 13, 14, 15, 16, 17,
    16, 17, 18, 19, 20, 21, 20, 21, 22, 23, 24, 25,
    24, 25, 26, 27, 28, 29, 28, 29, 30, 31, 32, 1
};

// Permutation P: Shuffles the 32-bit output of the S-Boxes.
int P[32] = {
    16, 7, 20, 21, 29, 12, 28, 17, 1, 15, 23, 26,
    5, 18, 31, 10, 2, 8, 24, 14, 32, 27, 3, 9,
    19, 13, 30, 6, 22, 11, 4, 25
};

// Permutation Choice 1 (PC1): Reduces the 64-bit key to 56 bits (drops parity bits).
int PC1[56] = {
    57, 49, 41, 33, 25, 17, 9, 1, 58, 50, 42, 34, 26, 18,
    10, 2, 59, 51, 43, 35, 27, 19, 11, 3, 60, 52, 44, 36,
    63, 55, 47, 39, 31, 23, 15, 7, 62, 54, 46, 38, 30, 22,
    14, 6, 61, 53, 45, 37, 29, 21, 13, 5, 28, 20, 12, 4
};

// Permutation Choice 2 (PC2): Selects 48 bits from the 56-bit key schedule to create subkeys.
int PC2[48] = {
    14, 17, 11, 24, 1, 5, 3, 28, 15, 6, 21, 10,
    23, 19, 12, 4, 26, 8, 16, 7, 27, 20, 13, 2,
    41, 52, 31, 37, 47, 55, 30, 40, 51, 45, 33, 48,
    44, 49, 39, 56, 34, 53, 46, 42, 50, 36, 29, 32
};

// Left Shift Schedule: Defines how many bits to rotate the key halves per round.
int shiftBits[16] = {1, 1, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 1};

// S-Boxes (Substitution Boxes): The core non-linear part of DES.
// They replace a 6-bit input with a 4-bit output. There are 8 different S-Boxes.
int S[8][4][16] = {
    { // S1
        {14, 4, 13, 1, 2, 15, 11, 8, 3, 10, 6, 12, 5, 9, 0, 7},
        {0, 15, 7, 4, 14, 2, 13, 1, 10, 6, 12, 11, 9, 5, 3, 8},
        {4, 1, 14, 8, 13, 6, 2, 11, 15, 12, 9, 7, 3, 10, 5, 0},
        {15, 12, 8, 2, 4, 9, 1, 7, 5, 11, 3, 14, 10, 0, 6, 13}
    },
    { // S2
        {15, 1, 8, 14, 6, 11, 3, 4, 9, 7, 2, 13, 12, 0, 5, 10},
        {3, 13, 4, 7, 15, 2, 8, 14, 12, 0, 1, 10, 6, 9, 11, 5},
        {0, 14, 7, 11, 10, 4, 13, 1, 5, 8, 12, 6, 9, 3, 2, 15},
        {13, 8, 10, 1, 3, 15, 4, 2, 11, 6, 7, 12, 0, 5, 14, 9}
    },
    { // S3
        {10, 0, 9, 14, 6, 3, 15, 5, 1, 13, 12, 7, 11, 4, 2, 8},
        {13, 7, 0, 9, 3, 4, 6, 10, 2, 8, 5, 14, 12, 11, 15, 1},
        {13, 6, 4, 9, 8, 15, 3, 0, 11, 1, 2, 12, 5, 10, 14, 7},
        {1, 10, 13, 0, 6, 9, 8, 7, 4, 15, 14, 3, 11, 5, 2, 12}
    },
    { // S4
        {7, 13, 14, 3, 0, 6, 9, 10, 1, 2, 8, 5, 11, 12, 4, 15},
        {13, 8, 11, 5, 6, 15, 0, 3, 4, 7, 2, 12, 1, 10, 14, 9},
        {10, 6, 9, 0, 12, 11, 7, 13, 15, 1, 3, 14, 5, 2, 8, 4},
        {3, 15, 0, 6, 10, 1, 13, 8, 9, 4, 5, 11, 12, 7, 2, 14}
    },
    { // S5
        {2, 12, 4, 1, 7, 10, 11, 6, 8, 5, 3, 15, 13, 0, 14, 9},
        {14, 11, 2, 12, 4, 7, 13, 1, 5, 0, 15, 10, 3, 9, 8, 6},
        {4, 2, 1, 11, 10, 13, 7, 8, 15, 9, 12, 5, 6, 3, 0, 14},
        {11, 8, 12, 7, 1, 14, 2, 13, 6, 15, 0, 9, 10, 4, 5, 3}
    },
    { // S6
        {12, 1, 10, 15, 9, 2, 6, 8, 0, 13, 3, 4, 14, 7, 5, 11},
        {10, 15, 4, 2, 7, 12, 9, 5, 6, 1, 13, 14, 0, 11, 3, 8},
        {9, 14, 15, 5, 2, 8, 12, 3, 7, 0, 4, 10, 1, 13, 11, 6},
        {4, 3, 2, 12, 9, 5, 15, 10, 11, 14, 1, 7, 6, 0, 8, 13}
    },
    { // S7
        {4, 11, 2, 14, 15, 0, 8, 13, 3, 12, 9, 7, 5, 10, 6, 1},
        {13, 0, 11, 7, 4, 9, 1, 10, 14, 3, 5, 12, 2, 15, 8, 6},
        {1, 4, 11, 13, 12, 3, 7, 14, 10, 15, 6, 8, 0, 5, 9, 2},
        {6, 11, 13, 8, 1, 4, 10, 7, 9, 5, 0, 15, 14, 2, 3, 12}
    },
    { // S8
        {13, 2, 8, 4, 6, 15, 11, 1, 10, 9, 3, 14, 5, 0, 12, 7},
        {1, 15, 13, 8, 10, 3, 7, 4, 12, 5, 6, 11, 0, 14, 9, 2},
        {7, 11, 4, 1, 9, 12, 14, 2, 0, 6, 10, 13, 15, 3, 5, 8},
        {2, 1, 14, 7, 4, 10, 8, 13, 15, 12, 9, 0, 3, 5, 6, 11}
    }
};

// ------------
// HELPER FUNCTIONS

// Function to permute bits based on a specific table
// Input: 'in' (binary string), 'arr' (permutation table), 'n' (size of table)
string permute(string in, int *arr, int n) {
    string out = "";
    for (int i = 0; i < n; i++) {
        // arr[i]-1 because standard DES tables are 1-based, but C++ arrays are 0-based
        out += in[arr[i] - 1];
    }
    return out;
}

// Bitwise XOR between two binary strings
string XOR(string a, string b) {
    string r = "";
    for (int i = 0; i < a.size(); i++) {
        // If bits are same -> '0', if different -> '1'
        r += (a[i] == b[i]) ? '0' : '1';
    }
    return r;
}

// Circular left shift for the key schedule
string shift_left(string k, int shifts) {
    // Moves the first 'shifts' characters to the end of the string
    string s = "";
    for (int i = 0; i < shifts; i++) {
        for (int j = 1; j < 28; j++) {
            swap(k[j - 1], k[j]);
        }
    }
    return k;
}

// ------------
// KEY GENERATION

// Generates 16 subkeys (48-bits each) from the main 64-bit key
vector<string> generate_keys(string key) {
    vector<string> roundKeys;
    
    // 1. Initial Key Permutation (PC1): 64 bits -> 56 bits
    key = permute(key, PC1, 56);

    // 2. Split into Left (C) and Right (D) halves (28 bits each)
    string L = key.substr(0, 28);
    string R = key.substr(28, 28);

    for (int i = 0; i < 16; i++) {
        // 3. Left Shift both halves according to the schedule
        L = shift_left(L, shiftBits[i]);
        R = shift_left(R, shiftBits[i]);
        
        // 4. Combine and Compress (PC2): 56 bits -> 48 bits
        roundKeys.push_back(permute(L + R, PC2, 48));
    }
    return roundKeys;
}

// ------------
// S-BOX SUBSTITUTION

// Takes 48-bit input, processes through 8 S-Boxes, returns 32-bit output
string sbox(string in) {
    string out = "";
    // Process 8 blocks of 6 bits each
    for (int i = 0; i < 8; i++) {
        string block = in.substr(i * 6, 6);
        
        // Row is determined by the outer bits (1st and 6th)
        int row = (block[0] - '0') * 2 + (block[5] - '0');
        
        // Column is determined by the inner 4 bits (2nd to 5th)
        int col = stoi(block.substr(1, 4), 0, 2);
        
        // Retrieve value from S-Box and convert to 4-bit binary string
        int val = S[i][row][col];
        out += bitset<4>(val).to_string();
    }
    return out;
}

// ------------
// MAIN DES ALGORITHM

string DES(string text, string key, bool encrypt) {
    // 1. Generate the 16 subkeys
    vector<string> keys = generate_keys(key);
    
    // If Decrypting, reverse the order of keys
    if (!encrypt) reverse(keys.begin(), keys.end());

    // 2. Initial Permutation (IP)
    text = permute(text, IP, 64);
    
    // 3. Split into Left and Right halves (32 bits each)
    string L = text.substr(0, 32); 
    string R = text.substr(32, 32);

    // 4. The 16 Rounds of the Feistel Network
    for (int i = 0; i < 16; i++) {
        string temp = R; // Save old R to become new L
        
        // f-function:
        // a. Expand R to 48 bits (E-table)
        // b. XOR with Subkey
        // c. S-Box substitution
        // d. Permutation (P)
        string f_result = permute(sbox(XOR(permute(R, E, 48), keys[i])), P, 32);
        
        // Feistel Swap: New R = Old L XOR f(Old R)
        R = XOR(L, f_result);
        
        // New L = Old R
        L = temp;
    }

    // 5. Final Swap (Standard DES requirement: R is MSB, L is LSB before final permutation)
    // Note: In standard descriptions, the swap is undone after the last round.
    // Here we strictly follow the structure where R becomes Left part of the final block.
    return permute(R + L, FP, 64);
}

// ------------
// TRIPLE DES (3DES) WRAPPER

// 3DES Encryption: Encrypt(k1) -> Decrypt(k2) -> Encrypt(k3)
string triple_des_encrypt(string pt, string k1, string k2, string k3) {
    string step1 = DES(pt, k1, true);
    string step2 = DES(step1, k2, false); // Decrypt with K2
    string step3 = DES(step2, k3, true);
    return step3;
}

// 3DES Decryption: Decrypt(k3) -> Encrypt(k2) -> Decrypt(k1)
// (Exact reverse of encryption)
string triple_des_decrypt(string ct, string k1, string k2, string k3) {
    string step1 = DES(ct, k3, false);
    string step2 = DES(step1, k2, true);  // Encrypt with K2
    string step3 = DES(step2, k1, false);
    return step3;
}

// ------------
// UTILITY: STRING <-> BINARY

string textToBinary(string text) {
    string binary = "";
    for (char c : text)
        binary += bitset<8>(c).to_string();
    return binary;
}

string binaryToText(string binary) {
    string text = "";
    for (int i = 0; i < binary.size(); i += 8) {
        bitset<8> b(binary.substr(i, 8));
        text += char(b.to_ulong());
    }
    return text;
}

// ------------
// MAIN DRIVER

int main() {
    string plaintext, k1, k2, k3;

    cout << "Enter plaintext (8 characters): ";
    getline(cin, plaintext);

    cout << "Enter Key 1 (8 characters): ";
    getline(cin, k1);

    cout << "Enter Key 2 (8 characters): ";
    getline(cin, k2);

    cout << "Enter Key 3 (8 characters): ";
    getline(cin, k3);

    // Basic Input Validation
    if (plaintext.length() != 8 || k1.length() != 8 ||
        k2.length() != 8 || k3.length() != 8) {
        cout << "Error: Plaintext and keys must be exactly 8 characters (64 bits)." << endl;
        return 0;
    }

    // Convert ASCII input to 64-bit binary strings
    string pt_bin = textToBinary(plaintext);
    string k1_bin = textToBinary(k1);
    string k2_bin = textToBinary(k2);
    string k3_bin = textToBinary(k3);

    // --- ENCRYPTION ---
    string cipher_bin = triple_des_encrypt(pt_bin, k1_bin, k2_bin, k3_bin);

    cout << "Ciphertext (Binary): " << cipher_bin << endl;

    // --- DECRYPTION ---
    string decrypted_bin = triple_des_decrypt(cipher_bin, k1_bin, k2_bin, k3_bin);
    string decrypted_text = binaryToText(decrypted_bin);

    cout << "Decrypted Text     : " << decrypted_text << endl;

    return 0;
}