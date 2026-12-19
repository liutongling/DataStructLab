//
// Created by liutongling on 2026/8/11.
//

#ifndef PROJECTTEST_BSUB_H
#define PROJECTTEST_BSUB_H
#define M 5
typedef struct BTNode
{
    int keynum;//关键字个数
    struct BTNode *parent;//节点的双亲指针
    int K[M+1];//记录关键字
    struct BTNode *ptr[M+1];//记录子树
    //Record *recptr[M+1] 记录文件在磁盘的地址
}BTNode,*BTNodePtr;

typedef struct //该结构体表示返回查找B-树节点结果
{
    BTNode *pt; //如果查找成功或者查找不成功，应该再那个b树节点
    int i; //如果查找成功，所在的位置，也就是索引。
    int tag; //tag == 1表示查找成功，tag ==0表示查找失败。
} Result,*ResultPtr;

BTNodePtr InitBTree();


ResultPtr SearchBTree(BTNodePtr root, int key);
/*
 *B-树的插入
 *1.首先对节点进行查找要插入的位置
 *2.判断该节点是否出现了上溢 （节点数> m-1）
 *3.如果出现上溢则进行拆分和根节点的合并，否则完成插入。
 */
void Insert(BTNodePtr qq,int i,int x,BTNodePtr ap);
BTNodePtr Split(BTNodePtr qq,int s);
BTNodePtr InsertBTree(BTNodePtr root, int key);

#endif //PROJECTTEST_BSUB_H