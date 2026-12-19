//
// Created by liutongling on 2026/11/18.
//
#include "Map.h"
#ifndef PROJECTTEST_PRIM_H
#define PROJECTTEST_PRIM_H
void MiniSpanTree_Prim(AMGraphPtr Graph,int u);
AMGraphPtr createAMGraph(int n,int a[n][n]);
AMGraphPtr createAMGraph_Direct(int n,int a[n][n]);
void TestPrim();
#endif //PROJECTTEST_PRIM_H