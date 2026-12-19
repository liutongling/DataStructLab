from Chapter05.BitTree import maxSort, minSort_for, preSort_for, bacSort_for, BacSequence, PreSequence
from Chapter05.Tree import TreeNode
from Chapter06.Aoe import CriticalPath
from Chapter06.Aov import createGraph_nei, TopologicalSort, TopologicalSort_Que
from Chapter07.BTree import BTree

if __name__ == '__main__':
    BT = BTree(5)
    for i in range(6,12):
        BT.insert(i)