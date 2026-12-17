/*************************************************************
 * 实验二（人工编程）：以引用为参数的函数重载
 * 内容：成绩管理系统中的"成绩调整"模块。
 *      用同名函数处理 int（分数）、double（绩点）、
 *      char（等级）、string（姓名）和 Student（学生记录），
 *      参数用引用，让函数内部修改能带回主函数。
 *************************************************************/
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// 学生记录（实验二只用到姓名和两科成绩）
struct Student
{
    string name;
    int cppScore;
    int mathScore;

    int getTotal() const
    {
        return cppScore + mathScore;
    }
};

// ============================================================
// 一、同一函数名 swapScore，参数类型不同 —— 函数重载
//     参数都是引用，交换后主函数里的实参真的变了
// ============================================================
void swapScore(int &a, int &b)
{
    int temp = a;
    a = b;
    b = temp;
}

void swapScore(double &a, double &b)
{
    double temp = a;
    a = b;
    b = temp;
}

void swapScore(char &a, char &b)
{
    char temp = a;
    a = b;
    b = temp;
}

void swapScore(string &a, string &b)
{
    string temp = a;
    a = b;
    b = temp;
}

void swapScore(Student &a, Student &b)
{
    Student temp = a;
    a = b;
    b = temp;
}

// ============================================================
// 二、同一函数名 addBonus，参数个数不同 —— 也是函数重载
// ============================================================
void addBonus(int &score) // 默认加 5 分
{
    score = score + 5;
    if (score > 100)
    {
        score = 100;
    }
}

void addBonus(int &score, int bonus) // 指定加多少分
{
    score = score + bonus;
    if (score > 100)
    {
        score = 100;
    }
    if (score < 0)
    {
        score = 0;
    }
}

void addBonus(double &gpa) // double 版本的加分
{
    gpa = gpa + 2.5;
    if (gpa > 100)
    {
        gpa = 100;
    }
}

// ============================================================
// 三、printScore：普通引用和 const 引用重载
//     普通引用参数可以改实参；const 引用参数只读，不会改实参
// ============================================================
void printScore(int &score)
{
    cout << "  [调用 printScore(int &)] 分数 = " << score
         << "（普通引用，可修改）" << endl;
}

void printScore(const int &score)
{
    cout << "  [调用 printScore(const int &)] 分数 = " << score
         << "（const 引用，只读）" << endl;
}

void printScore(const double &gpa)
{
    cout << fixed << setprecision(2);
    cout << "  [调用 printScore(const double &)] 绩点 = " << gpa << endl;
}

// ============================================================
// 四、传值和传引用的区别
// ============================================================
void addByValue(int score) // 传值：改的是副本
{
    score = score + 10;
    cout << "  addByValue 函数内部：score = " << score << endl;
}

void addByRef(int &score) // 传引用：改的是实参本身
{
    score = score + 10;
    cout << "  addByRef  函数内部：score = " << score << endl;
}

// ============================================================
// 演示函数
// ============================================================
void demoSwap()
{
    cout << "\n【演示 1】用重载的 swapScore 交换不同类型的成绩" << endl;

    int a = 88, b = 95;
    cout << "  int  交换前：a = " << a << "，b = " << b << endl;
    swapScore(a, b);
    cout << "  int  交换后：a = " << a << "，b = " << b << endl;

    double g1 = 3.20, g2 = 4.00;
    cout << fixed << setprecision(2);
    cout << "  double 交换前：" << g1 << "，" << g2 << endl;
    swapScore(g1, g2);
    cout << "  double 交换后：" << g1 << "，" << g2 << endl;

    char lv1 = 'B', lv2 = 'A';
    cout << "  char 交换前：" << lv1 << "，" << lv2 << endl;
    swapScore(lv1, lv2);
    cout << "  char 交换后：" << lv1 << "，" << lv2 << endl;

    string n1 = "张三", n2 = "李四";
    cout << "  string 交换前：" << n1 << "，" << n2 << endl;
    swapScore(n1, n2);
    cout << "  string 交换后：" << n1 << "，" << n2 << endl;

    Student s1 = {"张三", 88, 92};
    Student s2 = {"李四", 76, 68};
    cout << "  Student 交换前：" << s1.name << "(" << s1.getTotal() << "分) "
         << s2.name << "(" << s2.getTotal() << "分)" << endl;
    swapScore(s1, s2);
    cout << "  Student 交换后：" << s1.name << "(" << s1.getTotal() << "分) "
         << s2.name << "(" << s2.getTotal() << "分)" << endl;

    cout << "  结论：函数名相同、参数类型不同，编译器按实参类型自动选择版本。" << endl;
}

void demoBonus()
{
    cout << "\n【演示 2】用引用参数给成绩加分" << endl;

    int score = 88;
    cout << "  加分前 score = " << score << endl;
    addBonus(score);
    cout << "  调用 addBonus(score) 后 score = " << score << "（参数个数不同）" << endl;
    addBonus(score, 8);
    cout << "  调用 addBonus(score, 8) 后 score = " << score << "（两个参数）" << endl;

    double gpaScore = 92.5;
    cout << "  double 加分前：" << fixed << setprecision(1) << gpaScore << endl;
    addBonus(gpaScore);
    cout << "  double 加分后：" << gpaScore << "（类型不同）" << endl;

    int full = 98;
    addBonus(full, 10);
    cout << "  98 分再加 10 分，被限制为：" << full << "（不能超过 100）" << endl;
}

void demoConst()
{
    cout << "\n【演示 3】普通引用与 const 引用重载" << endl;

    int score = 77;
    const int fullScore = 100;

    printScore(score);     // 非 const 左值，优先匹配 int &
    printScore(fullScore); // const 左值，只能匹配 const int &
    printScore(100);       // 字面量是临时量，只能绑定 const 引用

    printScore(3.85); // double 版本

    cout << "  说明：const 对象和字面量只能绑定到 const 引用上。" << endl;
}

void demoValueRef()
{
    cout << "\n【演示 4】传值和传引用的区别" << endl;

    int score1 = 60;
    cout << "  原始 score1 = " << score1 << endl;
    addByValue(score1);
    cout << "  调用 addByValue 之后 score1 = " << score1 << "（没变，改的是副本）" << endl;

    int score2 = 60;
    cout << "  原始 score2 = " << score2 << endl;
    addByRef(score2);
    cout << "  调用 addByRef 之后 score2 = " << score2 << "（变了，改的是实参）" << endl;
}

void demoSort()
{
    cout << "\n【演示 5】用引用参数交换整条学生记录，实现按总分排序" << endl;

    Student list[4] = {
        {"张三", 88, 92},
        {"李四", 76, 68},
        {"王五", 95, 88},
        {"赵六", 59, 72}};

    cout << "  排序前：";
    for (int i = 0; i < 4; i++)
    {
        cout << list[i].name << "(" << list[i].getTotal() << ") ";
    }
    cout << endl;

    // 冒泡排序，交换时调用 swapScore(Student &, Student &)
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3 - i; j++)
        {
            if (list[j].getTotal() < list[j + 1].getTotal())
            {
                swapScore(list[j], list[j + 1]);
            }
        }
    }

    cout << "  排序后：";
    for (int i = 0; i < 4; i++)
    {
        cout << list[i].name << "(" << list[i].getTotal() << ") ";
    }
    cout << endl;
    cout << "  说明：数组元素 list[j] 本身就是左值，可以直接绑定到 Student & 参数。"
         << endl;
}

void showMenu()
{
    cout << "\n========== 实验二：引用参数与函数重载 ==========" << endl;
    cout << "   1. 交换不同类型的成绩（swapScore 重载）" << endl;
    cout << "   2. 给成绩加分（addBonus 重载）" << endl;
    cout << "   3. const 引用与普通引用的重载" << endl;
    cout << "   4. 传值和传引用的区别" << endl;
    cout << "   5. 用引用交换学生记录并排序" << endl;
    cout << "   0. 退出" << endl;
    cout << "================================================" << endl;
}

int main()
{
    int choice;

    cout << "实验二：以引用为参数的函数重载（人工版）" << endl;
    showMenu(); // 菜单只在开头显示一次

    while (true)
    {
        cout << endl << "请选择(0-5)：";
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
            demoSwap();
            break;
        case 2:
            demoBonus();
            break;
        case 3:
            demoConst();
            break;
        case 4:
            demoValueRef();
            break;
        case 5:
            demoSort();
            break;
        case 0:
            cout << "程序结束。" << endl;
            return 0;
        default:
            cout << "没有这个选项！下面是菜单：" << endl;
            showMenu();
            break;
        }
    }
    return 0;
}

/* ------------------------------------------------------------
   附：下面这种写法会编译报错，因为在"引用"和"传值"之间
   编译器无法判断该调用哪一个（二义性），所以不能这样重载：

   void showScore(int score);    // 传值
   void showScore(int &score);   // 引用

   int x = 90;
   showScore(x);   // 报错：call of overloaded 'showScore(int&)' is ambiguous

   改成"普通引用 + const 引用"就没有问题，见 printScore。
   ------------------------------------------------------------ */
