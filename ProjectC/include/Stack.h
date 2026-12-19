//
// Created by liu on 2026/7/27.
//
#include "Common.h"
#ifndef PROJECTTEST_STACK_H
#define PROJECTTEST_STACK_H
typedef struct {
    int *base;
    int *top;
    int stacksize;
}SqStack, *SqStackPtr;
Status InitStack(SqStackPtr *S);
Status Push(SqStackPtr S, int *x);
Status Pop(SqStackPtr S, int *x);
//链栈节点定义
typedef struct StackNode {
    int data;
    struct StackNode *next;
}StackNode, *LinkStack;
typedef struct
{
    int top[2],bot[2];
    int V[5];
    int m;
}DblStack;
#endif //PROJECTTEST_STACK_H
