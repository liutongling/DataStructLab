# 创建一个5阶B-树
class BTreeNode:
    def __init__(self,vexnum:int,parent=None):
        self.vexnum = vexnum
        self.parent = parent
        self.children = []
        self.vexlist = []

class BTree:
    def __init__(self,vnum:int):
        self.vNum = vnum # 表示几阶树
        self.root = BTreeNode(0)
    def search(self,val:int):
        vexNode = self.root
        if not vexNode or vexNode.vexnum == 0:
            return vexNode # 表示查找失败
        while vexNode.vexnum > 0:
            if val > vexNode.vexlist[-1]:
                vexNode = vexNode.children[-1]
            else:
                for i,v in enumerate(vexNode.vexlist):
                    if v == val:
                        return vexNode
                    elif val < v:
                        vexNode = vexNode.children[i]
                        break
        return vexNode
    def Up(self,Node:BTreeNode):
        if Node.vexnum < self.vNum:
            return
        idx = (self.vNum ) // 2
        upval = Node.vexlist[idx]
        newNode = BTreeNode(0,None)
        newNode.vexlist = Node.vexlist[0:idx]
        newNode.children = Node.children[0:idx+1]
        newNode.vexnum = idx
        Node.vexlist = Node.vexlist[idx+1:]
        Node.children = Node.children[idx+1:]
        Node.vexnum = idx
        # 将idx的值添加到Node.parent中
        NodeParent = Node.parent
        NodeParent.vexnum = NodeParent.vexnum + 1
        NodeParent.vexlist.append(0)
        NodeParent.children.append(None)

        l = len(NodeParent.vexlist)
        NodeParent.children[l] = NodeParent.children[l-1]
        for i in range(l-1,1,-1):
            if NodeParent.vexlist[i-1] > upval:
                NodeParent.vexlist[i] = NodeParent.vexlist[i-1]
                NodeParent.children[i] = NodeParent.children[i-1]
            else:
                NodeParent.vexlist[i] = upval
                NodeParent.children[i] = newNode
                break
        self.Up(NodeParent)






    def insert(self,val:int):
        res = self.search(val)
        if res.vexnum!=0:
            print("this value already exists")
            return
        if res == self.root and res.vexnum==0:
            res.vexnum = 1
            res.vexlist.append(val)
            res.children.append(BTreeNode(0,res))
            res.children.append(BTreeNode(0,res))
            return
        parent = res.parent
        Nvexlist = []
        nchildren = []
        if parent.vexlist[-1]<val:
            parent.vexlist.append(val)
            parent.children.append(BTreeNode(0,parent))
            parent.vexnum = len(parent.vexlist)
        else:
            for i,v in enumerate(parent.vexlist):
                if val < v:
                    Nvexlist.append(val)
                    nchildren.append(BTreeNode(0,parent))
                    Nvexlist.append(v)
                    nchildren.append(parent.children[i])
                else:
                    Nvexlist.append(v)
                    nchildren.append(parent.children[i])
            parent.vexlist = Nvexlist
            parent.vexnum = len(Nvexlist)
            parent.children = nchildren
        # 判断是否出现上溢出
        self.Up(parent)
