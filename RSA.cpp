// Run command -
// g++ RSA.cpp -o RSA
// ./RSA
#include <iostream>
using namespace std;

// Recursive function to find GCD
int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

// Function to find modular exponentiation
long long modExp(long long base, long long exp, long long mod) {
    long long result = 1;

    // (a . b) (mod m) = (a (mod m)) . (b (mod m)) (mod m)
    while (exp > 0) {
        if (exp % 2 == 1)
            result = (result * base) % mod;

        // Square the base
        base = (base * base) % mod;

        // Divide the exponent by 2
        exp /= 2;
    }
    return result;
}

// Function to find modular inverse
int modInverse(int e, int phi) {
    // hit and trial method
    for (int d = 1; d < phi; d++) {
        if ((d * e) % phi == 1)
            return d;
    }
    return -1;
}

int main() {
    int p, q;
    cout << "Enter prime number, P : ";
    cin >> p;
    cout << "Enter prime number, Q : ";
    cin >> q;

    int n = p * q;
    int phi = (p - 1) * (q - 1);
    cout << "\nN = " << n;
    cout << "\nPhi = " << phi;

    int e;
    for (e = 2; e < phi; e++) {
        // find an integer e such that e and phi are coprimes
        if (gcd(e, phi) == 1)
            break;
    }

    int d = modInverse(e, phi);

    cout << "\nPublic Key (e, n): (" << e << ", " << n << ")";
    cout << "\nPrivate Key (d, n): (" << d << ", " << n << ")";

    int inputMessage;
    cout << "\n\nEnter message (length must be less than N): ";
    cin >> inputMessage;

    long long encrypted = modExp(inputMessage, e, n);
    cout << "\nEncrypted message: " << encrypted;

    long long decrypted = modExp(encrypted, d, n);
    cout << "\nDecrypted message: " << decrypted << endl;

    return 0;
}