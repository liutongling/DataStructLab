//
// Created by liutongling on 2026/8/11.
//
#include "Common.h"
#include "Bsub.h"

#include <stdio.h>
#include <stdlib.h>
/*
 *B-树的查找
 *
 *
 */
// typedef struct BTNode
// {
//     int keynum;//关键字个数
//     struct BTNode *parent;//节点的双亲指针
//     int K[M+1];//记录关键字
//     struct BTNode *ptr[M+1];//记录子树
//     //Record *recptr[M+1] 记录文件在磁盘的地址
// }BTNode,*BTNodePtr;
BTNodePtr InitBTree()
{
    BTNodePtr p = (BTNodePtr) malloc(sizeof(BTNode));
    if (p == NULL)
    {
        return NULL;
    }
    p->keynum = 0;
    for (int i = 0; i <= M; i++)
    {
        p->K[i] = 0;
        p->ptr[i] = NULL;
    }
    p->parent = NULL;
    return p;
}
ResultPtr InitResult()
{
    ResultPtr p = (ResultPtr) malloc(sizeof(Result));
    if (p == NULL)
        return NULL;
    p->pt = NULL;
    p->i = 0;
    p->tag = 0;
    return p;
}
ResultPtr SearchBTree(BTNodePtr root, int key)
{
    BTNodePtr p = root;
    int found = 0;
    int i = 1;
    ResultPtr q = InitResult();
    BTNodePtr temp = NULL;
    while(p && found==0)
    {
        int len = p->keynum;

        while(i<=len && p->K[i] <= key)
        {
            i++;
        }
        i--;
        //loc 获得是出相关的查找的关键字或关键字的子树索引
        if (i >0 && p->K[i] == key)
        {
            temp = p;
            found = 1;
        }else
        {
            temp = p;
            p = p->ptr[i];
        }
    }

    if (found)
    {
        q->i = i;
        q->pt = temp;
        q->tag = 1;
        return  q;
    }else
    {
        q->i = i;
        q->pt = temp;
        q->tag = 0;
        return q;
    }
}
/*
 *B-树的插入
 *1.首先对节点进行查找要插入的位置
 *2.判断该节点是否出现了上溢 （节点数> m-1）
 *3.如果出现上溢则进行拆分和根节点的合并，否则完成插入。
 */
void Insert(BTNodePtr qq,int i,int x,BTNodePtr ap)
{
    int len = qq->keynum;
    while (len > i)
    {
        qq->ptr[len+1] = qq->ptr[len];
        qq->K[len+1] = qq->K[len];
        len--;
    }
    // 子树节点要多一个指针
    qq->ptr[len+1] = qq->ptr[len];
    len++;
    qq->K[len] = x;
    qq->ptr[len] = ap;
    qq->keynum ++;

}
BTNodePtr Split(BTNodePtr qq,int s)
{
    BTNodePtr ap = InitBTree();
    ap->ptr[0] = qq->ptr[s]; // 执行 qq->ptr[s]的前驱
    int i = s+1;
    int j = 1;
    while (i <= qq->keynum)
    {
        ap->ptr[j] = qq->ptr[i];
        ap->K[j] = qq->K[i];
        qq->ptr[i] = NULL;
        qq->K[i] = 0;
        j++;
        i++;
    }
    ap->keynum = j-1;
    qq->ptr[s] =NULL;
    qq->K[s] = 0;
    qq->keynum = s-1;
    return ap;
}
BTNodePtr InsertBTree(BTNodePtr root, int key)
{
    ResultPtr p = SearchBTree(root, key);
    if (p ->tag==1)
    {
        printf("not Insert!");
        return ERROR;
    }
    BTNodePtr q = p->pt;
    int i = p->i;
    int finished = 0;
    BTNodePtr ap = NULL;
    BTNodePtr q_son = NULL;
    while (q && finished == 0)
    {
        //将节点插入到待插入的节点
        Insert(q,i,key,ap);
        if (q->keynum < M)
        {
            finished = 1;
            return root;
        }
        else
        {
            int s = (M+1)/2;
            key = q->K[s];
            ap = Split(q,s);
            q_son = q;
            q = q->parent;
            p = SearchBTree(q, s);
            i = p->i;
        }
    }
    //最后，如果根节点也出现上溢，将进行分裂
    if (finished == 0 && q == NULL)
    {
        root = InitBTree();
        root->keynum = 1;
        root->ptr[0] = q_son;
        root->ptr[1] = ap;
        root->K[1] = key;
        q_son->parent = root;
        ap->parent = root;
    }
    return root;

}
// void InsertTest()
// {
//     BTNodePtr p = InitBTree();
//     p->K[1] = 6;
//     p->keynum =1;
//     ResultPtr res = SearchBTree(p,6);
//     if (res != NULL)
//     {
//         printf("Result is %d:\n",res->tag);
//     }
//     InsertBTree(p,10);
//     res = SearchBTree(p,10);
//     if (res != NULL)
//     {
//         printf("Result is %d:\n",res->tag);
//     }
//
//     BTNodePtr temp = InsertBTree(p,20);
//     if (temp != NULL)
//     {
//         p = temp;
//     }
//     res = SearchBTree(p,10);
//     if (res != NULL)
//     {
//         printf("Result is %d:\n",res->tag);
//         BTNodePtr temp = res->pt;
//         for (int i = 1; i <= temp->keynum; i++)
//             printf("key is %d:",res->pt->K[i]);
//     }
//
//
//     temp = InsertBTree(p,4);
//     if (temp != NULL)
//     {
//         p = temp;
//     }
//     res = SearchBTree(p,10);
//     if (res != NULL)
//     {
//         printf("Result is %d:\n",res->tag);
//         BTNodePtr temp = res->pt;
//         for (int i = 1; i <= temp->keynum; i++)
//             printf("key is %d:",res->pt->K[i]);
//     }
//     //system("pause");
//     temp = InsertBTree(p,5);
//     if (temp != NULL)
//     {
//         p = temp;
//     }
//     res = SearchBTree(p,10);
//     if (res != NULL)
//     {
//         printf("Result is %d:\n",res->tag);
//         BTNodePtr temp = res->pt;
//         for (int i = 1; i <= temp->keynum; i++)
//             printf("key is %d:",res->pt->K[i]);
//     }
// }