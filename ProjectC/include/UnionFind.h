//
// Created by liu on 2026/10/30.
//

#ifndef PROJECTTEST_UNIONFIND_H
#define PROJECTTEST_UNIONFIND_H
typedef struct UnionFind {
    int *array;
    int len;
}UnionFind,*UnionFindPtr;

typedef struct UnionFindPro {
    int *array;
    int *flag;
    int len;
}UnionFindPro,*UnionFindProPtr;

#endif //PROJECTTEST_UNIONFIND_H
