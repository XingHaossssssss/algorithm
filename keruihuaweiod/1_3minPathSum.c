/*
给定一个包含非负整数的 m x n 网格 grid ，请找出一条机器人从左上角到右下角的路径，使得路径上的数字总和为最小。
说明：一个机器人每次只能向下或者向右移动一步。
*/

// 动态规划 Dynamic Programming
/*
    dp[i][j]代表从左上角(0,0)到当前格子i,j的最短路径和
    1. 初始化起点 dp[0][0] = gridp[0][0]，即机器人从起点出发时的路径和就是该点的值
    2. 机器人只能从上面或者左边到达当前位置，因此可以通过状态转移来填充DP数组
        dp[i][j] = grid[i][j] + MIN(dp[i-1][j], dp[i][j-1])，即当前位置的最短路径和等于该点的值加上 从左方或上方到达的最小路径和
    3. 最后 dp[m-1][n-1] 即为从左上角到右下角的最短路径和

    边界条件
     第一行只能从最左边移动过来，所以对于第一行的每个dp[0][j] = dp[0][j-1] + grid[0][j]
     第一列只能从最上边移动过来，所以对于第一列的每个dp[i][0] = dp[i-1][o] + grid[i][0]
*/

#include <stdio.h>
#include <stdlib.h>
#define MIN(a, b) (a < b ? a : b)

int minPathSum(int** grid, int m, int n) {
    int dp[m][n]; // 动态规划数组

    dp[0][0] = grid[0][0];

    // 填充第一行
    for (int j = 1; j < n; j++) {
        dp[0][j] = dp[0][j - 1] + grid[0][j];
    }

    // 填充第一列
    for (int i = 1; i < m; i++) {
        dp[i][0] = dp[i - 1][0] + grid[i][0];
    }

    // 填充剩余位置
    for (int i = 1; i < m; i++) {
        for (int j = 1;j < n;j++) {
            dp[i][j] = grid[i][j] + MIN(dp[i - 1][j], dp[i][j - 1]);
        }
    }

    return dp[m - 1][n - 1];
}

int main() {
    int m = 3, n = 3;
    int grid[3][3] = {
        {1, 3, 1},
        {1, 5, 1},
        {4, 2, 1}
    };
    // int m = 2, n = 3;
    // int grid[2][3] = {
    //     {1, 2, 3},
    //     {4, 5, 6}
    // };


    // 动态分配内存，适配 int** 类型 
    // 静态数组大小是固定的，元素存储在栈上，直接传参会导致参数类型不匹配
    int** grid_ptr = (int**)malloc(m * sizeof(int*));
    for (int i = 0; i < m; i++) {
        grid_ptr[i] = grid[i];
    }


    int sum = minPathSum(grid_ptr, m, n);
    printf("min path sum: %d\n", sum);
}