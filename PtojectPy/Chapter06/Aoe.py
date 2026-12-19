from Chapter06.Aov import TopologicalSort
from Chapter06.Map import ALGraphPtr


def CriticalPath(G:ALGraphPtr)->bool:
    # 使用邻接表表示图
    TopologicalSort(G)
    # 对最早时间进行初始化
    n = G.vexnum
    G.ve = [0]*n
    # 按照拓扑排序的顺序开始对顶点进行计算最早时间
    for i in range(n):
        p = G.nodes[i].nextarc #p类型为
        while p:
            idx = p.adjvex
            w = p.weight
            if G.ve[idx] < G.ve[i] + w:
                G.ve[idx] = G.ve[i] + w
            p = p.nextarc

    # 对最迟进行初始化
    G.vl = [0]*n
    for i in range(n):
        G.vl[i] = G.ve[n-1]

    # 计算最迟节点的最迟时间

    for i in range(n-1,-1,-1):
        p = G.nodes[i].nextarc
        while p:
            idx = p.adjvex
            w = p.weight
            if G.vl[i] > G.vl[idx] - w:
                G.vl[i] = G.vl[idx] - w
            p = p.nextarc
    # 判断哪些节点是关键活动，判断的逻辑是最迟时间和最早时间相同
    for i in range(n):
        if G.vl[i] == G.ve[i] :
            print(i)
    return True


