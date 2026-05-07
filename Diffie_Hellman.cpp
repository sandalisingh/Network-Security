// Run command -
// g++ Diffie_Hellman.cpp -o Diffie_Hellman
// ./Diffie_Hellman
#include <iostream>
using namespace std;

// Function for modular exponentiation
long long modExp(long long base, long long exp, long long mod) {
    long long result = 1;
    base = base % mod;

    while (exp > 0) {
        if (exp % 2 == 1)
            result = (result * base) % mod;

        base = (base * base) % mod;
        exp = exp / 2;
    }
    return result;
}

int main() {
    // STEP 1: Both the users agree on a prime number p and base g
    long long p, g;
    cout << "Enter a prime number p: ";
    cin >> p;

    cout << "Enter a base g: ";
    cin >> g;

    // STEP 2: Each user selects a private key which is a random number
    long long a, b;
    cout << "Enter private key of Alice (a): ";
    cin >> a;

    cout << "Enter private key of Bob (b): ";
    cin >> b;

    // STEP 3: Compute public keys as A = g^a mod p and B = g^b mod p
    long long A = modExp(g, a, p);
    long long B = modExp(g, b, p);

    cout << "\nPublic key of Alice (A): " << A;
    cout << "\nPublic key of Bob (B): " << B;

    // Shared secret
    long long keyAlice = modExp(B, a, p);
    long long keyBob   = modExp(A, b, p);

    cout << "\n\nSecret key computed by Alice: " << keyAlice;
    cout << "\nSecret key computed by Bob: " << keyBob << endl;

    return 0;
}
