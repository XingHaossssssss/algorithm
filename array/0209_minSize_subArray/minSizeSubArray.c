#include <stdio.h>

/*
[力扣题目链接](https://leetcode.cn/problems/minimum-size-subarray-sum/)

给定一个含有 n 个正整数的数组和一个正整数 s ，找出该数组中满足其和 ≥ s 的长度最小的 连续 子数组，并返回其长度。如果不存在符合条件的子数组，返回 0。
*/

/*
[2, 3, 1, 2, 4, 3] 7
左右指针分别从第一项和第二项开始
初始化的连续子数组和为左右指针的和
右指针移动遍历数组
*/
int minSubArraylen(int target, int* nums, int numsSize) {
    if (numsSize < 2) {
        return nums[0] > target ?  1 : 0;
    }

    int left = 0, right = 1;
    int sum = nums[left] + nums[right];
    int len = -1;
    while(right < numsSize) {
        if (sum < target) {
            sum += nums[++right];
        }
        else {
            sum -= nums[left++];
            len = right - left + 1;
        }

        if (left == right) {
            right++;
            if (right == numsSize) break;
        }
        printf("%d %d %d %d\n", sum, left, right, len);
    }
    return len > 0 ? len : 0;
}

int main() {
    int nums[] = { 2, 3, 1, 2, 4, 3 };
    int val = 7;

    int nusSize = sizeof(nums) / sizeof(nums[0]);
    int ret = minSubArraylen(val, nums, nusSize);
    printf("%d", ret);
    return 0;
}