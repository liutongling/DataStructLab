//
// Created by liu on 2026/8/1.
//
#include <stdio.h>
#include "DSString.h"

#include <stdlib.h>

#include "Common.h"
Status StrAssign(StringPtr s,  char *t) {
    s->len  = 0;
    for (int i = 0; t[i] != '\0'; i++) {
        s->str[i] = t[i];
        s->len++;
    }
    s->str[s->len] = '\0';
    return OK;
}

// Status StrCpy(StringPtr s,  char *t) {
//     int i = 0;
//     while (*t != '\0') {
//         s->str[i] = *t;
//         t++;
//         i++;
//     }
//     s->str[i] = '\0';
//     s->len = i;
//     return OK;
//
// }
// 可以按照字典排序
int StrCompare(StringPtr s,  StringPtr t) {
    int i = 0;
    int j = 0;
    while (i < s->len && j < t->len) {
        if (s->str[i] == t->str[j]) {
            i++;
            j++;
        }
        else if (s->str[i] > t->str[j]) {
            return 1;
        }else {
            return -1;
        }
    }
    if (i == s->len && j == t->len) {
        return 0;
    }else if (i==s->len && j<t->len) {
        return -1;
    }else {
        return 1;
    }




    if (s->len == t->len) {
        int len = t->len;
        int i = 0;
        while (i<len) {
            if (s->str[i] == t->str[i]) {
                i++;
            }else if (t->str[i] > s->str[i]) {
                return -1;
            }else {
                return 1;
            }

        }
        return 0;
    }
    if (s->len < t->len) {
        return -1;
    }
    return 1;
}

StringPtr SubString(StringPtr s, int start, int end) {
    //可以改进增加长度判断
    if (start > s->len || end > s->len) {
        printf("Invalid substring");
        return NULL;
    }
    StringPtr result = (StringPtr)malloc(sizeof(String));
    //printf("%s\n",result->str);
    result->len = end - start;
    int i = 0;
    while (i < result->len) {
        result->str[i] = s->str[start];
        i++;
        start++;
    }
    result->str[i] = '\0';
    return result;
}
Status Concat(StringPtr s,  StringPtr s1, StringPtr s2) {
    s->len = s2->len+s1->len;
    int i = 0;
    if (s1!=NULL) {
        while (s1->str[i] != '\0') {
            s->str[i] = s1->str[i];
            i++;
        }
    }
    if (s2!=NULL) {
        int j = 0;
        while (s2->str[j] != '\0') {
            s->str[i] = s2->str[j];
            j++;
            i++;
        }
    }
    s->str[i] = '\0';
    return OK;
}
//将字符串s的pos删除长度len的字符串
Status StrDelete(StringPtr s,  int pos, int len) {
    int l = s->len;
    int num = l - (pos + len);
    int i = 0;
    while (i < num) {
        s->str[pos + i] = s->str[i+pos + len];
        i++;
    }
    s->str[pos + i] = '\0';
    s->len = pos + i;
    return OK;
}
Status StrInsert(StringPtr s,  StringPtr t, int pos) {
    int idx = s->len-1;
    s->len = s->len + t->len;
    for (int i = 0; i <s->len - pos; i++) {
        s->str[idx+t->len - i] = s->str[idx - i];
    }
    //剩下的将字符串t,加入移动过去
    for (int i = 0; i <t->len; i++) {
        s->str[pos + i] = t->str[i];
    }
    s->str[s->len] = '\0';
    return OK;

}
// void TestString() {
//     char s[10] = "sdfa";
//     String s1;
//     StringPtr s2 = NULL;
//     s2 = &s1;
//     StrCpy(s2,s);
//     printf("s2 is %s\n",s2->str);
//     StringPtr s3 = (StringPtr)malloc(sizeof(String));
//     StrCpy(s3,"ccc");
//     printf("s3 is %s\n",s3->str);
//     printf("%d\n",StrCompare(s2,s3));
//     StrInsert(s3,s2,1);
//     printf("s3 is %s\n",s3->str);
// }