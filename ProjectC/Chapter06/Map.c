#include <stdio.h>

#include "Common.h"
//
// Created by liutongling on 2026/11/15.
//

#include "Map.h"

#include <stdlib.h>
int Locate(AMGraphPtr G,char c)
{
    for(int i=0;i<G->vexnum;i++)
    {
        if (G->vexs[i] == c)
            return i;
    }
    return -1;
}

Status CreateUDN()
{
    AMGraphPtr Graph=malloc(sizeof(AMGraph));
    // 采用邻接矩阵表示法，创建无向图G
    scanf("%d %d",Graph->vexnum,Graph->arcnum);//输入边的数量和顶点的数量

    //设置矩阵全部是是最大值表示边不可达
    for(int i=0;i<Graph->vexnum;i++)
        for(int j=0;j<Graph->vexnum;j++)
            Graph->arcs[i][j]=0; // 表示不可达
    for(int i=0;i<Graph->arcnum;i++) //输入每条边和权重
    {
        char v1,v2;
        int wight;
        scanf("%c %c %d",v1,v2,wight);
        int m = Locate(Graph,v1);
        int n = Locate(Graph,v2);
        Graph->arcs[m][n]=wight;
        Graph->arcs[n][m]=wight;
    }
    return OK;
}

Status CreateALGraph()
{
    ALGraphPtr Graph=malloc(sizeof(ALGraph));
    scanf("%d %d",Graph->vexnum,Graph->arcnum);//输入顶点数量和边的数量
    for(int i=0;i<Graph->vexnum;i++)
    {
        scanf("%d",&(Graph->vexs[i].idx));
        Graph->vexs[i].next=NULL;
    }
    for(int i=0;i<Graph->arcnum;i++)
    {
        int v1,v2;
        scanf("%d %d",&v1,&v2);
        ArcNodePtr p=malloc(sizeof(ArcNode));
        p->adjvex = v2;
        p->nextarc = Graph->vexs[v1].next;
        Graph->vexs[v1].next=p;
        // 如果是无向图则对其进行双向设置
    }
    return OK;
}