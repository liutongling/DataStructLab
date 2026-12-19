//
// Created by liu on 2026/8/1.
//
#include "Common.h"
#ifndef PROJECTTEST_STRING_H
#define PROJECTTEST_STRING_H
# define MAXLEN 255
typedef struct {
    char str[MAXLEN];
    int len;
}String,*StringPtr;
typedef struct StringList
{
    char str[MAXLEN];
    struct StringList *next;
}StringList,*StringListPtr;

Status StrAssign(StringPtr s,  char *t);

int StrCompare(StringPtr s,  StringPtr t);
StringPtr SubString(StringPtr s, int start, int end);
Status Concat(StringPtr s,  StringPtr s1, StringPtr s2);
Status StrDelete(StringPtr s,  int pos, int len);
Status StrInsert(StringPtr s,  StringPtr t, int pos);
#endif //PROJECTTEST_STRING_H
