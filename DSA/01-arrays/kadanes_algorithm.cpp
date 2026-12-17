
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

long long kadanesAlgorithm(const vector<int>& arr) {
    long long currentSum = arr[0];
    long long maxSum = arr[0];

    for (int i = 1; i < arr.size(); i++) {
        currentSum = max((long long)arr[i],
                         currentSum + arr[i]);

        maxSum = max(maxSum, currentSum);
    }

    return maxSum;
}

int main() {
    int n;
    cin >> n;

    vector<int> arr(n);

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    cout << kadanesAlgorithm(arr) << '\n';

    return 0;
}

