from Chapter06.Map import ALGraphPtr, VNode, ArcNode


def createGraph_nei(a:list)->ALGraphPtr:
    G = ALGraphPtr()
    n = len(a)
    for i in range(n):
        V = VNode(i)
        G.nodes.append(V)
    G.vexnum = n
    count = 0
    for i in range(n):
        for j in range(n):
            if a[i][j]!=0:
                count += 1
                p = ArcNode(j,a[i][j],None)
                p.nextarc = G.nodes[i].nextarc
                G.nodes[i].nextarc = p

    G.arcnum = count
    G.indegree = [0]*n

    for j in range(n):
        for i in range(n):
            if a[i][j]!=0:
                G.indegree[j] += 1
    return G


# 实现拓扑排序

def TopologicalSort(G:ALGraphPtr)->list:
    Sta = []
    for i in range(G.vexnum):
        if G.indegree[i]==0:
            Sta.append(i)
    while Sta:
        idx = Sta.pop(0)
        G.topo.append(idx)
        # 然后找到以idx为弧尾的边，将其入度减1
        p = G.nodes[idx].nextarc
        while p:
            G.indegree[p.adjvex] -= 1
            if G.indegree[p.adjvex]==0:
                Sta.append(p.adjvex)
            p = p.nextarc
    print(G.topo)
    if len(G.topo) ==G.vexnum:
        return True
    return False

def TopologicalSort_Que(G:ALGraphPtr)->list:
    que = []
    for i in range(G.vexnum):
        if G.indegree[i]==0:
            que.append(i)
    while que:
        idx = que.pop(0)
        G.topo.append(idx)
        p = G.nodes[idx].nextarc
        while p:
            G.indegree[p.adjvex] -= 1
            if G.indegree[p.adjvex]==0:
                que.append(p.adjvex)
            p = p.nextarc
    print(G.topo)
    if len(G.topo) ==G.vexnum:
        return True
    return False