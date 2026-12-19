//
// Created by liutongling on 2026/11/30.
//

#include <stdio.h>
#include <stdlib.h>
#include "Common.h"
#include "AVLTree.h"
/*
 *实现二叉树的旋转操作
 */

int hei(AVLTreeNodePtr left, AVLTreeNodePtr right)
{
    int leftHeight = left==NULL?0:left->height;
    int rightHeight = right==NULL?0:right->height;
    return leftHeight>rightHeight?leftHeight:rightHeight;
}
int bla(AVLTreeNodePtr left, AVLTreeNodePtr right)
{
    int l = left==NULL?0:left->height;
    int r = right==NULL?0:right->height;
    return l - r;
}
AVLTreeNodePtr leftRotate(AVLTreeNodePtr node)
{
    //进行左旋，也就是按照当前节点的根进行逆时针进行旋转
    AVLTreeNodePtr root = node->right;
    node->right = root->left;
    root->left = node;
    // 完成左旋转之后，然后计算顶点的值

    //计算node点的高度，以及平衡因子

    node->height = hei(node->left,node->right)+1;
    node->balance = bla(node->left,node->right);
    //*计算root的高度，以及平衡因子
    root->height = hei(root->left,root->right)+1;
    root->balance = bla(root->left,root->right);
    return root;
}

AVLTreeNodePtr rightRotate(AVLTreeNodePtr node)
{
    //进行右旋，也就是按照当前节点的根进行顺时针进行旋转
    AVLTreeNodePtr root = node->left;
    node->left = root->right;
    root->right = node;
    // 完成左旋转之后，然后计算顶点的值

    //计算node点的高度，以及平衡因子

    node->height = hei(node->left, node->right)+1;
    node->balance = bla(node->left, node->right);
    //*计算root的高度，以及平衡因子
    root->height = hei(root->left,root->right)+1;
    root->balance = bla(root->left,root->right);
    return root;
}


AVLTreeNodePtr Insert_AVL(AVLTreeNodePtr node, int key)
{
    if (node == NULL)
    {
        AVLTreeNodePtr newNode = (AVLTreeNodePtr)malloc(sizeof(AVLTreeNode));
        newNode->key = key;
        newNode->left = NULL;
        newNode->right = NULL;
        newNode->balance = 0;
        newNode->height = 1;
        node=newNode;
        return node;
    }

    if (key < node->key)
    {
        node->left = Insert_AVL(node->left, key);
    }else if (key > node->key )
    {
        node->right = Insert_AVL(node->right, key);
    }else
    {
        return node; //当插入的节点存在直接返回节点
    }
    //对node节点的高度和平衡因子进行更新
    node->height = hei(node->left,node->right)+1;
    node->balance = bla(node->left,node->right);
    // 开始判断旋转方向了，总共分为四种旋转方向
    if (node->balance > 1 && node->left->balance ==1)
    {
        return rightRotate(node);
    }else if (node->balance < -1 && node->right->balance == -1)
    {
        return leftRotate(node);
    }else if (node->balance > 1 && node->left->balance == -1)
    {
        AVLTreeNodePtr node1 = leftRotate(node->left);
        node->left = node1;
        return rightRotate(node);
    }else if (node->balance < -1 && node->right->balance == 1)
    {
        AVLTreeNodePtr node2 = rightRotate(node->right);
        node->right = node2;
        return leftRotate(node);
    }
    return node;
}
int TestAVLTree()
{

    AVLTreeNodePtr root = NULL;
    for (int i=1;i<=4;i++)
    {
        root = Insert_AVL(root, i);
    }

}