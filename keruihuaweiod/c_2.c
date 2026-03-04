/*
题目：抓人游戏
输入描述：第一行3个数字N，L，K，D 标识矩阵M X N (N<100)
抓人的在第L行K列的位置，D标识需要在D步抓到人
第二行为举证内容，有若干0(空地), 1(其他人), 0xf(障碍物)组成
输出描述，返回D步之内步数最的小朋友的坐标位置(X, Y)，如果抓不到就范围(-1, -1)，用例保证步数最少的只有一个
可以斜着走
示例1
输入
6 0 0 3
0 0 f 1 0 0
0 0 f 0 0 0
0 0 0 0 1 0
0 0 1 0 0 0
0 0 0 1 0 0
0 0 0 0 0 0
输出
3.2

示例2
输入
6 0 0 3
0 0 0 0 0 0
0 0 0 0 0 0
0 0 0 0 0 0
0 0 0 0 0 0
0 0 0 1 0 0
0 0 0 1 0 0
输出
-1.-1
从0,0开始 3步抓不到返回-1,-1
*/

/* 最短步数搜索 */ 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_N 100 // 矩阵最大边长
#define OBS  0XF    // 障碍值


// 方向数组
/*
(-1,-1) (-1,0) (-1,1)
( 0,-1)   X    ( 0,1)
( 1,-1) ( 1,0) ( 1,1)

*/
int dx[] = { -1, 1, -1, 0, 0, 1, 1, 1 }; // 上(左中右) 左 右 下(左中右)
int dy[] = { -1, 0, 1, -1, 1, -1, 0, 1};

struct queue {
    int x;
    int y;
    int step; // 从起点走到这步用了多少步
};


/*
    在一个NxN网格图中，从起点start_x，start_y出发
    在最多D步之内，绕开障碍物 OBS，找到 步数最少的一个目标点 matrix[x][y] == 1
    无权图最短路径问题，BFS 广度优先搜索
*/
void bfs(int matrix[MAX_N][MAX_N], int n, int start_x, int start_y, int d, int* x, int* y) {
    // 初始化访问数组，标记是否已经访问
    int visited[MAX_N][MAX_N] = { 0 }; // 防止走回头路
    struct queue q[MAX_N * MAX_N];
    int front = 0, rear = 0;

    // 起点入队
    q[rear].x = start_x;
    q[rear].y = start_y;
    q[rear].step = 0;
    rear++;
    visited[start_x][start_y] = 1;

    while (front < rear) {
        // 按入队顺序，一个一个取点出来扩展
        struct queue curr = q[front++];
        if (curr.step > d) continue; // 步数减枝，超过D的直接丢弃

        // 第一个被访问到的目标点，是步数最少的
        if (matrix[curr.x][curr.y] == 1) {
            *x = curr.x;
            *y = curr.y;
            return;
        }

        // 遍历8个方向 图的边
        for (int i = 0; i < 8; i++) {
            int nx = curr.x + dx[i];
            int ny = curr.y + dy[i];

            // 判断障碍，和合法性校验
            if (nx >= 0 && nx < n &&
                ny >= 0 && ny < n &&
                !visited[nx][ny] && matrix[nx][ny] != OBS) {
                visited[nx][ny]  = 1;
                q[rear].x = nx;
                q[rear].y = ny;
                q[rear].step = curr.step + 1;
                rear++;

            }
        }
    }
    *x = -1;
    *y = -1;
}

void parse_int_line(int* arr, int n) {

    char line[4096];
    fgets(line, sizeof(line), stdin);

    char* token = strtok(line, " \n"); // 空格 和 \n 都算分隔符
    int i = 0;
    while (token && i<n) {
        if(token[0]=='f' || token[0]=='F') arr[i++] = OBS;
        else arr[i++] = atoi(token);
        token = strtok(NULL, " \n");
    }
}

void parse_int_linearr(int* nums, int n) {
    char* line = fgets();
    char* token = strtok(line, " \n");
    int i = 0;
    while (token && i < n) {
        nums[i++] = (unsigned int)atoi(token);
        token = strtok(NULL, " \n");
    }
}

int main() {
    // N，L，K，D 标识矩阵MXN (N<100)
    int n, L, K, D;
    scanf("%d %d %d %d", &n, &L, &K, &D);
    getchar(); // 缓冲区里还会残留一个 \n。 下一次 fgets(line, sizeof(line), stdin) 会直接把这个换行符读走，导致第一行矩阵被跳过一行。

    int matrix[MAX_N][MAX_N];
    for (int i = 0; i < n; i++) {
        parse_int_line(matrix[i], n);
    }

    int x, y;
    bfs(matrix, n, L, K, D, &x, &y);

    printf("%d.%d", x, y);
    return 0;
}
