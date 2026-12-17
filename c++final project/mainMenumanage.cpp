#include "mainmenumanage.h"
#include "person.h"
#include "student.h"
#include "teacher.h"
#include "supermanager.h"
#include <cstdlib>
//------------------------------------------------------
//--------------------整个程序用的读取函数--------------
// 读一整行
//（简而言之，这个函数是用来输出提示同时可以用来读取文件和cin输入的字符串）
string readLine(const string& prompt) {
    if (!prompt.empty()) cout << prompt;//先输出参数里面的字符串（提示）
    string s;//创造输出返回值的字符串
    if (!getline(cin, s)) return "";//如果读取失败就返回空串

//由于Windows系统里面，换行实际上是“/r/n”,getline读取到/n
// 那么读入s里面的内容最后面应该是“/r” 
    if (!s.empty() && s.back() == '\r') s.pop_back();  // 去掉 Windows 行尾的 \r
    return s;
}

// 读一个 [low, high] 之间的整数，非法就重输；输入结束返回 -1
int readInt(const string& prompt, int low, int high) {
    //循环函数
    while (true) {
        //调用readline函数，输出promot提示，获取cin
        string line = readLine(prompt);
        //如果cin遇到eof（即程序终止）
        if (cin.eof() ) return -1;//返回-1
        
        //将字符串转换为流
        istringstream iss(line);
        int v = 0;//返回值
        char extra = 0;//接收（检查是否还有额外的数字，保证只有一个数字输入）
        if ((iss >> v) && !(iss >> extra) && v >= low && v <= high) return v;//一个数字，符合范围才返回值
       //输入无效的反馈 
        cout << "  输入无效，请输入 " << low << "~" << high << " 之间的整数。" << endl;
    }
}
//------------------------------------------------------
//----------------------析构构造函数--------------------
//建构函数
MainMenumanage::MainMenumanage() : currentUser(NULL) {}
//析构函数
MainMenumanage::~MainMenumanage() {
    for (size_t i = 0; i < accounts.size(); i++) delete accounts[i];
    accounts.clear();
    students.clear();//销毁vector容器
}
//-------------------------------------------------------
//----------------------数据读取和保存-------------------
//-----------读取文件函数-----------------
void MainMenumanage::loadAll() {
    string line;
    //函数最开始先阅读accounts文件
    //根据现有的信息然后创建合适的new内存，以便后续操作
    //而其他读取则是依据不同的目标容器和文件，存放到对应的容器
    
    //1）读取账号
    //账号（data/accounts.txt：账号 密码 角色 年级 班级 姓名 电话）
    {
        //定义一个读取accounts文件的数据流
        ifstream ifa;
        ifa.open("data/accounts.txt", ios::in);//只读取，所以只采用iOS::in

        while (getline(ifa, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();//back查看最后一字符；pop_back删除最后一字符
            if (line.empty()) continue;//防止文件只有一个换行

            istringstream iss(line);//将line包装成输入流
            string useraccount, password, role, grade, clas, name, phone;//定义后面要用到的变量
            if (!(iss >> useraccount && iss >> password && iss >> role && iss >> grade && iss >> clas && iss >> name && iss >> phone)) continue;//判断字符串流的内容是否合理
            //根据role的不同，开辟不同的new内存
            if (role == "student") {
                Student* s = new Student(useraccount, password, name, "未知", phone);
                if (grade != "-" && clas != "-") s->setInfo(name, "未知", grade, clas);
                students.push_back(s);
                accounts.push_back(s);
            }
            else if (role == "teacher") {
                accounts.push_back(new Teacher(useraccount, password, grade, clas, name, phone));
            }
            else if (role == "admin") {
                accounts.push_back(new Supermanager(useraccount, password, name, phone));
            }
        }
        ifa.close();
    }
    //2）读取科目,"data/subjects.txt"
    {
        ifstream ifs;
        ifs.open("data/subjects.txt", ios::in);//只读取，所以只采用iOS::in
        string line;
        if (getline(ifs, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            istringstream iss(line);
            string name;
            while (iss >> name) subjects.push_back(name);
        }
        ifs.close();
    }
    //3）读取年级
    //年级（data/grades.txt，一行一个年级）
    {
        ifstream ifg;
        ifg.open("data/grades.txt", ios::in);
        while (getline(ifg, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (!line.empty()) grades.push_back(line);
        }
        ifg.close();
    }
    //4）读取班级
    // 班级（data/classes.txt，一行一个：年级 班级名）
    {
        ifstream fc("data/classes.txt");
        while (fc && getline(fc, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;
            istringstream iss(line);
            ClassInfo ci;
            if (iss >> ci.grade >> ci.name) classList.push_back(ci);
        }
        fc.close();
    }
    // 5)读取每个年级的每个班一个文件：data/grades/<年级>/<班级>.txt
    for (size_t k = 0; k < classList.size(); k++) {
        string path = "data/grades/" + classList[k].grade + "/" + classList[k].name + ".txt";
        ifstream fin(path);
        if (!fin) continue;
        while (getline(fin, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;

            istringstream iss(line);
            string id, name, gender;
            if (!(iss >> id >> name >> gender)) continue;
            //这里检查了s是否在我们的学生账号vector里面
            Student* s = findStudent(id);
            //如果不包含，说明是烂数据，不予读取
            if (s == NULL) continue;

            //设置（完善学生vector中的信息，前面没有读入完整信息
            // 这里就通过读取全部学生信息，完善了学生容器中的学生信息
            s->setInfo(name, gender, classList[k].grade, classList[k].name);
            s->getScores().clear();//清理干净对应的成绩容器
            //录入对应成员成绩
            double v;
            while (iss >> v) s->addScore(v);
        }
        fin.close();
    }
    // 6) 绩点规则（data/gpa.txt：门槛分 绩点）
    ifstream fga("data/gpa.txt");
    double sc = 0, gp = 0;
    //下面就是分行读取绩点规则，然后存到对应的vector
    while (fga >> sc >> gp) {
        gpaScores.push_back(sc);
        gpaValues.push_back(gp);
    }
    fga.close();
}
//-----------写回文件函数-----------------
//写回账号文件
void MainMenumanage::saveAccounts() {
    ofstream fout("data/accounts.txt");
    if (!fout) { cout << "无法写入 data/accounts.txt" << endl; return; }
    for (size_t i = 0; i < accounts.size(); i++) {
        Person* p = accounts[i];
        
        string g = "-", c = "-";//这个是默认，也就是单独对于超级管理员

        //这里单独定义教师和学生的年纪和班级输入
        Teacher* t = dynamic_cast<Teacher*>(p);
        if (t != nullptr) { g = t->getGrade(); c = t->getManagedClass(); }
        Student* st = dynamic_cast<Student*>(p);
        if (st != nullptr) { g = st->getGrade(); c = st->getClassName(); }
        fout << p->Getusername() << ' ' << p->Getuserpassword() << ' '
            << p->getRole() << ' ' << g << ' ' << c << ' '
            << p->getName() << ' ' << p->getPhone() << '\n';
    }
}
//班级信息写回
void MainMenumanage::saveClasses() {
    ofstream fout("data/classes.txt");
    if (!fout) return;
    for (size_t i = 0; i < classList.size(); i++) {
        fout << classList[i].grade << ' ' << classList[i].name << '\n';
    }
}

// 把某个班的学生和成绩写回 data/classes/<班级名>.txt
void MainMenumanage::saveClassFile(const string& cls) {
    string grade = gradeOfClass(cls);
    ofstream fout("data/grades/" + grade + "/" + cls + ".txt");
    if (!fout) {
        cout << "无法写入班级文件，请检查目录 data/grades/" << grade << "/ 是否存在。" << endl;
        return;
    }
    for (size_t i = 0; i < students.size(); i++) {
        Student* s = students[i];
        if (s->getClassName() != cls) continue;
        fout << s->Getusername() << ' ' << s->getName() << ' '
            << s->getGender();
        for (size_t k = 0; k < s->getScores().size(); k++) fout << ' ' << s->getScores()[k];
        fout << '\n';
    }
}

//----------数据容器中的查找函数------------
//查找账号函数（用于登录）
Person* MainMenumanage::findAccount(const string& useraccount) {
    //循环函数遍历查找
    for (size_t i = 0; i < accounts.size(); i++) {
        if (accounts[i]->Getusername() == useraccount) return accounts[i];
    }
    return NULL;   // 找不到返回空
}
//查找学生函数
Student* MainMenumanage::findStudent(const string& id) {
    for (size_t i = 0; i < students.size(); i++)
        if (students[i]->Getusername() == id) return students[i];
    return NULL;
}

//-------返回后续操作需要的返回值但不修改数据的函数---

//将读取的student容器存储的所有学生信息，按照班级来对应到所求的list
// 返回 vector<Student*>
vector<Student*> MainMenumanage::classStudents(const string& cls) {
    vector<Student*> list;
    for (size_t i = 0; i < students.size(); i++)
        if (students[i]->getClassName() == cls) list.push_back(students[i]);
    return list;
}
//将读取的学生信息，按照年级放入到所求的list
// 返回 vector<Student*>
vector<Student*> MainMenumanage::gradeStudents(const string& grade) {
    vector<Student*> list;
    for (size_t i = 0; i < students.size(); i++)
        if (students[i]->getGrade() == grade) list.push_back(students[i]);
    return list;
}
//绩点计算函数，返回对应分数的绩点
double MainMenumanage::calcGpa(double score) {
    for (size_t i = 0; i < gpaScores.size(); i++)
        if (score >= gpaScores[i]) return gpaValues[i];
    return 0.0;
}
//返回指定班级的年级
string MainMenumanage::gradeOfClass(const string& cls) {
    for (size_t i = 0; i < classList.size(); i++) {
        if (classList[i].name == cls) return classList[i].grade;
    }
    return "";
}
//返回指定学生的指定科目的成绩（总分或者单科）
//同样的，subject<0代表总分，不为0表示第subject+1门科目成绩
double MainMenumanage::scoreOf(Student* s, int subject) {
    if (subject < 0) return s->getTotal();
    if (subject < (int)s->getScores().size()) return s->getScores()[subject];
    return 0.0;
}
//计算班级的总分平均分
double MainMenumanage::classTotalAverage(const string& cls) {
    vector<Student*> list = classStudents(cls);
    if (list.empty()) return 0;
    double sum = 0;
    for (size_t i = 0; i < list.size(); i++) sum += list[i]->getTotal();
    return sum / list.size();
}
//计算班级的某一科的平均分
double MainMenumanage::subjectClassAverage(const string& cls, int subject) {
    vector<Student*> list = classStudents(cls);
    double sum = 0;
    int cnt = 0;
    for (size_t i = 0; i < list.size(); i++) {
        if (subject < (int)list[i]->getScores().size()) {
            sum += list[i]->getScores()[subject];
            cnt++;
        }
    }
    return cnt ? sum / cnt : 0;
}
//返回某一个年级的班级总数
int MainMenumanage::classCountInGrade(const string& grade) {
    int n = 0;
    for (size_t i = 0; i < classList.size(); i++)
        if (classList[i].grade == grade) n++;
    return n;
}

//----------有返回值的排名函数-----------

//返回某一个学生的指定科目（或者总分）的排名
// 在 list 里按分数从高到低排（同分按学号），返回 target 的名次（从 1 开始）
int MainMenumanage::rankOf(vector<Student*> list, Student* target, int subject) {
    sort(list.begin(), list.end(), [this, subject](Student* a, Student* b) {
        double va = scoreOf(a, subject);
        double vb = scoreOf(b, subject);
        if (va != vb) return va > vb;
        return a->Getusername() < b->Getusername();
        });
    for (size_t i = 0; i < list.size(); i++)
        if (list[i] == target) return (int)i + 1;
    return 0;
}
// 班级总分平均分在年级里的排名
int MainMenumanage::classRankInGrade(const string& cls) {
    string grade = gradeOfClass(cls);
    vector<string> gradeCls;
    for (size_t i = 0; i < classList.size(); i++)
        if (classList[i].grade == grade) gradeCls.push_back(classList[i].name);
    sort(gradeCls.begin(), gradeCls.end(), [this](const string& a, const string& b) {
        return classTotalAverage(a) > classTotalAverage(b);
        });
    for (size_t i = 0; i < gradeCls.size(); i++)
        if (gradeCls[i] == cls) return (int)i + 1;
    return 0;
}
// 某科班级平均分在年级里的排名
int MainMenumanage::subjectClassRankInGrade(const string& cls, int subject) {
    string grade = gradeOfClass(cls);
    vector<string> gradeCls;
    for (size_t i = 0; i < classList.size(); i++)
        if (classList[i].grade == grade) gradeCls.push_back(classList[i].name);
    sort(gradeCls.begin(), gradeCls.end(), [this, subject](const string& a, const string& b) {
        return subjectClassAverage(a, subject) > subjectClassAverage(b, subject);
        });
    for (size_t i = 0; i < gradeCls.size(); i++)
        if (gradeCls[i] == cls) return (int)i + 1;
    return 0;
}
//--------------------------------------------------------
//-------------------菜单与登录函数-----------------------

//------主页面菜单----
void MainMenumanage::show_mainMenu() {
    cout << "-----------学生管理系统-----------" << endl
        << "-------------主页面----------------" << endl
        << "1.登录账号" << endl
        << "0.退出程序" << endl;
}
//------主菜单退出程序的函数
void MainMenumanage::ExitSystem()
{
    cout << "期待下次相见！" << endl;
    system("pause");
    exit(0);
}
//-------系统循环运行函数
void MainMenumanage::run() {
    // 启动先读账号（accounts）文件
    loadAll();

    //循环主体
    while (true) {
        system("cls");   // 进入主菜单前清屏
        show_mainMenu();
        //调用这个 readInt函数，实际上
        //就是想要输出这个"请输入您想实现的功能序号："
        //同时限制用户只能输入0或者1
        int choice = readInt("请输入您想实现的功能序号：", 0, 1);
        if (choice == -1)  break;
        if (choice == 0) { ExitSystem(); break; }
        if (choice == 1) {
            login();
            system("pause");   // 退出登录后暂停，方便看提示
        }
    }
}
//-------登录函数---
void MainMenumanage::login() {
    //读入用户输入的内容
    string useraccount = readLine("请输入账号：");
    if (useraccount.empty()) return;//这里截断一下没有输入账号的情况
   //接下来先验证账号有没有和有没有被禁用
    Person* p = findAccount(useraccount);
    if (p == NULL) {
        cout << "账号不存在。" << endl;
        logAction(useraccount, "-", "登录失败：账号不存在");
        return;
    }
    if (!p->isEnabled()) {
        cout << "该账号已被禁用，请联系管理员。" << endl;
        logAction(useraccount, p->getRole(), "登录失败：账号已被禁用");
        return;
    }

    //通过以上检查，表示账号存在
    //那么进入验证密码程序
    int wrong = 0;//这个是密码输出错误次数
    //给三次输入机会
    while (true) {
        string pwd = readLine("请输入密码：");
        if (pwd == p->Getuserpassword()) break;
        wrong++;
        cout << "密码错误（第"<< wrong << "次，您还有" << 3-wrong << "次机会。）" << endl;
        logAction(useraccount, p->getRole(), "登录失败：密码错误");
        //输错三次，直接强制退出程序
        if (wrong >= 3) {
            cout << "密码连续输错 3 次，本次程序将对您锁定!" << endl;
            cout << "期待下次相见！" << endl;
            system("pause");
            exit(0);
        }
    }
    cout << "登录成功，欢迎 " << p->getName() << "（" << p->getRole() << "）" << endl;
    logAction(useraccount, p->getRole(), "登录成功");
    currentUser = p;
    p->run(*this);
    logAction(useraccount, p->getRole(), "退出登录");
    currentUser = NULL;
}
//-----------------------------------------------
//-----------输出数据但不修改的相关函数----------

//----打印一个学生（成绩、总分、平均、是否有不及格科目）
void MainMenumanage::printStudentLine(Student* s) {
    cout << s->Getusername() << "  " << s->getName() << "  " << s->getGender()
        << "  班级:" << s->getClassName() << "  成绩:";
    for (size_t i = 0; i < s->getScores().size(); i++) cout << " " << s->getScores()[i];
    cout << "  总分:" << s->getTotal() << "  平均:" << s->getAverage()
        << (s->hasFailed() ? "  [有不及格]" : "") << endl;
}
//------单独查询输出指定班级的指定学生的信息
void MainMenumanage::searchStudent(const string& cls) {
    string key = readLine("输入学号或姓名关键字：");
    vector<Student*> list = classStudents(cls);
    bool found = false;
    for (size_t i = 0; i < list.size(); i++) {
        if (list[i]->Getusername().find(key) != string::npos ||
            list[i]->getName().find(key) != string::npos) {
            found = true;
            printStudentLine(list[i]);
        }
    }
    if (!found) cout << "未找到匹配的学生。" << endl;
}
//----输出科目列表---
void MainMenumanage::printSubjects() {
    cout << "科目：";
    for (size_t i = 0; i < subjects.size(); i++)
        cout << i + 1 << "." << subjects[i] << "  ";
    cout << endl;
}

//--=--打印班级列表--
void MainMenumanage::printClasses() {
    cout << "班级列表：" << endl;
    for (size_t i = 0; i < classList.size(); i++) {
        cout << "  " << i + 1 << ". " << classList[i].grade << "级 "
            << classList[i].name << endl;
    }
}
//-----输出所有的账号
void MainMenumanage::showAllAccounts() {
    cout << "全部账号：" << endl;
    for (size_t i = 0; i < accounts.size(); i++) {
        Person* p = accounts[i];
        Teacher* t = dynamic_cast<Teacher*>(p);
        Student* st = dynamic_cast<Student*>(p);
        string gc = "- -";
        if (t != nullptr) gc = t->getGrade() + " " + t->getManagedClass();
        else if (st != nullptr) gc = st->getGrade() + " " + st->getClassName();
        cout << "  " << p->Getusername() << "  " << p->getName() << "  "
            << p->getRole() << "  年级班级:" << gc
            << "  电话:" << p->getPhone()
            << (p->isEnabled() ? "  [正常]" : "  [禁用]") << endl;
    }
    cout << "共 " << accounts.size() << " 个账号。" << endl;
}
//---班级学生平均分分布输出--
void MainMenumanage::showBarChart(const string& cls) {
    vector<Student*> list = classStudents(cls);
    if (list.empty()) return;
    int cnt[5] = { 0, 0, 0, 0, 0 };
    for (size_t i = 0; i < list.size(); i++) {
        double a = list[i]->getAverage();
        if (a < 60) cnt[0]++;
        else if (a < 70) cnt[1]++;
        else if (a < 80) cnt[2]++;
        else if (a < 90) cnt[3]++;
        else cnt[4]++;
    }
    const char* label[5] = { "<60", "60-69", "70-79", "80-89", "90-100" };
    cout << "===== " << cls << " 平均分分布 =====" << endl;
    for (int i = 0; i < 5; i++) {
        cout << setw(7) << label[i] << " |";
        for (int j = 0; j < cnt[i]; j++) cout << '#';
        cout << " " << cnt[i] << endl;
    }
}
//-----打印某个班的所有学生---
void MainMenumanage::printStudentsOf(const string& cls) {
    vector<Student*> list = classStudents(cls);
    if (list.empty()) { cout << "该班级暂无学生。" << endl; return; }
    cout << "班级：" << cls << "  人数：" << list.size() << endl;
    for (size_t i = 0; i < list.size(); i++) printStudentLine(list[i]);
}
//----输出班级整体学生数据
void MainMenumanage::showClassStats(const string& cls) {
    vector<Student*> list = classStudents(cls);
    if (list.empty()) { cout << "该班级暂无学生。" << endl; return; }

    double sum = 0, maxv = -1, minv = 1e9;
    int allPass = 0;
    for (size_t i = 0; i < list.size(); i++) {
        double t = list[i]->getTotal();
        sum += t;
        if (t > maxv) maxv = t;
        if (t < minv) minv = t;
        if (!list[i]->hasFailed()) allPass++;
    }
    cout << "===== 班级 " << cls << " 统计 =====" << endl;
    cout << "人数：" << list.size() << endl;
    cout << fixed << setprecision(1) << "总分平均：" << sum / list.size()
        << "  最高：" << maxv << "  最低：" << minv << endl;
    cout << setprecision(2) << "全科及格：" << allPass << " 人，及格率 "
        << 100.0 * allPass / list.size() << "%" << endl;

    for (size_t k = 0; k < subjects.size(); k++) {
        double s = 0, hi = -1, lo = 1e9;
        int pass = 0, cnt = 0;
        for (size_t i = 0; i < list.size(); i++) {
            if (k >= list[i]->getScores().size()) continue;
            double v = list[i]->getScores()[k];
            s += v; cnt++;
            if (v > hi) hi = v;
            if (v < lo) lo = v;
            if (v >= 60) pass++;
        }
        if (cnt == 0) continue;
        cout << setprecision(1) << "  " << subjects[k] << "：平均 " << s / cnt
            << "  最高 " << hi << "  最低 " << lo << "  及格 " << pass << "/" << cnt << endl;
    }
    showClassRankInGrade(cls);   // 本班总分平均在年级的位次
}
//---全校的学生和老师统计输出--
void MainMenumanage::showGlobalStats() {
    int sc = 0, tc = 0, ac = 0;
    for (size_t i = 0; i < accounts.size(); i++) {
        string r = accounts[i]->getRole();
        if (r == "student") sc++;
        else if (r == "teacher") tc++;
        else ac++;
    }
    double sum = 0;
    for (size_t i = 0; i < students.size(); i++) sum += students[i]->getTotal();
    cout << "===== 全校统计 =====" << endl;
    cout << "学生 " << sc << " 人，教师 " << tc << " 人，管理员 " << ac
        << " 人，年级 " << grades.size() << " 个，班级 " << classList.size() << " 个" << endl;
    if (sc > 0)
        cout << fixed << setprecision(1) << "学生总分平均：" << sum / sc << endl;
}
//-----------------排名输出函数-----------------
// （k，也就是这个subject=-1就是求总分）
//要是不是-1，就是求某一个具体的科目
//如果是具体科目（这里在使用时，要把用户输入的第x科，在传参数时，subject=x-1）

//指定班级的排名情况输出（总分或者单科）
void MainMenumanage::showRank(const string& cls, int subject) {
    vector<Student*> list = classStudents(cls);
    if (list.empty()) { cout << "该班级暂无学生。" << endl; return; }

    // 让用户选择排序方式
    int order = readInt("排序方式（1 从高到低，2 从低到高）：", 1, 2);
    if (order == -1) return;
    bool asc = (order == 2);

    sort(list.begin(), list.end(), [subject, asc](Student* a, Student* b) {
        double va = (subject < 0) ? a->getTotal()
            : (subject < (int)a->getScores().size() ? a->getScores()[subject] : 0.0);
        double vb = (subject < 0) ? b->getTotal()
            : (subject < (int)b->getScores().size() ? b->getScores()[subject] : 0.0);
        if (va != vb) return asc ? (va < vb) : (va > vb);   // 关键：按 asc 决定方向
        return a->Getusername() < b->Getusername();          // 同分按学号
        });

    string title = (subject < 0) ? "总分" : subjects[subject];
    cout << "班级 " << cls << "  " << title << "排名"
        << (asc ? "（从低到高）" : "（从高到低）") << "：" << endl;
    for (size_t i = 0; i < list.size(); i++) {
        cout << "  第" << setw(2) << i + 1 << "名  " << list[i]->Getusername() << "  "
            << list[i]->getName() << "  ";
        if (subject < 0) cout << "总分:" << list[i]->getTotal();
        else {
            double v = (subject < (int)list[i]->getScores().size()) ? list[i]->getScores()[subject] : 0.0;
            cout << title << ":" << v << "  总分:" << list[i]->getTotal();
        }
        cout << endl;
    }
}
//指定年级的整体排名输出（总分或者指定科目）
void MainMenumanage::showGradeRank(const string& grade, int subject) {
    vector<Student*> list = gradeStudents(grade);
    if (list.empty()) { cout << "该年级暂无学生。" << endl; return; }

    int order = readInt("排序方式（1 从高到低，2 从低到高）：", 1, 2);
    if (order == -1) return;
    bool asc = (order == 2);

    sort(list.begin(), list.end(), [this, subject, asc](Student* a, Student* b) {
        double va = scoreOf(a, subject);
        double vb = scoreOf(b, subject);
        if (va != vb) return asc ? (va < vb) : (va > vb);
        return a->Getusername() < b->Getusername();
        });

    string title = (subject < 0) ? "总分" : subjects[subject];
    cout << "===== " << grade << " 级  " << title << "排名"
        << (asc ? "（从低到高）" : "（从高到低）") << " =====" << endl;
    for (size_t i = 0; i < list.size(); i++) {
        cout << "  第" << setw(2) << i + 1 << "名  " << list[i]->Getusername() << "  "
            << list[i]->getName() << "  " << list[i]->getClassName() << "  "
            << title << ":" << scoreOf(list[i], subject)
            << "  总分:" << list[i]->getTotal() << endl;
    }
}
// ---输出本班总分平均分在年级的排名 + 各科班级平均分在年级的排名
void MainMenumanage::showClassRankInGrade(const string& cls) {
    string grade = gradeOfClass(cls);
    vector<string> gradeCls;
    for (size_t i = 0; i < classList.size(); i++)
        if (classList[i].grade == grade) gradeCls.push_back(classList[i].name);
    sort(gradeCls.begin(), gradeCls.end(), [this](const string& a, const string& b) {
        return classTotalAverage(a) > classTotalAverage(b);
        });

    cout << fixed << setprecision(1);
    cout << "本班总分平均 " << classTotalAverage(cls)
        << "，在 " << grade << " 级的 " << gradeCls.size() << " 个班中排第 "
        << classRankInGrade(cls) << " 名。" << endl;
    cout << "年级班级总分平均排名：";
    for (size_t i = 0; i < gradeCls.size(); i++) {
        cout << (i ? " > " : "") << (int)i + 1 << "." << gradeCls[i]
            << "(" << classTotalAverage(gradeCls[i]) << ")";
    }
    cout << endl;

    cout << "各科班级平均分年级排名：" << endl;
    for (size_t k = 0; k < subjects.size(); k++) {
        cout << "  " << subjects[k] << "：本班平均 " << subjectClassAverage(cls, (int)k)
            << "，年级第 " << subjectClassRankInGrade(cls, (int)k)
            << "/" << gradeCls.size() << " 名" << endl;
    }
}
//-------设置成绩预警函数-------
//不及格和低于班级平均分10分
void MainMenumanage::showWarning(const string& cls) {
    vector<Student*> list = classStudents(cls);
    if (list.empty()) return;
    double avg = 0;
    for (size_t i = 0; i < list.size(); i++) avg += list[i]->getTotal();
    avg /= list.size();
    cout << "===== 成绩预警（" << cls << "）=====" << endl;
    bool any = false;
    for (size_t i = 0; i < list.size(); i++) {
        Student* s = list[i];
        string msg;
        for (size_t k = 0; k < s->getScores().size() && k < subjects.size(); k++) {
            if (s->getScores()[k] < 60) msg += " " + subjects[k] + "不及格";
        }
        if (s->getTotal() < avg - 10) msg += " 总分低于班级平均10分以上";
        if (!msg.empty()) {
            any = true;
            cout << "  " << s->Getusername() << " " << s->getName() << ":" << msg << endl;
        }
    }
    if (!any) cout << "  没有需要预警的学生。" << endl;
}
//-----------------------------------------------------
//-----------------账号密码相关函数--------------------

//---改变账号密码的函数
void MainMenumanage::changePassword(Person* p) {
    string oldp = readLine("原密码：");
    if (p->Getuserpassword() != oldp) { cout << "原密码错误。" << endl; return; }
    string newp = readLine("新密码（至少6位）：");
    if (newp.size() < 6) { cout << "新密码太短。" << endl; return; }
    p->setPassword(newp);
    saveAccounts();
    logAction(p->Getusername(), p->getRole(), "修改密码");
    cout << "密码修改成功。" << endl;
}
//---添加账号的函数
void MainMenumanage::addAccount() {
    int type = readInt("账号类型（1学生 2教师 3管理员）：", 1, 3);
    if (type == -1) return;
    string id = readLine("账号（学号/工号）：");
    if (id.empty()) { cout << "账号不能为空。" << endl; return; }
    if (findAccount(id) != nullptr) { cout << "账号已存在。" << endl; return; }
    string pwd = readLine("密码（至少6位）：");
    if (pwd.size() < 6) { cout << "密码太短。" << endl; return; }
    string name = readLine("姓名：");
    string phone = readLine("联系电话：");

    Person* p = nullptr;
    if (type == 1) {
        string grade = readLine("年级（如 2025）：");
        string cls = readLine("班级（如 C2501）：");
        string gender = readLine("性别（男/女）：");
        bool exists = false;
        for (size_t i = 0; i < classList.size(); i++)
            if (classList[i].name == cls) exists = true;
        if (!exists) {
            ClassInfo ci;
            ci.grade = grade;
            ci.name = cls;
            classList.push_back(ci);
            saveClasses();
        }
        Student* s = new Student(id, pwd, name, gender, phone);
        s->setInfo(name, gender, grade, cls);
        for (size_t i = 0; i < subjects.size(); i++) {
            int v = readInt(subjects[i] + "成绩（0~100）：", 0, 100);
            if (v == -1) v = 0;
            s->addScore((double)v);
        }
        students.push_back(s);
        p = s;
        saveClassFile(cls);   // 写入 data/grades/<年级>/<班级>.txt
    }
    else if (type == 2) {
        string grade = readLine("负责年级（如 2025）：");
        string cls = readLine("负责班级（如 C2501）：");
        bool exists = false;
        for (size_t i = 0; i < classList.size(); i++)
            if (classList[i].name == cls) exists = true;
        if (!exists) {
            ClassInfo ci;
            ci.grade = grade;
            ci.name = cls;
            classList.push_back(ci);
            saveClasses();
        }
        p = new Teacher(id, pwd, grade, cls, name, phone);
    }
    else {
        p = new Supermanager(id, pwd, name, phone);
    }
    accounts.push_back(p);
    saveAccounts();
    logAction(currentName(), currentRole(), "新建账号 " + p->Getusername());
    cout << "账号创建成功。" << endl;
}

//----删除账号的函数
void MainMenumanage::deleteAccount() {
    string id = readLine("要删除的账号：");
    if (id.empty()) return;
    for (size_t i = 0; i < accounts.size(); i++) {
        if (accounts[i]->Getusername() != id) continue;
        Student* s = dynamic_cast<Student*>(accounts[i]);
        if (s != nullptr) {
            string cls = s->getClassName();
            for (size_t j = 0; j < students.size(); j++) {
                if (students[j] == s) { students.erase(students.begin() + j); break; }
            }
            delete accounts[i];
            accounts.erase(accounts.begin() + i);
            saveClassFile(cls);
        }
        else {
            delete accounts[i];
            accounts.erase(accounts.begin() + i);
        }
        saveAccounts();
        logAction(currentName(), currentRole(), "删除账号 " + id);
        cout << "删除成功。" << endl;
        return;
    }
    cout << "账号不存在。" << endl;
}
//-----将账号启用或者禁用
void MainMenumanage::toggleAccount() {
    string id = readLine("账号：");
    Person* p = findAccount(id);
    if (p == nullptr) { cout << "账号不存在。" << endl; return; }
    p->setEnabled(!p->isEnabled());
    saveAccounts();
    logAction(currentName(), currentRole(), string(p->isEnabled() ? "启用账号 " : "禁用账号 ") + id);
    cout << "账号已" << (p->isEnabled() ? "启用" : "禁用") << "。" << endl;
}
//---重置某个指定账号的密码
void MainMenumanage::resetPassword() {
    string id = readLine("账号：");
    Person* p = findAccount(id);
    if (p == nullptr) { cout << "账号不存在。" << endl; return; }
    string pwd = readLine("新密码（至少6位）：");
    if (pwd.size() < 6) { cout << "密码太短。" << endl; return; }
    p->setPassword(pwd);
    saveAccounts();
    logAction(currentName(), currentRole(), "重置密码 " + id);
    cout << "重置成功。" << endl;
}
//------------------------------------------------------
//--------------------报表输出函数-----------------------

//指定学生报表导出
//文件名为"data/reports/export_student_"
void MainMenumanage::exportStudentReport(Student* s) {
    string file = "data/reports/export_student_" + s->Getusername() + ".txt";
    ofstream fout(file);
    if (!fout) {
        cout << "无法写入报表，请先创建 data/reports/ 文件夹。" << endl;
        return;
    }
    fout << "学生成绩报表" << endl;
    fout << "学号：" << s->Getusername() << " 姓名：" << s->getName()
        << " 性别：" << s->getGender() << " 年级：" << s->getGrade()
        << " 班级：" << s->getClassName() << " 电话：" << s->getPhone() << endl;
    for (size_t i = 0; i < subjects.size() && i < s->getScores().size(); i++) {
        fout << subjects[i] << "：" << s->getScores()[i]
            << "  绩点：" << calcGpa(s->getScores()[i]) << endl;
    }
    fout << "总分：" << s->getTotal() << "  平均分：" << s->getAverage() << endl;
    // 班级 / 年级总分排名
    vector<Student*> clsList = classStudents(s->getClassName());
    vector<Student*> gradeList = gradeStudents(s->getGrade());
    fout << "班级总分排名：第 " << rankOf(clsList, s, -1) << " 名（共 "
        << clsList.size() << " 人）" << endl;
    fout << "年级总分排名：第 " << rankOf(gradeList, s, -1) << " 名（共 "
        << gradeList.size() << " 人）" << endl;
    fout.close();
    logAction(s->Getusername(), "student", "导出个人成绩报表");
    cout << "已导出到 " << file << endl;
}
//-----指定班级报表----
void MainMenumanage::exportClassReport(const string& cls) {
    string file = "data/reports/export_class_" + cls + ".txt";
    ofstream fout(file);
    if (!fout) {
        cout << "无法写入报表，请先创建 data/reports/ 文件夹。" << endl;
        return;
    }
    string grade = gradeOfClass(cls);
    fout << "班级成绩单：" << cls << "（" << grade << "级）" << endl;
    fout << "本班总分平均 " << classTotalAverage(cls) << "，在 " << grade << " 级的 "
        << classCountInGrade(grade) << " 个班中排第 " << classRankInGrade(cls) << " 名" << endl;
    fout << "各科班级平均分及年级排名：";
    for (size_t k = 0; k < subjects.size(); k++) {
        fout << " " << subjects[k] << " " << subjectClassAverage(cls, (int)k)
            << "(第" << subjectClassRankInGrade(cls, (int)k) << "名)";
    }
    fout << endl;
    vector<Student*> list = classStudents(cls);
    for (size_t i = 0; i < list.size(); i++) {
        fout << list[i]->Getusername() << " " << list[i]->getName() << " ";
        for (size_t k = 0; k < list[i]->getScores().size(); k++)
            fout << list[i]->getScores()[k] << " ";
        fout << "总分:" << list[i]->getTotal()
            << " 平均:" << list[i]->getAverage() << endl;
    }
    fout.close();
    logAction(currentName(), currentRole(), "导出班级报表 " + cls);
    cout << "已导出到 " << file << endl;
}
// 年级报表：班级总分平均表、班级总分平均排名、各科班级平均排名、学生总分排名
void MainMenumanage::exportGradeReport(const string& grade) {
    string file = "data/reports/export_grade_" + grade + ".txt";
    ofstream fout(file);
    if (!fout) {
        cout << "无法写入报表，请先创建 data/reports/ 文件夹。" << endl;
        return;
    }
    vector<string> gradeCls;
    for (size_t i = 0; i < classList.size(); i++)
        if (classList[i].grade == grade) gradeCls.push_back(classList[i].name);

    fout << "年级报表：" << grade << " 级" << endl;
    fout << "==============================" << endl;
    fout << "一、各班级总分平均与各科平均" << endl;
    for (size_t i = 0; i < gradeCls.size(); i++) {
        vector<Student*> list = classStudents(gradeCls[i]);
        fout << "  " << gradeCls[i] << "  人数:" << list.size()
            << "  总分平均:" << classTotalAverage(gradeCls[i]);
        fout << "  各科平均:";
        for (size_t k = 0; k < subjects.size(); k++) {
            fout << " " << subjects[k] << ":" << subjectClassAverage(gradeCls[i], (int)k);
        }
        fout << endl;
    }
    fout << "二、班级总分平均排名" << endl;
    sort(gradeCls.begin(), gradeCls.end(), [this](const string& a, const string& b) {
        return classTotalAverage(a) > classTotalAverage(b);
        });
    for (size_t i = 0; i < gradeCls.size(); i++) {
        fout << "  第" << i + 1 << "名  " << gradeCls[i] << "  "
            << classTotalAverage(gradeCls[i]) << endl;
    }
    fout << "三、各科班级平均分排名" << endl;
    for (size_t k = 0; k < subjects.size(); k++) {
        vector<string> tmp = gradeCls;
        sort(tmp.begin(), tmp.end(), [this, k](const string& a, const string& b) {
            return subjectClassAverage(a, (int)k) > subjectClassAverage(b, (int)k);
            });
        fout << "  " << subjects[k] << "：";
        for (size_t i = 0; i < tmp.size(); i++) {
            fout << " 第" << i + 1 << "名 " << tmp[i] << "("
                << subjectClassAverage(tmp[i], (int)k) << ")";
        }
        fout << endl;
    }
    fout << "四、学生总分排名" << endl;
    vector<Student*> all = gradeStudents(grade);
    sort(all.begin(), all.end(), [](Student* a, Student* b) {
        if (a->getTotal() != b->getTotal()) return a->getTotal() > b->getTotal();
        return a->Getusername() < b->Getusername();
        });
    for (size_t i = 0; i < all.size(); i++) {
        fout << "  第" << i + 1 << "名  " << all[i]->Getusername() << "  "
            << all[i]->getName() << "  " << all[i]->getClassName()
            << "  总分:" << all[i]->getTotal() << endl;
    }
    fout.close();
    logAction(currentName(), currentRole(), "导出年级报表 " + grade);
    cout << "已导出到 " << file << endl;
}
//------------------------------------------------------
//-------------------学生成绩相关修改函数---------------
//------编辑学生的成绩---------
void MainMenumanage::editScore(const string& cls) {
    string id = readLine("学生学号：");
    Student* s = findStudent(id);
    if (s == nullptr || s->getClassName() != cls) {
        cout << "未找到该学生，或该生不属于你负责的班级。" << endl;
        return;
    }
    printStudentLine(s);
    for (size_t i = 0; i < subjects.size(); i++)
        cout << "  " << i + 1 << "." << subjects[i];
    cout << endl;
    int k = readInt("选择第几科：", 1, (int)subjects.size());
    if (k == -1) return;
    string line = readLine("新成绩（0~100）：");
    istringstream iss(line);
    double v = 0;
    if (!(iss >> v) || v < 0 || v > 100) {
        cout << "成绩非法。" << endl;
        return;
    }
    while ((int)s->getScores().size() < (int)subjects.size()) s->addScore(0);
    if (s->setScore(k - 1, v)) {
        saveClassFile(cls);
        logAction(currentName(), currentRole(), "修改 " + id + " 的 " + subjects[k - 1] + " 为 " + to_string(v));
        cout << "修改成功。" << endl;
        printStudentLine(s);
    }
    else {
        cout << "修改失败。" << endl;
    }
}
//------------------------------------------------------
//-------------------操作日志相关函数---------------
string MainMenumanage::currentName() {
    if (currentUser == NULL) return "-";
    return currentUser->Getusername();
}

string MainMenumanage::currentRole() {
    if (currentUser == NULL) return "-";
    return currentUser->getRole();
}

string MainMenumanage::getNowTime() {
    time_t t = time(NULL);
    struct tm tm1;
    if (localtime_s(&tm1, &t) != 0) return "";
    char buf[32];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tm1);
    return string(buf);
}

void MainMenumanage::logAction(const string& who, const string& role, const string& action) {
    ofstream fout("data/log.txt", ios::app);   // ios::app 追加写
    if (!fout) return;
    fout << getNowTime() << " | " << who << " | " << role << " | " << action << endl;
}

bool MainMenumanage::showLog() {
    ifstream fin("data/log.txt");
    if (!fin) { cout << "暂无操作日志。" << endl; return false; }
    cout << "===== 操作日志 =====" << endl;
    string line;
    while (getline(fin, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        cout << line << endl;
    }
    return true;
}

void MainMenumanage::cleanLog() {
    ofstream fout("data/log.txt", ios::out | ios::trunc);  // 覆盖清空
    if (!fout) { cout << "无法打开日志文件，清空失败。" << endl; return; }
    fout.close();
    logAction(currentName(), currentRole(), "清空了操作日志文件。");
    cout << "操作日志已清空（本次清空操作会作为第一条新日志保留）。" << endl;
}
