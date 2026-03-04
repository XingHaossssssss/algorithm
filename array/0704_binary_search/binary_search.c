#include <stdio.h>

// 数组num为升序数组
#if 0
// 时间复杂度 O(1) 击败27%
int search(int* nums, int numsSize, int target) {
    for (int i = 0; i < numsSize; i++) {
        if (nums[i] == target) {
            return i;
        }
    }

    return -1;
}
#endif

#if 0
// O(log(n))
int search(int* nums, int numsSize, int target) {
    int left = 0, right = numsSize - 1;

    // [left, right]
    while (left <= right) {
        int mid = left + ((right - left) / 2);
        if (nums[mid] > target) right = mid - 1; // [l, r]
        else if (nums[mid] < target) left = mid + 1;
        else return mid;
    }

    return -1;
}
#endif

// O(log(n))
int search(int* nums, int numsSize, int target) {
    int left = 0, right = numsSize;

    // [left, right)
    while (left < right) {
        int mid = left + ((right - left) / 2);
        if (nums[mid] > target) right = mid; // [l, r)
        else if (nums[mid] < target) left = mid + 1;
        else return mid;
    }

    return -1;
}


int b_search(int* nums, int numSize, int target) {
    int left = 0, right = numSize;
    while (left < right) {
        int mid = left + ((right - left) / 2);
        if (nums[mid] > target) right = mid;
        else if (nums[mid] < target) left = mid + 1;
        else return mid;
    }
    return -1;
}

int main() {
    // 有序数组无重复元素
    // int nums[] = { -1 };
    // int target = -1;

    int nums[] = { -1, 0, 3, 5, 9, 12 };
    int target = 2;
    int numsSize = sizeof(nums) / sizeof(nums[0]);
    int ret = b_search(nums, numsSize, target);
    printf("ret: %d", ret);
    return 0;
}