class ArcNode:
    def __init__(self,i=0,weight=0,next=None):
        self.adjvex = i
        self.weight = weight
        self.nextarc = next

class VNode:
    def __init__(self,i=0,next=None):
        self.idx = i
        self.nextarc = next
class ALGraphPtr:
    def __init__(self):
        self.nodes = [] #存储VNode类型节点
        self.vexnum = 0
        self.arcnum = 0
        self.indegree = [] #各个顶点的的入度
        self.topo = [] #拓扑排序的所有的节点顺序
        self.ve = [] #各个顶点的最早时间
        self.vl = []# 各个顶点的最迟时间
