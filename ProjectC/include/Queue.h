//
// Created by liu on 2026/7/29.
//

#ifndef PROJECTTEST_QUEUE_H
#define PROJECTTEST_QUEUE_H
#include "Common.h"
typedef struct {
    int *base;
    int front;
    int rear;
    int size;//存储队列的长度（队列可以存放多少元素）
}sqQueue ,*QueuePtr;
typedef struct QNode {//链式存储方式
    int data;
    struct QNode *next;
}QNode,*QNodePtr;
typedef struct {
    QNodePtr front;
    QNodePtr rear;
}LinkQueue ,*LinkQueuePtr;

Status InitQueue(QueuePtr *SqQueuePtr);
Status Enqueue(QueuePtr *SqQueuePtr, int Value);
Status Dequeue(QueuePtr *SqQueuePtr, int *Value);
Status RecyleEnqueue(QueuePtr *SqQueuePtr, int Value);
Status RecyleDequeue(QueuePtr *SqQueuePtr, int *Value);
Status InitLinkQueue(LinkQueuePtr *SqQueuePtr) ;
Status LinkEnQueue(LinkQueuePtr *SqQueuePtr, int Value) ;
Status LinkDeQueue(LinkQueuePtr *SqQueuePtr, int *Value);
//课本上链式队列的入队
Status InitBookQueue(LinkQueuePtr *SqQueuePtr) ;
Status EnqueueBook(LinkQueuePtr *SqQueuePtr, int Value) ;
Status DequeueBook(LinkQueuePtr *SqQueuePtr, int *Value);
#endif //PROJECTTEST_QUEUE_H
