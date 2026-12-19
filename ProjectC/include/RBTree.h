//
// Created by liutongling on 2026/11/27.
//

#ifndef PROJECTTEST_RBTREE_H
#define PROJECTTEST_RBTREE_H
// 节点定义
typedef enum
{
    RED,
    BLACK
}Color;
typedef struct RBNode
{
    int data;
    Color color;
    struct RBNode *left, *right, *parent;
}RBNode,*RBNodePtr;
#endif //PROJECTTEST_RBTREE_H