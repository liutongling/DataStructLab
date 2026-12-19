//
// Created by liutongling on 2026/11/18.
//
#include <stdio.h>
#include <stdlib.h>

#include "DSString.h"
#include "Map.h"
struct closeedge
{
    int  adjvex;
    int lowcost;
}closeedge[MAXSIZE]; //辅助数组
void Initedge()
{
    for(int i=0;i<MAXSIZE;i++)
    {
        closeedge[i].adjvex=-1;
        closeedge[i].lowcost=MAXSIZE;
    }

}
AMGraphPtr createAMGraph(int n,int a[n][n])
{
    AMGraphPtr Graph = (AMGraphPtr)malloc(sizeof(AMGraph));
    Graph->vexnum = n;
    for(int i=0;i<n;i++)
    {
        Graph->vexs[i] = i;
    } //对顶点进行处理
    int count = 0;
    for(int i=0;i<n;i++)
    {
        for(int j=i;j<n;j++)//只使用一部分即可
        {
            if (a[i][j]!=0)
            {
                Graph->arcs[i][j]=a[i][j];
                Graph->arcs[j][i]=a[i][j];
                count++;
            }
            else
            {
                Graph->arcs[i][j]=MAXSIZE;
                Graph->arcs[j][i]=MAXSIZE;
            }

        }
    }
    Graph->arcnum = count;
    return Graph;
}
AMGraphPtr createAMGraph_Direct(int n,int a[n][n])
{
    AMGraphPtr Graph = (AMGraphPtr)malloc(sizeof(AMGraph));
    Graph->vexnum = n;
    for(int i=0;i<n;i++)
    {
        Graph->vexs[i] = i;
    } //对顶点进行处理
    int count = 0;
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<n;j++)//只使用一部分即可
        {
            if (a[i][j]!=0)
            {
                Graph->arcs[i][j]=a[i][j];
                count++;
            }
            else
            {
                Graph->arcs[i][j]=MAXSIZE;
            }

        }
    }
    Graph->arcnum = count;
    return Graph;
}
int min_edge(struct closeedge a[],int n)
{
    int k =MAXSIZE;
    int idx=0;
    for(int i=0;i<n;i++)
    {
        if (a[i].lowcost!=0&&k>a[i].lowcost)
        {
            k=a[i].lowcost;
            idx=i;
        }
    }
    return idx;
}

void MiniSpanTree_Prim(AMGraphPtr Graph,int u)
{
    Initedge();//对closedge进行初始化
    // 找到u能到的点

    for(int i=0;i<Graph->vexnum;i++)
    {
        closeedge[i].adjvex=u;
        closeedge[i].lowcost=Graph->arcs[u][i];
    }
    // 标记u顶点已被放在最小生成树集合
    closeedge[u].lowcost=0;

    for(int i=1;i<Graph->vexnum;i++)
    {
        int v = min_edge(closeedge,Graph->vexnum);
        printf("%d --- %d____%d\n",closeedge[v].adjvex,v,closeedge[v].lowcost);
        closeedge[v].lowcost = 0;//表示已经添加到最小生成树中
        for (int j=0;j<Graph->vexnum;j++)//更新能够连接的边
        {
            if (Graph->arcs[v][j]<closeedge[j].lowcost)
            {
                closeedge[j].lowcost=Graph->arcs[v][j];
                closeedge[j].adjvex=v;
            }
        }

    }
}
void TestPrim()
{
    int a[6][6] ={
        {0, 4, 2, 0, 0, 0},   // 0
        {4, 0, 1, 3, 0, 0},   // 1
        {2, 1, 0, 0, 7, 0},   // 2
        {0, 3, 0, 0, 5, 6},   // 3
        {0, 0, 7, 5, 0, 8},   // 4
        {0, 0, 0, 6, 8, 0}    // 5
    };
    AMGraphPtr Graph = createAMGraph(6,a);
    MiniSpanTree_Prim(Graph,0);
}