/*
[力扣题目链接](https://leetcode.cn/problems/squares-of-a-sorted-array/)

给你一个按 非递减顺序 排序的整数数组 nums，返回 每个数字的平方 组成的新数组，要求也按 非递减顺序 排序。

示例 1：
* 输入：nums = [-4,-1,0,3,10]
* 输出：[0,1,9,16,100]
* 解释：平方后，数组变为 [16,1,0,9,100]，排序后，数组变为 [0,1,9,16,100]

示例 2：
* 输入：nums = [-7,-3,2,3,11]
* 输出：[4,9,9,49,121]

*/
#include <stdio.h>
#include <stdlib.h>


/*
方法一
将数组中的元素平方后排序
时间复杂度：O(nlogn)，n是数组nums的长度
空间复杂度：O(logn)，除储存数组以外，还需要将O(logn)的栈空间进行排序
*/
int compare(const void* a, const void* b) {
    int num1 = *(int*)a, num2 = *(int*)b;
    return num1 - num2; // 递增
}

int* sortedSquaresSelf(int* nums, int numsSize, int* returnSize) {
    *returnSize = numsSize;
    int* rets = malloc(numsSize * sizeof(int));
    
    for (int i = 0; i < numsSize; i++) {
        rets[i] = nums[i] * nums[i];
    }

    qsort(rets, numsSize, sizeof(int), compare);
    return rets;
}

/*
方法二 升序数组找负数位置进行排序 双指针 最后一个负数和第一个非负数位置
分三种情况：
1. 全负数
2. 全正数
3. 混合，比较双指针大小插入新数组

题目说明 数组 nums 已经按照升序排序，
如果数组nums中的所有数都是非负数，每个数平方后，数组仍升序
如果数组nums中的所有数都是负数，每个数平方后，数组降序

如果能够找到数组nums中负数与正数的分界线，就可以使用类似 归并排序 的方法了
设neg为数组nums中负数与非负数的分界线，
nums[0] -> nums[neg] 均为负数
nums[neg+1] -> nums[n-1] 均为非负数
将数组nums中的数平方后，那么num[0] 到 nums[neg] 单调递减，nums[neg+1] 到 nums[n-1] 单调递增
已经得到两个有序的子数组，可以使用归并排序，使用指针分别指向 neg 和 neg + 1
每次比较两个指针对应的数，选择较小的那个放入答案并移动指针。当某一指针移至边界时，将另一指针还未遍历到的数一次放入答案

时间复杂度: O(n)，其中n是数组nums的长度
空间复杂度：O(1)，除了存储答案的数组以外，只需要维护常量空间
*/
int* sortedSquares1(int* nums, int numsSize, int* returnSize) {
    int* returnNums = malloc(numsSize * sizeof(int));
    int neg = -1;
    for (int i = 0; i < numsSize; i++) {
        if (nums[i] < 0) {
            neg = i;
        }
        else {
            break;
        }
    }

    *returnSize = 0;
    int i = neg;
    int j = neg + 1;
    while (i >= 0 || j < numsSize) {
        if (i < 0) {
            // 全非负数
            returnNums[(*returnSize)++] = nums[j] * nums[j];
            j++;
        }
        else if (j == numsSize) {
            // 全负数
            returnNums[(*returnSize)++] = nums[i] * nums[i];
            i--;
        }
        else if (nums[i] * nums[i] < nums[j] * nums[j]) {
            printf("%d\n", nums[j]);
            returnNums[(*returnSize)++] = nums[i] * nums[i];
            i--;
        }
        else {
            returnNums[(*returnSize)++] = nums[j] * nums[j];
            j++;
        }
    }

    return returnNums;
}

/*
方法三：双指针
使用两个指针分别指向0和n-1，每次比较两个指针对应的数，选择较大的那个逆序放入答案并移动指针
这是个升序数组后一个肯定比前一个大

时间复杂度: O(n)，其中n是数组nums的长度
空间复杂度: O(1), 处理存储答案数组外，只需要维护常量空间
*/
int* sortedSquares(int* nums, int numsSize, int* returnSize) {
    int* returnNums = malloc(numsSize * sizeof(int));
    *returnSize = numsSize;
    int left = 0, right = numsSize - 1, pos = (*returnSize) - 1;
    while (left <= right) {
        if (nums[left] * nums[left] > nums[right] * nums[right]) {
            returnNums[pos] = nums[left] * nums[left];
            left++;
        }
        else {
            returnNums[pos] = nums[right] * nums[right];
            right--;
        }
        pos--;
    }
    return returnNums;
}

int main() {
    int nums[] = { -4,-1,0,3,10 };
    // int nums[] = { -7,-3,2,3,11 };
    // int nums[] = { -5,-3,-2,-1 };
    printf("[");
    int numsSize = sizeof(nums) / sizeof(nums[0]), returnSize = 0;
    for (int i = 0; i < numsSize; i++) {
        printf("%d", nums[i]);
        if (i != numsSize - 1)
                printf(", ");
    }
    printf("]\n");

    int* ret = sortedSquares(nums, numsSize, &returnSize);
    printf("[");
    for (int i = 0; i < returnSize; i++) {
        printf("%d", ret[i]);
        if (i != returnSize - 1)
            printf(", ");
    }
    printf("]\n");
    return 0;
}