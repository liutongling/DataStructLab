#include "InsertSort.h"
//
// Created by liutongling on 2026/12/14.
//
void BubbleSort(int arr[],int len)
{
    for(int i=0;i<len;i++)
    {
        for(int j=0;j<len-i-1;j++)
        {
            if(arr[j]>arr[j+1])
            {
                int temp=arr[j];
                arr[j]=arr[j+1];
                arr[j+1]=temp;
            }
        }
    }
}

void QuickSort(int arr[],int left,int right)
{
    if (left >=right)
        return;
    int l=left,r=right;
    int pivot = arr[l];
    //使用挖洞法进行划分二个部分
    while(l<r)
    {
        while(l<r&&arr[r]>pivot)
            r--;
        arr[l]=arr[r];
        while (l<r&&arr[l]<= pivot)
            l++;
        arr[r]=arr[l];
    }
    arr[l]=pivot;
    QuickSort(arr,left,l-1);
    QuickSort(arr,l+1,right);
}