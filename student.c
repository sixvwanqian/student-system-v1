#include "student.h"//这是 C 语言中引入自定义头文件的标准写法，核心目的是把 student.h 里的所有内容 “复制粘贴” 到当前 .c 文件中

//初始化全局头指针
struct Student* head=NULL;


//添加学生
void addStudent() {
    //从程序的堆内存中，分配一块大小恰好能容纳一个 Student 结构体的内存空间
    struct Student* newStudent = (struct Student*)malloc(sizeof(struct Student));
   if (newStudent == NULL)
    {
        printf("内存分配失败！\n");
        return;
    }

    printf("请输入学生学号：");
    scanf("%s",newStudent->id);

    printf("请输入学生姓名：");
    scanf("%s",newStudent->name);

    printf("请输入学生性别：");
    scanf("%s",newStudent->gender);

    printf("请输入学生年龄：");
    scanf("%d",&newStudent->age);

    printf("请输入学生成绩：");
    scanf("%f",&newStudent->score);

    newStudent->next = head;

    //头插法插入链表（新节点始终插在链表最前面）
    if (head == NULL)
    {
     head = newStudent;
    } else {
        newStudent->next = head;
        head = newStudent;
    }

    printf("学生添加成功!\n");
    
}



//显示所有学生
void showAllStudents() {
    if (head == NULL)
    {
        printf("没有学生信息！\n");
        return;
    }

    struct Student* p = head;
    printf ("\n---- 学生列表 ----\n");
    printf ("学号\t姓名\t性别\t年龄\t成绩\n");

    while (p != NULL) {
        printf ("%s\t%s\t%s\t%d\t%.2f\n", 
            p->id, p->name, p->gender, p->age, p->score);
        p = p->next;
    }
    
    printf ("-----------------\n");

}



//查找学生
void findStudent() {
    if (head == NULL)
    {
        printf("没有学生信息！\n");
        return;
    }
    
    char searchID[20];
    printf("请输入需要查询的学生学号：");
    scanf("%s",searchID);

    struct Student* p = findStudentById(searchID);//调用查找函数，实现查找学生功能

    if(p!=NULL)
    {
        printf("找到了该学生！\n");
        printf("学号：%s\n",p->id);
        printf("姓名：%s\n",p->name);
        printf("性别：%s\n",p->gender);
        printf("年龄：%d\n",p->age);
        printf("成绩：%.2f\n",p->score);
        return; //找到后直接返回，结束函数
    }
    
    printf("未找到该学生！\n");
}



//删除学生
void deleteStudent(){
    if (head == NULL)
    {
        printf("没有学生信息！无法进行删除操作。\n");
        return;
    }
    
    char deleteID[20];
    printf("请输入需要删除的学生的学号：");
    scanf("%s",deleteID);

    struct Student*p = findStudentById(deleteID);
    struct Student*pre = findpreyById(deleteID);

    if(p!=NULL)
    {
        if (pre==NULL)
        {
            head = p->next;
        }
        else
        {
            pre->next = p->next;
        }
        free(p);
         printf("学生删除成功！\n");
        return;//删除成功后立即终止函数执行
    }
    printf("未找到该学生，无法删除！\n");
}



//修改学生信息
void modfyStudent()
{
    while (head == NULL){
    printf("没有学生信息！无法进行修改操作。\n");
    return;
    }

char modfyID[20];
printf("需要修改的学生的学号：\n");
scanf("%s",modfyID);

struct Student* p = findStudentById(modfyID);//调用查找函数，实现查找学生功能;

if (p!=NULL)
{
    printf("找到了该学生，该学生的原有信息：\n");
    printf("学号：%s\n",p->id);
    printf("姓名：%s\n",p->name);
    printf("性别：%s\n",p->gender);
    printf("年龄：%d\n",p->age);
    printf("成绩：%.2f\n",p->score);

    printf("请输入新的学生信息：\n");
    printf("学号：\n");
    scanf("%s",p->id);

    printf("姓名：\n");
    scanf("%s",p->name);
        
    printf("性别：\n");
    scanf("%s",p->gender);
        
    printf("年龄：\n");
    scanf("%d",&p->age);
        
    printf("成绩：\n");
    scanf("%f",&p->score);
        
    printf("学生信息修改成功！\n");
    return;//修改成功后立即终止函数执行
}
printf("未找到该学生，无法修改！\n");
return;
}



//把 students.txt 里的数据，读进链表
void loadFromFile()
{
    FILE* fp = fopen("students.txt","r");
    if (fp==NULL)
    {
        return;//文件不存在，直接返回NULL
    }
    while (1)
    {
        struct Student* s = (struct Student*)malloc(sizeof(struct Student));
       if (s==NULL)
       {
        break;//内存分配失败，退出循环
       }
       
       int res = fscanf(fp,"%s %s %s %d %f",s->id,s->name,s->gender,&s->age,&s->score);
       
       if (res!=5)
       {
        free(s);
        break;//文件读取完成 或 读取失败，退出循环
       }
       s->next = head;//头插法
       head = s;

    }
    fclose(fp);//关闭文件
}


//把链表里的学生，写进 students.txt 文件
void saveToFile()
{
    FILE* fp = fopen("students.txt","w");//"w"的含义：文件不存在-创建  文件存在清空原内容再写入
    if (fp==NULL)
    {
        printf("无法打开文件进行保存！\n");
        return;
    }

    struct Student* p = head;
    while (p!=NULL)
     {
        fprintf (fp,"%s %s %s %d %.2f\n",p->id,p->name,p->gender,p->age,p->score);
        p=p->next;
    }
    
    fclose(fp);//关闭文件
}


//按学号查找学生，返回该学生节点的指针
struct Student* findStudentById(char id[])
{
    struct Student* p = head;

    while (p != NULL)
    {
        if (strcmp(p->id,id)==0)
        {
            return p;//找到了，返回该学生节点的指针
        }
        p=p->next;
    }
    return NULL;//未找到，返回值为NULL
}


//按学号查找前驱节点，返回该前驱节点的指针
struct Student* findpreyById(char id[])
{
    struct Student* p = head;
    struct Student* pre = NULL;
    while (p != NULL)
    {
        if (strcmp(p->id,id)==0)
        {
            return pre;//找到了，返回该前驱节点的指针
        }
        pre = p;
        p=p->next;
    }

    return NULL;//未找到，返回值为NULL
}


//按成绩排序学生功能（冒泡排序）
void sortByScore()
{
    if (head == NULL || head->next==NULL)
    {
        printf("没有学生或只有一个学生无法排序！\n");
        return;
    }
    
    int swapped;//定义标记变量
    do
    {
        swapped = 0;//标记变量置零
        struct Student* p=head;
        struct Student* q=NULL;
        if(p->next != NULL)//确保有下一个节点
        {
            q = p->next;//q 指向下一个节点
            if (q->score>p->score)
            {
                struct Student temp = *p;
                *p = *q;
                *q = temp;

                //调整指针
                struct Student* tempnext = p->next;
                p->next = q->next;
                q->next = tempnext;

                swapped = 1;//发生交换，标记变量置1
            }
            
            p = p->next;
        }
        
    } while (swapped);
    
}