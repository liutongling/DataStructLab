//
// Created by liutongling on 2026/9/22.
//
#include <string.h>
#include "Common.h"
#include "Stack.h"
//共享栈的实现源码
void InitStack_Dbl(DblStack *stack)
{
    stack->top[0]=stack->bot[0]=-1;
    stack->top[1]=stack->bot[1]=MAXSIZE;
    //stack->top[0]=stack->bot[0]=0;
    //stack->top[1]=stack->bot[1]=MAXSIZE-1;注意两种区别;
    return;
}

Status IsStackEmpty_Dbl(DblStack *stack, int i)
{
    return stack->top[i]==stack->bot[i];
}

Status IsStackFull_Dbl(DblStack *stack)
{
    return stack->top[0]==stack->top[1]-1;
}

void Push_Dbl(DblStack *stack, int i,int x)
{
    if (IsStackFull_Dbl(stack))
        return;
    if (i==0)
    {
        stack->top[i]++;
        stack->V[stack->top[i]]=x;
    }else
    {
        stack->top[i]--;
        stack->V[stack->top[i]] = x;
    }
}
Status Pop_Dbl(DblStack *stack, int i,int *x)
{
    if (IsStackEmpty_Dbl(stack,i))
    {
        return ERROR;
    }
    if (i==0)
    {
        *x = stack->V[stack->top[i]];
        stack->top[i]--;
    }else
    {
        *x = stack->V[stack->top[i]];
        stack->top[i]++;
    }
}