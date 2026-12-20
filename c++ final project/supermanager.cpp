#include "supermanager.h"
#include "mainmenumanage.h"
#include <cstdlib>
#include <iostream>
using namespace std;

void Supermanager::showuser() {
    cout << "账号：" << p_username << "  姓名：" << getName()
        << "  角色：超级管理员  电话：" << p_phone << endl;
}

void Supermanager::showMenu() {
    cout << endl << "------------ 管理员菜单 ------------" << endl;
    cout << "1. 查看全部账号" << endl;
    cout << "2. 新建账号" << endl;
    cout << "3. 删除账号" << endl;
    cout << "4. 禁用 / 启用账号" << endl;
    cout << "5. 重置账号密码" << endl;
    cout << "6. 全校统计" << endl;
    cout << "7. 查看某个班级成绩" << endl;
    cout << "8. 修改登录密码" << endl;
    cout << "9. 查看操作日志" << endl;
    cout << "0. 退出登录" << endl;
}

void  Supermanager::showcleanlogmenu() {
    cout << endl << "------------ 是否选择清空操作日志 ------------" << endl;
    cout << "1. 清空" << endl;
    cout << "0.不清空/返回" << endl;
}
void Supermanager::run(MainMenumanage& sys) {
    while (true) {
        system("cls");   // 进入菜单前清屏
        showMenu();
        int choice = readInt("请输入您想实现的功能序号：", 0, 9);
        if (choice == -1) break;
        if (choice == 0) break;
        if (choice == 1) {
            sys.showAllAccounts();
            sys.logAction(sys.currentName(), sys.currentRole(), "查看全部账号");
        }
        else if (choice == 2) sys.addAccount();
        else if (choice == 3) sys.deleteAccount();
        else if (choice == 4) sys.toggleAccount();
        else if (choice == 5) sys.resetPassword();
        else if (choice == 6) {
            sys.showGlobalStats();
            sys.logAction(sys.currentName(), sys.currentRole(), "查看全校统计");
        }
        else if (choice == 7) {
            sys.printClasses();
            int k = readInt("选择第几个班级：", 1, (int)sys.getClasses().size());
            if (k != -1) {
                sys.printStudentsOf(sys.getClasses()[k - 1].name);
                sys.logAction(sys.currentName(), sys.currentRole(),
                    "查看班级成绩：" + sys.getClasses()[k - 1].name);
            }
        }
        else if (choice == 8) sys.changePassword(this);
        else if (choice == 9) {
            if (sys.showLog()) {
                sys.logAction(sys.currentName(), sys.currentRole(), "查看操作日志");
                system("pause");
                system("cls");
                showcleanlogmenu();
                int choice2 = readInt("请输入您想实现的功能序号：", 0, 1);
                if (choice2 == 1) sys.cleanLog();
            }
        }
        system("pause");   // 一次操作结束后暂停
    }
    cout << "已退出登录。" << endl;
}