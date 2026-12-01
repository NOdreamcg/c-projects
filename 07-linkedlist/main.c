/*
 * 07-linkedlist —— 单链表基础操作
 *
 * 动手写了这几件事：
 *   1. 建节点、串成链
 *   2. 遍历打印
 *   3. 头插（insert_front）
 *   4. 尾插（insert_back）
 *   5. 按值删除第一个匹配（delete_value）
 *   6. 整条链释放（free_list）
 *
 * 编译：gcc -Wall -Wextra main.c -o linkedlist
 * 运行：./linkedlist，输入一个值，会被追加到链尾
 */

#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

/* 头插：新节点放在最前面，返回新的头 */
struct node *insert_front(struct node *head, int v)
{
    struct node *n = (struct node *)malloc(sizeof(struct node));
    if (n == NULL) {
        printf("申请失败\n");
        return head;
    }
    n->data = v;
    n->next = head;
    return n;
}

/* 尾插：新节点接到链尾，返回头（空链时新节点就是整条链） */
struct node *insert_back(struct node *head, int v)
{
    struct node *i = (struct node *)malloc(sizeof(struct node));
    if (i == NULL) {
        printf("申请失败\n");
        return head;
    }
    i->data = v;

    if (head == NULL) {
        return i;               /* 空链：新节点就是链 */
    }

    struct node *p = head;
    while (p->next != NULL) {   /* 停在最后一个节点上 */
        p = p->next;
    }
    p->next = i;
    i->next = NULL;
    return head;
}

/* 删除第一个值为 v 的节点，返回新的头；找不到就原样返回 */
struct node *delete_value(struct node *head, int v)
{
    struct node *p = head;
    struct node *prev = NULL;

    /* 先找到目标，同时记住前一个 */
    while (p != NULL && p->data != v) {
        prev = p;
        p = p->next;
    }

    /* 没找到：直接返回，后面就可以放心用 p */
    if (p == NULL) {
        return head;
    }

    /* 只改线，不放内存 */
    if (prev == NULL) {
        head = head->next;      /* 删的是头 */
    } else {
        prev->next = p->next;   /* 删中间或尾 */
    }

    free(p);                    /* 线改完才放 */
    return head;
}

/* 整条链逐个释放 */
void free_list(struct node *head)
{
    struct node *p = head;
    struct node *q;
    while (p != NULL) {
        q = p->next;            /* 先记下一个，再放当前 */
        free(p);
        p = q;
    }
}

void print_list(struct node *head)
{
    struct node *p = head;
    printf("数据结果为：\n");
    while (p != NULL) {
        printf("%d\n", p->data);
        p = p->next;
    }
}

int main(void)
{
    int i;
    struct node *head = (struct node *)malloc(sizeof(struct node));
    if (head == NULL) {
        printf("申请失败\n");
        return 1;
    }
    struct node *second = (struct node *)malloc(sizeof(struct node));
    if (second == NULL) {
        printf("申请失败\n");
        return 1;
    }

    /* 先手搭一条 10 -> 20 */
    head->data = 10;
    second->data = 20;
    head->next = second;
    second->next = NULL;

    /* 头插 30，链变成 30 -> 10 -> 20 */
    head = insert_front(head, 30);

    printf("追加到链尾的值：");
    scanf("%d", &i);

    head = insert_back(head, i);
    print_list(head);

    free_list(head);
    head = NULL;
    return 0;
}
