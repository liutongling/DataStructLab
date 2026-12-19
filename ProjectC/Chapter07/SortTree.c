//
// Created by liutongling on 2026/8/10.
//
#include <stdlib.h>

#include "Common.h"
#include "Tree.h"
#include "BinTree.h"
/**************************************/
/*
 *
 *该文件实现二叉排序相关的操作
 *说明：二叉排序树，节点定义在Tree.h
 */
/**************************************/

//递归查找
BitNodePtr SearchBST(BitNodePtr root,int idx)
{
    if(root == NULL)
    {
        printf("Empty Tree or no find!\n");
        return NULL;
    }
    if (root->data == idx)
    {
        return root;
    }else if (root->data > idx)
    {
        return SearchBST(root->left,idx);
    }
    else
    {
        return SearchBST(root->right,idx);
    }

}


//非递归查找
BitNodePtr SearchBSTSort(BitNodePtr root,int idx)
{
    if(root == NULL)
    {
        printf("Empty Tree\n");
        return NULL;
    }
    while( root != NULL && root->data != idx)
    {
        if(root->data > idx)
        {
            root = root->left;
        }else if (root->data < idx)
        {
            root = root->right;
        }
    }
    return root ==NULL?NULL:root;
}


//二叉排序树的插入操作
/*
 *算法说明：二叉排序树的插入操作，该函数不能插入有重复值的节点
 *root 是节点指针的指针，需要进行指针的值的修改，所以要传指针的指针
 *e 待插入节点的值
 */
void InsertBST(BitNodePtr *root,int e)
{
    if (*root == NULL)
    {
        BitNodePtr node = (BitNodePtr)malloc(sizeof(BitNode));
        node->data = e;
        node->left = NULL;
        node->right = NULL;
        *root = node;
        return;
    }else if ((*root)->data > e)
    {
        InsertBST(&((*root)->left),e);
    }else if ((*root)->data < e)
    {
        InsertBST(&((*root)->right),e);
    }

}


//二叉树的删除
/*
 *第一种情况的节点删除，第一种情况节点删除规则
 *假设删除节点是p,p节点的双亲是f
 *算法规则：删除p节点，p节点的左子树当作f节点左子树，p节点右子树当作p节点左子树的最右侧节点的右子树
 */
BitNodePtr SearchRightNode(BitNodePtr root)
{
    while(root->right != NULL)
        root = root->right;
    return root;
}


/**
 *
 * @param root
 * @param e
 */
BitNodePtr DeleteBST(BitNodePtr root ,int e)
{
    if (root == NULL)
    {
        printf("Empty Tree\n");
        return NULL;
    }


    //p是待删除的节点，f是p的父节点
    BitNodePtr f = (BitNodePtr)malloc(sizeof(BitNode));
    BitNodePtr newRoot = f;
    f->left = root;
    BitNodePtr p = root;
    //找删除的节点
    while (p->data !=e)
    {
        f = p;
        if (p->data > e)
        {
            p = p->left;
        }else if (p->data < e)
        {
            p = p->right;
        }
    }
    //此时需要分三种情况
    if (p->left == NULL&&p->right == NULL)
    {
        if (f->right == p)
        {
            f->right = NULL;
        }else
        {
            f->left = NULL;
        }
        free(p);
        return newRoot->left;
    }else if (p->left != NULL&&p->right != NULL)
    {
        BitNodePtr rightNode = SearchRightNode(p->left);
        //需要进行分组讨论，待删除的p节点是f双亲的左孩子还是右孩子
        if (f->left == p)
        {
            f->left = p->left;
            rightNode->right = p->right;
        }else
        {
            f->right = p->left;
            rightNode->right = p->right;
        }
        free(p);
        p = NULL;
        return newRoot->left;

    }else
    {
        //需要进行分组讨论，待删除的p节点是f双亲的左孩子还是右孩子
        if (f->right == p)
        {
            f->right = p->left==NULL?p->right:p->left;
        }else
        {
            f->left = p->left==NULL?p->right:p->left;
        }
        free(p);
        p = NULL;
        return newRoot->left;
    }



}
/*
 *第一种情况的节点删除，第一种情况节点删除规则
 *假设删除节点是p,p节点的双亲是f
 *算法规则：删除p节点，用p节点的左子树最右节点（假设为节点s）替换p节点，然后讲最右节点s的左子树变为s节点父节点的右子树
 */

BitNodePtr SearchRightNodeOther(BitNodePtr root)
{
    BitNodePtr parent = NULL;
    while(root->right != NULL)
    {
        parent = root;
        root = root->right;
    }
    parent->right = root->left;
    root->left = NULL;
    root->right = NULL;
    return root;
}

BitNodePtr DeleteBSTOther(BitNodePtr root ,int e)
{
    if (root == NULL)
    {
        printf("Empty Tree\n");
        return NULL;
    }
    //p是待删除的节点，f是p的父节点
    BitNodePtr f = (BitNodePtr)malloc(sizeof(BitNode));
    BitNodePtr newRoot = f;
    f->left = root;
    BitNodePtr p = root;



    while (p->data !=e)
    {
        f = p;
        if (p->data > e)
        {
            p = p->left;
        }else if (p->data < e)
        {
            p = p->right;
        }
    }
    //此时需要分三种情况
    if (p->left == NULL&&p->right == NULL)
    {

        if (f->right == p)
        {
            f->right = NULL;
        }else
        {
            f->left = NULL;
        }
        free(p);
        return newRoot->left;
    }else if (p->left != NULL&&p->right != NULL)
    {
        BitNodePtr rightNode = SearchRightNodeOther(p->left);
        p->data = rightNode->data;
        free(rightNode);
        rightNode = NULL;
        return newRoot->left;

    }else
    {
        if (f->right == p)
        {
            f->right = p->left==NULL?p->right:p->left;
        }else
        {
            f->left = p->left==NULL?p->right:p->left;
        }
        free(p);
        return newRoot->left;
    }

}
