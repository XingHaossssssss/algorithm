#include <stdio.h>
#include <stdlib.h>

/*
// 自己写解法成功
int removeElement(int* nums, int numsSize, int val) {
    int i = 0, n = 0, count  = numsSize;
    while (i < numsSize) {
        if (val == nums[i]) {
            int last = numsSize - 1;
            int tmp = nums[last];
            nums[last] = val;
            nums[i] = tmp;
            numsSize--;
            n++;
        }
        i++;
    }
    return count - n;
}

int compare(const void* a, const void* b) {
    int num1 = *(const int*)a;
    int num2 = *(const int*)b;
    // 升序 / 降序
    return num1 - num2;
}


int main() {
    // int nums[] = { 3, 2, 2, 3 };
    // int val = 3;

    int nums[] = {0, 1, 2, 2, 3, 0, 4, 2};
    int val = 2;

    int numsSize = sizeof(nums) / sizeof(nums[0]);
    qsort(nums, numsSize, sizeof(int), compare);

    int ret = removeElement(nums, numsSize, val);
    printf("%d\n", ret);

    printf("[");
    for (int i = 0; i < ret; i++) {
        printf("%d", nums[i]);
        if (i != ret - 1) printf(", ");
    }
    printf("]\n");
    return 0;
}
*/

/*
思路及算法：
题目要求删除数组中等于val的元素，因此输出的数组长度一定小于等于输入数组的长度，可以直接把输出的数组直接写在输入数组上。
使用双指针：右指针right指向当前将要处理的元素，左指针left指向下一个将要复制的位置（最后做指针的位置就是要求的不等于val数组的长度）
- 如果右指针指向的元素不等于 val，那么它一定是输出数组的元素 ，所以将右指针指向的元素复制到左指针的位置，然后将左右指针同时右移
- 如果右指针指向的元素等于 val，那么它不能出现在输出数组中，所有将右指针右移，左指针不动
整个过程保持不变的性质是: 区间[0, left)中的元素都不等于val。
当右指针遍历完输入数组时，左指针left的值就是输出数组的长度
这样的算法在最坏的情况下（输入数组中没有元素等于val），左右指针个遍历了数组一遍
复杂度分析：
- 空间复杂度：O(n)，其中n为序列长度，最多遍历序列两次
- 时间复杂度: O(1), 只需要常熟的空间保存若干变量
*/
// 快慢指针 双指针
int remove_element(int* nums, int numsSize, int val) {
    int slow = 0;
    for (int first = 0; first < numsSize; first++) {
        if (nums[first] != val)
            nums[slow++] = nums[first];
    }
    return slow;
}

/*
双指针优化
思路：
如果要移除的元素恰好在数组的开头，
如序列[1, 2, 3, 4, 5]，当val为1时，需要把每一个元素都左移一位，
题中说：元素的顺序可以改变，实际上可以直接将最后一个元素5移动到序列开头，取代元素1，得到序列[5, 2, 3, 4]
这种优化在序列中val元素的数量较少时非常有效
实现方面，使用双指针，两个指针初始时分别位于数组的首尾，向中间移动遍历该序列

算法：
如果左指针left指向的元素等于val，将右指针right指向的元素复制到左指针left的位置，然后右指针左移一位，
如果复制过来的元素恰好也等于val，可以继续把右指针right指向的元素的值复制过来（左指针left指向的等于val的元素的位置继续被覆盖），直到左指针指向的元素不等于val为止。
当左指针left和右指针right重合的适合，左右指针遍历完数组中所有的元素

最坏的情况值遍历数组一次，避免需要保留的元素的重复复制操作
*/
int removeElement(int* nums, int numsSize, int val) {
    int left = 0, right = numsSize;
    while (left < right) {
        if (nums[left] == val) {
            nums[left] = nums[right-1]; // [)
            right--;
        }
        else {
            left++;
        }
    }
    return left;
}

int main() {
    int nums[] = { 3, 2, 2, 3 };
    int val = 3;

    // int nums[] = {0, 1, 2, 2, 3, 0, 4, 2};
    // int val = 2;


    int numsSize = sizeof(nums) / sizeof(nums[0]);

    int ret = removeElement(nums, numsSize, val);
    printf("%d\n", ret);

    printf("[");
    for (int i = 0; i < ret; i++) {
        printf("%d", nums[i]);
        if (i != ret-1) {
            printf(", ");
        }
    }
    printf("]\n");
}