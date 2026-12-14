#include <stdio.h>

typedef int ElemType; // 元素类型别名，方便以后统一修改数据类型

// 静态查找表（Static Search Table）结构体：
// 约定下标 0 留作“哨兵（Sentinel）”，有效数据存放在下标 1 ~ TableLen
typedef struct {
    ElemType *elem; // 指向存放数据的数组首地址
    int TableLen;   // 表中有效元素的个数（不含 0 号哨兵位）
} SSTable;

/*
 * 带哨兵的顺序查找（Sequential Search with Sentinel）：
 * 在表 ST 中从后往前查找关键字 key。
 * 找到时返回其所在位序/下标（1 ~ ST.TableLen）；找不到时停在 0 号哨兵位，返回 0。
 */
int Search_Seq(SSTable ST, ElemType key)
{
    int i;
    ST.elem[0] = key; // 将目标值放入 0 号位充当“哨兵”，兜底防越界
    for (i = ST.TableLen; ST.elem[i] != key; --i) {
        // 从表尾往前逐个比对；空循环体仅靠 --i 移动下标
    }
    return i; // 大于 0 表示查找成功，等于 0 表示查找失败
}

int main(void)
{
    // 下标 0 预留作哨兵位（先填 0 占位），有效元素 8, 3, 10, 5 依次存放在下标 1 ~ 4
    ElemType data[] = {0, 8, 3, 10, 5};
    SSTable ST;
    ST.elem = data;
    ST.TableLen = (int)(sizeof(data) / sizeof(data[0])) - 1; // 有效表长为总长度减 1（去掉 0 号位）

    ElemType key;
    printf("Array (index 1~%d): ", ST.TableLen);
    for (int i = 1; i <= ST.TableLen; i++) {
        printf("%d%s", ST.elem[i], i == ST.TableLen ? "\n" : " ");
    }

    // 输入 10 可演示查找成功（返回 3），输入 7 可演示查找失败（停在哨兵返回 0）
    printf("Enter an integer to search for: ");
    if (scanf("%d", &key) != 1) {
        printf("Invalid input.\n");
        return 1;
    }

    int pos = Search_Seq(ST, key);
    if (pos == 0) {
        printf("%d was not found (stopped at sentinel index 0).\n", key);
    } else {
        printf("%d was found at index/position %d.\n", key, pos);
    }

    return 0;
}
