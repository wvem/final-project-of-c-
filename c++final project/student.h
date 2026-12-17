#pragma once
#include "person.h"
class MainMenumanage;

class Student: public Person {
public:
    //构造函数
    Student(const string& username, const string& password,
        const string& name = "学生姓名未录入", const string& gender = "学生性别未知",const string & phone = "学生联系方式未录入")
        //这里是因为person没有默认无参构造函数（有了一个有参构造）；但是由于父类需要先构造，所以这里得构造一下
        : Person(username, password, "student", name,phone),
        //剩下就是直接有参构造了
        s_gender(gender), s_grade("未分年级"), s_className("未分班") { }
    //简单的重写
    void showuser() ;
    void showMenu() ;
    void run(MainMenumanage& sys);

    //---------读取函数----------
    //用 vector<double>&引用接收s_scores，方便外部访问
    vector<double>& getScores() { return s_scores; }
    //输出总分
    double getTotal();
    //输出平均分
    double getAverage();
    //输出学生性别
    string getGender() { return s_gender; }
    //输出学生班级
    string getClassName() { return s_className; }
    //输出学生年级
    string getGrade() { return s_grade; }
    //是否有不及格的函数
    bool hasFailed();
    //是否分班查询函数
    bool isInClass() { return s_className != "未分班"; }

    //-----设置成员属性的函数，方便外部设置--------
    //成绩修改（修改第几门的成绩）
    bool setScore(int index, double value);
    //追加一门成绩的函数
    void addScore(double value);
    
    //修改班级信息
    void setClassName(const string& c) { s_className = c; }
    
    //整体设置成员信息
    void setInfo(const string& name, const string& gender, const string& grade, const string& cls);
private:
    string s_gender;
    string s_className;
    string s_grade;
    vector<double> s_scores;
};