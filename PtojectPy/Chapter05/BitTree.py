from setuptools.command.rotate import rotate

from Chapter05.Tree import TreeNode


def minSort(root:TreeNode):
    if root is None:
        return
    minSort(root.left)
    print(root.val)
    minSort(root.right)
def minSort_for(root:TreeNode):
    stack = []
    while root or len(stack) > 0:

        if root:
            stack.append(root)
            root = root.left
        else:
            node = stack.pop()
            print(node.val)
            root = node.right

def preSort_for(root: TreeNode):
    stack = []
    while root or len(stack) > 0:

        if root:
            print(root.val)
            stack.append(root)
            root = root.left
        else:
            node = stack.pop()
            root = node.right

    return

def bacSort_for(root: TreeNode):
    stack = [root]
    l = [False]
    r = [False]

    while len(stack) > 0:
        node = stack[-1]
        if node and l[-1]==False:
            node = node.left
            l[-1] = True
            if node is not None:
                stack.append(node)
                l.append(False)
                r.append(False)
        elif len(stack) > 0 and r[-1] == True and l[-1] == True:
            n = stack.pop()
            print(n.val)
            l.pop()
            r.pop()
        elif node and r[-1] == False:
            node = node.right
            r[-1] = True
            if node is not None:
                stack.append(node)
                l.append(False)
                r.append(False)

    return

# 通过带空指针的序列初始化二叉树
def BacSequence(lastSequence:str)->TreeNode:
    st = []
    i = 0
    n = len(lastSequence)
    while i < n:
        if lastSequence[i] == "*":
            st.append("*")
            i += 1
        else:
            ra = st.pop()
            lb = st.pop()
            newNode = TreeNode(lastSequence[i])
            if lb == "*":
                newNode.left = None
            else:
                newNode.left = lb
            if ra == "*":
                newNode.right = None
            else:
                newNode.right = ra
            st.append(newNode)
            i += 1
    return st[0]

def PreSequence(lastSequence:str)->TreeNode:
    i = 0
    n = len(lastSequence)
    st=[TreeNode(lastSequence[i])]
    root = st[0]
    i += 1
    rNode = None
    while i < n:
        node = None if lastSequence[i] == "*" else TreeNode(lastSequence[i])
        if rNode is not None:
            rNode.right = node
            rNode = None
        elif len(st) > 0:
            prenode = st[-1]
            prenode.left = node
        if node is not None:
            st.append(node)
        elif len(st) > 0:
            rNode = st.pop()
        i += 1
    return root



def maxSort():
    print("qian")