//
// Created by liu on 2026/8/6.
//
#include <stdlib.h>

#include "Common.h"
#include "Tree.h"
#include "BinTree.h"
// 二叉树转成森林
/*******************************/
BitNodePtr TwoToForest(BitNodePtr root)
{
    int len = 0;
    BitNodePtr temp = root;
    while (temp!=NULL)
    {
        len ++;
        temp = temp->right;
    }
    BitNodePtr newNode = (BitNodePtr)malloc(len*sizeof(BitNode));

}


/*******************************/
//森林转成二叉树