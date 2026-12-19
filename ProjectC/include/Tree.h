//
// Created by liu on 2026/8/4.
//
#include <stdio.h>
#include "Common.h"
#ifndef PROJECTTEST_TREE_H
#define PROJECTTEST_TREE_H


/*******双亲节点表示法******/
typedef struct TreeNode
{
    int data;
    int parent;
}TreeNode,*TreeNodePtr;
/*******孩子表示法********/
/*
 * 第一种采用同构方式进行
 */
/*这里有一个比较难理解的坑，此处只能定义一个指针数组，
*数组的类型是TreeNode1指针,因为再结构体中是没办法定义自身类型的数组，原因是自己嵌套自己，再内部是没办法知道结构体是占用多少空间。
*/
typedef struct TreeNode1
{
    int data;
    struct TreeNode1 *child[MAXSIZE];
}TreeNode1,*TreeNode1Ptr;
/*
 * 第二种采用异构方式进行存储
 */
/*
 *这里需要一个二级指针，需要用一个二级指针指向一个指针数组
 */
typedef struct TreeNode2
{
    int data;
    struct TreeNode2 **child;
    int d;
}TreeNode2,*TreeNode2Ptr;

/*
 * 第三种采用孩子链表表示孩子
 */
/*
 *这里采用链表的策略来表示孩子
 */
typedef struct TreeNode3
{
    int data;
    struct TreeNode3 *child;
}TreeNode3,*TreeNode3Ptr;

/*
 * 第三种采用孩子链表表示孩子
 */
/*
 *这里采用链表的策略来表示孩子
 */
typedef struct TreeNode4
{
    int parent;
    int data;
    struct TreeNode4 *child;
}TreeNode4,*TreeNode4Ptr;
typedef struct AllNode
{
    TreeNode4 Node[MAXSIZE];
    int len;
}AllNode;
#endif //PROJECTTEST_TREE_H
