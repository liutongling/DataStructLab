//
// Created by liutongling on 2026/7/26.
//
#include <stdlib.h>
#include <stdio.h>
#include "Common.h"
#include "LineTable.h"

//根据一个数组初始化一个单链表
int InitListTable(LNodePtr head,int a[],int len) {
    LNodePtr p;
    p = head;
    for (int i=0;i<len;i++) {
        LNodePtr temp = (LNodePtr)malloc(sizeof(LNode));
        temp->data = a[i];
        temp->next = NULL;
        p->next = temp;
        p = temp;
    }
    return OK;
}


//初始化头指针
int InitList(LNodePtr *head)
{
    *head = (LNodePtr)malloc(sizeof(LNode));
    (*head)->next = NULL;
    return OK;
}
// 链表的增删改查
// 按照序号进行节点的查找
int GetElem( LNodePtr head, int i, int *elem) {
    LNodePtr p =  head->next;
    int j = 1;
    while (p&&j<i) {
        p = p->next;
        j++;
    }
    if (!p||j>i)
        return ERROR;
    *elem = p->data;
    return OK;
}
//按照值查找链表的，如果找到对应的值返回链表节点的地址（指针）
LNodePtr FindElem( LNodePtr head, int value) {
    LNodePtr p = head;
    while (p&&p->data!=value) {
        p = p->next;
    }
    if (!p||p->data!=value)
        return NULL;
    return p;
}
//插入一个节点
Status InsertElem( LNodePtr head, int loc, LNodePtr e) {
    if (!head)
        return ERROR;
    LNodePtr p = head;
    int i = 1;
    while (p->next!=NULL && i<loc)
        i++;
    if (i<loc)
        return ERROR;
    e->next = p->next;
    p->next = e;
    return OK;

}
Status InitListArr(SqList *q)
{
    q = (SqList *)malloc(sizeof(SqList));
    if (!q)
        return ERROR;
    q->length = 0;
    return OK;
}
DuLinkList newDuLNode()
{
    DuLinkList p = (DuLinkList)malloc(sizeof(DuLNode));
    if (!p)
        return NULL;
    p->prior = NULL;
    p->next = NULL;
    return p;

}
DuLinkList InitDuLNode(int a[] ,int len)
{
    //头节点的初始化
    DuLinkList head = newDuLNode();
    head->next = head;
    head->prior = head;
    DuLinkList p = head;
    for (int i=0;i<len;i++)
    {
        DuLinkList node = newDuLNode();
        node->data=a[i];
        p->next = node;
        node->prior = p;
        node->next = head;
        head->prior = node;
        p=p->next;

    }
    return head;
}

Status CutFunction(DuLinkList head)
{
    if (!head)
    {
        printf("空指针");
        return ERROR;
    }
    DuLinkList p = head->next;

    char input;
    while (input!='c')
    {
        if (p==head  && input=='b')
        {
            p = p->next;
            continue;
        }
        if (input=='a'&&p==head)
        {
            p = p->prior;
            continue;
        }
        int t = 2;
        printf("当前播放的是第 %d 首歌 \n",p->data);
        printf("向左切歌请输入a,向右切歌请输入b,退出请输入c\n");

        scanf("%c",&input);
        getchar();
        switch (input)
        {
            case 'a':
                p = p->prior;
                break;
            case 'b':
                p = p->next;
                break;
            default:
                break;

        }

    }
}
void TestDulNode()
{
    int a[5] = {1,2,3,4,5};
    DuLinkList head =InitDuLNode(a,5);
    CutFunction(head);
}