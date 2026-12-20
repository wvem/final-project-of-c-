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
	string grade;   // 年级，如 "2025"
	string name;    // 班级名，如 "C2501"
};

// 输入工具（声明，定义在 mainmenumanage.cpp）
// 输出 prompt 后读一整行；去掉 Windows 行尾的 \r；读取失败返回空串
string readLine(const string& prompt);
// 输出 prompt 后读一个 [low, high] 内的整数；非法输入会提示重输；输入结束返回 -1
int readInt(const string& prompt, int low, int high);

// 跨平台辅助函数（定义在 mainmenumanage.cpp）：Windows 用 cls/pause，其他平台用 ANSI/等待回车
void clearScreen();
void pauseScreen();

// 整个学生成绩管理系统的管理类：负责数据读写、查询统计、排名、报表和日志
class MainMenumanage {
public:
	// ==================== 一、构造与析构 ====================
	MainMenumanage();   // 构造函数：初始化 currentUser 为 NULL
	~MainMenumanage();  // 析构函数：delete accounts 中的全部账号对象

	// ==================== 二、程序流程（主菜单与登录） ====================
	void show_mainMenu(); // 显示主菜单（1.登录账号  0.退出程序）
	void ExitSystem();    // 输出“期待下次相见”，暂停后退出程序
	void run();           // 程序主循环：loadAll() 后显示主菜单，处理登录/退出
	void login();         // 登录：查找账号、检查禁用、密码最多输错 3 次；成功后进入对应角色菜单

	// ==================== 三、数据读取、保存与查找 ====================
	void loadAll();      // 启动时读入 accounts/subjects/grades/classes、各班成绩文件和 gpa.txt
	void saveAccounts(); // 写回 data/accounts.txt（账号 密码 角色 年级 班级 姓名 电话）
	void saveClasses();  // 写回 data/classes.txt（一行一个：年级 班级名）
	void saveClassFile(const string& cls); // 把某班学生和成绩写回 data/grades/<年级>/<班级>.txt
	Person* findAccount(const string& username); // 按账号在 accounts 中查找，找不到返回 NULL
	Student* findStudent(const string& id);      // 按学号在 students 中查找，找不到返回 NULL
	string gradeOfClass(const string& cls);      // 由班级名找所属年级，找不到返回空串
	vector<Student*> classStudents(const string& cls);   // 返回某班级的全部学生指针
	vector<Student*> gradeStudents(const string& grade); // 返回某年级的全部学生指针

	// ==================== 四、输出与展示（查询类） ====================
	void printSubjects();                  // 输出“科目：1.高等数学  2.概率论 ...”
	void printStudentLine(Student* s);     // 输出一个学生：学号/姓名/性别/班级、各科原始分与绩点、总分/平均分/平均绩点
	void printStudentsOf(const string& cls); // 输出某班级的全部学生（每个学生一行）
	void printClasses();                   // 按序号输出全部班级（年级 班级名）
	void showAllAccounts();                // 管理员：输出全部账号（账号、姓名、角色、年级班级、电话、启用状态）
	void showGlobalStats();                // 管理员：输出学生/教师/管理员人数、年级数、班级数、学生总分平均
	void showWarning(const string& cls);   // 成绩预警：列出不及格科目，以及总分低于班级平均 10 分以上的学生
	void showBarChart(const string& cls);  // 按平均分五段（<60、60-69、70-79、80-89、90-100）画 # 柱状图
	void searchStudent(const string& cls); // 输入关键字，按学号或姓名在本班模糊搜索并输出

	// ==================== 五、排名与统计计算 ====================
	double scoreOf(Student* s, int subject); // subject<0 返回总分，否则返回第 subject 科成绩（从 0 开始）
	int rankOf(vector<Student*> list, Student* target, int subject); // 在 list 中按总分/单科排名（同分按学号），返回 target 的 1 起名次
	void showRank(const string& cls, int subject);      // 询问升/降序，输出班级总分或单科排名
	void showGradeRank(const string& grade, int subject); // 询问升/降序，输出年级总分或单科排名
	void showClassStats(const string& cls); // 输出班级统计（总分/各科的平均、最高、最低、及格情况，及本班总分平均、本班人均绩点的年级名次）
	void showClassRankInGrade(const string& cls); // 输出本班总分平均在年级的排名及全年级班级总分排名顺序
	double subjectClassAverage(const string& cls, int subject);  // 某科班级平均分（该科成绩之和 ÷ 有该科成绩人数）
	int subjectClassRankInGrade(const string& cls, int subject); // 该科班级平均分在年级班级中的名次
	double classTotalAverage(const string& cls); // 班级总分平均（全班总分之和 ÷ 人数）
	int classCountInGrade(const string& grade);  // 该年级的班级数量
	int classRankInGrade(const string& cls);     // 班级总分平均在同年级班级中的名次

	// ==================== 六、成绩修改与账号管理 ====================
	void editScore(const string& cls);   // 教师修改某班某学生的某科成绩（0~100 校验），写回班级文件并记日志
	void addAccount();                   // 管理员新建账号（学生/教师/管理员）；学生还要录入性别和各科成绩，并同步写入班级文件
	void deleteAccount();                // 管理员删除账号；删除学生时同步更新 students 和班级文件
	void toggleAccount();                // 管理员禁用或启用账号，写回 accounts 并记日志
	void resetPassword();                // 管理员重置某账号密码（至少 6 位），写回 accounts 并记日志
	void changePassword(Person* p);      // 修改当前账号密码（先校验旧密码，新密码至少 6 位），写回 accounts 并记日志

	// ==================== 七、报表导出 ====================
	void exportStudentReport(Student* s);     // 导出个人报表 export_student_<学号>.txt（各科成绩与绩点、总分/平均、总分排名、绩点排名）
	void exportClassReport(const string& cls); // 导出班级报表 export_class_<班级>.txt（班级基本情况、各科平均及年级排名、学生成绩明细、学生总分排名、学生平均绩点排名）
	void exportGradeReport(const string& grade); // 导出年级报表 export_grade_<年级>.txt（班级汇总、班级总分平均/各科/人均绩点排名、学生总分排名、学生平均绩点排名）

	// ==================== 八、绩点计算与绩点排名 ====================
	double calcGpa(double score);   // 按 data/gpa.txt 的门槛分换算出该分数的绩点
	string formatGpa(double v);     // 把绩点格式化成两位小数的字符串（如 3.425 → "3.42"）
	double studentAverageGpa(Student* s);       // 学生平均绩点 = 该学生各科绩点的平均值；无成绩返回 0
	double classAverageGpa(const string& cls);  // 班级人均平均绩点 = 班内每个学生平均绩点的平均值
	int gpaRankOf(vector<Student*> list, Student* target); // 在 list 中按平均绩点排名（同绩点按学号），返回 1 起名次
	int classGpaRankInGrade(const string& cls); // 班级人均平均绩点在年级班级中的名次
	void showStudentDetail(Student* s); // 学生查看成绩：个人信息、各科原始分与绩点、总分/平均分/平均绩点、本人在班级和年级的平均绩点排名
	void showGpaRank(const string& cls);        // 输出某班每个学生的平均绩点排名
	void showGradeGpaRank(const string& grade); // 输出某年级每个学生的平均绩点排名
	void showClassGpaRankInGrade(const string& cls); // 输出本班人均平均绩点、在年级的名次及全年级各班级人均绩点顺序
	void showTeacherGpaRank(const string& cls); // 教师查看：本班学生平均绩点排名 + 本班人均平均绩点在年级的排名

	// ==================== 九、操作日志 ====================
	Person* currentUser;    // 当前登录的用户（登录成功时记录，退出时置 NULL）
	string currentName();   // 当前登录账号名，未登录返回 "-"
	string currentRole();   // 当前登录角色，未登录返回 "-"
	string getNowTime();    // 当前本地时间字符串（年-月-日 时:分:秒）
	void logAction(const string& who, const string& role, const string& action); // 以 ios::app 追加写 data/log.txt（时间 | 账号 | 角色 | 操作）
	bool showLog();         // 管理员查看日志：读到并显示返回 true，无日志文件返回 false
	void cleanLog();        // 清空 data/log.txt（ios::trunc），清空动作本身再记一条日志

	// ==================== 十、只读访问接口 ====================
	const vector<string>& getSubjects() { return subjects; } // 只读访问科目表
	const vector<ClassInfo>& getClasses() { return classList; } // 只读访问班级表

	// ==================== 十一、数据容器 ====================
	vector<Person*> accounts;    // 全部账号（按学生→教师→管理员稳定排序；由本类 new 创建，析构函数统一 delete）
	vector<Student*> students;   // 全部学生指针（指向 accounts 中的 Student 对象，不单独 delete）
	vector<string> subjects;     // 科目名列表
	vector<string> grades;       // 年级列表
	vector<ClassInfo> classList; // 班级列表（年级 + 班级名）

private:
	// ==================== 十二、绩点规则数据 ====================
	vector<double> gpaScores; // 绩点门槛分数（从 data/gpa.txt 读入，按成绩从高到低排列）
	vector<double> gpaValues; // 与门槛分数一一对应的绩点
};
