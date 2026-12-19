//
// Created by liutongling on 2026/9/16.
//
#include <stdio.h>
#include <stdlib.h>

#include "LineTable.h"
#include "Tree.h"
// 合并两个非递减链表，且重复的元素只保存一个
LNodePtr InitMergeLine(int a[],int len)
{
    LNodePtr head = (LNodePtr)malloc(sizeof(LNode));
    LNodePtr p = head;
    for (int i=0;i<len;i++)
    {
        LNodePtr node =(LNodePtr)malloc(sizeof(LNode));
        node->data = a[i];
        node->next = NULL;
        p->next = node;
        p = p->next;
    }
    return head->next;
}
LNodePtr MergeLine(LNodePtr head1,LNodePtr head2)
{
    LNodePtr head = (LNodePtr)malloc(sizeof(LNode));
    LNodePtr p = head;
    while (head1!=NULL&&head2!=NULL)
    {
        if (head1->data<=head2->data)
        {
            p->next = head1;
        }else
        {
            p->next = head2;
        }
        p=p->next;
        while (head1!=NULL&&head1->data==p->data)
            head1=head1->next;

        while (head2!=NULL&&head2->data==p->data)
            head2=head2->next;
    }
    while (head1!=NULL)
    {
        if (head1->data!=p->data)
        {
            p->next = head1;
            p=p->next;
            head1=head1->next;
        }else
        {
            head1=head1->next;
        }
    }
    while (head2!=NULL)
    {
        if (head2->data!=p->data)
        {
            p->next = head2;
            p=p->next;
            head2=head2->next;
        }else
        {
            head2=head2->next;
        }
    }

    return head->next;
}
LNodePtr mergeUnique(LNode *L1, LNode *L2) {
    LNode dummy;
    dummy.next = NULL;
    LNode *tail = &dummy;
    LNode *p = L1;
    LNode *q = L2;

    while (p != NULL && q != NULL) {
        if (p->data <= q->data) {
            // 接入当前值的第一个节点
            tail->next = p;
            tail = p;
            int curVal = p->data;
            // 批量跳过L1中所有等于curVal的连续重复节点
            while (p != NULL && p->data == curVal) {
                p = p->next;
            }
            // 同时批量跳过L2中所有等于curVal的节点
            while (q != NULL && q->data == curVal) {
                q = q->next;
            }
        } else {
            // 接入当前值的第一个节点
            tail->next = q;
            tail = q;
            int curVal = q->data;
            // 批量跳过L2中所有等于curVal的连续重复节点
            while (q != NULL && q->data == curVal) {
                q = q->next;
            }
            // 同时批量跳过L1中所有等于curVal的节点
            while (p != NULL && p->data == curVal) {
                p = p->next;
            }
        }
    }

    // 处理L1剩余片段，内部连续去重
    while (p != NULL) {
        int curVal = p->data;
        tail->next = p;
        tail = p;
        while (p != NULL && p->data == curVal) {
            p = p->next;
        }
    }

    // 处理L2剩余片段，内部连续去重
    while (q != NULL) {
        int curVal = q->data;
        tail->next = q;
        tail = q;
        while (q != NULL && q->data == curVal) {
            q = q->next;
        }
    }

    // 末尾置空，避免指针残留形成非法访问
    tail->next = NULL;
    return dummy.next;
}
LNodePtr MergeLine2(LNodePtr head1,LNodePtr head2)
{
    //第一个链表的去重复操作
    LNodePtr head = head1;
    LNodePtr headNext = head->next;
    while (headNext != NULL)
    {
        if (headNext->data==head->data)
        {
            headNext = headNext->next;
        }else
        {
            head->next = headNext;
            head = head->next;
            headNext = headNext->next;
        }
    }
    head = head2;
    headNext = head->next;
    while (headNext != NULL)
    {
        if (headNext->data==head->data)
        {
            headNext = headNext->next;
        }else
        {
            head->next = headNext;
            head = head->next;
            headNext = headNext->next;
        }
    }
    LNodePtr p = head1;
    LNodePtr q = head2;
    head = (LNodePtr)malloc(sizeof(LNode));
    headNext = head;
    while (p != NULL && q!=NULL)
    {
        if (p->data < q->data)
        {
            headNext->next = p;
            headNext = p;
            p = p->next;
        }else if (p->data > q->data)
        {
            headNext->next = q;
            headNext = q;
            q = q->next;
        }else
        {
            headNext->next = p;
            headNext = p;
            p = p->next;
            q = q->next;
        }
    }
    headNext->next = p?p:q;
    return head->next;
}

void TestMergeLine()
{
    int a[4] = {5,5,5,6};
    int b[5] = {2,3,5,5,7};
    LNodePtr head1 = InitMergeLine(a,4);
    LNodePtr head2 = InitMergeLine(b,5);
    LNodePtr head = MergeLine2(head1,head2);
    while (head!=NULL)
    {
        printf("%d\n",head->data);
        head=head->next;
    }
}