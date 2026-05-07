// Run command
// g++ Hill_cipher.cpp -o Hill_cipher
// ./Hill_cipher

#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Function to compute gcd
int gcd(int a, int b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

// Function to find modular inverse under mod 26
int modInverse(int a, int m) {
    a = (a % m + m) % m;
    for (int x = 1; x < m; x++) {
        if ((a * x) % m == 1)
            return x;
    }
    return -1;
}

// Function to preprocess text
string preprocess(string text) {
    string result = "";
    for (char c : text) {
        if (isalpha(c))
            result += tolower(c);
    }
    return result;
}

// Function to multiply matrix and vector
vector<int> multiply(vector<vector<int>> &key, vector<int> &block, int n) {
    vector<int> result(n, 0);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            result[i] += key[i][j] * block[j];
        }
        result[i] = (result[i] % 26 + 26) % 26;
    }

    return result;
}

// Function to compute determinant recursively
int determinant(vector<vector<int>> matrix, int n) {

    if (n == 1)
        return matrix[0][0];

    if (n == 2)
        return matrix[0][0] * matrix[1][1] -
               matrix[0][1] * matrix[1][0];

    int det = 0;

    for (int p = 0; p < n; p++) {

        vector<vector<int>> subMatrix(n - 1, vector<int>(n - 1));

        for (int i = 1; i < n; i++) {
            int colIndex = 0;
            for (int j = 0; j < n; j++) {
                if (j == p) continue;
                subMatrix[i - 1][colIndex] = matrix[i][j];
                colIndex++;
            }
        }

        int sign = (p % 2 == 0) ? 1 : -1;
        det += sign * matrix[0][p] * determinant(subMatrix, n - 1);
    }

    return det;
}

// Function to compute adjugate matrix
vector<vector<int>> adjugate(vector<vector<int>> matrix, int n) {

    vector<vector<int>> adj(n, vector<int>(n));

    if (n == 1) {
        adj[0][0] = 1;
        return adj;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {

            vector<vector<int>> subMatrix(n - 1, vector<int>(n - 1));

            int rowIndex = 0;

            for (int row = 0; row < n; row++) {

                if (row == i) continue;

                int colIndex = 0;

                for (int col = 0; col < n; col++) {

                    if (col == j) continue;

                    subMatrix[rowIndex][colIndex] = matrix[row][col];
                    colIndex++;
                }

                rowIndex++;
            }

            int sign = ((i + j) % 2 == 0) ? 1 : -1;

            adj[j][i] = sign * determinant(subMatrix, n - 1);
        }
    }

    return adj;
}

// Function to compute inverse matrix under mod 26
vector<vector<int>> inverseMatrix(vector<vector<int>> key, int n) {

    int det = determinant(key, n);
    det = (det % 26 + 26) % 26;

    int invDet = modInverse(det, 26);

    if (invDet == -1) {
        cout << "Key matrix is not invertible under mod 26." << endl;
        exit(1);
    }

    vector<vector<int>> adj = adjugate(key, n);

    vector<vector<int>> inverse(n, vector<int>(n));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            inverse[i][j] = (adj[i][j] * invDet) % 26;
            inverse[i][j] = (inverse[i][j] + 26) % 26;
        }
    }

    return inverse;
}

int main() {

    int n;

    cout << "Enter size of key matrix: ";
    cin >> n;

    vector<vector<int>> key(n, vector<int>(n));

    cout << "Enter key matrix elements:" << endl;

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> key[i][j];

    cin.ignore();

    string plaintext;

    cout << "Enter plaintext: ";
    getline(cin, plaintext);

    if(plaintext.length() != n) {
        cout << "Plaintext length must be equal to key matrix size." << endl;
        return 1;
    }

    plaintext = preprocess(plaintext);

    // Pad with 'x' if required
    while (plaintext.length() % n != 0)
        plaintext += 'x';

    string ciphertext = "";

    // Encryption
    for (int i = 0; i < plaintext.length(); i += n) {

        vector<int> block(n);

        for (int j = 0; j < n; j++)
            block[j] = plaintext[i + j] - 'a';

        vector<int> encryptedBlock = multiply(key, block, n);

        for (int j = 0; j < n; j++)
            ciphertext += (encryptedBlock[j] + 'a');
    }

    cout << "Ciphertext: " << ciphertext << endl;

    // Decryption
    vector<vector<int>> inverseKey = inverseMatrix(key, n);

    string decrypted = "";

    for (int i = 0; i < ciphertext.length(); i += n) {

        vector<int> block(n);

        for (int j = 0; j < n; j++)
            block[j] = ciphertext[i + j] - 'a';

        vector<int> decryptedBlock = multiply(inverseKey, block, n);

        for (int j = 0; j < n; j++)
            decrypted += (decryptedBlock[j] + 'a');
    }

    cout << "Decrypted text: " << decrypted << endl;

    return 0;
}