//
// Created by liutongling on 2026/9/19.
//

#ifndef PROJECTTEST_STACKLIST_H
#define PROJECTTEST_STACKLIST_H
SqStackPtr InitStack_ADT();
Status DestroyStack_ADT(SqStackPtr S);
Status EmptyStack_ADT(SqStackPtr S);

int StackLength_ADT(SqStackPtr S);
int GetTop_ADT(SqStackPtr S);
Status Push_ADT(SqStackPtr S, int x);

Status Pop_ADT(SqStackPtr S,int *x);
void StackTraverse_ADT(SqStackPtr S);
#endif //PROJECTTEST_STACKLIST_H