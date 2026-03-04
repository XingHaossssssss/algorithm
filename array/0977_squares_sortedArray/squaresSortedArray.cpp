#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// 双指针
class Solution {
public:
    vector<int> sortedSquares1(vector<int>& nums) { // 引用传递 避免拷贝开销，直接处理原数组
        int n = nums.size();
        vector<int> returnNums(n);  // 带参数的构造函数
        int left = 0, right = n - 1, pos = right;
        while (left <= right) {
            int nums1 = nums[left] * nums[left];
            int nums2 = nums[right] * nums[right];
            if (nums1 > nums2) {  // l > r
                returnNums[pos] = nums1;
                left++;
            }
            else {
                returnNums[pos] = nums2;
                right--;
            }
            pos--;
        }
        return returnNums;
    }

    // 动态数组容器 模板参数类型为整型
    vector<int> sortedSquare(vector<int>& nums) {
        vector<int> returnNums; // 默认构造函数
        for (int num : nums) {
            returnNums.push_back(num * num);
        }

        sort(returnNums.begin(), returnNums.end());
        return returnNums;
    }
};

int main() {
    vector<int> nums = { -4,-1,0,3,10 };
    Solution s;
    vector<int> ret = s.sortedSquares1(nums);
    cout << "[ ";
    for(int i=0; i<ret.size(); i++) {
        cout << ret[i];
        if (i != ret.size() - 1) {
            cout << ", ";
        }
    }
    cout << " ]" << endl;
    return 0;
}