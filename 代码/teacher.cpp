#include "teacher.h"
#include "mainmenumanage.h"
#include <cstdlib>
using namespace std;

//打印教师信息
void Teacher::showuser() {
    cout << "工号：" << p_username << "  姓名：" << getName()
        <<"负责年级：" <<t_grade<< "  负责班级：" << t_className << endl
        <<"联系电话："<<p_phone<<endl;
}

//教师次级菜单
void Teacher::showMenu() {
    cout << endl << "------------ 教师菜单（" << t_grade << " " << t_className
        << "）------------" << endl;
    cout << "1. 查看本班学生" << endl;
    cout << "2. 修改学生成绩" << endl;
    cout << "3. 班级总分排名" << endl;
    cout << "4. 班级单科排名" << endl;
    cout << "5. 班级成绩统计" << endl;
    cout << "6. 搜索本班学生" << endl;
    cout << "7. 成绩预警" << endl;
    cout << "8. 分数段柱状图" << endl;
    cout << "9. 导出班级成绩单" << endl;
    cout << "10. 年级总分排名" << endl;
    cout << "11. 年级单科排名" << endl;
    cout << "12. 导出年级报表" << endl;
    cout << "13. 查看平均绩点排名" << endl;
    cout << "14. 修改登录密码" << endl;
    cout << "0. 退出登录" << endl;
}

//教师运行函数
void Teacher::run(MainMenumanage& sys) {
 
    while (true) {
        system("cls");   // 进入菜单前清屏
        showMenu();
        //读取用户输入的选择
        int choice = readInt("请输入您想实现的功能序号：", 0, 14);   
        if (choice == 0)     break;
        if (choice == -1)    break;

        if (choice == 1) {
            sys.printStudentsOf(t_className);
            sys.logAction(sys.currentName(), sys.currentRole(), "查看本班学生：" + t_className);
        }
        else if (choice == 2) sys.editScore(t_className);
        else if (choice == 3) {
            sys.showRank(t_className, -1);
            sys.logAction(sys.currentName(), sys.currentRole(), "查看班级总分排名：" + t_className);
        }
        else if (choice == 4) {
            sys.printSubjects();
            int k = readInt("查看第几科（1~" + to_string(sys.getSubjects().size()) + "）：",
                1, (int)sys.getSubjects().size());
            if (k != -1) {
                sys.showRank(t_className, k - 1);
                sys.logAction(sys.currentName(), sys.currentRole(),
                    "查看班级单科排名：" + t_className + " " + sys.getSubjects()[k - 1]);
            }
        }
        else if (choice == 5) {
            sys.showClassStats(t_className);
            sys.logAction(sys.currentName(), sys.currentRole(), "查看班级成绩统计：" + t_className);
        }
        else if (choice == 6) sys.searchStudent(t_className);
        else if (choice == 7) {
            sys.showWarning(t_className);
            sys.logAction(sys.currentName(), sys.currentRole(), "查看成绩预警：" + t_className);
        }
        else if (choice == 8) {
            sys.showBarChart(t_className);
            sys.logAction(sys.currentName(), sys.currentRole(), "查看分数段柱状图：" + t_className);
        }
        else if (choice == 9) sys.exportClassReport(t_className);
        else if (choice == 10) {
            sys.showGradeRank(t_grade, -1);
            sys.logAction(sys.currentName(), sys.currentRole(), "查看年级总分排名：" + t_grade);
        }
        else if (choice == 11) {
            sys.printSubjects();
            int k = readInt("查看第几科（1~" + to_string(sys.getSubjects().size()) + "）：",
                1, (int)sys.getSubjects().size());
            if (k != -1) {
                sys.showGradeRank(t_grade, k - 1);
                sys.logAction(sys.currentName(), sys.currentRole(),
                    "查看年级单科排名：" + t_grade + " " + sys.getSubjects()[k - 1]);
            }
        }
        else if (choice == 12) sys.exportGradeReport(t_grade);
        else if (choice == 13) {
            sys.showTeacherGpaRank(t_className);
            sys.logAction(sys.currentName(), sys.currentRole(),
                "查看平均绩点排名（本班及年级）：" + t_className);
        }
        else if (choice == 14) sys.changePassword(this);
        system("pause");   // 一次操作结束后暂停
    }
    cout << "已退出登录。" << endl;
}