#include <stdio.h>
//
// Created by liutongling on 2026/9/23.
//
#include "QueueLink.h"

#include <stdlib.h>

LinkQueuePtr InitQueue_Link()
{
    LinkQueuePtr queue = (LinkQueuePtr)malloc(sizeof(LinkQueue));
    if (queue == NULL)
        return NULL;
    queue->front = queue->rear = (QNodePtr)malloc(sizeof(QNode));
    queue->front ->next = NULL;
    return queue;
}
Status EnQueue_Link(LinkQueuePtr SqQueuePtr, int Value)
{
    QNodePtr p = (QNodePtr)malloc(sizeof(QNode));
    if (p == NULL)
        return ERROR;
    p->data = Value;
    p->next = NULL;
    SqQueuePtr->rear->next = p;
    SqQueuePtr->rear = p;
    return OK;

}
Status DeQueue_Link(LinkQueuePtr SqQueuePtr, int *pValue)
{
    if (SqQueuePtr->front == SqQueuePtr->rear)
    {
        printf("Queue is empty\n");
        return ERROR;
    }

    QNodePtr p = SqQueuePtr->front->next;
    *pValue = p->data;
    SqQueuePtr->front->next = p->next;
    if (p ==SqQueuePtr->rear)
        SqQueuePtr->rear = SqQueuePtr->front;
    free(p);
    return OK;
}
void QueueLink_Test(void)
{
    LinkQueuePtr SqQueuePtr = InitQueue_Link();
    while (1)
    {
        printf("please input char to chioce:(1 input a number,2 output a number)\n");
        int ch;
        scanf("%d",&ch);
        if (ch == 1)
        {
            printf("please input a number:\n");
            int value;
            scanf("%d",&value);
            EnQueue_Link(SqQueuePtr, value);
        }
        else if (ch == 2)
        {
            int value1;
            DeQueue_Link(SqQueuePtr, &value1);
            printf(" output a number:%d\n",value1);
        }

    }
}