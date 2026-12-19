//
// Created by liutongling on 2026/11/30.
//

#ifndef PROJECTTEST_AVLTREE_H
#define PROJECTTEST_AVLTREE_H
typedef struct AVLTreeNode
{
    int key;
    int height;
    int balance;
    struct AVLTreeNode *left;
    struct AVLTreeNode *right;
}AVLTreeNode,*AVLTreeNodePtr;

int hei(AVLTreeNodePtr left, AVLTreeNodePtr right);
int bla(AVLTreeNodePtr left, AVLTreeNodePtr right);
AVLTreeNodePtr leftRotate(AVLTreeNodePtr node);
AVLTreeNodePtr rightRotate(AVLTreeNodePtr node);
AVLTreeNodePtr Insert_AVL(AVLTreeNodePtr node, int key);
#endif //PROJECTTEST_AVLTREE_H