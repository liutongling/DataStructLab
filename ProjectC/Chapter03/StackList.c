//
// Created by liutongling on 2026/9/19.
//
#include <stdio.h>
#include <stdlib.h>

#include "Stack.h"

SqStackPtr InitStack_ADT()
{
    SqStackPtr s = (SqStackPtr)malloc(sizeof(SqStack));
    s->base = (int *)malloc(SIZE*sizeof(int));
    s->top = s->base;
    return s;
}
Status DestroyStack_ADT(SqStackPtr S)
{
    free(S->base); // 注意函数外要让S的实参指向空；
    return OK;
}
Status EmptyStack_ADT(SqStackPtr S)
{
    if (S==NULL)
        return ERROR;
    if (S->top == S->base)
        return OK;

    return ERROR;
}

int StackLength_ADT(SqStackPtr S)
{
    if (S!=NULL)
        return S->top-S->base;
    printf("NULL pointer passed\n");
}
int GetTop_ADT(SqStackPtr S)
{
    if (S==NULL)
        printf("NULL pointer passed\n");
    return *(S->top-1);
}
Status Push_ADT(SqStackPtr S, int x)
{
    if (S==NULL)
        printf("NULL pointer passed\n");
    if (S->top - S->base< SIZE-1)
    {
        *(S->top) = x;
        S->top++;
    }else
        printf("Stack Overflow\n");
    return OK;
}

Status Pop_ADT(SqStackPtr S,int *x)
{
    if (S->top == S->base){
        printf("Stack Underflow\n");
        return ERROR;
    }
    else{
        S->top--;
        *x = *(S->top);
    }
    return OK;
}
void StackTraverse_ADT(SqStackPtr S)
{
    if (S!=NULL||S->top==S->base)
    {
        printf("Stack is Null \n");
    }
    int *p = S->base;
    int len = StackLength_ADT(S);
    for (int i = 0; i < len; i++)
        printf("%d ",*p++);

}