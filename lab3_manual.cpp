#include <iostream>
#include <string>
#include <vector>
using namespace std;

#define PASSLINE 60

// 基类：账号
class Person {
public:
    Person(string i, string n, string p) {
        id = i;
        name = n;
        pwd = p;
    }

    // 虚析构：用基类指针 delete 的时候，派生类的析构也会被调用
    virtual ~Person() {
        cout << "[删除账号] " << name << endl;
    }

    bool checkPwd(string p) { return p == pwd; }
    string getId() { return id; }
    string getName() { return name; }
    void setPwd(string p) { pwd = p; }

    // 纯虚函数，派生类必须自己实现
    virtual string getRole() = 0;
    virtual void showMenu() = 0;
    virtual void run() = 0;

protected:
    string id;
    string name;
    string pwd;
};

// 学生
class Student : public Person {
public:
    Student(string i, string n, string p, string c) : Person(i, n, p) {
        className = c;
    }

    string getRole() { return "学生"; }
    string getClassName() { return className; }

    void addScore(double s) { scores.push_back(s); }

    double getSum() {
        double sum = 0;
        for (int i = 0; i < (int)scores.size(); i++) sum += scores[i];
        return sum;
    }

    double getAverage() {
        if (scores.size() == 0) return 0;
        return getSum() / scores.size();
    }

    int getCount() { return (int)scores.size(); }
    void setScore(int k, double s) { scores[k] = s; }

    void showInfo() {
        cout << "学号:" << id << " 姓名:" << name << " 班级:" << className << " 成绩:";
        for (int i = 0; i < (int)scores.size(); i++) cout << " " << scores[i];
        cout << " 总分:" << getSum() << " 平均:" << getAverage() << endl;
    }

    void showMenu() {
        cout << endl << "--- 学生菜单 ---" << endl;
        cout << "1. 查看我的成绩" << endl;
        cout << "2. 修改密码" << endl;
        cout << "0. 退出登录" << endl;
        cout << "请选择: ";
    }

    void run() {
        while (1) {
            showMenu();
            int choice;
            cin >> choice;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                continue;
            }
            if (choice == 0) break;
            if (choice == 1) {
                showInfo();
            } else if (choice == 2) {
                string oldpwd, newpwd;
                cout << "原密码: ";
                cin >> oldpwd;
                cout << "新密码: ";
                cin >> newpwd;
                if (checkPwd(oldpwd)) {
                    setPwd(newpwd);
                    cout << "修改成功。" << endl;
                } else {
                    cout << "原密码错误。" << endl;
                }
            } else {
                cout << "无效选项。" << endl;
            }
        }
        cout << "已退出登录。" << endl;
    }

private:
    string className;
    vector<double> scores;
};

// 所有学生，教师要用
vector<Student*> allStudents;

// 教师
class Teacher : public Person {
public:
    Teacher(string i, string n, string p, string c) : Person(i, n, p) {
        className = c;
    }

    string getRole() { return "教师"; }

    void showMenu() {
        cout << endl << "--- 教师菜单（" << className << "）---" << endl;
        cout << "1. 查看我班学生" << endl;
        cout << "2. 修改学生成绩" << endl;
        cout << "0. 退出登录" << endl;
        cout << "请选择: ";
    }

    void run() {
        while (1) {
            showMenu();
            int choice;
            cin >> choice;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                continue;
            }
            if (choice == 0) break;
            if (choice == 1) {
                for (int i = 0; i < (int)allStudents.size(); i++) {
                    if (allStudents[i]->getClassName() == className) {
                        allStudents[i]->showInfo();
                    }
                }
            } else if (choice == 2) {
                string id;
                cout << "学生学号: ";
                cin >> id;
                bool found = false;
                for (int i = 0; i < (int)allStudents.size(); i++) {
                    // 只能改自己班的学生
                    if (allStudents[i]->getId() == id &&
                        allStudents[i]->getClassName() == className) {
                        found = true;
                        int k;
                        cout << "第几科: ";
                        cin >> k;
                        if (k < 1 || k > allStudents[i]->getCount()) {
                            cout << "科目号不对。" << endl;
                            break;
                        }
                        double s;
                        cout << "新成绩: ";
                        cin >> s;
                        if (s < 0 || s > 100) {
                            cout << "成绩不合法。" << endl;
                            break;
                        }
                        allStudents[i]->setScore(k - 1, s);
                        cout << "修改成功。" << endl;
                        allStudents[i]->showInfo();
                    }
                }
                if (!found) cout << "未找到该学生，或他不属于你带的班。" << endl;
            } else {
                cout << "无效选项。" << endl;
            }
        }
        cout << "已退出登录。" << endl;
    }

private:
    string className;
};

// 所有账号，管理员要用
vector<Person*> allUsers;

// 管理员
class Admin : public Person {
public:
    Admin(string i, string n, string p) : Person(i, n, p) {}

    string getRole() { return "管理员"; }

    void showMenu() {
        cout << endl << "--- 管理员菜单 ---" << endl;
        cout << "1. 查看全部账号" << endl;
        cout << "2. 重置密码" << endl;
        cout << "0. 退出登录" << endl;
        cout << "请选择: ";
    }

    void run() {
        while (1) {
            showMenu();
            int choice;
            cin >> choice;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                continue;
            }
            if (choice == 0) break;
            if (choice == 1) {
                for (int i = 0; i < (int)allUsers.size(); i++) {
                    cout << allUsers[i]->getId() << "  "
                         << allUsers[i]->getName() << "  "
                         << allUsers[i]->getRole() << endl;
                }
            } else if (choice == 2) {
                string id, pwd;
                cout << "账号: ";
                cin >> id;
                cout << "新密码: ";
                cin >> pwd;
                bool found = false;
                for (int i = 0; i < (int)allUsers.size(); i++) {
                    if (allUsers[i]->getId() == id) {
                        allUsers[i]->setPwd(pwd);
                        found = true;
                        cout << "重置成功。" << endl;
                    }
                }
                if (!found) cout << "账号不存在。" << endl;
            } else {
                cout << "无效选项。" << endl;
            }
        }
        cout << "已退出登录。" << endl;
    }
};

// 学生类里需要按科目改成绩，加两个小函数
int main() {
    // 准备数据
    Student* s1 = new Student("2025001", "张三", "123456", "计算机2501");
    s1->addScore(88);
    s1->addScore(76);
    s1->addScore(92);
    Student* s2 = new Student("2025002", "李四", "123456", "计算机2501");
    s2->addScore(55);
    s2->addScore(68);
    s2->addScore(47);

    Teacher* t1 = new Teacher("T001", "刘老师", "123456", "计算机2501");
    Admin* a1 = new Admin("A001", "系统管理员", "admin123");

    allStudents.push_back(s1);
    allStudents.push_back(s2);
    allUsers.push_back(s1);
    allUsers.push_back(s2);
    allUsers.push_back(t1);
    allUsers.push_back(a1);

    cout << "演示账号：A001/admin123（管理员）  T001/123456（教师）  2025001/123456（学生）" << endl;

    // 登录
    while (1) {
        string id, pwd;
        cout << endl << "请输入账号（输入 0 退出）: ";
        cin >> id;
        if (id == "0") break;
        cout << "请输入密码: ";
        cin >> pwd;

        Person* user = NULL;
        for (int i = 0; i < (int)allUsers.size(); i++) {
            if (allUsers[i]->getId() == id) {
                user = allUsers[i];
                break;
            }
        }

        if (user == NULL) {
            cout << "账号不存在。" << endl;
            continue;
        }
        if (!user->checkPwd(pwd)) {
            cout << "密码错误。" << endl;
            continue;
        }

        cout << "登录成功，欢迎 " << user->getName()
             << "（" << user->getRole() << "）" << endl;
        user->run();   // 多态：不同角色进入不同的菜单
    }

    // 释放内存，顺便看看虚析构有没有生效
    for (int i = 0; i < (int)allUsers.size(); i++) {
        delete allUsers[i];
    }
    allUsers.clear();
    allStudents.clear();
    cout << "程序结束。" << endl;
    return 0;
}
