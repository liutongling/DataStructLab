//
// Created by liutongling on 2026/11/27.
//
#include "RBTree.h"

#include <stdio.h>
#include <stdlib.h>
static RBNode chil = {0,BLACK,NULL,NULL,NULL};
static RBNodePtr childs=&chil;

RBNodePtr Create_RBNode(int data)
{
    RBNodePtr node = (RBNodePtr)malloc(sizeof(struct RBNode));
    if (!node)
    {
        printf("malloc failed\n");
    }
    node->data = data;
    node->left = childs;
    node->right = childs;
    node->parent = NULL;
    node->color = RED;
    return node;
}
RBNodePtr Find_UncleRBNode(RBNodePtr node)
{
    RBNodePtr parent = node->parent;
    if (parent->left==node)
    {
        return parent->right;
    }
    if (parent->right==node)
    {
        return parent->left;
    }
}
RBNodePtr Find_AncestorRBNode(RBNodePtr node)
{
    RBNodePtr parent = node->parent;
    if (parent==NULL)
        return NULL;
    return parent->parent;
}
RBNodePtr Right_Opt(RBNodePtr ancestor)
{
    RBNodePtr lchild = ancestor->left;
    ancestor->left = lchild->right;
    lchild->right = ancestor;
    //变色处理
    lchild->color = BLACK;
    ancestor->color = RED;
    return lchild;
}

RBNodePtr Left_Opt(RBNodePtr ancestor)
{
    RBNodePtr rchild = ancestor->right;
    ancestor->right = rchild->left;
    rchild->left = ancestor;
    //变色处理
    ancestor->color = RED;
    rchild->color = BLACK;
    return rchild;
}
RBNodePtr Insert_DFS(RBNodePtr root, RBNodePtr node)
{
    if (root->left == NULL&&root->data>node->data)
    {
        node->parent = root;
        root->left = node;
        return node;
    }
    if (root->right == NULL&&root->data<node->data)
    {
        node->parent = root;
        root->right = node;
        return node;
    }
    RBNodePtr temp = NULL;
    if (node->data < root->data)
        temp = Insert_DFS(root->left, node);
    else if (node->data > root->data)
        temp = Insert_DFS(root->right, node);
    return temp;
}
RBNodePtr Insert_RBTree(RBNodePtr *node,int key)
{
    //创建节点
    RBNodePtr new_node = Create_RBNode(key);
    if (node == NULL) //第一种情况，根节点为空时。
    {
        new_node->color = BLACK;
        return new_node;
    }
    RBNodePtr JudgeNode = Insert_DFS(node,new_node);
    //如果红黑树不为空，则按照递归的形式进行插入
    //第二种情况①如果插入之后并不破坏红黑树的性质直接结束
    if (JudgeNode->parent->color == BLACK)
    {
        return node;
    }
    //则出现第二种情况②，其中包含三种情况
    RBNodePtr parent = JudgeNode->parent;
    RBNodePtr Uncle = Find_UncleRBNode(JudgeNode);
    RBNodePtr Ancestor = Find_AncestorRBNode(JudgeNode);
    if (parent->color == RED&&Uncle->color == RED)
    {

    }else if (parent->color==RED&&Uncle->color==BLACK&&parent->left==JudgeNode&&Ancestor->left==parent)//LL类型
    {

    }else if (parent->color==RED&&Uncle->color==BLACK&&parent->right==JudgeNode&&Ancestor->right==parent)//RR类型
    {

    }else if (parent->color==RED&&Uncle->color==BLACK&&parent->left==JudgeNode&&Ancestor->right==parent)//LR类型
    {

    }else if (parent->color==RED&&Uncle->color==BLACK&&parent->right==JudgeNode&&Ancestor->left==parent)//RL类型
    {

    }

}