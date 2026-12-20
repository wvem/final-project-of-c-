#include "student.h"
#include "mainmenumanage.h"
#include <cstdlib>
using namespace std;

//定义学生的输出函数（只输出个人信息，供登录后和查看成绩时复用）
void Student::showuser() {
    cout << "学号：" << p_username << "  姓名：" << getName()
        << "  性别：" << s_gender << "  年级：" << s_grade
        << "  班级：" << s_className << "  电话：" << p_phone << endl;
}
//定义学生账号的菜单显示
void Student::showMenu() {
    cout << endl << "------------ 学生菜单 ------------" << endl;
    cout << "1. 查看我的成绩" << endl;
    cout << "2. 查看班级总分排名" << endl;
    cout << "3. 查看单科排名" << endl;
    cout << "4. 查看班级统计" << endl;
    cout << "5. 查看年级总分排名" << endl;
    cout << "6. 查看年级单科排名" << endl;
    cout << "7. 查看平均绩点排名" << endl;
    cout << "8. 导出我的成绩报表" << endl;
    cout << "9. 修改登录密码" << endl;
    cout << "0. 退出登录" << endl;
    }

//学生运行函数
void Student::run(MainMenumanage& sys) {

    while (true) {
        system("cls");   // 进入菜单前清屏
        showMenu();//展示次级菜单

        //读取用户输入的选择
        int choice = readInt("请输入您想实现的功能序号：", 0, 9);
        if (choice == -1)    break;
        if (choice == 0)     break;

        //功能选择
        if (choice == 1) {
            sys.showStudentDetail(this);
            sys.logAction(sys.currentName(), sys.currentRole(), "查看我的成绩");
        }
        else if (choice == 2) {
            if (isInClass()) {
                sys.showRank(s_className, -1);
                sys.logAction(sys.currentName(), sys.currentRole(),
                    "查看班级总分排名：" + s_className);
            }
            else cout << "你还未分班，暂无成绩。" << endl;
        }
        else if (choice == 3) {
            if (!isInClass()) { cout << "你还未分班，暂无成绩。" << endl; continue; }
            sys.printSubjects();
            int k = readInt("查看第几科（1~" + to_string(s_scores.size()) + "）：",
                1, (int)s_scores.size());
            if (k != -1) {
                sys.showRank(s_className, k - 1);
                sys.logAction(sys.currentName(), sys.currentRole(),
                    "查看班级单科排名：" + s_className + " " + sys.getSubjects()[k - 1]);
            }
        }
        else if (choice == 4) {
            if (isInClass()) {
                sys.showClassStats(s_className);
                sys.logAction(sys.currentName(), sys.currentRole(),
                    "查看班级成绩统计：" + s_className);
            }
            else cout << "你还未分班。" << endl;
        }
        else if (choice == 5) {
            sys.showGradeRank(s_grade, -1);
            sys.logAction(sys.currentName(), sys.currentRole(), "查看年级总分排名：" + s_grade);
        }
        else if (choice == 6) {
            sys.printSubjects();
            int k = readInt("查看第几科（1~" + to_string(s_scores.size()) + "）：",
                1, (int)s_scores.size());
            if (k != -1) {
                sys.showGradeRank(s_grade, k - 1);
                sys.logAction(sys.currentName(), sys.currentRole(),
                    "查看年级单科排名：" + s_grade + " " + sys.getSubjects()[k - 1]);
            }
        }
        else if (choice == 7) {
            int t = readInt("1. 班级学生平均绩点排名  2. 年级学生平均绩点排名：", 1, 2);
            if (t == 1) {
                if (isInClass()) {
                    sys.showGpaRank(s_className);
                    sys.logAction(sys.currentName(), sys.currentRole(),
                        "查看班级学生平均绩点排名：" + s_className);
                }
                else cout << "你还未分班，暂无绩点排名。" << endl;
            }
            else if (t == 2) {
                sys.showGradeGpaRank(s_grade);
                sys.logAction(sys.currentName(), sys.currentRole(),
                    "查看年级学生平均绩点排名：" + s_grade);
            }
        }
        else if (choice == 8) sys.exportStudentReport(this);
        else if (choice == 9) sys.changePassword(this);
        system("pause");   // 一次操作结束后暂停
    }
    cout << "已退出登录。" << endl;
}

//整体设置学生的信息
void Student::setInfo(const string& name, const string& gender,
    const string& grade, const string& className) {
    setName(name);
    s_gender = gender;
    s_grade = grade;
    s_className = className;
}

//------------成绩相关函数-----------
//成绩总分函数
double Student::getTotal() {
    double sum = 0;
    for (size_t i = 0; i < s_scores.size(); i++) sum += s_scores[i];
    return sum;
}

//成绩平均分函数
double Student::getAverage() {
    if (s_scores.empty()) return 0;
    return getTotal() / s_scores.size();
}

//是否有不及格科目函数
bool Student::hasFailed() {
    for (size_t i = 0; i < s_scores.size(); i++)
        if (s_scores[i] < 60) return true;
    return false;
}

//修改科目成绩函数（可以选择第几科）
bool Student::setScore(int index, double value) {
    if (index < 0 || index >= (int)s_scores.size()) return false;
    if (value < 0 || value > 100) return false;
    s_scores[index] = value;
    return true;
}

//追加成绩函数
void Student::addScore(double value) { s_scores.push_back(value); }