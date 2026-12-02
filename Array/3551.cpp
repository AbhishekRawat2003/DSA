#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;

class Solution {
public:
    int minSwaps(vector<int>& nums) {
        int n = nums.size();

        // {digit sum, number, original index}
        vector<array<int, 3>> target;
        target.reserve(n);

        for (int i = 0; i < n; i++) {
            int num = nums[i];
            int sum = 0;

            while (num > 0) {
                sum += num % 10;
                num /= 10;
            }

            target.push_back({sum, nums[i], i});
        }

        // Sort by digit sum, then by number
        sort(target.begin(), target.end());

        vector<bool> visited(n, false);
        int ans = 0;

        for (int i = 0; i < n; i++) {
            if (visited[i]) {
                continue;
            }

            int j = i;
            int length = 0;

            while (!visited[j]) {
                visited[j] = true;
                j = target[j][2];
                length++;
            }

            ans += length - 1;
        }

        return ans;
    }
};


int main()
{
    vector<int> nums = {18, 43, 34, 16};
    Solution s;
    cout << s.minSwaps(nums) << endl;
}