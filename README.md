# 学生的 C 语言练习

北京信息科技大学 · 数据科学与大数据技术 2026 级
记录从零开始学 C 的过程，以及每个能完整跑起来的小程序。

## 目录

| 编号 | 项目 | 涉及知识点 |
|---|---|---|
| 01 | struct-sort：学生成绩排序 | 结构体、结构体数组、整体赋值、冒泡排序 |
| 02 | dynamic-array：动态数组 | `malloc` / `realloc` / `free`、容量翻倍 |
| 03 | recursion：递归 | 递归调用栈、汉诺塔（带过程追踪） |
| 04 | file-io：文件读写 | `fopen` / `fprintf` / `fscanf`、三种文件模式 |
| 05 | functions：拆函数 | 数组传参退化、返回值语义、动态数组 + 文件 |
| 06 | multifile：多文件编译 | 声明 vs 定义、编译单元、链接、头文件保护 |
| 07 | linkedlist：单链表基础操作 | 链表节点、`->`、头插、尾插、按值删除（`prev` 前驱）、整链释放、NULL 判空 |
| 08 | contacts：链表版通讯录 | 多文件工程、链表增删查、`fopen`/`fprintf`/`fscanf` 持久化、菜单循环、`strcmp` 比较 |

## 编译方式

```bash
# 单文件（01–05）
gcc -Wall -Wextra -o program 源文件.c

# 多文件（06 起：所有 .c 一起交给编译器）
gcc -Wall -Wextra main.c student.c -o prog
```

所有程序都在 `gcc -Wall -Wextra` 下保持零警告。

## 学习路线

C 基础 → 数据结构（用 C 实现）→ 寒假做完整项目 → 大二上找实习。

## 说明

代码以「自己能讲清楚每一行为止」为标准，注释记录的是当时想明白的那个点。
