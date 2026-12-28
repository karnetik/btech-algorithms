#include <iostream>
#include <string>
using namespace std;

string longestPalindrome(const string& s) {
    int n = s.size();

    if (n == 0) {
        return "";
    }

    int start = 0;
    int maxLength = 1;

    auto expand = [&](int left, int right) {
        while (left >= 0 && right < n &&
               s[left] == s[right]) {
            left--;
            right++;
        }

        int length = right - left - 1;

        if (length > maxLength) {
            maxLength = length;
            start = left + 1;
        }
    };

    for (int i = 0; i < n; i++) {
        expand(i, i);
        expand(i, i + 1);
    }

    return s.substr(start, maxLength);
}

int main() {
    string s;
    getline(cin, s);

    cout << longestPalindrome(s) << '\n';

    return 0;
}

