//
// Created by liutongling on 2026/9/20.
//
#include "StackLink.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "Common.h"
StackLinkPtr newStackLink()
{
    StackLinkPtr p = (StackLinkPtr)malloc(sizeof(StackLink));
    return p;
}
StackLinkPtr InitStackLink( )
{
    StackLinkPtr head = NULL;
    return head;
}


Status Push_Link( StackLinkPtr *head,int data )
{
    if( head == NULL )
        return ERROR;
    StackLinkPtr p = newStackLink();
    if (p)
    {
        p->data = data;
    }
    p->next = *head;
    *head = p;
    return OK;
}
Status Pop_Link( StackLinkPtr *head ,int *data )
{
    if( head == NULL )
        return ERROR;
    StackLinkPtr p = *head;
    *data = p->data;
    StackLinkPtr next = p->next;
    *head = next;
    free(p);
    return OK;
}
void testStackLink()
{
    StackLinkPtr head,*headPtr;
    head = newStackLink();
    headPtr = &head;
    Push_Link(headPtr,1);
    Push_Link(headPtr,2);
    int *data = (int *)malloc(sizeof(int));
    Pop_Link(headPtr,data);
    printf("%d\n",*data);

}