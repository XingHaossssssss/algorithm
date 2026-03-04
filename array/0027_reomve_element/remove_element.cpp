#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    int removeElement(vector<int>& nums, int val) {
        int n = nums.size();
        int left = 0;
        for (int right = 0; right < n; right++)
            if (nums[right] != val) {
                nums[left++] = nums[right];
            }

        return left;
    }

    int removeElementOptimize(vector<int>& nums, int val) {
        int right = nums.size();
        int left = 0;
        while (left < right) {
            if (nums[left] == val) {
                nums[left] = nums[right - 1];
                right--;
            }
            else {  
                left++;
            }
        }
        return left;
    }
};


int main() {
    vector<int> nums = { 3, 2, 2, 3 };
    int val = 3;

    // vector<int> nums = { 0, 1, 2, 2, 3, 0, 4, 2 };
    // int val = 2;
    Solution s;
    int ret = s.removeElementOptimize(nums, val);
    cout << ret << endl;
    cout << "[";
    for (int i = 0; i < ret; i++) {
        cout << nums[i];
        if (i != ret - 1)
            cout << ", ";
    }
    cout << "]" << endl;
    return 0;
}
