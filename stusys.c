#include <stdio.h>
#include <stdlib.h>
#include "list.h"

int main() {
    Classroom *cls = CreateList();
    if (cls == NULL) {
        printf("系统初始化失败！\n");
        return -1;
    }

    size_t key;
    while (1) {
        system("clear");
        printf("\t欢迎来到学生管理系统 1.0 版！\n");
        printf("1. 查看当前班级学生信息\n");
        printf("2. 添加学生\n");
        printf("3. 修改信息\n");
        printf("4. 删除信息\n");
        printf("5. 退出\n");

        key = my_scanf();
        system("clear");

        switch (key) {
            case 1:
                PrintList(cls);
                printf("\n按回车键返回...");
                ClearBuf();
                break;
            case 2:
                if (AddStudent(cls) >= 0)
                    printf("\n添加操作完成！\n");
                else
                    printf("\n添加失败（班级已满或错误）！\n");
                printf("按回车键返回...");
                ClearBuf();
                break;
            case 3:
                ModifyStudent(cls);
                printf("\n按回车键返回...");
                ClearBuf();
                break;
            case 4:
                if (DeletList(cls) == 1)
                    printf("\n删除成功！\n");
                else
                    printf("\n删除取消或失败。\n");
                printf("按回车键返回...");
                ClearBuf();
                break;
            case 5:
                printf("感谢使用！\n");
                DesList(&cls);
                return 0;
        }
    }
}

