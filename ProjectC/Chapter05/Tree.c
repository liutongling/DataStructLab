
//
// Created by liu on 2026/8/4.
//
#include "Tree.h"

#include <stdlib.h>

#include "Common.h"
/*
 * 书的存储方式实现
 */
/***************双亲表示法****************/
/*
 *双亲表示法思路，之前的讲解是有相关思路
 **/
TreeNodePtr createTree()
{
    TreeNodePtr arr = (TreeNodePtr)malloc(MAXSIZE*sizeof(TreeNode));
    if (arr == NULL)
        return NULL;
    for (int i = 0; i < MAXSIZE; i++)
        arr[i].parent = -1;
    return arr;
}
/***************************************/
/***************孩子表示法****************/
/*
 *双亲表示法思路，之前的讲解是有相关思路
 */
/*
 *孩子表示法第一种同构方式的实现
 *思路：只需要定义出节点，节点指针数组，指向其孩子即可
 */
TreeNode1Ptr createTree1()
{
    TreeNode1Ptr node1 = (TreeNode1Ptr)malloc(sizeof(TreeNode1));
    if (node1 == NULL)
        return NULL;
    for (int i = 0; i < MAXSIZE; i++)
    {
        node1->child[i] = NULL;
    }
    return node1;
}
/*
 *孩子表示法第一种同构方式的实现
 *思路：只需要定义出节点，节点指针数组，指向其孩子即可
 */
TreeNode2Ptr createTree2(int child)
{
    TreeNode2Ptr node2 = (TreeNode2Ptr)malloc(sizeof(TreeNode2));
    if (node2 == NULL)
        return NULL;
    node2->child = (TreeNode2Ptr *)malloc(child*sizeof(TreeNode2Ptr));
    for (int i = 0; i < MAXSIZE; i++)
    {
        node2->child[i] = NULL;
    }
    return node2;
}
/***************************************/


