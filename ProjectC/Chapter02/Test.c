//
// Created by liutongling on 2026/7/26.
//

#include <stdlib.h>
#include <stdio.h>
#include "Test.h"
//定义一个

int initSqList(SqListDym *sq)
{
    sq->length = 0;
    sq->elem = (Polynomial *)malloc(sizeof(Polynomial)*MAXSIZE);
    if (sq->elem == NULL)
        return 0;
    return 1;
}

void addPloynomialLink(SqListDym *sq1, SqListDym *sq2)
{
    Polynomial *head1 = (Polynomial *)malloc(sizeof(Polynomial));
    head1->next = sq1->elem;
    Polynomial *head2 = (Polynomial *)malloc(sizeof(Polynomial));
    head2->next = sq2->elem;
    if (head1->next == NULL || head2->next == NULL)
        return;
    Polynomial *temp1 = head1->next;
    Polynomial *temp2 = head2->next;
    Polynomial *pre = head1;
    while (temp1 != NULL && temp2 != NULL)
    {
        if (temp1->expn == temp2->expn)
        {
            temp1->coef += temp2->coef;
            pre = temp1;
            temp1 = temp1->next;
            temp2 = temp2->next;
        }
        else if (temp1->expn > temp2->expn)
        {
            pre->next = temp2;
            pre = pre->next;
            temp2 = temp2->next;
            pre->next = temp1;
        }else if (temp1->expn < temp2->expn)
        {
            pre->next = temp1;
            temp1 = temp1->next;
        }
    }
    if (temp2 != NULL)
    {
        temp1->next = temp2;
    }
    sq1 -> elem = head1;
    return;

}
//顺序存储
void addPloynomial(SqListDym *a,SqListDym *b,SqListDym *c)
{
    int i = 0;
    int j = 0;
    int idx = 0;
    while (i<a->length&&j<b->length)
    {
        if (a->elem[i].expn==b->elem[j].expn)
        {
            c->elem[idx].coef=a->elem[i].coef+b->elem[j].coef;
            c->elem[idx].expn=a->elem[i].expn;
            i++;
            j++;
        }else if (a->elem[i].expn<b->elem[j].expn)
        {
            c->elem[idx].coef=a->elem[i].coef;
            c->elem[idx].expn=a->elem[i].expn;
            i++;
        }else
        {
            c->elem[idx].coef=b->elem[j].coef;
            c->elem[idx].expn=b->elem[j].expn;
            j++;
        }
        idx++;
    }

    while (i<a->length)
    {
        c->elem[idx].coef=a->elem[i].coef;
        c->elem[idx].expn=a->elem[i].expn;
        i++;
        idx++;
    }
    while (j<b->length)
    {
        c->elem[idx].coef=b->elem[j].coef;
        c->elem[idx].expn=b->elem[j].expn;
        j++;
        idx++;
    }
    c->length=idx;
}
//最后打印一下相关的C的结果；
void printSqList(SqListDym *sq)
{
    int len = 0;
    while (len<sq->length)
    {
        printf("%0.2f*x^%d \n",sq->elem[len].coef,sq->elem[len].expn);
        len++;
    }
}
//计算两个多项式相加或相减
//y = 3+2x+7x^2
//z = 3x+5x^3
// TIP 要<b>Run</b>代码，请按 <shortcut actionId="Run"/> 或点击装订区域中的 <icon src="AllIcons.Actions.Execute"/> 图标。
//使用数组即可

int addPloynomial1(Polynomial *a,int aidx,Polynomial *b,int bidx,Polynomial *c)
{
    int i = 0;
    int j = 0;
    int idx = 0;
    while (i<aidx&&j<bidx)
    {
        if (a[i].expn==b[j].expn)
        {
            c[idx].coef=a[idx].coef+b[idx].coef;
            c[idx].expn=a[i].expn;
            i++;
            j++;
        }else if (a[i].expn< b[j].expn)
        {
            c[idx].coef=a[idx].coef;
            c[idx].expn=a[i].expn;
            i++;
        }else
        {
            c[idx].coef=b[idx].coef;
            c[idx].expn=b[i].expn;
            j++;
        }
        idx++;
    }

    while (i<aidx)
    {
        c[idx].coef=a[idx].coef;
        c[idx].expn=a[i].expn;
        i++;
        idx++;
    }
    while (j<bidx)
    {
        c[idx].coef=b[idx].coef;
        c[idx].expn=b[i].expn;
        j++;
        idx++;
    }
    return idx;
}
void test()
{
    printf("hello myname is jack!");

}

//链式存储
Polynomial* initSqListLink(int cof[],int exp[],int len)
{
    Polynomial *head =(Polynomial *)malloc(sizeof(Polynomial));
    Polynomial *temp = head;
    for (int i = 0; i < len; i++)
    {

        Polynomial *node = (Polynomial *)malloc(sizeof(Polynomial));
        node->coef = cof[i];
        node->expn = exp[i];
        temp->next = node;
        temp = temp->next;
    }
    temp->next = NULL;
    return head->next;
}
int main_start_Test1()
{
    SqListDym sq;
    sq.length = 0;
    int cof1[4] = {7,3,9,5};
    int exp1[4] = {0,1,8,17};
    sq.elem = initSqListLink(cof1,exp1,4);
    SqListDym sq2;
    int cof2[4] = {8,22,9};
    int exp2[4] = {1,7,8};
    sq2.elem = initSqListLink(cof2,exp2,3);
    addPloynomialLink(&sq,&sq2);
    Polynomial *head = sq.elem;
    while (head!=NULL)
    {
        printf("%d\n",head->coef);
        head = head->next;
    }
    printf("ok!");
}