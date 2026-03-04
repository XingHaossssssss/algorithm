/*
请你设计并实现一个满足 LRU (最近最少使用) 缓存 约束的数据结构。
实现 LRUCache 类：

LRUCache(int capacity) 以 正整数 作为 容量 capacity 初始化 LRU 缓存
int get(int key) 如果关键字 key 存在于缓存中，则返回关键字的值，否则返回 -1 。

void put(int key, int value) 如果关键字 key 已经存在，则变更其数据值 value ；如果不存在，则向缓存中插入该组 key-value 。如果插入操作导致关键字数量超过 capacity ，则应该 逐出 最久未使用的关键字。

函数 get 和 put 必须以 O(1) 的平均时间复杂度运行。
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CACHEDATA_NUM 1024
typedef struct _cacheData_t_ {
    int value;
    int key;
    struct _cacheData_t_* prev;
    struct _cacheData_t_* next;
}cacheData_t;

typedef struct _lruCache_t_ {
    cacheData_t* cacheDataBuf[MAX_CACHEDATA_NUM];
    cacheData_t* head; // 哨兵头
    cacheData_t* tail; // 哨兵尾 不存储数据 方便操作
    int size;
    int capacity;
}LRUCache_t;


// 创建一个cacheData_t节点
cacheData_t* createCacheData(int key, int value) {
    cacheData_t* node = (cacheData_t*)malloc(sizeof(cacheData_t));
    node->value = value;
    node->key = key;
    node->prev = NULL;
    node->next = NULL;
    return node;
}

void lruCacheInit(LRUCache_t* lruCache, int cap) {
    lruCache->capacity = cap;
    lruCache->size = 0;
    lruCache->head = createCacheData(0, 0);
    lruCache->tail = createCacheData(0, 0);
    lruCache->head->next = lruCache->tail;
    lruCache->tail->prev = lruCache->head;
    memset(lruCache->cacheDataBuf, 0, sizeof(lruCache->cacheDataBuf));
}

void addHead(LRUCache_t* lruCache, cacheData_t* cacheData) {
    cacheData->next = lruCache->head->next;
    cacheData->prev = lruCache->head;
    lruCache->head->next->prev = cacheData;
    lruCache->head->next = cacheData;
}

void moveToHead(LRUCache_t* lruCache, cacheData_t* cacheData) {
    cacheData->prev->next = cacheData->next;
    cacheData->next->prev = cacheData->prev;

    addHead(lruCache, cacheData);
}

cacheData_t* removeTail(LRUCache_t* lruCache) {
    cacheData_t* node = lruCache->tail->prev;
    if (node == lruCache->head) return NULL;
    node->prev->next = lruCache->tail;
    lruCache->tail->prev = node->prev;
    return node;
}

int get(LRUCache_t* lruCache, int key) {
    if (key < 0 || key >= MAX_CACHEDATA_NUM) return -1;
    cacheData_t* node = lruCache->cacheDataBuf[key];
    if (!node) return -1;
    moveToHead(lruCache, node);
    return node->value;
}

void put(LRUCache_t* lruCache, int key, int value) {
    if (key < 0 || key >= MAX_CACHEDATA_NUM) return;
    cacheData_t* node = lruCache->cacheDataBuf[key];
    if (node) {
        node->value = value;
        moveToHead(lruCache, node);
    }
    else {
        node = createCacheData(key, value);
        lruCache->cacheDataBuf[key] = node;
        addHead(lruCache, node);
        if (++lruCache->size > lruCache->capacity) {
            cacheData_t* tail = removeTail(lruCache);
            lruCache->cacheDataBuf[tail->key] = NULL;
            free(tail);
            lruCache->size--;
        }
    }
}

int main() {
    LRUCache_t lruCache;
    lruCacheInit(&lruCache, 2);
    put(&lruCache, 1, 1);
    put(&lruCache, 2, 2);
    printf("%d\n", get(&lruCache, 1)); // 1
    put(&lruCache, 3, 3); // 使2，2抛弃 缓存是 {1=1, 3=3}
    printf("%d\n", get(&lruCache, 2)); // -1
    put(&lruCache, 4, 4); // 缓存是 {4=4, 3=3}
    printf("%d\n", get(&lruCache, 1)); // -1
    printf("%d\n", get(&lruCache, 3)); // 3
    printf("%d\n", get(&lruCache, 4)); // 4
}