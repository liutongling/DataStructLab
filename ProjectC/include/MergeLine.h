//
// Created by liutongling on 2026/9/16.
//

#ifndef PROJECTTEST_MERGELINE_H
#define PROJECTTEST_MERGELINE_H
//
// Created by liutongling on 2026/9/16.
//
#include <stdio.h>
#include <stdlib.h>

#include "LineTable.h"
// 合并两个非递减链表，且重复的元素只保存一个
LNodePtr InitMergeLine(int a[],int len);
LNodePtr MergeLine(LNodePtr head1,LNodePtr head2);
LNodePtr MergeLine2(LNodePtr head1,LNodePtr head2);
void TestMergeLine();

#endif //PROJECTTEST_MERGELINE_H