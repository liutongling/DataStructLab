//
// Created by liutongling on 2026/12/13.
//
#include "InsertSort.h"
void InsertSorted(SqlSortList *list)// 直接插入排序
{
    for (int i = 2; i < list->length+1; i++) //1索引不需要操作
    {
        list->array[0] = list->array[i];
        list->array[i] = list->array[i-1];
        int j=0;
        for (j = i-2; list->array[0]<list->array[j]; j--)
            list->array[j+1] = list->array[j];
        list->array[j] = list->array[0];

    }
}
// 普通版本的插入排序算法 ,仍然遵循1号索引不使用的原则
void InsertSorted1(SqlSortList *list)
{
    for (int i = 2; i < list->length+1; i++)
    {
        //对其进行移动
        int j = i;
        int key = list->array[i];
        while ( j > 1 && list->array[j-1] > key)
        {
            list->array[j] = list->array[j-1];
            j--;
        }
        list->array[j] = key;

    }
}

//折半插入排序
void BInsertSorted(SqlSortList *list)
{
    //进行
    for (int i = 2; i < list->length+1; i++)
    {
        int m = i-1;
        int l=1,h=i-1;
        while(l<=h)
        {
            m =(l+h)/2;
            if(list->array[m] < list->array[i]) l=m+1;
            else h=m-1;
        }
        m = list->array[i];
        for (int j = i-1; j > h; j--)
            list->array[j+1] = list->array[j];
        list->array[h+1] = m;
    }
}
// 希尔排序
void ShellInsert(SqlSortList *list,int dk)
{

    for (int i=dk+1; i <= list->length; i++)
    {
        int temp = list->array[i];
        int j = i;
        for (j = i-dk; j >= 1 && list->array[j] > temp; j-=dk)
        {
            list->array[j+dk] = list->array[j];
        }
        list->array[j+dk] = temp;

    }
}
void ShelledSorted(SqlSortList *list,int d[],int t)
{
    for(int i=0;i<t;i++)
        ShellInsert(list,d[i]);
}