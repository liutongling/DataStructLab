//
// Created by liutongling on 2026/11/18.
//
#include <stdio.h>

#include "Common.h"
#include "Map.h"
#include "Prim.h"

int S[MAXSIZE];
int Path[MAXSIZE];
int D[MAXSIZE];
void initArr()
{
    for (int i = 0; i < MAXSIZE; i++)
    {
        S[i] = False; //表示当前节点没有
        Path[i] = -1; //-1 表示当前节点不可达
        D[i] = MAXNUM; //表示节点不可达
    }
}
/*
 *Dijkstra算法按照教材思路实现：算法实现的前提使用AMGraph(邻接矩阵描述图)，节点直接使用数字表示（数字就是节点，节点也是索引）
 *定义三个辅助数组，分别S、Path和D数组，分别的作用是节点是否已经找到最短路径、路径（最近的路径，是指源点到达当前i的前驱节点 Path[i]就是当前i节点的前驱节点）和当前最短路径的值
 *
 */
void ShortestPath_DIJ(AMGraphPtr G,int v0)
{
    initArr();
    //设置v0当前节点是可以达到的,并开始对算法进行初始化

    for (int i=0;i<G->vexnum;i++)
    {
        if (G->arcs[v0][i]!=0)// 邻接矩阵不可达用0表示
        {
            D[i] = G->arcs[v0][i];
            Path[i] = v0;
        }
    }
    S[v0] = True;
    D[v0] = 0; //D数组的作用是记录从原点到其余顶点的距离，源点距离源点是0
    for (int i=1;i<G->vexnum;i++)//生成一个有向树，需要n-1边，所以循环n-1次
    {
        //从D[i]找到最小值，然后将该节点添加到最短路径中
        int shortPath = MAXNUM;
        int idx = 0;
        for (int j=0;j<G->vexnum;j++)
        {
            if (S[j]!=True && D[j]<shortPath)
            {
                shortPath = D[j];
                idx = j;
            }
        }
        printf("%d ---- %d ________%d\n",Path[idx],idx,D[idx]); //找到了当前最短的点 idx,以及对应的边
        S[idx] = True;
        //当把idx节点，添加到最短路径树中，看是否能更新
        for (int j=0;j<G->vexnum;j++)
        {
            if (S[j] != True && (D[idx] + G->arcs[idx][j] < D[j]))
            // 当前idx 能到哪些节点，当前节点j到源点v0的路径长度就是D[idx]+G.arcs[idx][j],如果比原来小，就对其进行更新。
            {
                D[j] = D[idx]+G->arcs[idx][j];
                Path[j] = idx;
            }
        }

    }
}
void TestDijkstra()
{
    int a[5][5] ={
        { 0, 7, 1, 0, 0},   // 0
        { 1, 0, 4, 0, 1},   // 1
        { 0, 0, 0, 14, 0},   // 2
        { 8, 16, 0, 0, 0},   // 3
        { 0, 0, 1, 0, 0},   // 4

    };
    AMGraphPtr Graph = createAMGraph_Direct(5,a);
    ShortestPath_DIJ(Graph,4);
}