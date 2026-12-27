#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

vector<int> twoSum(const vector<int>& arr, int target) {
    unordered_map<int, int> mp;

    for (int i = 0; i < arr.size(); i++) {
        int complement = target - arr[i];

        if (mp.find(complement) != mp.end()) {
            return {mp[complement], i};
        }

        mp[arr[i]] = i;
    }

    return {};
}

int main() {
    int n, target;
    cin >> n;

    vector<int> arr(n);

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    cin >> target;

    vector<int> result = twoSum(arr, target);

    if (result.empty()) {
        cout << "No solution found\n";
    } else {
        cout << result[0] << " " << result[1] << '\n';
    }

    return 0;
}

