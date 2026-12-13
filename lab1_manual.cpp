#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

#define MAXSCORE 100
#define PASSLINE 60

class Student {
public:
    // 无参构造
    Student() {
        idnum = "";
        name = "未命名";
        gender = "";
        className = "";
        phonenum = "";
        count++;
        cout << "[构造] " << name << "，当前 " << count << " 个对象" << endl;
    }

    // 带参构造
    Student(string id, string n, string g, string c, string p) {
        idnum = id;
        name = n;
        gender = g;
        className = c;
        phonenum = p;
        count++;
        cout << "[构造] " << name << "，当前 " << count << " 个对象" << endl;
    }

    // 拷贝构造：vector 里存对象的时候会用到
    Student(const Student& s) {
        idnum = s.idnum;
        name = s.name;
        gender = s.gender;
        className = s.className;
        phonenum = s.phonenum;
        scores = s.scores;
        count++;
        cout << "[拷贝构造] " << name << "，当前 " << count << " 个对象" << endl;
    }

    // 析构函数
    ~Student() {
        count--;
        cout << "[析构] " << name << "，剩余 " << count << " 个对象" << endl;
    }

    string getId() const { return idnum; }
    string getName() const { return name; }

    void addScore(double s) { scores.push_back(s); }

    double getSum() const {
        double sum = 0;
        for (int i = 0; i < (int)scores.size(); i++) {
            sum += scores[i];
        }
        return sum;
    }

    double getAverage() const {
        if (scores.size() == 0) return 0;
        return getSum() / scores.size();
    }

    bool hasFail() const {
        for (int i = 0; i < (int)scores.size(); i++) {
            if (scores[i] < PASSLINE) return true;
        }
        return false;
    }

    int getSubjectCount() const { return (int)scores.size(); }
    double getScore(int i) const { return scores[i]; }

    // 输出一个学生
    void show() const {
        cout << "学号: " << idnum
             << "  姓名: " << name
             << "  性别: " << gender
             << "  班级: " << className
             << "  电话: " << phonenum
             << "  成绩: ";
        for (int i = 0; i < (int)scores.size(); i++) {
            cout << scores[i] << " ";
        }
        cout << " 总分: " << getSum()
             << " 平均分: " << getAverage() << endl;
    }

    static int getCount() { return count; }

private:
    string idnum;
    string name;
    string gender;
    string className;
    string phonenum;
    vector<double> scores;
    static int count;   // 记录一共有多少个对象
};

int Student::count = 0;

// 输入成绩，防止输错
double inputScore() {
    double v;
    while (1) {
        cin >> v;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "输入错误，请重新输入: ";
            continue;
        }
        if (v < 0 || v > MAXSCORE) {
            cout << "成绩必须在0-" << MAXSCORE << "之间，请重新输入: ";
            continue;
        }
        return v;
    }
}

// 判断学号是否已经存在
int findstubyidnum(const vector<Student>& students, string id) {
    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].getId() == id) return 1;
    }
    return 0;
}

// 录入学生
void addStudent(vector<Student>& students) {
    string id, name, gender, className, phonenum;
    cout << "请输入学号: ";
    cin >> id;
    if (findstubyidnum(students, id) == 1) {
        cout << "学号已存在，录入失败。" << endl;
        return;
    }
    cout << "请输入姓名: ";
    cin >> name;
    cout << "请输入性别: ";
    cin >> gender;
    cout << "请输入班级: ";
    cin >> className;
    cout << "请输入电话: ";
    cin >> phonenum;

    int n;
    while (1) {
        cout << "请输入科目数: ";
        cin >> n;
        if (n <= 0) {
            cout << "科目数必须大于0，请重新输入。" << endl;
            continue;
        }
        break;
    }

    Student stu(id, name, gender, className, phonenum);
    for (int i = 0; i < n; i++) {
        cout << "第 " << i + 1 << " 科成绩: ";
        stu.addScore(inputScore());
    }
    students.push_back(stu);
    cout << "录入成功。" << endl;
}

// 显示全部
void printAll(const vector<Student>& students) {
    if (students.size() == 0) {
        cout << "当前没有学生数据。" << endl;
        return;
    }
    for (int i = 0; i < (int)students.size(); i++) {
        students[i].show();
    }
    cout << "共 " << students.size() << " 名学生。" << endl;
}

// 按学号查找
void findbyidnumAndshow(const vector<Student>& students) {
    if (students.size() == 0) {
        cout << "当前没有学生数据。" << endl;
        return;
    }
    string id;
    cout << "请输入要查找的学号: ";
    cin >> id;
    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].getId() == id) {
            students[i].show();
            return;
        }
    }
    cout << "未找到学号为 " << id << " 的学生。" << endl;
}

// 删除学生
void deleteStudent(vector<Student>& students) {
    if (students.size() == 0) {
        cout << "当前没有学生数据。" << endl;
        return;
    }
    string id;
    cout << "请输入要删除的学号: ";
    cin >> id;
    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].getId() == id) {
            students.erase(students.begin() + i);
            cout << "删除成功，剩余 " << students.size() << " 人。" << endl;
            return;
        }
    }
    cout << "未找到学号为 " << id << " 的学生。" << endl;
}

// 排序用的比较函数
bool cmpBySum(const Student& a, const Student& b) {
    return a.getSum() > b.getSum();
}

// 按总分从高到低排序
void sortBysumofscore(vector<Student>& students) {
    if (students.size() == 0) {
        cout << "当前没有学生数据。" << endl;
        return;
    }
    sort(students.begin(), students.end(), cmpBySum);
    cout << "已按总分从高到低排序：" << endl;
    printAll(students);
}

// 统计
void showStatistics(const vector<Student>& students) {
    if (students.size() == 0) {
        cout << "当前没有学生数据，无法统计。" << endl;
        return;
    }
    double maxT = students[0].getSum();
    double minT = students[0].getSum();
    double sumT = 0;
    int passAll = 0;
    for (int i = 0; i < (int)students.size(); i++) {
        double t = students[i].getSum();
        sumT += t;
        if (t > maxT) maxT = t;
        if (t < minT) minT = t;
        if (!students[i].hasFail()) passAll++;
    }
    cout << "===== 全体学生成绩统计 =====" << endl;
    cout << "学生人数: " << students.size() << endl;
    cout << "总分平均: " << sumT / students.size() << endl;
    cout << "总分最高: " << maxT << endl;
    cout << "总分最低: " << minT << endl;
    cout << "全科及格人数: " << passAll << "，及格率 "
         << 100.0 * passAll / students.size() << "%" << endl;
    cout << "各科平均分: ";
    for (int k = 0; k < students[0].getSubjectCount(); k++) {
        double sum = 0;
        for (int i = 0; i < (int)students.size(); i++) {
            sum += students[i].getScore(k);
        }
        cout << "第" << k + 1 << "科 " << sum / students.size() << "  ";
    }
    cout << endl;
}

// 筛选不及格
void showFailed(const vector<Student>& students) {
    if (students.size() == 0) {
        cout << "当前没有学生数据。" << endl;
        return;
    }
    bool found = false;
    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].hasFail()) {
            found = true;
            cout << "学号: " << students[i].getId()
                 << "  姓名: " << students[i].getName()
                 << "  不及格科目: ";
            for (int k = 0; k < students[i].getSubjectCount(); k++) {
                if (students[i].getScore(k) < PASSLINE) {
                    cout << "第" << k + 1 << "科 ";
                }
            }
            cout << endl;
        }
    }
    if (!found) cout << "没有不及格的学生。" << endl;
}

int main() {
    vector<Student> students;

    while (1) {
        cout << endl;
        cout << "===== 学生成绩管理（实验1） =====" << endl;
        cout << "1. 录入学生" << endl;
        cout << "2. 显示全部学生" << endl;
        cout << "3. 按学号查找" << endl;
        cout << "4. 按学号删除" << endl;
        cout << "5. 按总分降序排序" << endl;
        cout << "6. 全体成绩统计" << endl;
        cout << "7. 筛选不及格学生" << endl;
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
        case 3: findbyidnumAndshow(students); break;
        case 4: deleteStudent(students); break;
        case 5: sortBysumofscore(students); break;
        case 6: showStatistics(students); break;
        case 7: showFailed(students); break;
        case 0:
            cout << "程序退出。" << endl;
            return 0;
        default:
            cout << "无效选项，请重新选择。" << endl;
        }
    }
    return 0;
}
