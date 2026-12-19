//
// Created by liutongling on 2026/8/10.
//

#ifndef PROJECTTEST_SORTTREE_H
#define PROJECTTEST_SORTTREE_H
#include "Common.h"
#include "Tree.h"
#include "BinTree.h"
BitNodePtr SearchBST(BitNodePtr root,int idx);
//非递归查找
BitNodePtr SearchBSTSort(BitNodePtr root,int idx);
void InsertBST(BitNodePtr *root,int e);


BitNodePtr SearchRightNode(BitNodePtr root);
BitNodePtr DeleteBST(BitNodePtr root ,int e);
BitNodePtr DeleteBSTOther(BitNodePtr root ,int e);
#endif //PROJECTTEST_SORTTREE_H