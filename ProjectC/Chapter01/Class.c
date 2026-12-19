//
// Created by liu on 2026/7/26.
//
#include <stdio.h>
#include <string.h>
#include "Class.h"

void sayHello(void *cat) {
    Cat *c = (Cat *)cat;
    printf("Hello %s!\n", c->name);
    printf("my age is %d\n", c->age);
}
void initCat(Cat *cat,char *name,int age) {
    cat->age = age;
    strcpy(cat->name,name);
    cat->sayHello = sayHello;
}
// int main(void) {
//     Cat cat;
//     initCat(&cat,"dog",11);
//     cat.sayHello(&cat);
// }