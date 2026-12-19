//
// Created by liutongling on 2026/9/15.
//

#ifndef PROJECTTEST_SONGFUN_H
#define PROJECTTEST_SONGFUN_H
// 循环链表的定义
typedef struct DuLNode{
    char data[20];
    struct DuLNode *prior, *next;
}DuLNode, *DuLinkList;

#endif //PROJECTTEST_SONGFUN_H