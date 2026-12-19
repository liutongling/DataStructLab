//
// Created by liutongling on 2026/11/15.
//
#include "Common.h"
#ifndef PROJECTTEST_MAP_H
#define PROJECTTEST_MAP_H
typedef struct Graph
{
    int vexs[MAXSIZE];
    int arcs[MAXSIZE][MAXSIZE];
    int vexnum,arcnum;
}AMGraph,*AMGraphPtr;
/*************************/
/*
 *邻接表的定义
 */
typedef struct ArcNode
{
    int adjvex;//当前顶点信息（索引）；
    int weight; //权重
    struct ArcNode *nextarc;
    //otherInfo info;
}ArcNode,*ArcNodePtr;
typedef struct VNode
{
    int idx;//当前顶点数据域
    ArcNodePtr next;
}VNode;
typedef struct ALGraph
{
    VNode vexs[MAXSIZE];
    int vexnum,arcnum; //记录顶点和边数目；
}ALGraph,*ALGraphPtr;
/*************************/
#endif //PROJECTTEST_MAP_H