#ifndef LIST_H
#define LIST_H

#include <stdio.h>
#include <stddef.h>   // size_t

/* ---------- 宏定义 ---------- */
#define MAX_STU     30      // 最大学生人数
#define MAX_NAME    21      // 姓名最大长度（含'\0'）
#define MAX_GENDER  7       // 性别最大长度（含'\0'）
#define MAX_NUM     5       // 学号最大长度（4个数字 + '\0'）

/* ---------- 结构体定义 ---------- */
typedef struct {
    char   num[MAX_NUM];
    char   name[MAX_NAME];
    char   gender[MAX_GENDER];
    float  grade;
} Student;

typedef struct {
    Student room[MAX_STU];
    int     index;          // 当前学生个数 = index + 1，初始为 -1
} Classroom;

/* ---------- 函数声明 ---------- */
Classroom* CreateList(void);
size_t     GetListLength(const Classroom *p);
int        IsListEmpty(const Classroom *p);
int        IsListFull(const Classroom *p);
void       PrintList(const Classroom *p);

int        AddStudent(Classroom *p);
int        DeletList(Classroom *p);
int        ModifyStudent(Classroom *p);

void       DesList(Classroom **p);

size_t     my_scanf(void);
void       ClearBuf(void);

#endif

