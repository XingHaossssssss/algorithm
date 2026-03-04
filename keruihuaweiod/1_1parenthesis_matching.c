/*
# 1_1 括号是否匹配

- 给定一个只包括 '(', ')', '{', '}', '\[', '\]' 的字符串 s ，判断字符串是否有效。

- 有效字符串需满足：
    - 左括号必须用相同类型的右括号闭合。
    - 左括号必须以正确的顺序闭合。
    - 每个右括号都有一个对应的相同类型的左括号。
*/

// 括号匹配，核心是先进后出，检测到左括号入栈，检测到右括号出栈
#include <stdio.h>
#include <string.h>
#define MAX_STACK_SIZE 1000

typedef struct {
    char c[MAX_STACK_SIZE];
    int top;
}stack;


int pm(char* str) {
    // 奇数个数直接不满足
    if (!str || (strlen(str) % 2 != 0)) {
        return -1;
    }

    stack s;
    s.top = -1;

    // 优化右括号比较次数 映射
    char map[256] = { 0 };
    map['}'] = '{';
    map[')'] = '(';
    map[']'] = '[';

    for (int i = 0; str[i] != '\0'; i++) {
        char c = str[i];
        if (c == '{' || c == '[' || c == '(') {
          
            if (s.top >= MAX_STACK_SIZE-1) {
                return -1;
            }

            // 入栈左括号
            s.c[++(s.top)] = c;
        }
        else if(map[c] != 0){
            if (s.top == -1) return -1;
            // 出栈 右括号对比
            char s_top = s.c[(s.top)--];
            // if ((s_top == '{' && c != '}') || (s_top == '(' && c != ')') || (s_top == '[' && c != ']')) {
            //     return -1;
            // }
            if (map[c] != s_top) {
                return -1;
            }
        }
        else {
            return -1;
        }
    }

    // 栈部位空也不符合
    return s.top == -1 ? 0 : -1;
}


int main() {
    char* s = "(";
    printf("%d\n", pm(s));    // 输出 -1（正确，奇数长度）

    char* s1 = "()[]{}";
    printf("%d\n", pm(s1));   // 输出 0（正确，完全匹配）

    char* s2 = "(]";
    printf("%d\n", pm(s2));   // 输出 -1（正确，类型不匹配）

    char* s3 = "((";
    printf("%d\n", pm(s3));   // 输出 -1（正确，栈非空）

    char* s4 = "([])";
    printf("%d\n", pm(s4));   // 输出 0（正确，嵌套匹配）

    char* s5 = "([)]";
    printf("%d\n", pm(s5));   // 输出 -1（正确，顺序错误）
}