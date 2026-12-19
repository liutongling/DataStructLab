//
// Created by liutongling on 2026/10/15.
//
//
// Created by liu on 2026/8/4.
//


#include <stdio.h>
#include <stdlib.h>
#include "BinTree.h"
#include "Common.h"
// 对二叉树进行 先中后序遍历
/*
 *算法说明：给定一个数组，该数组表示一颗二叉树的层序遍历顺序，然后根据该数组创建一颗二叉树
 *node 数组 层序遍历的二叉树数组，不可忽略空节点，空姐点用0表示
 *len  数组长度
 *idx  当前创建的节点的索引
 */
BitNodePtr InitTwoTree(int *node, int len,int idx) {
    // 这里有一个二叉树的属性
    /*
     * lidx = 2*root + 1
     * ridx = 2*root + 2
     *
     */
    if (idx>=len || node[idx] == 0 ) {
        return NULL;
    }
    BitNodePtr nodePtr = (BitNodePtr)malloc(sizeof(BitNode));
    nodePtr->data = node[idx];
    nodePtr->left = NULL;
    nodePtr->right = NULL;
    nodePtr->left = InitTwoTree(node,len,2*idx+1);
    nodePtr->right = InitTwoTree(node,len,2*idx+2);
    return nodePtr;

}
/*
 *算法说明：同InitTwoTree算法类似，该函数是创建字符二叉树
 *node 数组 层序遍历的二叉树数组，不可忽略空节点，空姐点用*表示
 *len  数组长度
 *idx  当前创建的节点的索引
 */
BitNodePtr InitTwoTreeChar(char *node, int len,int idx) {
    // 这里有一个二叉树的属性
    /*
     * lidx = 2*root + 1
     * ridx = 2*root + 2
     *
     */
    if (idx>=len || node[idx] == '*' ) {
        return NULL;
    }
    BitNodePtr nodePtr = (BitNodePtr)malloc(sizeof(BitNode));
    nodePtr->c = node[idx];
    nodePtr->left = NULL;
    nodePtr->right = NULL;
    nodePtr->left = InitTwoTreeChar(node,len,2*idx+1);
    nodePtr->right = InitTwoTreeChar(node,len,2*idx+2);
    return nodePtr;

}


void BiTNodeToPre(BitNodePtr node) {
    if (!node) {
        return ;
    }
    printf("%d ",node->data);
    BiTNodeToPre(node->left);
    BiTNodeToPre(node->right);
}
void BiTNodeToMin(BitNodePtr node) {
    if (!node) {
        return ;
    }
    BiTNodeToMin(node->left);
    printf("%d ",node->data);
    BiTNodeToMin(node->right);
}
void BiTNodeToBlc(BitNodePtr node) {
    if (!node) {
        return ;
    }
    BiTNodeToBlc(node->left);
    BiTNodeToBlc(node->right);
    printf("%d ",node->data);

}

Status SearchToTree(BitNodePtr node, int key) {
    void (*func)(BitNodePtr);
    if (key == 0) {
        func = BiTNodeToPre;
        func(node);
    }
    else if (key == 1) {
        func = BiTNodeToMin;
        func(node);
    }else if (key == 2) {
        func = BiTNodeToBlc;
        func(node);
    }else {
        printf("key is 0,1,2\n");
    }

}




/*
 *
 *通过中序遍历进行线索化
 *
 */
//该算法有一点需要注意，就是需要一个pre节点，因此在调用该函数之前应需要找打中序遍历的第一个节点
//可以定义一个空节点当作中序遍历的第一个节点。根据此思路可以对该算法进行再封装，直接返回遍历的头节点。
void InTreading(BitNodePtr node,BitNodePtr *pre) {
    if (node) {
        InTreading(node->left,pre);
        if (!node->left) {
            node->Ltag = 1;
            node->left = (*pre);
        }else {
            node->Ltag = 0;
        }
        if (!(*pre)->right) {
            (*pre)->Rtag = 1;
            (*pre)->right = node;
        }else {
            (*pre)->Rtag = 0;
        }
        (*pre) = node;
        InTreading(node->right,pre);
    }
}
//该函数直接返回一个空节点，该节点的直接后继就是中序线索二叉树的第一个节点
BitNodePtr InTreadingHead(BitNodePtr node) {
    BitNodePtr t = (BitNodePtr)malloc(sizeof(BitNode));
    BitNodePtr save = t;
    t->right = NULL;
    t->left = NULL;
    BitNodePtr *temp = &t;
    InTreading(node,temp);
    return save;
}

//中序二叉树的遍历
/*
 *函数说明：遍历中序线索二叉树
 *node:为根节点
 *
 */
void InOrderTraversal(BitNodePtr node) {
    if (!node) {
        printf("this node is NULL\n");
        return;
    }
    BitNodePtr temp = node;
    while (temp) {
        printf("%c ",temp->c);
        if (temp->Rtag) {
            temp = temp->right;
        }else {
            //如果右指针有节点则需要进行寻找右节点最左侧节点
            temp = temp->right;
            while (temp->Ltag==0) {
                temp = temp->left;
            }
        }
    }
}
/*
 *函数说明：遍历中序线索二叉树
 *node:为中序线索二叉树头节点
 *
 */
void InOrderTraversal_Head(BitNodePtr node) {
    if (!node) {
        printf("this node is NULL\n");
        return;
    }
    BitNodePtr temp = node;
    while (temp->Ltag==0)
        temp = temp->left;
    while (temp!=node) {
        printf("%c ",temp->c);
        if (temp->Rtag) {
            temp = temp->right;
        }else {
            //如果右指针有节点则需要进行寻找右节点最左侧节点
            temp = temp->right;
            while (temp->Ltag==0) {
                temp = temp->left;
            }
        }
    }
}


// void TestTwoTreeMyself() {
//     int a[7] = {1,2,3,4,0,0,5};
//     char trees[14] = {'a','b','f','t','c','*','g','*','*','d','e','*','*','h'};
//     BitNodePtr Root  = InitTwoTree(a,7,0);
//     BitNodePtr Root2 = InitTwoTreeChar(trees,14,0);
//     //SearchToTree(Root2,1);
//     // 对二叉树进行线索化
//     BitNodePtr head = InTreadingHead(Root2);
//     InOrderTraversal(head->right);
//     system("pause");
// }



/*****************课本上的思路***************/


/*
 * 算法思路：该算法思路完全按照课本（数据结构C语言 附微课 P130）思路实现
 * 不同的地方是课本上InThreading函数采用全局变量pre来实现，该函数的实现
 * 则是使用传参地址来实现。
 * 该函数未测试！
 *
 *
 */
void InOrderThreading(BitNodePtr *head,BitNodePtr root) {
    BitNodePtr save = (BitNodePtr)malloc(sizeof(BitNode));
    head = &save;
    (*head)->Ltag = 0;
    (*head)->Rtag = 1;
    (*head)->right = (*head);
    if (!root) {
        (*head)->left = (*head);
    }else {
        (*head)->left = root;
        InTreading(root,head);
        (*head)->Rtag = 1;
        (*head)->right = save;
        save->right = (*head);
    }
}

void InOrderTraverse_Threading(BitNodePtr T) {
    BitNodePtr p = T->left;//头节点的左指针指向根节点
    while (p!=T) {
        while (p->Ltag==0) {
            p = p->left;
        }
        printf("%c ",p->c);
        while (p->Rtag==1&&p->right!=T) {
            p = p->right;
            printf("%c ",p->c);
        }
        p = p->right;
    }

}
/********************************/
/*************实现前序遍历的线索化和后序遍历的线索化*******************/
/*
 *函数说明：复用指针前序遍历的线索化，
 *参数：node指根节点，pre是指上前驱节点
 */
void preTreading(BitNodePtr node,BitNodePtr *pre)
{
    if (node)
    {
        if (!node->left)
        {
            node->Ltag = 1;
            node->left = (*pre);
        }else
        {
            node->Ltag = 0;
        }
        if (!(*pre)->right)
        {
            (*pre)->Rtag = 1;
            (*pre)->right = node;
        }else
        {
            (*pre)->Rtag = 0;
        }
        (*pre) = node;
        preTreading(node->left,pre);
        preTreading(node->right,pre);

    }
}
void blcTreading(BitNodePtr node,BitNodePtr *pre)
{
    if (node)
    {
        blcTreading(node->left,pre);
        blcTreading(node->right,pre);
        if (!node->left)
        {
            node->Ltag = 1;
            node->left = (*pre);
        }else
        {
            node->Ltag = 0;
        }
        if (!(*pre)->right)
        {
            (*pre)->Rtag = 1;
            (*pre)->right = node;
        }else
        {
            (*pre)->Rtag = 0;
        }
        (*pre) = node;
    }
}
/********************************/
/*
 * 四个指针的前序线索化
 */

void preThreading(BiTreePtr root,BiTreePtr *pre)
{
    if (!root)
        return ;
    if (*pre)
    {
        (*pre)->next = root;
        root->priort = *pre;
        *pre = root;
    }
    preThreading(root->lchild,pre);
    preThreading(root->rchild,pre);

}
void minThreading(BiTreePtr root,BiTreePtr *pre)
{
    if (!root)
        return ;
    minThreading(root->lchild,pre);
    if (*pre)
    {
        root->priort = *pre;
        (*pre)->next = root;
        (*pre) = root;
    }
    minThreading(root->rchild,pre);
}
void blcThreading(BiTreePtr root,BiTreePtr *pre)
{
    if (!root)
        return ;
    blcThreading(root->lchild,pre);
    blcThreading(root->rchild,pre);
    if (*pre)
    {
        (*pre)->next = root;
        root->priort = *pre;
        *pre = root;
    }
}
BiTreePtr CreateBiTreeNode(int data)
{
    BiTreePtr pre = (BiTreePtr)malloc(sizeof(BiTree));
    if (!pre)
        return NULL;
    pre->data = data;
    pre->lchild = NULL;
    pre->rchild = NULL;
    pre->priort = NULL;
    pre->next = NULL;
    return pre;
}
void TestPreThreading()
{
    printf("preThreading\n");
    BiTreePtr root = CreateBiTreeNode(1);
    BiTreePtr node1 = CreateBiTreeNode(2);
    BiTreePtr node2 = CreateBiTreeNode(3);
    BiTreePtr node3 = CreateBiTreeNode(4);
    BiTreePtr node4 = CreateBiTreeNode(5);
    root->lchild = node1;
    root->rchild = node2;
    node1->lchild = node3;
    node1->rchild = node4;
    BiTreePtr temp = CreateBiTreeNode(6);
    BiTreePtr temp1 = temp;
    BiTreePtr *pre = &temp;
    preThreading(root,pre);
    //blcThreading(root,pre);
    temp = root;
    while (temp)
    {
        printf("%d ",temp->data);
        temp = temp->next;
    }
    printf("*");
}

void TestBlcThreading()
{
    printf("preThreading\n");
    BiTreePtr root = CreateBiTreeNode(1);
    BiTreePtr node1 = CreateBiTreeNode(2);
    BiTreePtr node2 = CreateBiTreeNode(3);
    BiTreePtr node3 = CreateBiTreeNode(4);
    BiTreePtr node4 = CreateBiTreeNode(5);
    root->lchild = node1;
    root->rchild = node2;
    node1->lchild = node3;
    node1->rchild = node4;
    BiTreePtr temp = CreateBiTreeNode(6);

    BiTreePtr *pre = &temp;
    //preThreading(root,pre);
    blcThreading(root,pre);
    BiTreePtr temp1 = temp->next;
    temp = root;
    while (temp1)
    {
        printf("%d ",temp1->data);
        temp1 = temp1->next;
    }
    printf("*");
}
/********************************/

/********************************/
/*
 *基本算法实现
 */

/*
 *根据一种遍历序列实现二叉树的创建
 */
BNodePtr createBTree(char a[],int *d,int len)
{
    if (*d>len || a[*d]=='#')
        return NULL;
    BNodePtr p = (BNodePtr)malloc(sizeof(BNode));
    p->data = a[*d];
    *d+=1;
    p->lchild = createBTree(a,d,len);
    *d+=1;
    p->rchild = createBTree(a,d,len);
    return p;
}
/*
 *根据扩展后序遍历序列构建一棵二叉树的实现，在Projectpy中实现。
 */
/********************************/