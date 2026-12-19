//
// Created by liutongling on 2026/11/18.
//
#include <stdio.h>

#include "Common.h"
#include "Prim.h"

struct Edge
{
    int head;
    int tail;
    int lowcost;
}Edge[MAXSIZE]; //用来对所有的边进行排序
int Vexset[MAXSIZE];
void SortEdge(AMGraphPtr G)
{
    int k=0;
    for (int i=0;i<G->vexnum;i++)
    {
        for (int j=i;j<G->vexnum;j++)
        {
            if (G->arcs[i][j]!=0)
            {
                Edge[k].head=i;
                Edge[k].tail=j;
                Edge[k].lowcost=G->arcs[i][j];
                k+=1;
            }
        }
    }
    // 冒泡排序算法对edge进行排序
    for (int i=0;i<k;i++)
    {
        for (int j=1;j<k-i;j++)
        {
            if (Edge[j-1].lowcost>Edge[j].lowcost)
            {
                struct Edge temp = Edge[j-1];
                Edge[j-1]=Edge[j];
                Edge[j]=temp;
            }
        }
    }
}
int find(int ufset[],int x)
{
    if (ufset[x]==x)
    {
        return x;
    }
    return ufset[x]=find(ufset,ufset[x]);
}
void MiniSpanTree_Kruskal(AMGraphPtr G)
{
    SortEdge(G);
    for (int i=0;i<G->vexnum;i++)
        Vexset[i]=i; //每个顶点都只想自己，表示根节点，并查集的思想
    for (int i=0;i<G->arcnum;i++)
    {
        int v0 = Edge[i].head;
        int v1 = Edge[i].tail;
        int w0 = Edge[i].lowcost;
        int rootv0 = find(Vexset,v0);
        int rootv1 = find(Vexset,v1);
        if (rootv0!=rootv1)
        {
            printf("%d --- %d _____ %d\n",v0,v1,w0);
            Vexset[rootv0]=rootv1;
        }
    }
}
void TestKruskal()
{
    printf("Testing Kruskal...\n");
    int a[6][6] ={
        {0, 4, 2, 0, 0, 0},   // 0
        {4, 0, 1, 3, 0, 0},   // 1
        {2, 1, 0, 0, 7, 0},   // 2
        {0, 3, 0, 0, 5, 6},   // 3
        {0, 0, 7, 5, 0, 8},   // 4
        {0, 0, 0, 6, 8, 0}    // 5
    };
    AMGraphPtr Graph = createAMGraph(6,a);
    MiniSpanTree_Kruskal(Graph);
}