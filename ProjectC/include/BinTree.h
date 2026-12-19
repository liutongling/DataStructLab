//
// Created by liutongling on 2026/10/15.
//
#include "Common.h"
#ifndef PROJECTTEST_BINTREE_H
#define PROJECTTEST_BINTREE_H
typedef struct BiTNode {
    union {
        int data;
        char c;
    };
    struct BiTNode *left, *right;
    int Ltag,Rtag;

}BitNode, *BitNodePtr;

typedef struct BiTree
{
    int data;
    struct BiTree *lchild, *rchild;
    struct BiTree *priort ,*next;
}BiTree,*BiTreePtr ;

typedef struct BNode
{
    char data;
    struct BNode *lchild,*rchild;
}BNode,*BNodePtr;

BitNodePtr InitTwoTree(int *node, int len,int idx);
void BiTNodeToPre(BitNodePtr node);
void BiTNodeToMin(BitNodePtr node);
void BiTNodeToBlc(BitNodePtr node);
Status SearchToTree(BitNodePtr node, int key);
BitNodePtr InitTwoTreeChar(char *node, int len,int idx);
void InTreading(BitNodePtr node,BitNodePtr *pre);
//该函数直接返回一个空节点，该节点的直接后继就是中序线索二叉树的第一个节点
BitNodePtr InTreadingHead(BitNodePtr node);
//中序二叉树的遍历
void InOrderTraversal(BitNodePtr node) ;

void preThreading(BiTreePtr root,BiTreePtr *pre);
void blcThreading(BiTreePtr root,BiTreePtr *pre);
BiTreePtr CreateBiTreeNode(int data);
void TestPreThreading();

BNodePtr createBTree(char a[],int *d,int len);

#endif //PROJECTTEST_BINTREE_H