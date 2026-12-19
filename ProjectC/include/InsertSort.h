//
// Created by liutongling on 2026/12/13.
//

#ifndef PROJECTTEST_INSERSORT_H
#define PROJECTTEST_INSERSORT_H
#include "DSString.h"

// 按照课本上思路实现
typedef struct SqlSortList
{
    int length;
    int array[MAXLEN+1]; //0号索引用作哨兵结点
}SqlSortList,*SqlSortListPtr;
void InsertSorted(SqlSortList *list);
// 普通版本的插入排序算法 ,仍然遵循1号索引不使用的原则
void InsertSorted1(SqlSortList *list);

//折半插入排序
void BInsertSorted(SqlSortList *list);
// 希尔排序
void ShellInsert(SqlSortList *list,int dk);

void ShelledSorted(SqlSortList *list,int d[],int t);
#endif //PROJECTTEST_INSERSORT_H