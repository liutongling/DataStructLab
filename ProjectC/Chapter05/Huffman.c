//
// Created by liu on 2026/8/6.
//
#include<stdio.h>
#include "Huffman.h"
#include <stdlib.h>

#include "LineTable.h"

void select(HuffmanTree tree , int len,int *s1,int *s2) {
    //先找最小的
    int minNum = 1000000;
    for (int i=1;i<len;i++) {
        if (tree[i].parent == 0 && tree[i].weight <= minNum) {
            minNum = tree[i].weight;
            *s1 = i;
        }
    }
    //再找第二小的
    int twoMinNum = 100000;
    for (int i=1;i<len;i++) {

        if ( tree[i].parent == 0 && tree[i].weight <= twoMinNum && tree[i].weight >= minNum && *s1 != i) {
            twoMinNum = tree[i].weight;
            *s2 = i;
        }
    }
}
HuffmanTree CreateHuffmanTree(int *node,int len) {//传参是节点的权重和数组长度
    //创建一个动态数组
    HuffmanTree tree =(HuffmanTree)malloc(2*len*sizeof(HTNode)); //根据结论，n个节点要有2*n-1哈夫曼树节点，第一个节点不用所以从索引序号1 开始
    //对动态数组进行初始化
    int NodeLen = 2*len;
    for(int i=1;i<=len;i++) {
        tree[i].weight = node[i-1];
        tree[i].left=0;
        tree[i].right=0;
        tree[i].parent=0;
    }
    for(int i=len+1;i< NodeLen;i++) {
        tree[i].weight = 0;
        tree[i].left=0;
        tree[i].right=0;
        tree[i].parent=0;
    }
    int s1=0;
    int s2=0;
    for(int i=len +1 ;i<NodeLen;i++) {
        select(tree,i,&s1,&s2);
        tree[i].weight = tree[s1].weight+tree[s2].weight;
        tree[i].left =s1;
        tree[i].right =s2;
        tree[s1].parent =i;
        tree[s2].parent =i;
    }
    for(int i=1;i<2*len;i++) {
        printf("%d ,",tree[i].weight);
    }
    printf("\n");
    for(int i=1;i<2*len;i++) {
        printf("%d ,",tree[i].parent);
    }
    return tree;
}
/*
 *利用哈夫曼树进行编码
 **/
/******************************.*/
void CreateHuffmanCode(HuffmanTree tree,int len)
{
    char (*arr)[len+1] = malloc((len+1)*sizeof(char[len+1]));
    for(int i=0;i<=len;i++) //为了显示方便，初始化将其为空格字符。
    {
        for(int j=0;j<=len;j++)
            arr[i][j]=' ';
    }
    for (int i=1;i<=len;i++) // 叶子节点是从1-n
    {
        arr[i][len] ='\0';
        int start = len;
        int c = i;
        int f = tree[i].parent;
        while (f!=0)
        {
            start--;
            if (tree[f].left==c)
                arr[i][start] = '1';
            else
                arr[i][start] = '0';
            c = f;
            f = tree[f].parent;
        }
    }
    for (int i=1;i<=len;i++)
        printf("\n %s+ %d\n",arr[i],i);
}
/******************************  **/
void HuffmanTest()
{
    int node[5] = {1,2,3,4,5};
    HuffmanTree tree = CreateHuffmanTree(node,5);
    CreateHuffmanCode(tree,5);

}