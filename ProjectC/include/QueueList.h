//
// Created by liutongling on 2026/9/23.
//

#ifndef PROJECTTEST_QUEUELIST_H
#define PROJECTTEST_QUEUELIST_H
#include "Queue.h"
#include "Common.h"
QueuePtr InitQueue_List();

void EnQueue_List(QueuePtr queue, int item);

int DeQueue_List(QueuePtr queue);

void QueueList_Test(void);
#endif //PROJECTTEST_QUEUELIST_H