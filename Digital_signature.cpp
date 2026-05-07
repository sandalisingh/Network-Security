// Run - g++ -std=c++14 Digital_signature.cpp -o Digital_signature
#include <iostream>
using namespace std;

// Power function
long long power(long long base, long long exp, long long mod) {
    long long result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp % 2)
            result = (result * base) % mod;
        base = (base * base) % mod;
        exp /= 2;
    }
    return result;
}

// Modular inverse
long long modInverse(long long a, long long m) {
    for (long long i = 1; i < m; i++) {
        if ((a * i) % m == 1)
            return i;
    }
    return -1;
}

int main() {
    long long p, q, g, x, k, Hm;

    cout << "Enter prime p: ";
    cin >> p;

    cout << "Enter prime q (must divide p-1): ";
    cin >> q;

    cout << "Enter generator g: ";
    cin >> g;

    cout << "Enter private key x (0 < x < q): ";
    cin >> x;

    cout << "Enter random number k (0 < k < q and coprime with q): ";
    cin >> k;

    cout << "Enter hash of message H(m): ";
    cin >> Hm;

    // Public key
    long long y = power(g, x, p);

    // Signature generation
    long long r = power(g, k, p) % q;
    long long kinv = modInverse(k, q);

    if (kinv == -1) {
        cout << "Error: k has no modular inverse. Choose different k." << endl;
        return 0;
    }

    long long s = (kinv * (Hm + x * r)) % q;

    cout << "\nPublic key (y): " << y << endl;
    cout << "Signature (r, s): (" << r << ", " << s << ")" << endl;

    // Verification
    long long w = modInverse(s, q);
    long long u1 = (Hm * w) % q;
    long long u2 = (r * w) % q;

    long long v = ((power(g, u1, p) * power(y, u2, p)) % p) % q;

    if (v == r)
        cout << "Signature is VALID" << endl;
    else
        cout << "Signature is INVALID" << endl;

    return 0;
}