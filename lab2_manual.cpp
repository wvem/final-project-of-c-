#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

#define MAXSCORE 100
#define PASSLINE 60

// 分数类，重载 ++ 和 << >>
class Score {
public:
    Score() { score = 0; }
    Score(double s) { score = s; }

    // 前置++
    Score& operator++() {
        if (score < MAXSCORE) score = score + 1;
        return *this;
    }

    // 后置++，多一个 int 参数
    Score operator++(int) {
        Score tmp(*this);
        ++(*this);
        return tmp;
    }

    double getScore() const { return score; }

    // 输出运算符重载，必须写成非成员函数
    friend ostream& operator<<(ostream& out, const Score& s) {
        out << s.score;
        return out;
    }

    friend istream& operator>>(istream& in, Score& s) {
        in >> s.score;
        if (s.score < 0 || s.score > MAXSCORE) {
            in.setstate(ios::failbit);   // 成绩不对就让输入失败
        }
        return in;
    }

private:
    double score;
};

// 学生类
class Student {
public:
    Student() {}
    Student(string id, string n, string c) {
        idnum = id;
        name = n;
        className = c;
    }

    string getId() const { return idnum; }
    string getName() const { return name; }
    int getCount() const { return (int)scores.size(); }
    Score& getScore(int i) { return scores[i]; }

    void addScore(Score s) { scores.push_back(s); }

    double getSum() const {
        double sum = 0;
        for (int i = 0; i < (int)scores.size(); i++) {
            sum += scores[i].getScore();
        }
        return sum;
    }

    double getAverage() const {
        if (scores.size() == 0) return 0;
        return getSum() / scores.size();
    }

    bool hasFail() const {
        for (int i = 0; i < (int)scores.size(); i++) {
            if (scores[i].getScore() < PASSLINE) return true;
        }
        return false;
    }

    // 输出运算符重载：把一整条记录打印出来
    friend ostream& operator<<(ostream& out, const Student& s) {
        out << "学号:" << s.idnum << " 姓名:" << s.name << " 班级:" << s.className << " 成绩:";
        for (int i = 0; i < (int)s.scores.size(); i++) {
            out << " " << s.scores[i];
        }
        out << " 总分:" << s.getSum() << " 平均:" << s.getAverage();
        return out;
    }

    // 输入运算符重载：格式是 学号 姓名 班级 科目数 成绩1 成绩2 ...
    friend istream& operator>>(istream& in, Student& s) {
        int n;
        in >> s.idnum >> s.name >> s.className >> n;
        if (n <= 0) {
            in.setstate(ios::failbit);
            return in;
        }
        s.scores.clear();
        for (int i = 0; i < n; i++) {
            Score tmp;
            if (!(in >> tmp)) return in;
            s.scores.push_back(tmp);
        }
        return in;
    }

private:
    string idnum;
    string name;
    string className;
    vector<Score> scores;
};

int findstubyidnum(const vector<Student>& students, string id) {
    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].getId() == id) return i;
    }
    return -1;
}

// 录入一个学生（用 cin >> 学生，也就是 operator>>）
void addStudent(vector<Student>& students) {
    Student stu;
    cout << "请输入：学号 姓名 班级 科目数 成绩1 成绩2 ..." << endl;
    cin >> stu;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "输入格式不对，录入失败。" << endl;
        return;
    }
    if (findstubyidnum(students, stu.getId()) >= 0) {
        cout << "学号已存在，录入失败。" << endl;
        return;
    }
    students.push_back(stu);
    cout << "录入成功：" << students[students.size() - 1] << endl;
}

// 显示全部（用 operator<<）
void printAll(const vector<Student>& students) {
    if (students.size() == 0) {
        cout << "当前没有学生数据。" << endl;
        return;
    }
    for (int i = 0; i < (int)students.size(); i++) {
        cout << students[i] << endl;
    }
}

// 给某个学生某个科目加 1 分，用的是重载的 ++
void addOneScore(vector<Student>& students) {
    if (students.size() == 0) {
        cout << "当前没有学生数据。" << endl;
        return;
    }
    string id;
    cout << "请输入学号: ";
    cin >> id;
    int index = findstubyidnum(students, id);
    if (index < 0) {
        cout << "未找到该学号。" << endl;
        return;
    }
    int k;
    cout << "要给第几科加1分: ";
    cin >> k;
    if (k < 1 || k > students[index].getCount()) {
        cout << "科目号不对。" << endl;
        return;
    }
    Score old = students[index].getScore(k - 1)++;   // 后置++，先返回旧值
    cout << "加分成功，原分数是 " << old << "，现在是 "
         << students[index].getScore(k - 1) << endl;
}

// 统计
void showStatistics(const vector<Student>& students) {
    if (students.size() == 0) {
        cout << "当前没有学生数据。" << endl;
        return;
    }
    double sum = 0;
    int pass = 0;
    for (int i = 0; i < (int)students.size(); i++) {
        sum += students[i].getSum();
        if (!students[i].hasFail()) pass++;
    }
    cout << "===== 成绩统计 =====" << endl;
    cout << "人数: " << students.size() << endl;
    cout << "总分平均: " << sum / students.size() << endl;
    cout << "全科及格人数: " << pass << endl;
}

int main() {
    vector<Student> students;
    while (1) {
        cout << endl;
        cout << "===== 学生成绩管理（实验2） =====" << endl;
        cout << "1. 录入学生（cin >> 学生）" << endl;
        cout << "2. 显示全部（cout << 学生）" << endl;
        cout << "3. 给某科加1分（++）" << endl;
        cout << "4. 成绩统计" << endl;
        cout << "0. 退出" << endl;
        cout << "请选择: ";

        int choice;
        cin >> choice;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "请输入数字。" << endl;
            continue;
        }

        switch (choice) {
        case 1: addStudent(students); break;
        case 2: printAll(students); break;
        case 3: addOneScore(students); break;
        case 4: showStatistics(students); break;
        case 0:
            cout << "程序退出。" << endl;
            return 0;
        default:
            cout << "无效选项。" << endl;
        }
    }
    return 0;
}
