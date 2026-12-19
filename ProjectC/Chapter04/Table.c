//
// Created by liu on 2026/8/3.
/*
 *广义表说明：
 *本文件实现广义表的初始化、获取表头元素和表尾元素，实现根据索引获得对应的数据元素以及广义表的打印
 *
 */
//
#include "Table.h"

#include <stdio.h>
#include <stdlib.h>

#include "Common.h"
#include "LineTable.h"
#include <stdio.h>
#include <string.h>

// 查找与start位置左括号配对的右括号索引，找不到返回-1
// int find_matching_paren(const char *s, int start, int end)
// {
//     if (start > end || s[start] != '(')
//         return -1;
//     int count = 0;
//     for (int i = start; i <= end; i++)
//     {
//         if (s[i] == '(')
//             count++;
//         else if (s[i] == ')')
//         {
//             count--;
//             if (count == 0)
//                 return i;
//         }
//     }
//     return -1;
// }
//
// /*
//  * 功能：拆分当前区间的第一个顶层元素与剩余区间
//  * 参数：
//  *   s: 源字符串
//  *   front: 当前解析区间的起始索引（闭区间）
//  *   back: 当前解析区间的结束索引（闭区间）
//  *   first[2]: 传出-第一个顶层元素的起止索引 [起始, 结束]
//  *   rest[2]: 传出-剩余待解析区间的起止索引 [起始, 结束]
//  */
// void get_first_top_element(const char *s, int front, int back,
//                            int first[2], int rest[2])
// {
//     // 区间无效，无元素
//     if (front > back)
//     {
//         first[0] = -1;
//         first[1] = -1;
//         rest[0] = 1;
//         rest[1] = 0;
//         return;
//     }
//
//     if (s[front] == '(')
//     {
//         // 遇到左括号：整个括号块为一个顶层元素，返回括号内部区间
//         int match_right = find_matching_paren(s, front, back);
//         if (match_right == -1)
//         {
//             // 括号不匹配，返回异常状态
//             first[0] = -1;
//             first[1] = -1;
//             rest[0] = 1;
//             rest[1] = 0;
//             return;
//         }
//         first[0] = front + 1;
//         first[1] = match_right - 1;
//         rest[0] = match_right + 1;
//         rest[1] = back;
//     }
//     else
//     {
//         // 普通字符：单个字符为一个顶层元素
//         first[0] = front;
//         first[1] = front;
//         rest[0] = front + 1;
//         rest[1] = back;
//     }
// }
int find_matching_paren(const char *s, int start, int end)
{
    if (start > end || s[start] != '(')
        return -1;
    int count = 0;
    for (int i = start; i <= end; i++)
    {
        if (s[i] == '(')
            count++;
        else if (s[i] == ')')
        {
            count--;
            if (count == 0)
                return i;
        }
    }
    return -1;
}

/*
 * 功能：拆分当前区间的第一个顶层元素与剩余区间
 * 参数：
 *   s: 源字符串
 *   front: 当前解析区间的起始索引（闭区间）
 *   back: 当前解析区间的结束索引（闭区间）
 *   first[2]: 传出-第一个顶层元素的起止索引 [起始, 结束]
 *   rest[2]: 传出-剩余待解析区间的起止索引 [起始, 结束]
 */
void get_first_top_element(const char *s, int front, int back,
                           int first[2], int rest[2])
{
    // 区间无效，无元素
    if (front > back)
    {
        first[0] = -1;
        first[1] = -1;
        rest[0] = 1;
        rest[1] = 0;
        return;
    }

    if (s[front] == '(')
    {
        // 遇到左括号：整个括号块为一个顶层元素，返回括号内部区间
        int match_right = find_matching_paren(s, front, back);
        if (match_right == -1)
        {
            // 括号不匹配，返回异常状态
            first[0] = -1;
            first[1] = -1;
            rest[0] = 1;
            rest[1] = 0;
            return;
        }
        first[0] = front + 1;
        first[1] = match_right - 1;
        rest[0] = match_right + 1;
        rest[1] = back;
    }
    else
    {
        // 普通字符：单个字符为一个顶层元素
        first[0] = front;
        first[1] = front;
        rest[0] = front + 1;
        rest[1] = back;
    }
}



GLNodePtr GetHead(GLNodePtr node)
{
    if (node == NULL)
        return NULL;
    if (node->tag==ATOM)
    {
        printf("this is ATOM,please input a List");
    }

    return node->ptr.hp;
}

GLNodePtr GetTail(GLNodePtr node)
{
    if (node == NULL)
        return NULL;
    if (node->tag==ATOM)
        printf("this is ATOM,please input a List");
    return node->ptr.tp;
}
GLNodePtr InitTableList(GLNodePtr hp, GLNodePtr tp) {
    GLNodePtr temp;
    temp = (GLNodePtr) malloc(sizeof(GLNode));
    if (temp==NULL) {
        printf("Error allocating memory for new GLNode");
        return ERROR;
    }
    temp->tag = LIST;
    temp->ptr.hp=hp;
    temp->ptr.tp=tp;
    return temp;
}

Status InitTableAtom(GLNodePtr *table, int data) {
    *table = (GLNodePtr) malloc(sizeof(GLNode));
    if (*table == NULL) {
        printf("Error allocating memory for new GLNode");
        return ERROR;
    }
    (*table)->tag = ATOM;
    (*table)->data = data;
    return OK;
}

/*
 *初始化广义表
 *输入：链表的字符形式：（12(3)4） 以及链表的始末索引 i:0, j:7
 * 输出：返回值形式，输出链表的指针；
 * 第一版上传的有bug，如果输入"12(3)4",则会出现降（3）当作一个原子节点进行处理，修改的技巧也很简单，只需要当处理的是一个数值的时候看看是否有括号删除即可。
 *
 *
 */
GLNodePtr InitStrToList(char a[],int i,int j)
{
    if (i>j)
        return NULL;
    int f[2],r[2];
    // [1,2,3,[4,5]]
    GLNodePtr temp = (GLNodePtr) malloc(sizeof(GLNode));
    temp->tag = LIST;
    GLNodePtr head = NULL;
    get_first_top_element(a,i,j,f,r);
    if (f[0]==f[1])
    {
        head = (GLNodePtr) malloc(sizeof(GLNode));
        InitTableAtom(&head,a[f[0]]-'0');
    }else
    {
        head = (GLNodePtr) malloc(sizeof(GLNode));
        head->tag = LIST;
        GLNodePtr headd = head;
        GLNodePtr nd = (GLNodePtr) malloc(sizeof(GLNode));
        InitTableAtom(&nd,a[f[0]]-'0');
        headd->ptr.hp = nd;
        headd->ptr.tp = NULL;
        for (int k=f[0]+1;k<=f[1];k++)
        {
            GLNodePtr li = (GLNodePtr) malloc(sizeof(GLNode));
            li->tag = LIST;
            GLNodePtr ndd = (GLNodePtr) malloc(sizeof(GLNode));
            ndd->tag = ATOM;
            ndd->data = a[k]-'0';
            li->ptr.hp = ndd;
            li->ptr.tp = NULL;
            headd->ptr.tp = li;
            headd = li;
        }

    }
    temp->ptr.hp = head;
    temp->ptr.tp = InitStrToList(a,r[0],r[1]);
    return temp;
}
/*
 *函数功能：初始化链表
 *输入：输入链表字符串，例如"(12(7)3)12(6)8",长度13
 *输出链表指针
 *实现思想：当输入一个链表字符串，字符串本身就是链表，首先用字符串处理函数get_first_top_element(a,i,j,f,r);将字符串
 *处理成两部分，第一步就是链表的头节点，例如"(12(7)3)12(6)8"链表字符串，则出经过get_first_top_element函数处理，则将字符
 *处理成二部分，头和尾巴，头则是"12(7)3",尾则是"12(6)8",然后递归处理头和尾。也就是上课讲的二叉树
 *当然还有特殊的处理例如输入的字符串是"1234"的链表，则头是一个原子节点，则没有必要继续递归直接创建节点让链表头指向即可，剩下"234"则递归处理。
 *
 */
GLNodePtr InitStrToList1(char a[],int i,int j)
{
    if (i>j)
        return NULL;
    int f[2],r[2];
    // [1,2,3,[4,5]]
    GLNodePtr temp = (GLNodePtr) malloc(sizeof(GLNode));
    temp->tag = LIST;
    GLNodePtr head = NULL;
    get_first_top_element(a,i,j,f,r);
    if (f[0]==f[1] && f[1]+1==r[0])//f[1]+1 != r[0]时候说明有括号处理，则说明其是一个链表则下一个分支进行递归处理,f[1]+1 == r[0]则说明是没有括号则进行当作原子节点处理。
    {
        head = (GLNodePtr) malloc(sizeof(GLNode));
        InitTableAtom(&head,a[f[0]]-'0');
    }else
    {
        head = InitStrToList1(a,f[0],f[1]);

    }
    temp->ptr.hp = head;
    temp->ptr.tp = InitStrToList1(a,r[0],r[1]);
    return temp;
}

/*
 *函数名：AppendTable1
 *向链表的尾部，添加一个节点
 *输入：链表的指针，以及链表的索引位置
 * 输出：节点指针
 */
GLNodePtr AppendTable1(GLNodePtr table, GLNodePtr p) {
    //向列表中插入一个列表或一个元素；
    //新建一个GLNode指针，找到最后一个列表的指针；
    if (table==NULL) {
        printf("Error allocating memory for new GLNode");
        return ERROR;
    }
    GLNodePtr temp = table;
    while (temp->ptr.tp!=NULL) {
        temp = temp->ptr.tp;
    }

    GLNodePtr NewList = (GLNodePtr) malloc(sizeof(GLNode));
    NewList->tag = LIST;
    NewList->ptr.hp = p;
    NewList->ptr.tp = NULL;
    temp->ptr.tp = NewList;


    return table;

}
/*
 *函数名：GetIndex
 *根据索引获取链表的子节点
 *输入：链表的指针，以及链表的索引位置
 * 输出：节点指针
 */

GLNodePtr GetIndex(GLNodePtr table, int idx)
{
    if (table==NULL)
    {
        printf("Error allocating memory for new GLNode");
    }
    //增加 一个判断条件，如果给的idx 超出了列表长度，则直接报错

    if (idx==-1) return NULL;
    int i = 0;
    GLNodePtr result = table->ptr.hp;
    GLNodePtr head = table;
    while (i<idx && head->ptr.tp!=NULL)
    {
        head = head->ptr.tp;
        result = head->ptr.hp;
        i++;
    }
    return result;
}

int GetDepth(GLNodePtr table)
{
    if (table==NULL)
        return -1;
    if (table->tag==ATOM)
    {
        return 0;
    }
    int lDepth = GetDepth(table->ptr.hp)+1;
    int rDepth = GetDepth(table->ptr.tp);
    return lDepth>rDepth ? lDepth : rDepth;
}
void printTable(GLNodePtr table) {
    //打印广义表
    if (table==NULL) {
        return;
    }
    if (table->tag==ATOM) {
        printf("%d",table->data);
        return;
    }
    printf("(");
    while (table!=NULL) {
        if (table->ptr.hp!=NULL) {
            printTable(table->ptr.hp);
        }
        table = table->ptr.tp;
    }
    printf(")");
}



void TestTable_getindex()// 测试GetIndex函数
{
    //初始化一个列表
    //char s[]= ;
    GLNodePtr head = InitStrToList("12(126)",0,6);
    printf("\n**********\n");
    printTable(head);
    printf("\n**********\n");
    GLNodePtr h = GetIndex(head,2);
    printTable(h);
    printf("\n**********加上之后\n");
    GLNodePtr t;
    InitTableAtom(&t,5);
    h = AppendTable1(h,t);
    printTable(h);
    printf("\n**********\n");
    printTable(head);
    printf("\n**********\n");
}
void TestTable() {
    //创建一个链表（a,b,c,d）
    GLNodePtr a;
    GLNodePtr b;
    GLNodePtr c;
    GLNodePtr d;
    InitTableAtom(&a,1);
    InitTableAtom(&b,2);
    InitTableAtom(&c,3);
    InitTableAtom(&d,4);
    d = InitTableList(d,NULL);
    c = InitTableList(c,d);
    b = InitTableList(b,c);
    GLNodePtr temp  = InitTableList(a,b);
    GLNodePtr temp2 = NULL;
    InitTableAtom(&temp2,1);
    temp2 = InitTableList(temp2,NULL);
    printTable(temp2);
    printf("\n*****************\n");
    temp = InitTableList(temp,temp2);
    printTable(temp);

}

// void TestTable2()
// {
//     GLNodePtr a;
//     a = InitStrToList("(123)(456)",0,9);
//     GLNodePtr c = GetTail(a);
//     printTable(c);
// }
// void TestTable2()
// {
//     GLNodePtr a,b,c,d;
//     b = InitStrToList1("34",0,1);
//     printTable(a);
//     printf("\n****************\n");
//     a = InitStrToList("12",0,1);
//
//     InitTableAtom(&c,5);
//     AppendTable1(a,b);
//     AppendTable1(a,c);
//     printTable(a);
// }
void TestTable2()
{
    GLNodePtr a,b,c,d;
    b = InitStrToList1("(12(7)3)12(6)8",0,13);
    printTable(b);
    int result = GetDepth(b);
    printf("\n%d\n",result);
}