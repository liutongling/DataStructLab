//
// Created by liu on 2026/7/26.
//
#include "Class.h"
#include "Common.h"

#ifndef PROJECTTEST_LINETABLE_H
#define PROJECTTEST_LINETABLE_H
// 循环链表的定义
typedef struct DuLNode{
    int data;
    struct DuLNode *prior, *next;
}DuLNode, *DuLinkList;

typedef struct LNode {
    int data;
    struct LNode *next;

}LNode,*LNodePtr; //这里需要注意一下，LNode直接定义节点，LNodePtr直接定义指针
typedef struct LineTableArr
{
    LNodePtr *arr;
    int size;
    Status (*initList)();
    Status (*insert)();

};

typedef struct LineTable
{
    int elem[MAXSIZE];
    int length;
}SqList;
void pr();
int InitList(LNodePtr *head);
int GetElem( LNodePtr head, int i, int *elem);
int InitListTable(LNodePtr head,int a[],int len);
LNodePtr FindElem( LNodePtr head, int value);
DuLinkList newDuLNode();
void TestDulNode();
Status CutFunction(DuLinkList head);

DuLinkList InitDuLNode(int a[] ,int len);
#endif //PROJECTTEST_LINETABLE_H