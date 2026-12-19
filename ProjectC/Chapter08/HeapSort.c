//
// Created by liutongling on 2026/12/15.
//
//堆排序 ，规定0索引不使用
#include <stdio.h>
#include <stdlib.h>

#include "InsertSort.h"
static int lChild(int i)
{
    return 2*i;
}
static int rChild(int i)
{
    return 2*i+1;
}
static int Parent(int i)
{
    return i/2;
}

void createHeap(SqlSortListPtr arr)
{
    // 使用自底向上的构建方式
    for (int i= arr->length; i>=1;i--)
    {
        int j = i;
        while (j < arr->length)
        {
            int maxidx = j;
            int l = lChild(j);
            int r = rChild(j);
            if (l<=arr->length && arr->array[l]>arr->array[j])
            {
                maxidx = l;
            }
            if (r<=arr->length && arr->array[r]>arr->array[maxidx])
            {
                maxidx = r;
            }
            if (maxidx == j)
                break;
            int temp = arr->array[j];arr->array[j] = arr->array[maxidx]; arr->array[maxidx] = temp;
            j = maxidx;
        }
    }
}
void adjustHeap(SqlSortListPtr arr)
{
    //往上进行调整
    int j = 1;
    while (j<arr->length)
    {
        int l = lChild(j);
        int r = rChild(j);
        int maxidx = j;
        if (l<=arr->length &&arr->array[l] > arr->array[maxidx])
        {
            maxidx = l;
        }
        if (r<=arr->length &&arr->array[r] > arr->array[maxidx])
        {
            maxidx = r;
        }
        if (maxidx == j)
            break;
        int temp = arr->array[j];
        arr->array[j] = arr->array[maxidx];
        arr->array[maxidx] = temp;
        j = maxidx;
    }
}
void HeapSort(SqlSortListPtr arr)
{
    createHeap(arr);
    //开始堆排序
    for (int i= arr->length; i>=1;i--)
    {
        //将第一个与最后一个进行交换
        int temp = arr->array[i];
        arr->array[i] = arr->array[1];
        arr->array[1] = temp;
        arr->length--;
        adjustHeap(arr);
    }
    arr->length = 10;
}
void TestHeapSort()
{
    int arr[10] = {4,10,3,5,1,2,8,7,9,6};
    SqlSortListPtr arrPtr= (SqlSortListPtr)malloc(sizeof(SqlSortList));
    for(int i=0;i<10;i++)
    {
        arrPtr->array[i+1] = arr[i];
    }
    arrPtr->length = 10;
    HeapSort(arrPtr);
    for(int i=1;i<=10;i++)
        printf("%d ",arrPtr->array[i]);
}