// Run command: g++ SimplifiedDES.cpp -o SimplifiedDES & ./SimplifiedDES
#include <iostream>
#include <vector>
using namespace std;

// Permutation function
vector<int> permute(vector<int> input, vector<int> pattern) {
    vector<int> output;
    for (int i = 0; i < pattern.size(); i++) {
        output.push_back(input[pattern[i] - 1]);
    }
    return output;
}

// Left shift function
vector<int> leftShift(vector<int> input, int shifts) {
    int n = input.size();
    vector<int> output(n);
    for (int i = 0; i < n; i++) {
        output[i] = input[(i + shifts) % n];
    }
    return output;
}

// Combine two halves
vector<int> combine(vector<int> left, vector<int> right) {
    vector<int> result = left;
    result.insert(result.end(), right.begin(), right.end());
    return result;
}

int main() {
    vector<int> key(10);

    cout << "Enter 10-bit key (space separated): ";
    for (int i = 0; i < 10; i++) {
        cin >> key[i];
    }

    // P10 and P8 tables
    vector<int> P10 = {3, 5, 2, 7, 4, 10, 1, 9, 8, 6};
    vector<int> P8  = {6, 3, 7, 4, 8, 5, 10, 9};

    // Step 1: Apply P10
    vector<int> key_p10 = permute(key, P10);

    // Step 2: Split
    vector<int> left(key_p10.begin(), key_p10.begin() + 5);
    vector<int> right(key_p10.begin() + 5, key_p10.end());

    // Step 3: LS-1
    left = leftShift(left, 1);
    right = leftShift(right, 1);

    // Step 4: Generate K1
    vector<int> combined = combine(left, right);
    vector<int> K1 = permute(combined, P8);

    // Step 5: LS-2 (on already shifted halves)
    left = leftShift(left, 2);
    right = leftShift(right, 2);

    // Step 6: Generate K2
    combined = combine(left, right);
    vector<int> K2 = permute(combined, P8);

    // Output
    cout << "\nK1: ";
    for (int bit : K1) cout << bit;

    cout << "\nK2: ";
    for (int bit : K2) cout << bit;

    cout << endl;

    return 0;
}