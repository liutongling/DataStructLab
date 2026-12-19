//
// Created by liu on 2026/7/29.
//
#include "Common.h"
#include "Queue.h"

#include <stdio.h>
#include <stdlib.h>
/*****************************/
/***************顺序队列****************/
Status InitQueue(QueuePtr *SqQueuePtr) {
    //给队列开辟相应的空间

    *SqQueuePtr = (QueuePtr) malloc(sizeof(sqQueue));

    if (*SqQueuePtr == NULL)
        return ERROR;
    (*SqQueuePtr)->base = (int *)malloc(sizeof(int) * SIZE);
    if ((*SqQueuePtr)->base == NULL)
        return ERROR;
    (*SqQueuePtr)->front = (*SqQueuePtr)->rear = 0;
    (*SqQueuePtr)->size = SIZE - 1;
    printf("Init is success! \n");
    return OK;

}
Status Enqueue(QueuePtr *SqQueuePtr, int Value) {
    if (abs((*SqQueuePtr)->rear - (*SqQueuePtr)->front) == SIZE) {
        printf("Queue is full\n");
        return ERROR;
    }
    (*SqQueuePtr)->base[(*SqQueuePtr)->rear] = Value;
    (*SqQueuePtr)->rear = (*SqQueuePtr)->rear + 1;
    return OK;
    //这里需要改进一下，队尾增加到顺序栈的顶部不代表队列空。利用循环队列的思路进行改进。

}
Status Dequeue(QueuePtr *SqQueuePtr, int *Value) {
    if ((*SqQueuePtr)->front == (*SqQueuePtr)->rear ) {
        printf("Queue is empty\n");
        return ERROR;
    }
    *Value = (*SqQueuePtr)->base[(*SqQueuePtr)->front];
    (*SqQueuePtr)->front = (*SqQueuePtr)->front + 1;
    return OK;

}

Status RecyleEnqueue(QueuePtr *SqQueuePtr, int Value) {
    if ( ((*SqQueuePtr)->rear+1) %((*SqQueuePtr)->size+1)==(*SqQueuePtr)->front  ) {
        printf("Queue is full\n");
        return ERROR;
    }
    (*SqQueuePtr)->base[(*SqQueuePtr)->rear] = Value;
    (*SqQueuePtr)->rear = ((*SqQueuePtr)->rear + 1)%((*SqQueuePtr)->size+1);
    return OK;
}
Status RecyleDequeue(QueuePtr *SqQueuePtr, int *Value) {
    if ((*SqQueuePtr)->front == (*SqQueuePtr)->rear ) {
        printf("Queue is empty\n");
        return ERROR;
    }
    *Value = (*SqQueuePtr)->base[(*SqQueuePtr)->front];
    (*SqQueuePtr)->front = ((*SqQueuePtr)->front + 1 )%((*SqQueuePtr)->size+1);
    return OK;
}
// void TestRecyleEnqueue() {
//      QueuePtr q = NULL;
    // InitQueue(&q);
    // RecyleEnqueue(&q,1);
    // RecyleEnqueue(&q,2);
    // RecyleEnqueue(&q,3);
    // RecyleEnqueue(&q,4);
    // //RecyleEnqueue(&q,5);
    // int v = 0;
    // RecyleDequeue(&q,&v);
    // printf("%d\n",v);
    // RecyleDequeue(&q,&v);
    // printf("%d\n",v);
    // RecyleDequeue(&q,&v);
    // printf("%d\n",v);
    // RecyleDequeue(&q,&v);
    // printf("%d\n",v);
    // RecyleDequeue(&q,&v);
    // printf("%d\n",v);
    // RecyleEnqueue(&q,1);
    // RecyleEnqueue(&q,2);
    // RecyleEnqueue(&q,3);
    // RecyleEnqueue(&q,4);
    // RecyleEnqueue(&q,5);
    //
    // RecyleDequeue(&q,&v);
    // printf("%d\n",v);
    // RecyleDequeue(&q,&v);
    // printf("%d\n",v);
    // RecyleDequeue(&q,&v);
    // printf("%d\n",v);
    // RecyleDequeue(&q,&v);
    // printf("%d\n",v);
    // RecyleDequeue(&q,&v);
    // printf("%d\n",v);
// }
/*****************************/

/*****************************/
/***************链表队列****************/
Status InitLinkQueue(LinkQueuePtr *SqQueuePtr) {
    *SqQueuePtr = (LinkQueuePtr) malloc(sizeof(LinkQueue));
    if (*SqQueuePtr == NULL)
        return ERROR;
    (*SqQueuePtr)->front = (*SqQueuePtr)->rear = NULL;
    return OK;
}


Status LinkEnQueue(LinkQueuePtr *SqQueuePtr, int Value) {
    QNodePtr q = (QNodePtr) malloc(sizeof(QNode));
    if (q == NULL)
        return ERROR;
    q->data = Value;
    q->next = NULL;
    if ((*SqQueuePtr)->rear == NULL) {//说明队列就是空，则首位指针同时指向一个节点；
        (*SqQueuePtr)->rear = q;
        (*SqQueuePtr)->front = (*SqQueuePtr)->rear;

    }else {
        (*SqQueuePtr)->rear->next = q;
        (*SqQueuePtr)->rear = q;

    }
    return OK;


}
Status LinkDeQueue(LinkQueuePtr *SqQueuePtr, int *Value) {
    if ((*SqQueuePtr)->front ==NULL) {//说明没有节点，则直接不处理；
        printf("Queue is empty\n");
        return ERROR;

    }
    if ((*SqQueuePtr)->front == (*SqQueuePtr)->rear) {//只有一个节点的时候；
        QNodePtr q = (*SqQueuePtr)->front;
        *Value = q->data;
        (*SqQueuePtr)->front = (*SqQueuePtr)->front->next;
        (*SqQueuePtr)->rear = NULL;//如果头指针已空，说明队列已空；
        free(q);

    }else {
        QNodePtr q = (*SqQueuePtr)->front;
        *Value = q->data;
        (*SqQueuePtr)->front = (*SqQueuePtr)->front->next;
        free(q);
    }
    return OK;
}


//课本上实现思路
Status InitBookQueue(LinkQueuePtr *SqQueuePtr) {
    *SqQueuePtr = (LinkQueuePtr) malloc(sizeof(LinkQueue));
    //创建一个空节点
    if (*SqQueuePtr == NULL) {
        printf("InitQueue is failure\n");
        return ERROR;
    }

    //创建一个空链节点
    QNodePtr q = (QNodePtr) malloc(sizeof(QNode));
    if (q == NULL) {
        printf("InitQueue is failure\n");
        return ERROR;
    }
    (*SqQueuePtr)->front = (*SqQueuePtr)->rear = q;
    (*SqQueuePtr)->rear->next = NULL;
    return OK;

}
//课本上链式队列的入队
Status EnqueueBook(LinkQueuePtr *SqQueuePtr, int Value) {
    QNodePtr q = (QNodePtr) malloc(sizeof(QNode));
    if (q == NULL) {
        printf("EnqueueQueue is failure\n");
        return ERROR;
    }
    q->data = Value;
    q->next = NULL;
    (*SqQueuePtr)->rear->next = q;
    (*SqQueuePtr)->rear = q;
    return OK;


}
Status DequeueBook(LinkQueuePtr *SqQueuePtr, int *Value) {
    if ((*SqQueuePtr)->front == (*SqQueuePtr)->rear) {
        printf("Queue is empty\n");
        return ERROR;
    }

    QNodePtr q = (*SqQueuePtr)->front->next;
    *Value = q->data;
    (*SqQueuePtr)->front->next = q->next;
    if (q==(*SqQueuePtr)->rear)
        (*SqQueuePtr)->rear = (*SqQueuePtr)->front;
    free(q);
    return OK;
}
// void LinkQueueBookTest(void) {
//     //课本上链式队列的入队
//     LinkQueuePtr SqQueuePtr;
//     InitBookQueue(&SqQueuePtr);
//     EnqueueBook(&SqQueuePtr, 10);
//     EnqueueBook(&SqQueuePtr, 20);
//     EnqueueBook(&SqQueuePtr, 30);
//     int v = 0;
//     DequeueBook(&SqQueuePtr, &v);
//     DequeueBook(&SqQueuePtr, &v);
//     DequeueBook(&SqQueuePtr, &v);
//     printf(" this is value %d\n", v);
//     DequeueBook(&SqQueuePtr, &v);
//     printf(" this is value %d\n", v);
// }
/*****************************/