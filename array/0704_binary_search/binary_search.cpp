#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    // vector<int> 动态整数数组（向量），可以理解为 “长度能自动变化的 int 数组”；
#if 0
    int search(vector<int>& nums, int target) {
        for (int i = 0; i < nums.size(); i++) {
            if (nums[i] == target) {
                return i;
            }
        }
        return -1;
    }
#endif
    int search(vector<int>& nums, int target) {
        int left = 0, right = nums.size() - 1;
        while (left <= right) {
            int mid = left + ((right - left) / 2);
            if (nums[mid] > target) {
                right = mid - 1;
            }
            else if (nums[mid] < target) {
                left = mid + 1;
            }
            else return mid;
        }
        return -1;
    }

    

};

int main() {
    vector<int> nums = { -1, 0, 3, 5, 9, 12 };
    int target = 2;

    Solution s;
    int ret = s.search(nums, target);
    cout << "ret: " << ret << endl;
    return 0;
}