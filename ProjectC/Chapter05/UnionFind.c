//
// Created by liu on 2026/10/30.
//

#include "UnionFind.h"
#include <stdlib.h>
#include "Common.h"
/*
 *普通的并查集实现
 *
 */
UnionFindPtr UnionFindCreate(int MaxSize) {
    UnionFindPtr uf = malloc(sizeof(UnionFind));
    uf->array = (int *) malloc(MaxSize * sizeof(int));
    for (int i = 0; i < MaxSize; i++) {//对数组进行初始化将每个数据元素指向自己，表示自己是一个孤立的节点
        uf->array[i] = i;
    }
    uf->len = MaxSize;
    return uf;
}
int UnionFindFindRoot(UnionFindPtr uf, int u) {
    while (uf->array[u] != u) {
        u = uf->array[u];
    }
    return u;
}

Status UnionFindUnion(UnionFindPtr uf, int u, int v) {
    int root1u = UnionFindFindRoot(uf, u);
    int root2u = UnionFindFindRoot(uf, v);
    if (root1u != root2u) {
        uf->array[u] = v;
        return OK; //完成合并；
    }else {
        return ERROR; //表示属于同一个树，无法进行合并
    }
}
/************************************* ****/
UnionFindProPtr UnionFindProCreate(int MaxSize) {
    UnionFindProPtr uf = malloc(sizeof(UnionFindPro));
    uf->array = (int *) malloc(MaxSize * sizeof(int));//表示节点
    uf->flag = (int *) malloc(MaxSize * sizeof(int));//表示节点的高度
    //进行初始化
    for (int i = 0; i < MaxSize; i++) {
        uf->array[i] = i;
        uf->flag[i] = 0;
    }
    uf->len = MaxSize;
    return uf;
}
int UnionFindProFindRoot(UnionFindProPtr uf, int u) {
    while (uf->array[u] != u) {
        u = uf->array[u];
    }
    return u;
}

/**********************************************/
//路径压缩版 递归版的实现
int UnionFindDfs(UnionFindProPtr uf, int u)
{
    if (uf->array[u] == u)
    {
        return u;
    }
    int root = UnionFindDfs(uf, uf->array[u]);
    uf->array[u] = root;
    return root;
}
int UnionFindProFindRoot_plus(UnionFindProPtr uf, int u) {
    int root = u;
    while (uf->array[root] != root) {
        root = uf->array[root];
    }
    while (uf->array[u] != u)
    {
        u = uf->array[u];
        uf->array[u] = root;
    }
    return root;
}
/**********************************************/

/*
 *
 *说明：如果普通的并查集（不使用路径压缩和按秩合并），则并查集的时间复杂度是O(n)
 *如果使用按秩合并的优化技巧则并查集的时间复杂度是O(logn)
 *如果使用路径压缩的优化技巧则并查集的时间复杂度是O(1)
 *重点是：如果只使用路径压缩，其时间复杂度上限是是O(n),下线是O(1)
 *如果使用了路径压缩和按秩合并，时间复杂度的上限是O(logn),下线是O(1)
 */
Status UnionFindProUnion(UnionFindProPtr uf, int u, int v) {
    int root1u = UnionFindDfs(uf, u); //如果想要使用路径压缩的优化，将该函数替换为UnionFindProFindRoot_plus或者是UnionFindDfs
    int root2u = UnionFindDfs(uf, v);

    if (root1u != root2u) {//此时需要进行合并操作，但是需要进行完成两个细节1.让根节点指向根节点，2.同时需要比较根节点的高度，让高度低向高度高进行指向
        if (uf->flag[root1u] > uf->flag[root2u]) {
            uf->array[root2u] = root1u; // 让根节点指向根节点
        }else if (uf->flag[root1u] == uf->flag[root2u]) {
            uf->array[root2u] = root1u;
            uf->flag[root1u]+=1;
        }else {
            uf->array[root1u] = root2u;
        }
        return OK;
    }
    return ERROR;//表示不可以进行合并

}
Status UnionFindProUnion_gen(UnionFindProPtr uf, int u, int v) {
    int root1u = UnionFindProFindRoot(uf, u); //如果想要使用路径压缩的优化，将该函数替换为UnionFindProFindRoot_plus或者是UnionFindDfs
    int root2u = UnionFindProFindRoot(uf, v);

    if (root1u != root2u) {//此时需要进行合并操作，但是需要进行完成两个细节1.让根节点指向根节点，2.同时需要比较根节点的高度，让高度低向高度高进行指向
        uf->array[root2u] = root1u;
        return OK;
    }
    return ERROR;//表示不可以进行合并

}

/*****************************************/