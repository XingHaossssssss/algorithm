/*
# 无重复字符的最长字符串
- 给定一个字符串 s ，请你找出其中不含有重复字符的 最长子串 的长度。
*/

#include <stdio.h>
#include <string.h>
#include <stdint.h>

// 滑动窗口+字符哈希表 O(n)
/*
 [l, r]的滑动窗口中无重复的字符串，r右移动，l随着r更新位置
 字符哈希表 快速记录，查询字符的位置，避免嵌套循环检查
*/
int get_substring_norepeatc_len(const char* str) {
    if (!str || *str == '\0') {
        return 0;
    }

    uint8_t chash[128]; // 记录字符最后出现的位置 位置
    memset(chash, 0xFF, sizeof(chash));

    const uint8_t* s = (const uint8_t*)str;
    // lr都是下标 r：滑动窗口的右边界（遍历字符串的指针）；l：滑动窗口的左边界（保证窗口内无重复字符）； 
    int l = 0, r = 0, max_len = 0;
    int len = strlen(s);
    for (;r < len; ++r) {
        uint8_t c = s[r];
        // 统一转为小写（不区分大小写）
        if (c >= 'A' && c <= 'Z') {
            c += 32;
        }

        // 若字符已经出现在窗口内，更新左边界
        if (chash[c] != 0xFF && (r-chash[c]) <= (r-l)) {
            l = chash[c] + 1; // 核心缩窗操作: 把左边界移到「重复字符上一次出现位置的下一位」，确保窗口内无重复。
        }
        chash[c] = r;  // chash[c]： 记录字符最后出现的位置
        int curr_len = r - l + 1;
        max_len = curr_len > max_len ? curr_len : max_len;
    }

    return max_len;
}

int lengthOfLongestSubString(const char* str) {
    if (!str || *str == '\0') return 0;

    uint8_t hash[128] = { 0 };
    int l = 0, max_len = 0;
    int str_len = strlen(str);

    for (int r = 0; r < str_len; ++r) {
        uint8_t c = (uint8_t)str[r]; // 要显示转换
        hash[c] += 1;
        while (hash[c] > 1) {  // 把左边的从hash数组中减去，然后移动左边界，指导当前字符作为索引的哈希值小于1
            hash[(uint8_t)str[l]] -= 1;
            l += 1;
        }
        max_len = max_len > r - l + 1 ? max_len : r - l + 1;
    }

    return max_len;
}

int main() {
    char* str[] = { "abcabcbb", "bbbbb", "pwwkew", "", NULL};
    int i = 0;
    while (str[i]) {
        printf("s1:%d\n", get_substring_norepeatc_len(str[i]));
        printf("s2:%d\n", lengthOfLongestSubString(str[i]));
        i++;
    }
    return 0;
}