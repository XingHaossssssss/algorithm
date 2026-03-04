
#include <stdio.h>

// 数组，相邻不能相加，去最大值
int dp(int* nums, int numSize) {
    if (numSize <= 0) return 0;
    else if (numSize < 1) return nums[0];
    int dp[numSize];
    dp[0] = nums[0];
    dp[1] = nums[0] > nums[1] ? nums[0] : nums[1];
    for (int i = 2; i < numSize; i++) {
        dp[i] = nums[i] + dp[i - 2] > dp[i - 1] ? nums[i] + dp[i - 2] : dp[i - 1];
    }

    return dp[numSize - 1];
}

int main() {
    int nums1[] = { 1, 2, 3, 1 };    // 4=1+3
    int nums2[] = { 2, 7, 9, 3, 1 }; // 12=2+9+1

    printf("%d\n", dp(nums1, sizeof(nums1) / sizeof(nums1[0])));
    printf("%d\n", dp(nums2, sizeof(nums2) / sizeof(nums1[0])));
}