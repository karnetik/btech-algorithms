#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<vector<int>> threeSum(vector<int>& arr) {
    vector<vector<int>> result;

    sort(arr.begin(), arr.end());

    int n = arr.size();

    for (int i = 0; i < n - 2; i++) {
        if (i > 0 && arr[i] == arr[i - 1]) {
            continue;
        }

        int left = i + 1;
        int right = n - 1;

        while (left < right) {
            long long sum = (long long)arr[i] +
                            arr[left] + arr[right];

            if (sum == 0) {
                result.push_back({
                    arr[i], arr[left], arr[right]
                });

                left++;
                right--;

                while (left < right &&
                       arr[left] == arr[left - 1]) {
                    left++;
                }

                while (left < right &&
                       arr[right] == arr[right + 1]) {
                    right--;
                }
            }
            else if (sum < 0) {
                left++;
            }
            else {
                right--;
            }
        }
    }

    return result;
}

int main() {
    int n;
    cin >> n;

    vector<int> arr(n);

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    vector<vector<int>> result = threeSum(arr);

    for (const auto& triplet : result) {
        cout << triplet[0] << " "
             << triplet[1] << " "
             << triplet[2] << '\n';
    }

    if (result.empty()) {
        cout << "No triplets found\n";
    }

    return 0;
}

