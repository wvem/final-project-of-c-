#pragma once
#include<iostream>
#include<string>
#include<vector>
#include<sstream>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <ctime>
using namespace std;

class Person;
class Student;

// 一个班级 = 年级 + 班级名
struct ClassInfo {       
	string grade;
	string name;
};
// 输入工具（声明，定义在 mainmenumanage.cpp）
string readLine(const string& prompt);                 // 读一整行
int readInt(const string& prompt, int low, int high);  // 读范围内整数

class MainMenumanage {
public:
	    MainMenumanage();    // 构造函数
	   ~MainMenumanage();   // 析构函数


		void show_mainMenu();//主菜单显示函数
		void ExitSystem();//主菜单退出函数

		//程序主循环函数
		void run();

		void login();//登录函数

		//---------------------数据函数-------------------------
		//程序最开始，需要根据现有的账号文件开辟现有的这些账号的new内存
		//然后加载好账号数据，以便后续使用
		void loadAll();
		//----写回文件函数----
		//写回账号
		void saveAccounts();
		//写回班级
		void saveClasses();
		//写回班级文件
		void saveClassFile(const string& cls);
		//----读取时会用到检验数据合理性函数----
		//查找账号的函数
		Person* findAccount(const string& username);
		//查找学生的函数（返回student指针）
		Student* findStudent(const string& id);
		// 由班级名找到所属年级
		string gradeOfClass(const string& cls);
		//创建一个vector<Student*>返回值的函数，来放指定班级的学生
		vector<Student*> classStudents(const string& cls);
		
		//------------------输出数据相关函数--------------------
		//-----------------
		void printSubjects();
		//----------------------
		void printStudentLine(Student* s);
		void printStudentsOf(const string& cls);
		void printClasses();
		void showRank(const string& cls, int subject);
		void showClassStats(const string& cls);
		void showAllAccounts();
		void showGlobalStats();
		void showWarning(const string& cls);
		void showBarChart(const string& cls);
		void searchStudent(const string& cls);
		void editScore(const string& cls);
		
		vector<Student*> gradeStudents(const string& grade);
		double scoreOf(Student* s, int subject);          // subject=-1 总分
		int rankOf(vector<Student*> list, Student* target, int subject);
		void showGradeRank(const string& grade, int subject);
		void showClassRankInGrade(const string& cls);
		double subjectClassAverage(const string& cls, int subject);  // 某科班级平均分
		int subjectClassRankInGrade(const string& cls, int subject); // 该科班级平均分的年级排名
		double classTotalAverage(const string& cls);
		int classCountInGrade(const string& grade);
		int classRankInGrade(const string& cls);   // 总分平均在年级的排名
		// ------------------- 操作设置数据函数 ----------
		void addAccount();
		void deleteAccount();
		void toggleAccount();
		void resetPassword();
		void changePassword(Person* p);
		void exportStudentReport(Student* s);
		void exportClassReport(const string& cls);
		void exportGradeReport(const string& grade);
		double calcGpa(double score);
		//---------------操作日志相关函数-----------------
		//为记录当前操作人引入的函数
		Person* currentUser;    // 当前登录的用户（登录时记住，退出时清空）
		string currentName();   // 当前登录账号名，没登录返回 "-"
		string currentRole();   // 当前登录角色，没登录返回 "-"
		// 返回当前时间字符串
		string getNowTime();   
		// 写日志函数
		void logAction(const string& who, const string& role, const string& action);  
		// 管理员查看日志（输出日志）
		//使用bool类型是为了下一步清空日志做准备
		bool showLog();   
		//管理员函数查看完当前日志后，清空日志
		void cleanLog();

		const vector<string>& getSubjects() { return subjects; }
		const vector<string>& getGrades() { return grades; }
		const vector<ClassInfo>& getClasses() { return classList; }
		
		
		//-------------------数据用到的容器--------------
		//定义所需容器：
		//（一定注意！！！accounts账号文件里，只有老师和学生有年级和班级）超级管理员用 - -来分别代替年级和姓名
		vector<Person*> accounts;//账号列表
		vector<Student*> students;  // 所有学生（指向 accounts 里的对象）
		vector<string> subjects;     //科目列表
		vector<string> grades;          // 年级列表
		vector<ClassInfo> classList;    // 班级列表
private:
	    vector<double> gpaScores;   // 绩点门槛分数
        vector<double> gpaValues;   // 对应的绩点
};