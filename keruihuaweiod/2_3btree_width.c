/**
    二叉树宽度问题，计算每一层宽度，层序遍历（BFS 广度优先搜索），遍历过程中记录每个节点的位置或（索引），
    并根据每一层最左和最右节点的索引来计算宽度

    二叉树宽度：第一个非空节点和最后一个非空节点 相减 + 1
    “最大宽度”是二叉树中的一个度量，它描述了树中某一层的节点之间的“宽度”，也就是该层中最左节点和最右节点之间的距离（包括中间的 null 节点）。

    解法：
    1. 层序遍历，每次从队列中取出节点进行处理 并将其左右节点入队
    2. 节点位置标记，计算宽度，给每个节点唯一标识。在每一层中，编号的顺序就是节点的"位置"，即层宽度
    3. 最大宽度：对于每一层，记录下当前层中最左和最右非空节点的位置，计算差值+1，即位当前层的宽度
 */

#include <stdio.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode* r;
    struct TreeNode* l;
};

struct TreeNode* create_node(int value) {
    struct TreeNode* t = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    t->val = value;
    t->r = NULL;
    t->l = NULL;
    return t;
}

// 二叉搜索树BST 有序的例题中无序
struct TreeNode* insert(struct TreeNode* root, int value) {
    if (root == NULL) {
        return create_node(value);
    }

    if (value < root->val) {
        root->l = insert(root, value);
    }
    else {
        root->r = insert(root, value);
    }

    return root;
}

// 中序遍历
void inorderTraversal(struct TreeNode* root) {
    if (root == NULL) {
        return;
    }

    inorderTraversal(root->l);
    printf("%d", root->val);
    inorderTraversal(root->r);
}

// 前序
void preorderTraversal(struct TreeNode* root) {
    if (root == NULL) {
        return;
    }

    printf("%d", root->val);
    preorderTraversal(root->l);
    preorderTraversal(root->r);
}

// 后序
void postorderTraversal(struct TreeNode* root) {
    if (root == NULL) {
        return;
    }

    postorderTraversal(root->l);
    postorderTraversal(root->r);
    printf("%d", root->val);
}

// 示例 1: [1,3,2,5,3,null,9]
struct TreeNode* build_example1() {
    struct TreeNode* n1 = create_node(1);
    struct TreeNode* n2 = create_node(3);
    struct TreeNode* n3 = create_node(2);
    struct TreeNode* n4 = create_node(5);
    struct TreeNode* n5 = create_node(3);
    struct TreeNode* n6 = create_node(9);

    n1->l = n2;
    n1->r = n3;
    n2->l = n4;
    n2->r = n5;
    n3->r = n6;

    return n1;
}

// 示例 2: [1,3,2,5,null,null,9,6,null,7]
struct TreeNode* build_example2() {
    struct TreeNode* n1 = create_node(1);
    struct TreeNode* n2 = create_node(3);
    struct TreeNode* n3 = create_node(2);
    struct TreeNode* n4 = create_node(5);
    struct TreeNode* n5 = create_node(9);
    struct TreeNode* n6 = create_node(6);
    struct TreeNode* n7 = create_node(7);

    n1->l = n2;
    n1->r = n3;
    n2->l = n4;
    n3->r = n5;
    n4->l = n6;
    n5->l = n7;

    return n1;
}

// 示例 3: [1,3,2,5]
struct TreeNode* build_example3() {
    struct TreeNode* n1 = create_node(1);
    struct TreeNode* n2 = create_node(3);
    struct TreeNode* n3 = create_node(2);
    struct TreeNode* n4 = create_node(5);

    n1->l = n2;
    n1->r = n3;
    n2->l = n4;

    return n1;
}

// 解法
struct Queue {
    struct TreeNode* node;
    int index;
};

void enqueue(struct Queue* q, int* rear, struct TreeNode* node, int index) {
    q[*rear].node = node;
    q[*rear].index = index;
    (*rear)++;
}

struct Queue dequeue(struct Queue* q, int* front) {
    (*front)++;
    return q[*front - 1];
}

// bfs 广度优先搜索层序遍历
int widthOfBinaryTree(struct TreeNode* root) {
    if (!root) return 0;

    struct Queue q[1000];
    int front = 0, rear = 0;
    enqueue(q, &rear, root, 0);
    int max_width = 0;

    while (front < rear) {
        int level_size = rear - front; // 每次中的节点数量

        int first_index = q[front].index;
        int last_index = 0;

        // 遍历每层的节点
        for (int i = 0; i < level_size; i++) {
            struct Queue current = dequeue(q, &front);
            struct TreeNode* node = current.node;
            int index = current.index;

            // 如果是最后一个节点
            if (i == level_size - 1) {
                last_index = index;
            }

            // 完全 满二叉树 计算节点下标的方法
            /*
                索引是通过计算 2 * parent_index + 1 和 2 * parent_index + 2 来计算左、右子节点的位置。
            */
            if (node->l) {
                enqueue(q, &rear, node->l, 2 * index + 1);
            }
            if (node->r) {
                enqueue(q, &rear, node->r, 2 * index + 2);

            }
        }

        max_width = (last_index - first_index + 1) > max_width ? (last_index - first_index + 1) : max_width;
    }

    return max_width;
}

// dfs 深度优先搜索
unsigned long long leftmost_index[1000]; // 假设树的最大深度不超过1000
int max_width = 0;
void dfs(struct TreeNode* node, int depth, unsigned long long index) {
    if (!node) return;

    if (leftmost_index[depth] == -1) {
        leftmost_index[depth] = index;
    }

    int width = (int)(index - leftmost_index[depth] + 1);
    if (width > max_width) max_width = width;

    dfs(node->l, depth + 1, 2 * index + 1);
    dfs(node->r, depth + 1, 2 * index + 2);
}

int dfs_width(struct TreeNode* root) {
    if (!root) return 0;
    for (int i = 0; i < 1000; i++) leftmost_index[i] = -1;
    max_width = 0;
    dfs(root, 0, 0);
    return max_width;
}

int main() {
    struct TreeNode* root1 = build_example1();
    struct TreeNode* root2 = build_example2();
    struct TreeNode* root3 = build_example3();

    inorderTraversal(root1); printf("\n");
    preorderTraversal(root1);printf("\n");
    postorderTraversal(root1);printf("\n");
    printf("max width: %d\n", widthOfBinaryTree(root1));
    printf("max width: %d\n", dfs_width(root1));

    printf("--------\n");
    inorderTraversal(root2);printf("\n");
    preorderTraversal(root2);printf("\n");
    postorderTraversal(root2);printf("\n");
    printf("max width: %d\n", widthOfBinaryTree(root2));
    printf("max width: %d\n", dfs_width(root2));

    printf("-----------]\n");
    inorderTraversal(root3);printf("\n");
    preorderTraversal(root3);printf("\n");
    postorderTraversal(root3);printf("\n");
    printf("max width: %d\n", widthOfBinaryTree(root3));
    printf("max width: %d\n", dfs_width(root3));
}