#include <iostream>
#include <vector>
#include <string>
using namespace std;

const long long MOD = 1000000007;
const long long BASE = 256;

vector<int> rabinKarp(const string& text,
                      const string& pattern) {
    vector<int> positions;

    int n = text.size();
    int m = pattern.size();

    if (m == 0) {
        for (int i = 0; i <= n; i++) {
            positions.push_back(i);
        }
        return positions;
    }

    if (m > n) {
        return positions;
    }

    long long patternHash = 0;
    long long windowHash = 0;
    long long highPower = 1;

    for (int i = 0; i < m - 1; i++) {
        highPower = (highPower * BASE) % MOD;
    }

    for (int i = 0; i < m; i++) {
        patternHash =
            (patternHash * BASE +
             static_cast<unsigned char>(pattern[i])) % MOD;

        windowHash =
            (windowHash * BASE +
             static_cast<unsigned char>(text[i])) % MOD;
    }

    for (int i = 0; i <= n - m; i++) {
        if (patternHash == windowHash &&
            text.compare(i, m, pattern) == 0) {
            positions.push_back(i);
        }

        if (i < n - m) {
            long long outgoing =
                (static_cast<unsigned char>(text[i]) *
                 highPower) % MOD;

            windowHash = (windowHash - outgoing + MOD) % MOD;

            windowHash =
                (windowHash * BASE +
                 static_cast<unsigned char>(text[i + m])) % MOD;
        }
    }

    return positions;
}

int main() {
    string text, pattern;

    getline(cin, text);
    getline(cin, pattern);

    vector<int> result = rabinKarp(text, pattern);

    if (result.empty()) {
        cout << "Pattern not found\n";
    } else {
        for (int index : result) {
            cout << index << " ";
        }
        cout << '\n';
    }

    return 0;
}

