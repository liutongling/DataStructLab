//
// Created by liu on 2026/8/6.
//

#ifndef PROJECTTEST_HUFFMAN_H
#define PROJECTTEST_HUFFMAN_H
//哈夫曼树节点
typedef struct {
    int weight;
    int parent, left, right;
}HTNode, *HuffmanTree;


void select(HuffmanTree tree , int len,int *s1,int *s2);
HuffmanTree CreateHuffmanTree(int *node,int len);
void HuffmanTest();
#endif //PROJECTTEST_HUFFMAN_H
