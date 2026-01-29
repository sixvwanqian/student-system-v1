#ifndef STUDENT_H// 第一步：检查STUDENT_H是否未定义
#define STUDENT_H// 第二步：如果未定义，立即定义（标记已包含）


#include <stdio.h>// 输入输出：printf/scanf
#include <stdlib.h>// 内存管理：malloc/free
#include <string.h>// 字符串处理：strcpy/strlen

// 定义名为Student的结构体类型
struct Student {
    char id[20];
    char name[20];
    char gender[10];
    int age;
    float score;
    struct Student* next;// 链表指针：指向"下一个Student节点"的指针（核心）
    //指针要指向什么类型的变量 / 对象，就必须定义成「该类型 +*」的指针格式
};

// 全局头指针
extern struct Student* head;//C 语言中，不同 .c 文件的变量默认是 “隔离” 的，如果想让多个文件操作同一个链表（比如 linklist.c 实现链表操作，main.c 调用这些操作），就需要把 head 定义为全局变量，并通过 extern 让其他文件访问。


//函数声明
void addStudent();
void showAllStudents();
void findStudent();
void deleteStudent();
void modfyStudent();//修改学生信息
void loadFromFile();//从文件加载学生信息到链表
void saveToFile();//把当前链表中的学生信息保存到文件
struct Student* findStudentById(char id[]);//查找学生功能
struct Student* findpreyById(char id[]);//查找前驱节点功能
void sortByScore();//按成绩排序学生功能


#endif// 第三步：结束条件编译块（必须配对）