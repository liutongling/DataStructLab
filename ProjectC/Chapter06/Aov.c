//
// Created by liutongling on 2026/11/24.
//

#include <stdlib.h>

#include "Map.h"
ALGraphPtr createGraph_nei(int n,int a[n][n])
{
    ALGraphPtr G = (ALGraphPtr)malloc(sizeof(ALGraph));
    for(int i=0;i<n;i++)
    {
        G->vexs[i].idx=i;
        G->vexs[i].next=NULL;
    }

    G->vexnum = n;
    int count=0;
    for(int i=0;i<n;i++)
        for (int j=0;j<n;j++)
        {
            if(a[i][j]!=0)
            {
                count++;
                ArcNodePtr p = (ArcNodePtr)malloc(sizeof(ArcNode));
                p->adjvex = j;
                p->weight = a[i][j];
                p->nextarc = G->vexs[i].next;
                G->vexs[i].next = p;
            }
        }
    return G;
}
