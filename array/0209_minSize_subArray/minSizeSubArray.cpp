#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    int minSubArrayLen1(int s, vector<int>& nums) {
        int n = nums.size();
        int ans = INT_MAX;
        for (int i = 0; i < n; i++) {
            int sums = 0;
            for (int j = i; j < n; j++) {
                sums += nums[j];
                if (sums >= s) {
                    ans = min(ans, j-i+1);
                    break;
                }
            }
        }
        return ans == INT_MAX ? 0 : ans;
    }

    int minSubArrayLen2(int s, vector<int> nums) {
        int n = nums.size();
        if (n == 0) return 0;

        int ans = INT_MAX;

        // 前缀和计算
        vector<int> sums(n + 1, 0);
        for (int i = 1; i <= n; i++) {
            sums[i] = sums[i-1] + nums[i - 1];
        }

        // 二分查找最小子数组
        for (int i = 1; i <= n; i++) {
            int target = s + sums[i - 1];
            // lower_bound 有序区间内查找第一个大于等于target的元素的迭代器 找不到返回 end()
            auto bound = lower_bound(sums.begin(), sums.end(), target);
            if (bound != sums.end()) {
                // 迭代器转下标：bound - sums.begin() 就是对应的下标
                ans = min(ans, static_cast<int>((bound - sums.begin()) - (i - 1)));
            }
        }

        return ans == INT_MAX ? 0 : ans;
    }

    int minSubArrayLen(int s, vector<int> nums) {
        if (nums.size() == 0) return 0;
        int left = 0, right = 0, sum = 0, ans=INT_MAX;
        while (right < nums.size()) {
            sum += nums[right];
            while (sum >= s) {
                ans = min(ans, right- left + 1);
                sum -= nums[left];
                left += 1;
            }

            right += 1;
        }
        return ans == INT_MAX ? 0:ans;
    }
};

int main() {
    vector<int> nums = { 2, 3, 1, 2, 4, 3 };
    int val = 7;
    Solution s;
    cout << s.minSubArrayLen(val, nums) << endl;
    return 0;
}