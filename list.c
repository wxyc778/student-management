#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "list.h"

/* ================================================================
 *  基础工具函数
 * ================================================================ */

/**
 * @brief  安全读取一个菜单选项 (1~5)
 * @return 返回用户输入的有效选项
 * @note   遇到 EOF 时直接退出程序
 */
size_t my_scanf(void) {
    char buf[256];
    size_t key;
    while (1) {
        printf("请输入指令 (1-5): ");
        if (fgets(buf, sizeof(buf), stdin) == NULL) {
            if (feof(stdin)) {
                printf("\n检测到 EOF，程序退出。\n");
                exit(0);
            }
            clearerr(stdin);
            printf("读取错误，请重新输入。\n");
            continue;
        }
        // 检查输入是否超长
        if (strchr(buf, '\n') == NULL) {
            printf("输入过长，请精简后重新输入。\n");
            ClearBuf();
            continue;
        }
        buf[strcspn(buf, "\n")] = '\0';

        char extra;
        if (sscanf(buf, "%zu %c", &key, &extra) == 1 && key >= 1 && key <= 5)
            return key;

        printf("输入不合法，请重新输入。\n");
    }
}

/**
 * @brief  清空标准输入缓冲区中的残留字符（直到换行符或 EOF）
 */
void ClearBuf(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

/* ================================================================
 *  班级管理函数
 * ================================================================ */

/**
 * @brief  创建一个新的班级（动态分配内存并初始化）
 * @return 指向新班级的指针，失败返回 NULL
 */
Classroom* CreateList(void) {
    Classroom *p = (Classroom*)calloc(1, sizeof(Classroom));
    if (p == NULL) {
        fprintf(stderr, "内存分配失败！\n");
        return NULL;
    }
    p->index = -1;          // 初始无学生
    return p;
}

/**
 * @brief  获取班级当前学生人数
 * @param  p  班级指针
 * @return 学生人数（0 表示班级为空或指针无效）
 */
size_t GetListLength(const Classroom *p) {
    if (p == NULL) return 0;
    return (size_t)(p->index + 1);
}

/**
 * @brief  判断班级是否为空
 * @param  p  班级指针
 * @return 1 为空，0 不为空，-1 表示无效指针
 */
int IsListEmpty(const Classroom *p) {
    if (p == NULL) return -1;
    return (p->index == -1) ? 1 : 0;
}

/**
 * @brief  判断班级是否已满
 * @param  p  班级指针
 * @return 1 已满，0 未满，-1 表示无效指针
 */
int IsListFull(const Classroom *p) {
    if (p == NULL) return -1;
    return (p->index + 1 == MAX_STU) ? 1 : 0;
}

/**
 * @brief  打印班级中所有学生的信息
 * @param  p  班级指针
 */
void PrintList(const Classroom *p) {
    if (p == NULL || IsListEmpty(p)) {
        printf("班级中没有学生信息。\n");
        return;
    }

    printf("学号\t姓名\t\t性别\t成绩\n");
    int total = (int)GetListLength(p);
    for (int i = 0; i < total; i++) {
        printf("%s\t%s\t\t%s\t%.2f\n",
               p->room[i].num,
               p->room[i].name,
               p->room[i].gender,
               p->room[i].grade);
    }
}

/**
 * @brief  批量添加学生（遇到 "over" 或满员时停止）
 * @param  p  班级指针
 * @return 成功添加的学生个数，-1 表示参数错误
 */
int AddStudent(Classroom *p) {
    if (p == NULL || IsListFull(p)) {
        printf("无法添加：班级已满或不存在。\n");
        return -1;
    }

    Student stu;
    char buf[256];
    int added = 0;

    printf("开始添加学生（输入 over 结束）\n");
    while (!IsListFull(p)) {
        printf("请输入第 %zu 个学生（学号 姓名 性别 成绩）：",
               GetListLength(p) + 1);

        if (fgets(buf, sizeof(buf), stdin) == NULL) {
            if (feof(stdin)) {
                printf("\n检测到 EOF，停止添加。\n");
                break;
            }
            clearerr(stdin);
            printf("读取错误，请重试。\n");
            continue;
        }
        if (strchr(buf, '\n') == NULL) {
            printf("输入过长，请精简后重新输入。\n");
            ClearBuf();
            continue;
        }
        buf[strcspn(buf, "\n")] = '\0';

        // 结束标志
        if (strcmp(buf, "over") == 0) {
            printf("用户终止添加。\n");
            break;
        }

        // 解析四个字段（限制宽度）
        if (sscanf(buf, "%4s %20s %6s %f",
                   stu.num, stu.name, stu.gender, &stu.grade) == 4) {

            // 学号必须是纯数字
            int valid = 1;
            for (size_t i = 0; stu.num[i]; i++) {
                if (!isdigit((unsigned char)stu.num[i])) {
                    valid = 0;
                    break;
                }
            }
            if (!valid || stu.num[0] == '\0') {
                printf("学号必须为纯数字，请重新输入。\n");
                continue;
            }

            // 安全复制到数组中
            p->index++;
            strncpy(p->room[p->index].num,     stu.num,    MAX_NUM - 1);
            strncpy(p->room[p->index].name,    stu.name,   MAX_NAME - 1);
            strncpy(p->room[p->index].gender,  stu.gender, MAX_GENDER - 1);
            // 确保字符串末尾有 '\0'
            p->room[p->index].num[MAX_NUM - 1]     = '\0';
            p->room[p->index].name[MAX_NAME - 1]   = '\0';
            p->room[p->index].gender[MAX_GENDER - 1] = '\0';
            p->room[p->index].grade = stu.grade;

            added++;
            printf("添加成功！当前人数：%zu\n", GetListLength(p));
        } else {
            printf("输入格式错误，请按格式重新输入。\n");
        }
    }

    if (IsListFull(p)) {
        printf("班级已满，无法继续添加。\n");
    }
    return added;
}

/**
 * @brief  根据学号删除学生（带确认提示）
 * @param  p  班级指针
 * @return 1 删除成功，0 取消或未找到，-1 班级为空
 */
int DeletList(Classroom *p) {
    if (p == NULL || IsListEmpty(p)) {
        printf("班级为空，无法删除。\n");
        return -1;
    }

    char buf[256];
    char aimNum[MAX_NUM];

    while (1) {
        printf("请输入要删除的学生学号（输入 over 退出）：");
        if (fgets(buf, sizeof(buf), stdin) == NULL) {
            if (feof(stdin)) {
                printf("\n检测到 EOF，退出删除。\n");
                return 0;
            }
            clearerr(stdin);
            printf("读取错误，请重试。\n");
            continue;
        }
        if (strchr(buf, '\n') == NULL) {
            printf("输入过长，请精简后重新输入。\n");
            ClearBuf();
            continue;
        }
        buf[strcspn(buf, "\n")] = '\0';

        if (strcmp(buf, "over") == 0) {
            printf("退出删除功能。\n");
            return 0;
        }

        if (sscanf(buf, "%4s", aimNum) != 1) {
            printf("学号格式错误，请重新输入。\n");
            continue;
        }

        // 查找学生
        int total = (int)GetListLength(p);
        int pos = -1;
        for (int i = 0; i < total; i++) {
            if (strcmp(p->room[i].num, aimNum) == 0) {
                pos = i;
                break;
            }
        }
        if (pos == -1) {
            printf("未找到学号为 %s 的学生。\n", aimNum);
            continue;
        }

        // 显示信息并确认
        printf("找到学生：%s  %s  %s  %.2f\n",
               p->room[pos].num, p->room[pos].name,
               p->room[pos].gender, p->room[pos].grade);
        printf("确认删除请按 1，取消请按 2：");
        int key = (int)my_scanf();   // my_scanf 用于 1~5，这里只关心 1 和 2
        if (key == 1) {
            // 将后续元素前移
            for (int i = pos; i < total - 1; i++) {
                p->room[i] = p->room[i + 1];
            }
            p->index--;
            printf("删除成功！当前人数：%zu\n", GetListLength(p));
            return 1;
        } else {
            printf("取消删除。\n");
            return 0;
        }
    }
}

/**
 * @brief  修改指定学号的学生信息（子菜单方式）
 * @param  p  班级指针
 * @return 1 操作完成，0 班级为空或异常退出
 */
int ModifyStudent(Classroom *p) {
    if (p == NULL || IsListEmpty(p)) {
        printf("班级为空，无法修改信息。\n");
        return 0;
    }

    char buf[256];
    char aimNum[MAX_NUM];

    while (1) {
        printf("请输入要修改的学生学号（输入 over 退出）：");
        if (fgets(buf, sizeof(buf), stdin) == NULL) {
            if (feof(stdin)) {
                printf("\n检测到 EOF，退出修改。\n");
                return 0;
            }
            clearerr(stdin);
            printf("读取错误，请重试。\n");
            continue;
        }
        if (strchr(buf, '\n') == NULL) {
            printf("输入过长，请精简后重新输入。\n");
            ClearBuf();
            continue;
        }
        buf[strcspn(buf, "\n")] = '\0';

        if (strcmp(buf, "over") == 0) {
            printf("退出修改功能。\n");
            return 1;
        }

        if (sscanf(buf, "%4s", aimNum) != 1) {
            printf("学号格式错误，请重新输入。\n");
            continue;
        }

        // 查找学生
        int total = (int)GetListLength(p);
        int pos = -1;
        for (int i = 0; i < total; i++) {
            if (strcmp(p->room[i].num, aimNum) == 0) {
                pos = i;
                break;
            }
        }
        if (pos == -1) {
            printf("未找到学号为 %s 的学生，请重新输入。\n", aimNum);
            continue;
        }

        // 修改子菜单
        while (1) {
            printf("\n当前学生信息：\n");
            printf("学号：%s  姓名：%s  性别：%s  成绩：%.2f\n",
                   p->room[pos].num, p->room[pos].name,
                   p->room[pos].gender, p->room[pos].grade);
            printf("请选择要修改的字段：\n");
            printf("1. 修改学号\n");
            printf("2. 修改姓名\n");
            printf("3. 修改性别\n");
            printf("4. 修改成绩\n");
            printf("5. 返回上一级（重新输入学号）\n");
            printf("请输入选项：");

            char choice_buf[32];
            if (fgets(choice_buf, sizeof(choice_buf), stdin) == NULL) {
                if (feof(stdin)) {
                    printf("\n检测到 EOF，退出修改。\n");
                    return 0;
                }
                clearerr(stdin);
                printf("读取错误，请重试。\n");
                continue;
            }
            if (strchr(choice_buf, '\n') == NULL) {
                printf("输入过长，请重试。\n");
                ClearBuf();
                continue;
            }
            choice_buf[strcspn(choice_buf, "\n")] = '\0';

            int choice;
            char extra;
            if (sscanf(choice_buf, "%d %c", &choice, &extra) != 1 ||
                choice < 1 || choice > 5) {
                printf("无效选项，请重新输入。\n");
                continue;
            }

            if (choice == 5) {
                printf("返回上一级。\n");
                break;
            }

            printf("请输入新的值：");
            char new_val[256];
            if (fgets(new_val, sizeof(new_val), stdin) == NULL) {
                if (feof(stdin)) {
                    printf("\n检测到 EOF，退出修改。\n");
                    return 0;
                }
                clearerr(stdin);
                printf("读取错误，修改失败。\n");
                continue;
            }
            if (strchr(new_val, '\n') == NULL) {
                printf("输入过长，修改失败。\n");
                ClearBuf();
                continue;
            }
            new_val[strcspn(new_val, "\n")] = '\0';

            switch (choice) {
            case 1: {   // 修改学号
                if (strlen(new_val) >= MAX_NUM || strlen(new_val) == 0) {
                    printf("学号长度不合法（1-%d个数字）。\n", MAX_NUM - 1);
                    break;
                }
                // 纯数字检查
                int num_ok = 1;
                for (size_t i = 0; new_val[i]; i++) {
                    if (!isdigit((unsigned char)new_val[i])) {
                        num_ok = 0;
                        break;
                    }
                }
                if (!num_ok) {
                    printf("学号只能包含数字。\n");
                    break;
                }
                // 唯一性检查
                int dup = 0;
                for (int i = 0; i < total; i++) {
                    if (i != pos && strcmp(p->room[i].num, new_val) == 0) {
                        dup = 1;
                        break;
                    }
                }
                if (dup) {
                    printf("学号已存在，修改失败。\n");
                    break;
                }
                strncpy(p->room[pos].num, new_val, MAX_NUM - 1);
                p->room[pos].num[MAX_NUM - 1] = '\0';
                printf("学号修改成功。\n");
                break;
            }
            case 2: {   // 修改姓名
                if (strlen(new_val) >= MAX_NAME) {
                    printf("姓名过长（最多%d个字符）。\n", MAX_NAME - 1);
                    break;
                }
                strncpy(p->room[pos].name, new_val, MAX_NAME - 1);
                p->room[pos].name[MAX_NAME - 1] = '\0';
                printf("姓名修改成功。\n");
                break;
            }
            case 3: {   // 修改性别
                if (strlen(new_val) >= MAX_GENDER) {
                    printf("性别过长（最多%d个字符）。\n", MAX_GENDER - 1);
                    break;
                }
                strncpy(p->room[pos].gender, new_val, MAX_GENDER - 1);
                p->room[pos].gender[MAX_GENDER - 1] = '\0';
                printf("性别修改成功。\n");
                break;
            }
            case 4: {   // 修改成绩
                char *endptr;
                float grade = strtof(new_val, &endptr);
                if (*endptr != '\0' || endptr == new_val) {
                    printf("成绩格式错误，请输入数字。\n");
                    break;
                }
                if (grade < 0.0f || grade > 100.0f) {
                    printf("成绩应在 0 ~ 100 之间。\n");
                    break;
                }
                p->room[pos].grade = grade;
                printf("成绩修改成功。\n");
                break;
            }
            default:
                break;
            }
        }
    }
}

/**
 * @brief  销毁班级，释放内存并将外部指针置空
 * @param  p  班级指针的地址
 */
void DesList(Classroom **p) {
    if (p != NULL && *p != NULL) {
        free(*p);
        *p = NULL;
    }
}

