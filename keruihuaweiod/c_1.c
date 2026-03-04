/*
题目：统计活跃员工数量
输入描述：
int[] employeeIDs 员工唯一ID
int[] longs 员工登录时间戳
int[] logouts 员工登出时间戳 相对时间
String["work", "meeting", "break"] activities  员工活动类型
int start 查询开始的时间戳
int end 查询结束的时间戳
String activityType 需要过滤的活动类型
输出描述
int 给定时间段内特定活动类型的不同活跃员工数量
数据内各元素一一对应，且各数组内元素非空，时间戳重合不算符合要求

示例1
输入
101 202 303               employeeIDs
30 60 90                  longs
40 70 100                 logouts
work meeting break        activities
20                       start
100                      end
work                     需要过滤的活动类型
输出
1
说明
employeeIDs = [101, 202, 303], logins = [30, 60, 90], logouts = [40, 70, 100], activities = ["work", "meeting", "break"], start = 20, end = 100, activityType = "work"
在时间区间[20, 100]内，有一个员工（ID为101）进行了"work"活动

示例2
输入
101 202 303 404 505
7 10 15 20 25
12 18 22 28 30
work meeting break work meeting
5
24
work
输出
2
说明
employeeIDs = [101, 202, 303, 404, 505], logins = [7, 10, 15, 20, 25], logouts = [12, 18, 22, 28, 30], activities = ["work", "meeting", "break", "work", "meeting"], start = 5, end = 24, activityType = "work"
在时间区间[5, 24], 有两个

示例3
输入
505
50
50
work
50
50
work
输出
0
说明
时间点重合不算符合要求
*/


/*
    1. 暴力加双循环，匹配活动类型，在匹配活动时间     时间：O(n2) 空间O(1)
    2. 先筛选O(n)再去重O(nlogn)，排序+去重防止id相同，    o(nlogn) o(n) 条件 活动类型匹配 && 时间区间重叠:
    3. 哈希扫描一次  o(n) 一次扫描记录并匹配 不用排序去重

login < end && logout > start

*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXN 10000
#define STRLEN 32
/*如果 HASH_SIZE 是：2 的幂或非质数 👉 很容易产生 聚集冲突,因为取余2的倍数相当于去低n位，编号容易重复
质数的好处：均匀分布\探测次数少\性能稳定*/
#define HASH_SIZE 200003 // 哈希桶数量

int emplyeeIDs[MAXN];
int logins[MAXN];
int logouts[MAXN];
char activities[MAXN][STRLEN];
int cnt = 0;

int hash_table[HASH_SIZE];

void hash_init() {
    for (int i = 0; i < HASH_SIZE; i++) {
        hash_table[i] = -1;
    }
}

int hash_insert(int key) {
    int h = key % HASH_SIZE;
    if (h < 0) h += HASH_SIZE;

    while (hash_table[h] != -1) {
        if (hash_table[h] == key) return 0;
        h = (h + 1) % HASH_SIZE; // 冲突解决，线性探测法，当前槽被占用，就到下一个槽，如果是最后就到开头
    }
    hash_table[h] = key;
    return  1;
}

// 解析一行int
void parse_int_line(int* arr, int* n) {
    char buf[4096];
    fgets(buf, sizeof(buf), stdin);

    char* token = strtok(buf, " \n");
    *n = 0;
    while (token) {
        arr[(*n)++] = atoi(token);
        token = strtok(NULL, " \n");
    }
}

// 解析一行string
void parse_str_line(char arr[][STRLEN], int n) {
    char buf[4096];
    fgets(buf, sizeof(buf), stdin);

    char* token = strtok(buf, " \n");
    int i = 0;
    while (token && i<n) {
        strncpy(arr[i++], token, STRLEN - 1);
        token = strtok(NULL, " \n");
    }
}


int main() {
    // 用 fgets + strtok 解析不定长数组
    parse_int_line(emplyeeIDs, &cnt);
    int tmp;
    parse_int_line(logins, &tmp);
    parse_int_line(logouts, &tmp);
    parse_str_line(activities, tmp);
    int start, end;
    scanf("%d", &start);
    scanf("%d", &end);
    char at[STRLEN];
    scanf("%s", at);

    hash_init();
    int res = 0;
    for (int i = 0; i < cnt; i++) {
        if (strcmp(activities[i], at))
            continue;

        if (end > logins[i] && start < logouts[i]) {
            if (hash_insert(emplyeeIDs[i])) res++;
        }
    }

    printf("%d", res);
    return 0;
}