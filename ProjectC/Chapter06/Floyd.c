//
// Created by liutongling on 2026/11/20.
//
#include "Common.h"
#include "Map.h"

int Path1[MAXSIZE][MAXSIZE] ={0}; //表示路径
int D1[MAXSIZE][MAXSIZE] ={0}; //每个节点最短的节点
void Init_Flody(AMGraphPtr G)
{
    for (int i = 0; i < G->vexnum; i++)
    {
        for (int j = 0; j < G->vexnum; j++)
        {
            Path1[i][j] = -1;
            D1[i][j] = G->arcs[i][j];
        }
    }
}
void ShortestPath_Floyd(AMGraphPtr G)
{
    Init_Flody(G);
    for (int i = 0; i < G->vexnum; i++)
    {
        for (int j = 0; j < G->vexnum; j++)
        {
            for (int k = 0; k < G->vexnum; k++)
            {
                if (D1[j][k]>D1[j][i] + D1[i][k])
                {
                    D1[j][k] = D1[j][i] + D1[i][k];
                    Path1[j][k] = i;
                }
            }
        }
    }

}