#pragma once
#include "person.h"

class Teacher : public Person {
public:
    //构造函数
    Teacher(const string& username, const string& password,
        const string& grade, const string& managedClass,
        const string& name = "教师姓名未录入", const string& phone = "教师联系方式未录入")
        : Person(username, password, "teacher", name, phone),
        t_grade(grade), t_className(managedClass) {
    }
   //重写函数
    void showuser();
    void showMenu() ;
    void run(MainMenumanage& sys);//运行的函数

    //输出成员管理年级的函数
    string getGrade() { return t_grade; }
    //输出成员管理班级的函数
    string getManagedClass() { return t_className; }
private:
    string t_className;
    string t_grade;
};