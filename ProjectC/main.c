
#include <stdio.h>
#include "Test.h"
#include "LineTable.h"
#include "MergeLine.h"
#include "Stack.h"
#include "StackList.h"
#include <stdio.h>
#include <stdlib.h>
#include "QueueList.h"
#include "QueueLink.h"
#include <string.h>
#include "Table.h"
#include <stdio.h>
#include <stdio.h>
#include "PatternStr.h"
#include <stdio.h>
#include <string.h>

#include "AVLTree.h"
#include "BinTree.h"
#include "Huffman.h"
#include "Prim.h"
#include "Kruskal.h"
#include "Dijkstra.h"
#include "InsertSort.h"

//#include "RBTree.h"

#ifndef RBTREE_H
#define RBTREE_H

#include <stdio.h>
#include <stdlib.h>
#include "SelectSort.h"
#include "HeapSort.h"
/* 节点颜色 */
typedef enum {
    RED,
    BLACK
} Color;

/* 红黑树节点 */
typedef struct RBNode {
    int key;
    Color color;
    struct RBNode *parent;
    struct RBNode *left;
    struct RBNode *right;
} RBNode;

/* 红黑树 */
typedef struct {
    RBNode *root;
    RBNode *nil;   // 哨兵节点，统一表示空节点
} RBTree;

/* 初始化和销毁 */
int RBTree_Init(RBTree *tree);
void RBTree_Destroy(RBTree *tree);

/* 查找 */
RBNode *RBTree_Search(RBTree *tree, int key);

/* 插入 */
void RBTree_Insert(RBTree *tree, int key);
void RBTree_InsertFixup(RBTree *tree, RBNode *z);

/* 删除 */
void RBTree_Delete(RBTree *tree, int key);
void RBTree_DeleteFixup(RBTree *tree, RBNode *x);

/* 旋转 */
void RBTree_LeftRotate(RBTree *tree, RBNode *x);
void RBTree_RightRotate(RBTree *tree, RBNode *y);

/* 辅助操作 */
RBNode *RBTree_Minimum(RBTree *tree, RBNode *node);
void RBTree_Transplant(RBTree *tree, RBNode *u, RBNode *v);

/* 遍历和输出 */
void RBTree_InOrder(RBTree *tree, RBNode *node);
void RBTree_Print(RBTree *tree);

#endif

/* ==================== 初始化 ==================== */

int RBTree_Init(RBTree *tree)
{
    tree->nil = (RBNode *)malloc(sizeof(RBNode));

    if (tree->nil == NULL)
        return 0;

    tree->nil->color = BLACK;
    tree->nil->left = tree->nil;
    tree->nil->right = tree->nil;
    tree->nil->parent = tree->nil;

    tree->root = tree->nil;

    return 1;
}

/* ==================== 左旋 ==================== */

void RBTree_LeftRotate(RBTree *tree, RBNode *x)
{
    RBNode *y = x->right;

    x->right = y->left;

    if (y->left != tree->nil)
        y->left->parent = x;

    y->parent = x->parent;

    if (x->parent == tree->nil)
        tree->root = y;
    else if (x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;

    y->left = x;
    x->parent = y;
}

/* ==================== 右旋 ==================== */

void RBTree_RightRotate(RBTree *tree, RBNode *y)
{
    RBNode *x = y->left;

    y->left = x->right;

    if (x->right != tree->nil)
        x->right->parent = y;

    x->parent = y->parent;

    if (y->parent == tree->nil)
        tree->root = x;
    else if (y == y->parent->left)
        y->parent->left = x;
    else
        y->parent->right = x;

    x->right = y;
    y->parent = x;
}

/* ==================== 查找 ==================== */

RBNode *RBTree_Search(RBTree *tree, int key)
{
    RBNode *p = tree->root;

    while (p != tree->nil && p->key != key) {
        if (key < p->key)
            p = p->left;
        else
            p = p->right;
    }

    return p;
}

/* ==================== 插入 ==================== */

void RBTree_Insert(RBTree *tree, int key)
{
    RBNode *z = (RBNode *)malloc(sizeof(RBNode));

    if (z == NULL)
        return;

    z->key = key;
    z->color = RED;
    z->left = tree->nil;
    z->right = tree->nil;

    RBNode *y = tree->nil;
    RBNode *x = tree->root;

    /* 查找插入位置 */
    while (x != tree->nil) {
        y = x;

        if (key < x->key)
            x = x->left;
        else if (key > x->key)
            x = x->right;
        else {
            free(z);
            return;  // 不允许重复关键字
        }
    }

    z->parent = y;

    if (y == tree->nil)
        tree->root = z;
    else if (key < y->key)
        y->left = z;
    else
        y->right = z;

    RBTree_InsertFixup(tree, z);
}

/* ==================== 插入调整 ==================== */

void RBTree_InsertFixup(RBTree *tree, RBNode *z)
{
    RBNode *y;

    while (z->parent->color == RED) {

        if (z->parent == z->parent->parent->left) {

            y = z->parent->parent->right; // 叔叔节点

            /* 情况1：叔叔为红色 */
            if (y->color == RED) {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;

                z = z->parent->parent;
            }
            else {
                /* 情况2：叔叔黑色，当前节点为右孩子 */
                if (z == z->parent->right) {
                    z = z->parent;
                    RBTree_LeftRotate(tree, z);
                }

                /* 情况3：叔叔黑色，当前节点为左孩子 */
                z->parent->color = BLACK;
                z->parent->parent->color = RED;

                RBTree_RightRotate(tree, z->parent->parent);
            }
        }
        else {

            y = z->parent->parent->left;

            /* 情况1：叔叔为红色 */
            if (y->color == RED) {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;

                z = z->parent->parent;
            }
            else {
                /* 情况2：当前节点为左孩子 */
                if (z == z->parent->left) {
                    z = z->parent;
                    RBTree_RightRotate(tree, z);
                }

                /* 情况3：当前节点为右孩子 */
                z->parent->color = BLACK;
                z->parent->parent->color = RED;

                RBTree_LeftRotate(tree, z->parent->parent);
            }
        }
    }

    tree->root->color = BLACK;
}

/* ==================== 查找最小节点 ==================== */

RBNode *RBTree_Minimum(RBTree *tree, RBNode *node)
{
    while (node->left != tree->nil)
        node = node->left;

    return node;
}

/* ==================== 节点替换 ==================== */

void RBTree_Transplant(RBTree *tree, RBNode *u, RBNode *v)
{
    if (u->parent == tree->nil)
        tree->root = v;
    else if (u == u->parent->left)
        u->parent->left = v;
    else
        u->parent->right = v;

    v->parent = u->parent;
}

/* ==================== 删除 ==================== */

void RBTree_Delete(RBTree *tree, int key)
{
    RBNode *z = RBTree_Search(tree, key);

    if (z == tree->nil)
        return;

    RBNode *y = z;
    RBNode *x;

    Color originalColor = y->color;

    /* 情况1：没有左孩子 */
    if (z->left == tree->nil) {
        x = z->right;
        RBTree_Transplant(tree, z, z->right);
    }

    /* 情况2：没有右孩子 */
    else if (z->right == tree->nil) {
        x = z->left;
        RBTree_Transplant(tree, z, z->left);
    }

    /* 情况3：左右孩子均存在 */
    else {
        y = RBTree_Minimum(tree, z->right);

        originalColor = y->color;
        x = y->right;

        if (y->parent == z) {
            x->parent = y;
        }
        else {
            RBTree_Transplant(tree, y, y->right);

            y->right = z->right;
            y->right->parent = y;
        }

        RBTree_Transplant(tree, z, y);

        y->left = z->left;
        y->left->parent = y;

        y->color = z->color;
    }

    free(z);

    /* 删除的是黑色节点，需要进行调整 */
    if (originalColor == BLACK)
        RBTree_DeleteFixup(tree, x);
}

/* ==================== 删除调整 ==================== */

void RBTree_DeleteFixup(RBTree *tree, RBNode *x)
{
    RBNode *w;

    while (x != tree->root && x->color == BLACK) {

        if (x == x->parent->left) {

            w = x->parent->right;

            /* 情况1：兄弟节点为红色 */
            if (w->color == RED) {
                w->color = BLACK;
                x->parent->color = RED;

                RBTree_LeftRotate(tree, x->parent);

                w = x->parent->right;
            }

            /* 情况2：兄弟节点为黑色，两个孩子均为黑色 */
            if (w->left->color == BLACK &&
                w->right->color == BLACK) {

                w->color = RED;
                x = x->parent;
            }
            else {

                /* 情况3：兄弟黑色，左红右黑 */
                if (w->right->color == BLACK) {
                    w->left->color = BLACK;
                    w->color = RED;

                    RBTree_RightRotate(tree, w);

                    w = x->parent->right;
                }

                /* 情况4：兄弟黑色，右孩子为红色 */
                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->right->color = BLACK;

                RBTree_LeftRotate(tree, x->parent);

                x = tree->root;
            }
        }
        else {

            w = x->parent->left;

            /* 情况1：兄弟节点为红色 */
            if (w->color == RED) {
                w->color = BLACK;
                x->parent->color = RED;

                RBTree_RightRotate(tree, x->parent);

                w = x->parent->left;
            }

            /* 情况2：兄弟节点为黑色，两个孩子均为黑色 */
            if (w->right->color == BLACK &&
                w->left->color == BLACK) {

                w->color = RED;
                x = x->parent;
            }
            else {

                /* 情况3：兄弟黑色，右红左黑 */
                if (w->left->color == BLACK) {
                    w->right->color = BLACK;
                    w->color = RED;

                    RBTree_LeftRotate(tree, w);

                    w = x->parent->left;
                }

                /* 情况4：兄弟黑色，左孩子为红色 */
                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->left->color = BLACK;

                RBTree_RightRotate(tree, x->parent);

                x = tree->root;
            }
        }
    }

    x->color = BLACK;
}

/* ==================== 中序遍历 ==================== */

void RBTree_InOrder(RBTree *tree, RBNode *node)
{
    if (node == tree->nil)
        return;

    RBTree_InOrder(tree, node->left);

    printf("%d(%s) ",
           node->key,
           node->color == RED ? "R" : "B");

    RBTree_InOrder(tree, node->right);
}

/* ==================== 输出红黑树 ==================== */

void RBTree_Print(RBTree *tree)
{
    printf("中序遍历：");
    RBTree_InOrder(tree, tree->root);
    printf("\n");
}

/* ==================== 销毁红黑树 ==================== */

static void RBTree_FreeNodes(RBTree *tree, RBNode *node)
{
    if (node == tree->nil)
        return;

    RBTree_FreeNodes(tree, node->left);
    RBTree_FreeNodes(tree, node->right);

    free(node);
}

void RBTree_Destroy(RBTree *tree)
{
    if (tree->nil == NULL)
        return;

    RBTree_FreeNodes(tree, tree->root);

    free(tree->nil);

    tree->nil = NULL;
    tree->root = NULL;
}

/* ==================== 测试主函数 ==================== */

// int main(void)
// {
//     RBTree tree;
//
//     if (!RBTree_Init(&tree)) {
//         printf("红黑树初始化失败！\n");
//         return 1;
//     }
//
//     int data[] = {10, 20, 30, 15, 25, 5, 1, 8, 12, 18};
//
//     int n = sizeof(data) / sizeof(data[0]);
//
//     printf("开始插入节点：\n");
//
//     for (int i = 0; i < n; i++) {
//         RBTree_Insert(&tree, data[i]);
//         printf("插入 %d：", data[i]);
//         RBTree_Print(&tree);
//     }
//
//     printf("\n删除节点 20：\n");
//     RBTree_Delete(&tree, 20);
//     RBTree_Print(&tree);
//
//     printf("\n删除节点 10：\n");
//     RBTree_Delete(&tree, 10);
//     RBTree_Print(&tree);
//
//     printf("\n删除节点 5：\n");
//     RBTree_Delete(&tree, 5);
//     RBTree_Print(&tree);
//
//     RBTree_Destroy(&tree);
//
//     return 0;
// }

int main()
{
    TestHeapSort();
}