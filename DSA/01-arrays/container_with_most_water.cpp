#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int maxArea(const vector<int>& height) {
    int left = 0;
    int right = height.size() - 1;

    int maxWater = 0;

    while (left < right) {
        int width = right - left;

        int currentHeight = min(height[left], height[right]);

        int area = width * currentHeight;

        maxWater = max(maxWater, area);

        if (height[left] < height[right]) {
            left++;
        } else {
            right--;
        }
    }

    return maxWater;
}

int main() {
    int n;
    cin >> n;

    vector<int> height(n);

    for (int i = 0; i < n; i++) {
        cin >> height[i];
    }

    cout << maxArea(height) << '\n';

    return 0;
}

