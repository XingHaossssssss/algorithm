#include <stdio.h>
#include <limits.h>
#include <math.h>
#include <stdlib.h>
/*
[力扣题目链接](https://leetcode.cn/problems/minimum-size-subarray-sum/)

给定一个含有 n 个正整数的数组和一个正整数 s ，找出该数组中满足其和 ≥ s 的长度最小的 连续 子数组，并返回其长度。如果不存在符合条件的子数组，返回 0。
*/

/*
方法一
暴力破解 遍历不断更新子数组的长度 超出时间限制
时间复杂度: O(n2) n是数组长度
空间复杂度: O(1)
*/
int minSubArrayLen1(int target, int* nums, int numsSize) {
    if (numsSize == 0) return 0;
    int ans = INT_MAX;

    for(int i=0; i<numsSize; i++) {
        int sum =0;
        for(int j=i; j<numsSize; j++) {
            sum += nums[j];
            if (sum >= target) {
                ans = fmin(ans, j - i + 1);
                break;  // 找长度最短
            }

        }
    }
    return ans == INT_MAX ? 0 : ans;
}

/*
方法二
方法一的时间复杂度是O(n2)，因为在确认每个子数组的开始下标后，找到长度最小的子数组要O(n)时间
如果使用二分查找，则可以将时间优化到O(logn)
为了使用二分查找，需要创建一个数组sums用于存储数组nums的前缀和，
其中sums[i]标识从nums[0]到nums[i-1]的元素和。
得到前缀和之后，对每个开始下标i，通过二分查找得到大于或等于i的最小下标bound，使s=sums[bound] - sums[i-1] >= target
s >= target + sums[i-1]
并更新子数组的最小长度，此时子数组的长度为bound - (i-1)
因为题目确保了数组中的每个元素都为正数，所以 前缀和 一定是递增的，可以用二分
nums = { 2, 3, 1, 2, 4, 3 }   target = 7
sums = { 0, 2, 5, 6, 8, 12, 15}
*/
int lowerBound(int* sums, int l, int r, int s) {
    if (sums[r] < s) return -1; // 子数组所有项和都小于target  sums[r] - sums[i - 1] >= target
    while (l < r) {
        int mid = (l + r) >> 1;
        if (sums[mid] >= s) 
            r = mid;
        else
            l = mid + 1;
    }
    return l;
}
int minSubArrayLen2(int target, int* nums, int numsSize) {
    if (numsSize == 0)
        return 0;
    int ans = INT_MAX;
    int* sums = (int*)malloc(sizeof(int) * numsSize + 1); // 前n个数的和
    for (int i = 1; i <= nlumsSize; i++) {
        sums[i] = sums[i - 1] + nums[i - 1];
    }

    for (int i = 1; i <= numsSize; i++) {
        int s = target + sums[i - 1]; // 从i-1到下标bound的和小于等于target  s-sums[i-1] = target
        int bound = lowerBound(sums, 1, numsSize, s);
        if (bound != -1) ans = fmin(ans, bound - (i - 1));
    }

    return ans == INT_MAX ? 0 : ans;
}

/*
方法三： 滑动窗口
方法一和方法二中，都是每次确定子数组的开始下标，然后得到长度最小的子数组，因此时间复杂度较高。
为降低时间复杂度，使用滑动窗口
定义两个指针left和right标识子数组（滑动窗口）的开始位置和结束位置，sum存储子数组中的元素和
初始状态，left和right都为0，sum为0
每一轮迭代，将nums[right]加到sum，如果sum>=target，则更新子数组的最小长度r-l+1，然后将sums[left]从sums中减去并将left右移
直到sum<struct MyStruct
此过程中同样更新子数组的最小长度，每一轮迭代最后，将right右移
*/
int minSubArrayLen(int target, int* nums, int numsSize) {
    if (numsSize == 0) return 0;
    int ans = INT_MAX;
    int left = 0, right = 0, sum = 0;
    while (right < numsSize) {
        sum += nums[right];
        while (sum >= target) {
            ans = fmin(ans, right - left + 1);
            sum -= nums[left];
            left++;
        }
        right++;
    }
    return ans == INT_MAX ? 0 : ans;
}


int main() {
    // int nums[] = { 2, 3, 1, 2, 4, 3 };
    // int val = 7;

    int nums[] = { 1,1,1,1,1,1,1,1 };
    int val = 11;

    // int nums[] = { 1, 4, 4 };
    // int val = 4;

    int nusSize = sizeof(nums) / sizeof(nums[0]);
    int ret = minSubArrayLen(val, nums, nusSize);
    printf("%d", ret);
    return 0;
}