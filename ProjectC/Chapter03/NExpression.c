//
// Created by liutongling on 2026/9/18.
//
//Numeric Expression Evaluator
#include <stdlib.h>

#include "Stack.h"


char opt[7][7] = {{'>','>','<','<','<','>','>'},{},{},{},{},{},{}};
int Evaluator(char c[] ,int len)
{
    //申请两个栈
    SqStackPtr S1 = (SqStackPtr)malloc(sizeof(SqStack));
    InitStack(&S1);
    SqStackPtr S2 = (SqStackPtr)malloc(sizeof(SqStack));
    InitStack(&S2);
    // 表达式中只有 * + - () 数字符号
    for(int i=0;i<len;i++)
    {

    }

}