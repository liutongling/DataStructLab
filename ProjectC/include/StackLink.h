//
// Created by liutongling on 2026/9/20.
//

#ifndef PROJECTTEST_STACKLINK_H
#define PROJECTTEST_STACKLINK_H
typedef struct StackLink
{
    int data;
    struct StackLink *next;
}StackLink ,*StackLinkPtr;
#endif //PROJECTTEST_STACKLINK_H