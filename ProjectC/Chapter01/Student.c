//
// Created by liutongling on 2026/9/1.
//
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include "LineTable.h"
#include "Stack.h"
#include "Queue.h"
#include "DSString.h"
#include <string.h>
#include "Huffman.h"
#include "Table.h"
#include "Tree.h"
#include "SortTree.h"
#include "Bsub.h"
#include "Class.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ID_LEN     20
#define MAX_NAME_LEN   50
#define MAX_GENDER_LEN 10
#define DATA_FILE      "students.dat"

/* 学生结构体 */
typedef struct Student {
    char id[MAX_ID_LEN];
    char name[MAX_NAME_LEN];
    char gender[MAX_GENDER_LEN];
    int age;
    float score;          // 总成绩（可扩展为数组）
    struct Student *next;
} Student;

/* 全局链表头指针 */
static Student *head = NULL;

/* 函数声明 */
void display_menu(void);
void clear_input_buffer(void);
int get_int_input(const char *prompt);
float get_float_input(const char *prompt);
void get_string_input(const char *prompt, char *buffer, int max_len);

void add_student(void);
void delete_student(void);
void update_student(void);
void find_student(void);
void display_all_students(void);
void sort_students(void);
void show_statistics(void);
void save_to_file(void);
void load_from_file(void);
void free_list(void);

Student* find_student_by_id(const char *id);
Student* find_student_by_name(const char *name);
int compare_by_id(const void *a, const void *b);
int compare_by_name(const void *a, const void *b);
int compare_by_score(const void *a, const void *b);
void sort_list(int (*cmp)(const void*, const void*));
void print_student(const Student *s);
int count_students(void);
/* 主函数 */
int main_start(void) {
    int choice;

    /* 启动时自动加载数据 */
    load_from_file();

    do {
        display_menu();
        printf("请输入您的选择 (0-9): ");
        if (scanf("%d", &choice) != 1) {
            clear_input_buffer();
            printf("无效输入，请重新输入。\n");
            continue;
        }
        clear_input_buffer();  // 清除输入缓冲区

        switch (choice) {
            case 1: add_student(); break;
            case 2: delete_student(); break;
            case 3: update_student(); break;
            case 4: find_student(); break;
            case 5: display_all_students(); break;
            case 6: sort_students(); break;
            case 7: show_statistics(); break;
            case 8: save_to_file(); break;
            case 9: load_from_file(); break;
            case 0:
                printf("正在保存数据并退出...\n");
                save_to_file();
                free_list();
                printf("系统已退出。\n");
                break;
            default:
                printf("无效选项，请重新选择。\n");
        }
    } while (choice != 0);

    return 0;
}

/* 显示菜单 */
void display_menu(void) {
    printf("\n========================================\n");
    printf("        学生管理系统 (主菜单)\n");
    printf("========================================\n");
    printf("1. 添加学生\n");
    printf("2. 删除学生\n");
    printf("3. 修改学生信息\n");
    printf("4. 查询学生\n");
    printf("5. 显示所有学生\n");
    printf("6. 排序\n");
    printf("7. 统计信息\n");
    printf("8. 保存数据到文件\n");
    printf("9. 从文件加载数据\n");
    printf("0. 退出系统\n");
    printf("========================================\n");
}

/* 清除输入缓冲区 */
void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* 安全地获取整数输入 */
int get_int_input(const char *prompt) {
    int value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &value) == 1) {
            clear_input_buffer();
            return value;
        }
        clear_input_buffer();
        printf("输入无效，请输入整数。\n");
    }
}

/* 安全地获取浮点数输入 */
float get_float_input(const char *prompt) {
    float value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%f", &value) == 1) {
            clear_input_buffer();
            return value;
        }
        clear_input_buffer();
        printf("输入无效，请输入数字。\n");
    }
}

/* 安全地获取字符串输入（使用 fgets 避免缓冲区溢出） */
void get_string_input(const char *prompt, char *buffer, int max_len) {
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, max_len, stdin) != NULL) {
            // 移除末尾换行符
            size_t len = strlen(buffer);
            if (len > 0 && buffer[len-1] == '\n') {
                buffer[len-1] = '\0';
            } else {
                clear_input_buffer(); // 输入过长，清除剩余
            }
            if (strlen(buffer) == 0) {
                printf("输入不能为空，请重新输入。\n");
                continue;
            }
            return;
        }
    }
}

/* 检查学号是否已存在 */
int is_id_exists(const char *id) {
    Student *cur = head;
    while (cur) {
        if (strcmp(cur->id, id) == 0)
            return 1;
        cur = cur->next;
    }
    return 0;
}

/* 添加学生 */
void add_student(void) {
    Student *new_student = (Student*)malloc(sizeof(Student));
    if (!new_student) {
        printf("内存分配失败！\n");
        return;
    }

    printf("\n--- 添加学生 ---\n");

    /* 学号 */
    while (1) {
        get_string_input("请输入学号: ", new_student->id, MAX_ID_LEN);
        if (is_id_exists(new_student->id)) {
            printf("学号已存在，请重新输入。\n");
        } else {
            break;
        }
    }

    /* 姓名 */
    get_string_input("请输入姓名: ", new_student->name, MAX_NAME_LEN);

    /* 性别 */
    get_string_input("请输入性别 (男/女): ", new_student->gender, MAX_GENDER_LEN);

    /* 年龄 */
    new_student->age = get_int_input("请输入年龄: ");
    while (new_student->age <= 0 || new_student->age > 150) {
        printf("年龄必须在1-150之间。\n");
        new_student->age = get_int_input("请重新输入年龄: ");
    }

    /* 成绩 */
    new_student->score = get_float_input("请输入总成绩 (0-100): ");
    while (new_student->score < 0 || new_student->score > 100) {
        printf("成绩必须在0-100之间。\n");
        new_student->score = get_float_input("请重新输入总成绩: ");
    }

    new_student->next = head;
    head = new_student;

    printf("学生添加成功！\n");
}

/* 按学号查找学生，返回节点指针 */
Student* find_student_by_id(const char *id) {
    Student *cur = head;
    while (cur) {
        if (strcmp(cur->id, id) == 0)
            return cur;
        cur = cur->next;
    }
    return NULL;
}

/* 按姓名查找学生（返回第一个匹配项） */
Student* find_student_by_name(const char *name) {
    Student *cur = head;
    while (cur) {
        if (strcmp(cur->name, name) == 0)
            return cur;
        cur = cur->next;
    }
    return NULL;
}

/* 删除学生 */
void delete_student(void) {
    char id[MAX_ID_LEN];
    printf("\n--- 删除学生 ---\n");
    get_string_input("请输入要删除的学生学号: ", id, MAX_ID_LEN);

    Student *cur = head, *prev = NULL;
    while (cur) {
        if (strcmp(cur->id, id) == 0) {
            if (prev) {
                prev->next = cur->next;
            } else {
                head = cur->next;
            }
            free(cur);
            printf("学生删除成功！\n");
            return;
        }
        prev = cur;
        cur = cur->next;
    }
    printf("未找到学号为 %s 的学生。\n", id);
}

/* 修改学生信息 */
void update_student(void) {
    char id[MAX_ID_LEN];
    printf("\n--- 修改学生信息 ---\n");
    get_string_input("请输入要修改的学生学号: ", id, MAX_ID_LEN);

    Student *s = find_student_by_id(id);
    if (!s) {
        printf("未找到学号为 %s 的学生。\n", id);
        return;
    }

    printf("当前学生信息：\n");
    print_student(s);
    printf("\n请选择要修改的字段：\n");
    printf("1. 姓名\n");
    printf("2. 性别\n");
    printf("3. 年龄\n");
    printf("4. 成绩\n");
    printf("0. 取消修改\n");
    int choice = get_int_input("请输入选项: ");

    switch (choice) {
        case 1:
            get_string_input("请输入新姓名: ", s->name, MAX_NAME_LEN);
            break;
        case 2:
            get_string_input("请输入新性别: ", s->gender, MAX_GENDER_LEN);
            break;
        case 3:
            s->age = get_int_input("请输入新年龄: ");
            while (s->age <= 0 || s->age > 150) {
                printf("年龄必须在1-150之间。\n");
                s->age = get_int_input("请重新输入年龄: ");
            }
            break;
        case 4:
            s->score = get_float_input("请输入新成绩: ");
            while (s->score < 0 || s->score > 100) {
                printf("成绩必须在0-100之间。\n");
                s->score = get_float_input("请重新输入成绩: ");
            }
            break;
        case 0:
            printf("修改已取消。\n");
            return;
        default:
            printf("无效选项，修改取消。\n");
            return;
    }
    printf("学生信息修改成功！\n");
}

/* 查询学生 */
void find_student(void) {
    printf("\n--- 查询学生 ---\n");
    printf("1. 按学号查询\n");
    printf("2. 按姓名查询\n");
    int choice = get_int_input("请选择查询方式: ");

    if (choice == 1) {
        char id[MAX_ID_LEN];
        get_string_input("请输入学号: ", id, MAX_ID_LEN);
        Student *s = find_student_by_id(id);
        if (s) {
            printf("查询结果：\n");
            print_student(s);
        } else {
            printf("未找到学号为 %s 的学生。\n", id);
        }
    } else if (choice == 2) {
        char name[MAX_NAME_LEN];
        get_string_input("请输入姓名: ", name, MAX_NAME_LEN);
        Student *s = find_student_by_name(name);
        if (s) {
            printf("查询结果：\n");
            print_student(s);
        } else {
            printf("未找到姓名为 %s 的学生。\n", name);
        }
    } else {
        printf("无效选项。\n");
    }
}

/* 打印单个学生信息 */
void print_student(const Student *s) {
    printf("学号: %s | 姓名: %s | 性别: %s | 年龄: %d | 成绩: %.2f\n",
           s->id, s->name, s->gender, s->age, s->score);
}

/* 显示所有学生 */
void display_all_students(void) {
    if (!head) {
        printf("当前没有学生记录。\n");
        return;
    }

    printf("\n--- 所有学生列表 ---\n");
    printf("%-15s %-15s %-8s %-5s %-8s\n", "学号", "姓名", "性别", "年龄", "成绩");
    printf("------------------------------------------------------\n");
    Student *cur = head;
    while (cur) {
        printf("%-15s %-15s %-8s %-5d %-8.2f\n",
               cur->id, cur->name, cur->gender, cur->age, cur->score);
        cur = cur->next;
    }
    printf("共 %d 名学生\n", count_students());
}

/* 统计学生人数 */
int count_students(void) {
    int count = 0;
    Student *cur = head;
    while (cur) {
        count++;
        cur = cur->next;
    }
    return count;
}

/* 比较函数：按学号 */
int compare_by_id(const void *a, const void *b) {
    const Student *sa = *(const Student**)a;
    const Student *sb = *(const Student**)b;
    return strcmp(sa->id, sb->id);
}

/* 比较函数：按姓名 */
int compare_by_name(const void *a, const void *b) {
    const Student *sa = *(const Student**)a;
    const Student *sb = *(const Student**)b;
    return strcmp(sa->name, sb->name);
}

/* 比较函数：按成绩（降序） */
int compare_by_score(const void *a, const void *b) {
    const Student *sa = *(const Student**)a;
    const Student *sb = *(const Student**)b;
    if (sa->score < sb->score) return 1;
    if (sa->score > sb->score) return -1;
    return 0;
}

/* 将链表转换为数组，排序后重建链表 */
void sort_list(int (*cmp)(const void*, const void*)) {
    int n = count_students();
    if (n == 0) {
        printf("没有学生可排序。\n");
        return;
    }

    // 创建指针数组
    Student **arr = (Student**)malloc(n * sizeof(Student*));
    if (!arr) {
        printf("内存分配失败！\n");
        return;
    }

    Student *cur = head;
    for (int i = 0; i < n; i++) {
        arr[i] = cur;
        cur = cur->next;
    }

    // 排序
    qsort(arr, n, sizeof(Student*), cmp);

    // 重建链表
    head = arr[0];
    for (int i = 0; i < n - 1; i++) {
        arr[i]->next = arr[i + 1];
    }
    arr[n - 1]->next = NULL;

    free(arr);
    printf("排序完成。\n");
}

/* 排序菜单 */
void sort_students(void) {
    printf("\n--- 排序 ---\n");
    printf("1. 按学号排序\n");
    printf("2. 按姓名排序\n");
    printf("3. 按成绩排序（降序）\n");
    int choice = get_int_input("请选择排序方式: ");

    switch (choice) {
        case 1: sort_list(compare_by_id); break;
        case 2: sort_list(compare_by_name); break;
        case 3: sort_list(compare_by_score); break;
        default: printf("无效选项。\n");
    }
}

/* 显示统计信息 */
void show_statistics(void) {
    if (!head) {
        printf("没有学生数据，无法统计。\n");
        return;
    }

    int count = count_students();
    float sum = 0, max_score = -1, min_score = 101;
    int pass_count = 0; // 及格（>=60）
    Student *cur = head;
    while (cur) {
        sum += cur->score;
        if (cur->score > max_score) max_score = cur->score;
        if (cur->score < min_score) min_score = cur->score;
        if (cur->score >= 60) pass_count++;
        cur = cur->next;
    }
    float avg = sum / count;
    float pass_rate = (float)pass_count / count * 100;

    printf("\n--- 统计信息 ---\n");
    printf("学生总数: %d\n", count);
    printf("平均成绩: %.2f\n", avg);
    printf("最高成绩: %.2f\n", max_score);
    printf("最低成绩: %.2f\n", min_score);
    printf("及格人数: %d\n", pass_count);
    printf("及格率: %.2f%%\n", pass_rate);
}

/* 保存数据到二进制文件 */
void save_to_file(void) {
    FILE *fp = fopen(DATA_FILE, "wb");
    if (!fp) {
        printf("无法打开文件 %s 进行写入。\n", DATA_FILE);
        return;
    }

    // 写入学生数量
    int count = count_students();
    fwrite(&count, sizeof(int), 1, fp);

    // 写入每个学生数据
    Student *cur = head;
    while (cur) {
        fwrite(cur, sizeof(Student) - sizeof(Student*), 1, fp); // 不写 next 指针
        cur = cur->next;
    }

    fclose(fp);
    printf("数据已保存到 %s。\n", DATA_FILE);
}

/* 从二进制文件加载数据 */
void load_from_file(void) {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) {
        printf("未找到数据文件 %s，启动新系统。\n", DATA_FILE);
        return;
    }

    // 释放现有链表
    free_list();

    int count;
    if (fread(&count, sizeof(int), 1, fp) != 1) {
        printf("读取文件格式错误。\n");
        fclose(fp);
        return;
    }

    for (int i = 0; i < count; i++) {
        Student *new_student = (Student*)malloc(sizeof(Student));
        if (!new_student) {
            printf("内存分配失败！\n");
            fclose(fp);
            return;
        }
        // 读取除 next 指针外的所有字段
        if (fread(new_student, sizeof(Student) - sizeof(Student*), 1, fp) != 1) {
            printf("读取学生数据失败。\n");
            free(new_student);
            fclose(fp);
            return;
        }
        new_student->next = head;
        head = new_student;
    }

    fclose(fp);
    printf("已从 %s 加载 %d 条学生记录。\n", DATA_FILE, count);
}

/* 释放整个链表 */
void free_list(void) {
    Student *cur = head;
    while (cur) {
        Student *next = cur->next;
        free(cur);
        cur = next;
    }
    head = NULL;
}