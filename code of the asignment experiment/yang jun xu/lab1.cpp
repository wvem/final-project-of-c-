/*************************************************************
 * 实验一（人工编程）：vector 的使用
 * 题目：用 vector 管理一个班的学生成绩
 * 功能：1.录入成绩  2.显示全部  3.按总分排序
 *       4.统计信息  5.按学号查找  6.按学号删除  0.退出
 *************************************************************/
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>
using namespace std;

// 一个学生的信息
struct Student
{
    string id;        // 学号
    string name;      // 姓名
    int cppScore;     // C++ 成绩
    int mathScore;    // 数学成绩
    int englishScore; // 英语成绩
};

const int PASS_LINE = 60; // 及格线

// 求一个学生的总分
// 一开始写的是 getTotal(Student s) 传值，后来改成 const 引用，
// 这样不用拷贝整个结构体，效率高一些。
int getTotal(const Student &s)
{
    return s.cppScore + s.mathScore + s.englishScore;
}

// 求一个学生的平均分
double getAverage(const Student &s)
{
    return getTotal(s) / 3.0; // 注意这里必须写 3.0，写 3 就成了整数除法
}

// 打印菜单
void showMenu()
{
    cout << endl;
    cout << "================ 学生成绩管理 ================" << endl;
    cout << "   1. 录入学生成绩" << endl;
    cout << "   2. 显示全部学生" << endl;
    cout << "   3. 按总分从高到低排序" << endl;
    cout << "   4. 统计班级信息" << endl;
    cout << "   5. 按学号查找" << endl;
    cout << "   6. 按学号删除" << endl;
    cout << "   0. 退出程序" << endl;
    cout << "==============================================" << endl;
}

// 输入一科成绩，要求 0~100，不合法就一直让用户重新输入
int inputScore(const string &subject)
{
    int score;
    while (true)
    {
        cout << "请输入" << subject << "成绩(0-100)：";
        if (cin >> score && score >= 0 && score <= 100)
        {
            return score;
        }
        cout << "输入不合法，请重新输入！" << endl;
        cin.clear();           // 清掉错误状态
        cin.ignore(1024, '\n'); // 把这一行剩下的字符扔掉
    }
}

// 录入一个学生
void addStudent(vector<Student> &list)
{
    Student s;
    cout << "请输入学号：";
    cin >> s.id;
    cout << "请输入姓名：";
    cin >> s.name;
    s.cppScore = inputScore("C++");
    s.mathScore = inputScore("数学");
    s.englishScore = inputScore("英语");

    list.push_back(s); // vector 会自动变大，不用像数组那样先确定长度
    cout << "录入成功！当前共有 " << list.size() << " 名学生。" << endl;
}

// 求字符串在屏幕上占的宽度：一个汉字算 2 个字符宽
// （一开始直接用 setw，结果中文表头全部对不齐，
//   因为 setw 是按字节数补空格的，一个汉字在 UTF-8 里占 3 个字节）
int textWidth(const string &s)
{
    int width = 0;
    for (size_t i = 0; i < s.size(); i++)
    {
        unsigned char c = (unsigned char)s[i];
        if ((c & 0xC0) != 0x80) // 不是 UTF-8 的后续字节，说明是一个新字符的开头
        {
            width = width + (c < 128 ? 1 : 2);
        }
    }
    return width;
}

// 把平均分转成保留一位小数的字符串
string averageToString(double value)
{
    ostringstream out;
    out << fixed << setprecision(1) << value;
    return out.str();
}

// 输出字符串并补空格，让它占满 width 个字符宽
void printCell(const string &s, int width)
{
    cout << s;
    for (int i = textWidth(s); i < width; i++)
    {
        cout << ' ';
    }
}

// 显示全部学生
void printAll(const vector<Student> &list)
{
    if (list.empty())
    {
        cout << "还没有录入任何成绩！" << endl;
        return;
    }

    cout << fixed << setprecision(1);
    printCell("序号", 6);
    printCell("学号", 12);
    printCell("姓名", 10);
    printCell("C++", 8);
    printCell("数学", 8);
    printCell("英语", 8);
    printCell("总分", 8);
    printCell("平均分", 8);
    cout << endl;

    for (size_t i = 0; i < list.size(); i++)
    {
        printCell(to_string(i + 1), 6);
        printCell(list[i].id, 12);
        printCell(list[i].name, 10);
        printCell(to_string(list[i].cppScore), 8);
        printCell(to_string(list[i].mathScore), 8);
        printCell(to_string(list[i].englishScore), 8);
        printCell(to_string(getTotal(list[i])), 8);
        printCell(averageToString(getAverage(list[i])), 8);
        cout << endl;
    }
}

// 按总分从高到低排序（冒泡排序，直接交换整个结构体）
void sortByTotal(vector<Student> &list)
{
    if (list.size() < 2)
    {
        cout << "学生人数太少，不用排序。" << endl;
        return;
    }

    int n = (int)list.size(); // size() 返回的是 size_t，转成 int 好写循环
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (getTotal(list[j]) < getTotal(list[j + 1]))
            {
                Student temp = list[j]; // 用一个临时变量交换，和上课讲的一样
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }
    cout << "排序完成！" << endl;
}

// 统计班级信息
void showStatistics(const vector<Student> &list)
{
    if (list.empty())
    {
        cout << "还没有录入任何成绩！" << endl;
        return;
    }

    int sum = 0;
    int maxTotal = -1;
    int minTotal = 1000;
    string maxName, minName;
    int passCount = 0;

    for (size_t i = 0; i < list.size(); i++)
    {
        int total = getTotal(list[i]);
        sum = sum + total;

        if (total > maxTotal)
        {
            maxTotal = total;
            maxName = list[i].name;
        }
        if (total < minTotal)
        {
            minTotal = total;
            minName = list[i].name;
        }

        // 三科都不低于 60 分才算及格
        if (list[i].cppScore >= PASS_LINE &&
            list[i].mathScore >= PASS_LINE &&
            list[i].englishScore >= PASS_LINE)
        {
            passCount++;
        }
    }

    int n = (int)list.size();
    cout << fixed << setprecision(2);
    cout << "----------- 班级统计 -----------" << endl;
    cout << "学生人数：" << n << " 人" << endl;
    cout << "总分平均分：" << (double)sum / n << endl;
    cout << "最高总分：" << maxTotal << " 分（" << maxName << "）" << endl;
    cout << "最低总分：" << minTotal << " 分（" << minName << "）" << endl;
    cout << "及格人数：" << passCount << " 人，及格率："
         << passCount * 100.0 / n << "%" << endl;
}

// 按学号查找，找到返回下标，找不到返回 -1
int findById(const vector<Student> &list, const string &id)
{
    for (size_t i = 0; i < list.size(); i++)
    {
        if (list[i].id == id)
        {
            return (int)i;
        }
    }
    return -1;
}

void searchStudent(const vector<Student> &list)
{
    if (list.empty())
    {
        cout << "还没有录入任何成绩！" << endl;
        return;
    }

    string id;
    cout << "请输入要查找的学号：";
    cin >> id;

    int index = findById(list, id);
    if (index == -1)
    {
        cout << "没有找到学号为 " << id << " 的学生。" << endl;
        return;
    }

    cout << fixed << setprecision(1);
    cout << "找到学生：" << list[index].name << endl;
    cout << "  C++：" << list[index].cppScore
         << "  数学：" << list[index].mathScore
         << "  英语：" << list[index].englishScore << endl;
    cout << "  总分：" << getTotal(list[index])
         << "  平均分：" << getAverage(list[index]) << endl;
}

// 按学号删除
void deleteStudent(vector<Student> &list)
{
    if (list.empty())
    {
        cout << "还没有录入任何成绩！" << endl;
        return;
    }

    string id;
    cout << "请输入要删除的学号：";
    cin >> id;

    int index = findById(list, id);
    if (index == -1)
    {
        cout << "没有找到学号为 " << id << " 的学生，删除失败。" << endl;
        return;
    }

    // erase 需要迭代器，所以要用 begin() 加上下标
    // 注意：删除之后原来的迭代器就失效了，不能再使用
    string name = list[index].name;
    list.erase(list.begin() + index);
    cout << "已删除学生：" << name << "，剩余 " << list.size() << " 人。" << endl;
}

int main()
{
    vector<Student> list; // 用 vector 存学生，刚开始是空的
    int choice;

    cout << "欢迎使用学生成绩管理系统（vector 版）" << endl;
    showMenu(); // 菜单只在开头显示一次，之后只提示输入

    while (true)
    {
        cout << endl << "请选择(0-6)：";
        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(1024, '\n');
            cout << "请输入数字！" << endl;
            continue;
        }

        switch (choice)
        {
        case 1:
            addStudent(list);
            break;
        case 2:
            printAll(list);
            break;
        case 3:
            sortByTotal(list);
            printAll(list);
            break;
        case 4:
            showStatistics(list);
            break;
        case 5:
            searchStudent(list);
            break;
        case 6:
            deleteStudent(list);
            break;
        case 0:
            cout << "谢谢使用，再见！" << endl;
            return 0;
        default:
            cout << "没有这个选项！下面是菜单：" << endl;
            showMenu();
            break;
        }
    }

    return 0;
}
