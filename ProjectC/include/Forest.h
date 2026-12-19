//
// Created by liu on 2026/8/6.
//

#ifndef PROJECTTEST_FOREST_H
#define PROJECTTEST_FOREST_H

//孩子表示法的定义

//根据教材的上的说明这里其实将指针定义一个指针数组，数组长度为节点的度 或树的度
typedef struct ForNode {
    union {
        int data;
        char c;
    };
    struct ForNode *next;
};


//孩子兄弟表示法的节点
typedef struct CSNode {
    union {
        int data;
        char c;
    };
    struct CSNode *firstNode, *nextBro;
};



#endif //PROJECTTEST_FOREST_H
