# 08-contacts：链表版通讯录

C 语言练习的收尾项目：**用单链表存联系人**，带菜单，能加、能查、能删、能存盘、能读回，退出时整链释放。

不用定长数组装人——这是它和 01–05 那些练习最大的区别。

## 编译与运行

```bash
gcc -Wall -Wextra -std=c11 main.c contact.c -o contacts
./contacts
```

`gcc -Wall -Wextra` 下零警告。

## 文件结构

| 文件 | 内容 |
|---|---|
| `contact.h` | 结构体定义 + 七个函数声明（带 `#ifndef` 头文件保护） |
| `contact.c` | 七个函数的实现 |
| `main.c` | 菜单循环，把七个函数串起来 |

## 数据结构

```c
struct contact {
    char name[32];
    char phone[16];
    struct contact *next;
};
```

通讯录本体就是一个头指针 `struct contact *head = NULL;`。

## 实现的功能

| 函数 | 作用 |
|---|---|
| `add_contact` | 新建节点（malloc + strcpy），空表时它就是头，否则走到链尾接上 |
| `print_contacts` | 遍历打印；空表输出「通讯录为空」 |
| `find_contact` | 按名字遍历比对，命中返回该节点，走完没找到返回 `NULL` |
| `delete_contact` | `prev` 前驱 + `p` 当前，删头 / 删中 / 删不存在三种情况 |
| `save_contacts` | `fopen(filename, "w")` + `fprintf` 每条一行 |
| `load_contacts` | `fopen(filename, "r")` + `while (fscanf(...) == 2)` 循环建链 |
| `free_contacts` | 先用 `next` 存下一个，再 `free` 当前，避免踩已释放内存 |
| `modify_contact` | 按名字找到节点，用新号码覆盖 `phone`；找到返回 1，没找到返回 0 |

菜单：`1 添加 / 2 打印 / 3 查找 / 4 删除 / 5 保存 / 6 读取 / 7 改号码 / 0 退出`。

## 八条判据的验收结果

| # | 判据 | 结果 |
|---|---|---|
| 1 | 空表启动直接打印，出「通讯录为空」，不崩 | 通过 |
| 2 | 头插 A、B、C 打印出 C、B、A | 通过（`head == NULL` 时新节点直接当头） |
| 3 | 尾插 A、B、C 打印出 A、B、C | 通过（走到 `p->next == NULL` 再接） |
| 4 | 按名字查，查到打出来，查不到返回 NULL 不崩 | 通过 |
| 5 | 按名字改，只变那一条 | 通过（`modify_contact`，12-08 补上；已实测改张三不影响李四） |
| 6 | 删头、删中、删不存在各试一次 | 通过 |
| 7 | 遍历打印，空表非空表都不崩，条数对 | 通过 |
| 8 | 退出前整链释放 | 通过（`case 0` 里先 `free_contacts` 再 `return`） |

## 实际跑过的流程

输入序列：添加「温泉鹅 12345」→ 添加「张三 13800000001」→ 打印 → 存盘 → 删除「温泉鹅」→ 再打印 → 退出。

12-08 补测：添加「张三 111」「李四 222」→ 改「张三」为 999 → 打印（张三 999、李四 222 未变）→ 改不存在的「王五」（打印「未找到」）→ 输 0 正常退出。

结果：打印出两条 → 存盘文件两行 → 删除后剩「张三」一条，输出正确，无崩溃。

## 踩过的坑（都记在错题库里）

- `case` 标签后面不能直接跟变量声明，要加 `{}`（编译报 `a label can only be part of a statement`）。
- 判断字符串相等要用 `strcmp(a, b) == 0`，**不能**用 `p->name == name` 比指针。
- `fopen(filename, "w")` 要传参数，别写死文件名。
- `save_contacts` 的 while 里必须 `p = p->next`，少了就是死循环。
- `fscanf` 前要有数组可写，`%31s` / `%15s` 与 `char[32]` / `char[16]` 对应。
- `switch` 的每个 `case` 必须写 `break`，否则会**穿透**到下一个 `case`（`case 7` 漏 `break` 会让程序直接退出）。
- `printf("%31s")` 的宽度按**字节**算，中文一字符 3 字节，短名会补一大段空格（想要整齐用 `%-12s` 左对齐）。

