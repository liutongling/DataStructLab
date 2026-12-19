//
// Created by liutongling on 2026/9/6.
//

#ifndef PROJECTTEST_TEST_H
#define PROJECTTEST_TEST_H
//
// Created by liutongling on 2026/7/26.
//
#include "LineTable.h"
#define MAXSIZE 100
#include <stdlib.h>
#include <stdio.h>
//定义一个
typedef struct Polynomial
{
    float coef;
    int expn;
    struct Polynomial *next;
} Polynomial;
typedef struct
{
    struct Polynomial *elem;
    int length;
} SqListDym;
int initSqList(SqListDym *sq);
void printSqList(SqListDym *sq);

void addPloynomial(SqListDym *a,SqListDym *b,SqListDym *c);

void addPloynomialLink(SqListDym *sq1, SqListDym *sq2);
int addPloynomial1(Polynomial *a,int aidx,Polynomial *b,int bidx,Polynomial *c);
void test();
Polynomial* initSqListLink(int cof[],int exp[],int len);
int main_start_Test1();
#endif //PROJECTTEST_TEST_H