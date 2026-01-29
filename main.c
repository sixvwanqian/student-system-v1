#include"student.h"

int main() {
    loadFromFile();//程序启动时，从文件加载学生信息到链表
    int choice;

    while (1)
    {
        printf("\n学生管理系统\n");
        printf("1.添加学生\n");
        printf("2.显示所有学生\n");
        printf("3.按学号查找学生\n");
        printf("4.删除学生\n");
        printf("5.修改学生信息\n");
        printf("6.按成绩排序学生\n");
        printf("7.退出系统\n");
        printf("请输入你的选择：");
        scanf("%d",&choice);

        switch (choice) {
            case 1:
            addStudent();
            break;
            case 2:
            showAllStudents();
            break;
            case 3:
            findStudent();
            break;
            case 4:
            deleteStudent();
            break;
            case 5:
            modfyStudent();
            break;
            case 6:
            sortByScore();
            saveToFile();
            printf("已排序完成，已保存到文件。\n");
            break;
            case 7:
            saveToFile();//退出系统前，把当前链表中的学生信息保存到文件
            printf("退出系统,再见！\n");
            exit(0);
            default:
            printf("无效选择，请重新输入。\n");
        }
    }
    
    return 0;
}