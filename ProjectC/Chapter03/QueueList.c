//
// Created by liutongling on 2026/9/23.
// 实现循环队列；
//


#include "QueueList.h"

#include <stdio.h>
#include <stdlib.h>
#define LEN 5
QueuePtr InitQueue_List()
{
    QueuePtr queue = (QueuePtr)malloc(sizeof(sqQueue));
    if (queue == NULL)
        return NULL;
    queue->base = (int *)malloc(sizeof(int) * LEN);
    queue->size = LEN;
    queue->rear = 0;
    queue->front =0;
    return queue;
}

void EnQueue_List(QueuePtr queue, int item)
{
    if (queue == NULL)
        return;
    //采用第一种方案，可以采用空出一个存储单元当作队满和对空的区别
    int l = queue->rear; //rear一直指向的是队尾最后一个数据元素的存储单元
    if ((l+1)%LEN == queue->front)
    {
        printf("Queue is full\n");
        return;
    }

    queue->base[l] = item;
    queue->rear = (l+1)%LEN;
    return;
}

int DeQueue_List(QueuePtr queue)
{
    if (queue == NULL)
        return 0;
    if (queue->rear == queue->front)
    {
        printf("Queue is empty\n");
        return 0;
    }

    int res = queue->base[queue->front];
    queue->front = (queue->front+1)%LEN;
    return res;
}
void QueueList_Test(void)
{
    QueuePtr queue = InitQueue_List();
    EnQueue_List(queue, 10);
    EnQueue_List(queue, 20);
    EnQueue_List(queue, 30);
    EnQueue_List(queue, 40);
    EnQueue_List(queue, 50);
    int res = DeQueue_List(queue);
    printf("DeQueue is %d\n", res);
    res = DeQueue_List(queue);
    printf("DeQueue is %d\n", res);
    res = DeQueue_List(queue);
    printf("DeQueue is %d\n", res);
    res = DeQueue_List(queue);
    printf("DeQueue is %d\n", res);
    res = DeQueue_List(queue);
    printf("DeQueue is %d\n", res);
    EnQueue_List(queue, 10);
    EnQueue_List(queue, 20);
    res = DeQueue_List(queue);
    printf("DeQueue is %d\n", res);

}