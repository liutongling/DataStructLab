//
// Created by liu on 2026/7/27.
//
#include "Stack.h"

#include <stdio.h>
#include <stdlib.h>

#include "Common.h"
/***************顺序栈****************/
//Stack的初始化

Status InitStack(SqStackPtr *S) {
    (*S)->base = (int *)malloc(SIZE*sizeof(int));
    if ((*S)->base == NULL)
        return ERROR;
    (*S)->top = (*S)->base;
    (*S)->stacksize = SIZE;
    return OK;
}
//Test 代码
// void Test() {
//     SqStackPtr S;
//     InitStack(&S);
// }

//入栈操作（顺序栈）
Status Push(SqStackPtr S, int *x) {
    printf("%X\n",S->top);
    printf("%X\n",S->base);
    printf("this is number = %d\n",(int)(S->top-S->base));
    if ((int)(S->top-S->base) >= SIZE)
        return ERROR;
    *(S->top) = *x;
    S->top++;
    return OK;
}
// void TestPush() {
//     SqStackPtr S = (SqStackPtr)malloc(sizeof(SqStack));
//     InitStack(&S);
//     printf("%d\n",S->stacksize);
//     int a=1,b=2,c=3,d=4,e=5;
//     Push(S,&a);
//     Push(S,&b);
//     if (Push(S,&c))
//         printf("Push Ok!\n");
// }

//弹出栈顶操作
Status Pop(SqStackPtr S, int *x) {
    /*
     * 注意当前的栈顶指针指向的是一个未存放的值
     */
    if (S->top == S->base)
        return ERROR;
    S->top--;
    *x = *(S->top);
    return OK;
}

Status GetTop(SqStackPtr S, int *x) {
    if (S->top == S->base)
        return ERROR;
    *x = *(S->top - 1);
    return OK;
}

/**********************************/


/***************链栈****************/
// 链栈节点的定义
Status InitLinkeStack(LinkStack *S) {//注意传参是指针的指针
    (*S) = NULL;
    return OK;
}
//链栈的入栈操作
Status LinkStackPush(LinkStack *S, int x) {
    LinkStack temp = (LinkStack)malloc(sizeof(StackNode));
    temp->data = x;
    temp->next = *S;
    *S = temp;
    return OK;
}
//弹出栈顶操作
Status LinkStackPop(LinkStack *S, int *x) {
    if (*S == NULL)
        return ERROR;
    *x = (*S)->data;
    LinkStack temp = *S;
    *S = (*S)->next;
    free(temp);
    return OK;
}
//取栈顶元素操作
Status LinkStackTop(LinkStack *S, int *x) {
    if (*S == NULL)
        return ERROR;
    *x = (*S)->data;
    return OK;
}
// void TestPop() {
//     SqStackPtr S = (SqStackPtr)malloc(sizeof(SqStack));
//     InitStack(&S);
//     printf("%d\n",S->stacksize);
//     int a=1,b=2,c=3,d=4,e=5;
//     Push(S,&a);
//     Push(S,&b);
//     if (Push(S,&c))
//         printf("Push Ok!\n");
//     int f = 0;
//     if (Pop(S,&f))
//         printf("Pop Ok! and value = %d\n",f);
//     if (Pop(S,&f))
//         printf("Pop Ok! and value = %d\n",f);
//     if (Pop(S,&f))
//         printf("Pop Ok! and value = %d\n",f);
// }
/**********************************/