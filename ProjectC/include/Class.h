//
// Created by liu on 2026/7/26.
//

#ifndef PROJECTTEST_CLASS_H
#define PROJECTTEST_CLASS_H

typedef  struct {
    int age;
    char name[20];
    void (*sayHello)(void *);
}Cat;
void sayHello(void *cat);
void initCat(Cat *cat,char *name,int age);
#endif //PROJECTTEST_CLASS_H