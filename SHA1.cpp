// Run command: g++ SHA1.cpp -o SHA1 & ./SHA1
#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;

unsigned int leftrotate(unsigned int value, int bits) {
    return (value << bits) | (value >> (32 - bits));
}

int main() {
    string input;
    cout << "Enter message: ";
    getline(cin, input);

    vector<unsigned char> msg(input.begin(), input.end());

    // Original length in bits
    unsigned long long bit_len = msg.size() * 8;

    // Append '1' bit (0x80)
    msg.push_back(0x80);

    // Padding with 0s
    while ((msg.size() * 8) % 512 != 448) {
        msg.push_back(0x00);
    }

    // Append original length (64-bit)
    for (int i = 7; i >= 0; i--) {
        msg.push_back((bit_len >> (i * 8)) & 0xFF);
    }

    // Initialize hash values
    unsigned int h0 = 0x67452301;
    unsigned int h1 = 0xEFCDAB89;
    unsigned int h2 = 0x98BADCFE;
    unsigned int h3 = 0x10325476;
    unsigned int h4 = 0xC3D2E1F0;

    // Process chunks
    for (int chunk = 0; chunk < msg.size(); chunk += 64) {
        unsigned int w[80];

        // Break chunk into sixteen 32-bit words
        for (int i = 0; i < 16; i++) {
            w[i] = (msg[chunk + i*4] << 24) |
                   (msg[chunk + i*4 + 1] << 16) |
                   (msg[chunk + i*4 + 2] << 8) |
                   (msg[chunk + i*4 + 3]);
        }

        // Extend to 80 words
        for (int i = 16; i < 80; i++) {
            w[i] = leftrotate(w[i-3] ^ w[i-8] ^ w[i-14] ^ w[i-16], 1);
        }

        // Initialize working variables
        unsigned int a = h0, b = h1, c = h2, d = h3, e = h4;

        // Main loop
        for (int i = 0; i < 80; i++) {
            unsigned int f, k;

            if (i < 20) {
                f = (b & c) | ((~b) & d);
                k = 0x5A827999;
            } else if (i < 40) {
                f = b ^ c ^ d;
                k = 0x6ED9EBA1;
            } else if (i < 60) {
                f = (b & c) | (b & d) | (c & d);
                k = 0x8F1BBCDC;
            } else {
                f = b ^ c ^ d;
                k = 0xCA62C1D6;
            }

            unsigned int temp = leftrotate(a,5) + f + e + k + w[i];
            e = d;
            d = c;
            c = leftrotate(b,30);
            b = a;
            a = temp;
        }

        // Add to hash
        h0 += a;
        h1 += b;
        h2 += c;
        h3 += d;
        h4 += e;
    }

    // Print result
    cout << "SHA-1 Hash: ";
    cout << hex << setfill('0')
         << setw(8) << h0
         << setw(8) << h1
         << setw(8) << h2
         << setw(8) << h3
         << setw(8) << h4 << endl;

    return 0;
}