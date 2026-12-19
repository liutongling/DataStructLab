//
// Created by liu on 2026/8/3.
//
#include <stdio.h>
#include "Common.h"
#ifndef PROJECTTEST_TABLE_H
#define PROJECTTEST_TABLE_H
typedef enum {ATOM,LIST} ElemTag;

typedef struct GLNode {
    ElemTag tag;
    union {
        int data;
        struct {struct GLNode *hp,*tp;} ptr;
    };
}GLNode, *GLNodePtr;

struct Temp {
    struct GLNode *head;
    struct GLNode *tail;
};
typedef struct GLNodeT {
    ElemTag tag;
    union {
        int atom;
        struct Temp ptr;
    };
}GLNodeT, *GLNodePtrT;



GLNodePtr InitTableList(GLNodePtr hp, GLNodePtr tp) ;
Status InitTableAtom(GLNodePtr *table, int data) ;

void printTable(GLNodePtr table);
GLNodePtr AppendTable1(GLNodePtr table, GLNodePtr p);
void TestTable();
void parse_first(const char *s, int front, int back,
                 int first[2], int rest[2]);
void walk(const char *s, int front, int back);
GLNodePtr InitStrToList(char a[],int i,int j);
GLNodePtr InitStrToList1(char a[],int i,int j);
void TestTable2();

void TestTable_getindex();
#endif //PROJECTTEST_TABLE_H
