
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

string longestUniqueSubstring(const string& s) {
    vector<int> lastSeen(256, -1);

    int left = 0;
    int maxLength = 0;
    int start = 0;

    for (int right = 0; right < s.size(); right++) {
        unsigned char ch = s[right];

        if (lastSeen[ch] >= left) {
            left = lastSeen[ch] + 1;
        }

        lastSeen[ch] = right;

        int currentLength = right - left + 1;

        if (currentLength > maxLength) {
            maxLength = currentLength;
            start = left;
        }
    }

    return s.substr(start, maxLength);
}

int main() {
    string s;
    getline(cin, s);

    string result = longestUniqueSubstring(s);

    cout << "Length: " << result.size() << '\n';
    cout << "Substring: " << result << '\n';

    return 0;
}

