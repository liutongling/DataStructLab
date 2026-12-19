//
// Created by liutongling on 2026/9/15.
//
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "SongFun.h"
#include "Common.h"

DuLinkList newDuLNode_Song()
{
    DuLinkList p = (DuLinkList)malloc(sizeof(DuLNode));
    if (!p)
        return NULL;
    p->prior = NULL;
    p->next = NULL;
    return p;

}
Status InitDuLNode_Song(DuLinkList *newhead,char a[][20] ,int len)
{
    //头节点的初始化
    DuLinkList head = newDuLNode_Song();
    head->next = head;
    head->prior = head;
    DuLinkList p = head;
    for (int i=0;i<len;i++)
    {
        DuLinkList node = newDuLNode_Song();
        strcpy(node->data,a[i]);
        p->next = node;
        node->prior = p;
        node->next = head;
        head->prior = node;
        p=p->next;

    }
    *newhead = head;
    return OK;
}

Status CutFunction_Song(DuLinkList head)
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
        printf("this is number %s \n",p->data);
        printf("please a b and c\n");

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
void TestDulNode_SongFun()
{
    char a[][20] = {"依然范特西","夜的第七章","听妈妈的话","千里之外","本草纲目"};
    DuLinkList head = newDuLNode_Song();
    DuLinkList headHouse = head;
    InitDuLNode_Song(&headHouse,a,5);
    DuLinkList p = headHouse;
    CutFunction_Song(p);
}