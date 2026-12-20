#include "mainmenumanage.h"
#include "person.h"
#include "student.h"
#include "teacher.h"
#include "supermanager.h"
#include <cstdlib>
//------------------------------------------------------
// 跨平台辅助函数：清屏与暂停
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    cout << "\033[2J\033[H" << flush;
#endif
}

void pauseScreen() {
#ifdef _WIN32
    system("pause");
#else
    cout << "按回车键继续..." << flush;
    string dummy;
    getline(cin, dummy);
#endif
}

//------------------------------------------------------
// 给角色编排序号：学生=0，教师=1，管理员=2
int accountRoleOrder(Person* p) {
    string role = p->getRole();
    if (role == "student") return 0;
    if (role == "teacher") return 1;
    return 2;
}

// 把 accounts 按“学生 → 教师 → 管理员”重新排列，同一类保持原来的先后顺序
void groupAccountsByRole(vector<Person*>& accounts) {
    vector<Person*> result;                  // 先准备一个空的新列表

    for (int order = 0; order < 3; order++) { // 第1轮找学生，第2轮找教师，第3轮找管理员
        for (size_t i = 0; i < accounts.size(); i++) {
            if (accountRoleOrder(accounts[i]) == order) {
                result.push_back(accounts[i]); // 按原顺序挑出这一类账号
            }
        }
    }

    accounts = result;                       // 用排好序的列表替换原来的 accounts
}

//---------------------------------------------------------------------------------------------------------------
//---------------------------------------------整个程序用的读取输入函数----------------------------------------------

// ---------------读一整行
//（简而言之，这个函数是用来输出提示同时可以用来读取文件和cin输入的字符串）
// 功能：输出提示后读取一整行；返回读到的字符串，输入失败（EOF）返回空串
string readLine(const string& prompt) {
    if (!prompt.empty()) cout << prompt;//先输出参数里面的字符串（提示）
    string s;//创造输出返回值的字符串
    if (!getline(cin, s)) return "";//如果读取失败就返回空串

//由于Windows系统里面，换行实际上是“/r/n”,getline读取到/n
// 那么读入s里面的内容最后面应该是“/r” 
    if (!s.empty() && s.back() == '\r') s.pop_back();  // 去掉 Windows 行尾的 \r
    return s;
}

//----------------读一个 [low, high] 之间的整数，非法就重输；输入结束返回 -1
// 功能：反复读取并检查，直到得到 [low, high] 内的整数；输入结束返回 -1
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
//--------------------------------------------------------------------------------------------------------------
//----------------------------------------------析构构造函数----------------------------------------------------

// --------------构造函数：系统启动时还没有登录用户，currentUser 先置为 NULL
// accounts、students 等 vector 成员由编译器自动初始化
MainMenumanage::MainMenumanage() : currentUser(NULL) {}

//---------------析构函数
MainMenumanage::~MainMenumanage() {
    // 逐个 delete 用 new 创建的账号对象；accounts 是这些对象的所有者
    for (size_t i = 0; i < accounts.size(); i++) delete accounts[i];
    accounts.clear();
    // students 里只是同一批 Student 对象的指针，不能再 delete；清空 vector 即可
    students.clear();//销毁vector容器
}
//----------------------------------------------------------------------------------------------------------------
//---------------------------------------------数据读取和保存-----------------------------------------------------

//--------------------------------------------读取文件函数--------------------------------------------------------
// 功能：程序启动时把 data 目录下的全部文本数据一次性读入内存
// 顺序：账号 → 科目 → 年级 → 班级 → 每个班成绩 → 绩点规则
// 说明：先根据账号建 Person 对象，再用班级成绩文件补全学生的性别、年级、班级和成绩
void MainMenumanage::loadAll() {
    // 复用的行缓冲：下面的各个读取块都用 getline 往这个 string 里读一行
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

        // 逐行读取 accounts.txt；每行应为 7 列：账号 密码 角色 年级 班级 姓名 电话
        while (getline(ifa, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();//back查看最后一字符；pop_back删除最后一字符
            if (line.empty()) continue;//防止文件只有一个换行

            istringstream iss(line);//将line包装成输入流
            string useraccount, password, role, grade, clas, name, phone;//定义后面要用到的变量
            if (!(iss >> useraccount && iss >> password && iss >> role && iss >> grade && iss >> clas && iss >> name && iss >> phone)) continue;//判断字符串流的内容是否合理
            //根据role的不同，开辟不同的new内存
            // 按 role 创建不同的派生类对象，放入 accounts；学生还要额外放入 students
            if (role == "student") {
                Student* s = new Student(useraccount, password, name, "未知", phone);
                // 账号文件里如果已经写了年级班级（不是 "-"），先设置；否则等班级文件补全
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
    // 账号统一归类：学生 -> 教师 -> 管理员，同类保持读入顺序
    groupAccountsByRole(accounts);
    //2）读取科目,"data/subjects.txt"
    {
        ifstream ifs;
        ifs.open("data/subjects.txt", ios::in);//只读取，所以只采用iOS::in
        // 科目文件只有一行，用空格把每个科目名分开，逐个放入 subjects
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
        // 年级文件一行一个年级；去掉行尾 \r，空行跳过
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
        // 班级文件一行是“年级 班级名”，解析成功后组成 ClassInfo 放入 classList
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
    // 按班级列表逐个打开 data/grades/<年级>/<班级>.txt
    for (size_t k = 0; k < classList.size(); k++) {
        string path = "data/grades/" + classList[k].grade + "/" + classList[k].name + ".txt";
        ifstream fin(path);
        if (!fin) continue;
        while (getline(fin, line)) {
        // 每行：学号 姓名 性别 成绩1 成绩2 ...；先去掉 \r，空行跳过
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;

            istringstream iss(line);
            string id, name, gender;
            if (!(iss >> id >> name >> gender)) continue;
            //这里检查了s是否在我们的学生账号vector里面
            // 只读取在 accounts 中已经存在的学生（账号是学生身份的依据）
            Student* s = findStudent(id);
            //如果不包含，说明是烂数据，不予读取
            if (s == NULL) continue;

            //设置（完善学生vector中的信息，前面没有读入完整信息
            // 这里就通过读取全部学生信息，完善了学生容器中的学生信息
            s->setInfo(name, gender, classList[k].grade, classList[k].name);
            // 用班级文件中的信息补全/覆盖学生信息，并清空旧成绩后重新读入
            s->getScores().clear();//清理干净对应的成绩容器
            //录入对应成员成绩
            double v;
            while (iss >> v) s->addScore(v);
        }
        fin.close();
    }
    // 6) 绩点规则（data/gpa.txt：门槛分 绩点）
    // 读取绩点规则：每行“门槛分 绩点”，两个 vector 的下标一一对应
    ifstream fga("data/gpa.txt");
    double sc = 0, gp = 0;
    //下面就是分行读取绩点规则，然后存到对应的vector
    while (fga >> sc >> gp) {
        gpaScores.push_back(sc);
        gpaValues.push_back(gp);
    }
    fga.close();
}

//--------------------------------------------写回文件函数--------------------------------------------------------

//--------------------写回账号文件
// 默认ofstream的打开方式是“ios::out|ios:: trunc”
// 整体就是清空文件，从头开始写
// 功能：把 accounts 中全部账号写回 data/accounts.txt
// 每行 7 列：账号 密码 角色 年级 班级 姓名 电话；管理员没有年级班级，写 "-"
void MainMenumanage::saveAccounts() {
    ofstream fout("data/accounts.txt");
    // 打开文件（默认覆盖写）；打不开时提示并返回，避免误以为保存成功
    if (!fout) { cout << "无法写入 data/accounts.txt" << endl; return; }
    for (size_t i = 0; i < accounts.size(); i++) {
        Person* p = accounts[i];
        
        // 默认值给管理员用；教师、学生下面用 dynamic_cast 分别取自己的年级班级
        string g = "-", c = "-";//这个是默认，也就是单独对于超级管理员

        //这里单独定义教师和学生的年纪和班级输入
        // 教师取负责年级/负责班级，学生取本人年级/班级
        Teacher* t = dynamic_cast<Teacher*>(p);//调用dynamic_cast，返回当前多态的实际指向的类型
        if (t != nullptr) { g = t->getGrade(); c = t->getManagedClass(); }
        Student* st = dynamic_cast<Student*>(p);
        if (st != nullptr) { g = st->getGrade(); c = st->getClassName(); }
        // 按 7 列写一行；行尾 '\n' 用来分隔下一条记录
        fout << p->Getusername() << ' ' << p->Getuserpassword() << ' '
            << p->getRole() << ' ' << g << ' ' << c << ' '
            << p->getName() << ' ' << p->getPhone() << '\n';
    }
}

//--------------------班级信息写回
// 功能：把 classList 全部写回 data/classes.txt（每行：年级 班级名）
void MainMenumanage::saveClasses() {
    ofstream fout("data/classes.txt");
    if (!fout) return;
    // 逐个班级输出
    for (size_t i = 0; i < classList.size(); i++) {
        fout << classList[i].grade << ' ' << classList[i].name << '\n';
    }
}

// ------------------把某个班的学生和成绩写回 data/grades/<年级>/<班级>.txt
// 功能：把某个班的学生和成绩写回 data/grades/<年级>/<班级>.txt
// 每行格式：学号 姓名 性别 成绩1 成绩2 ...
void MainMenumanage::saveClassFile(const string& cls) {
    // 先由班级名查年级，才能拼出正确路径
    string grade = gradeOfClass(cls);
    ofstream fout("data/grades/" + grade + "/" + cls + ".txt");
    // 打开文件；对应的年级目录必须存在，否则打开失败
    if (!fout) {
        cout << "无法写入班级文件，请检查目录 data/grades/" << grade << "/ 是否存在。" << endl;
        return;
    }
    // 遍历全部学生，只写出属于本班的学生
    for (size_t i = 0; i < students.size(); i++) {
        Student* s = students[i];
        if (s->getClassName() != cls) continue;
        fout << s->Getusername() << ' ' << s->getName() << ' '
            << s->getGender();
        for (size_t k = 0; k < s->getScores().size(); k++) fout << ' ' << s->getScores()[k];
        fout << '\n';
    }
}

//---------------------------------------数据容器中的查找函数-----------------------------------------------------

//------------------查找账号函数（用于登录）
// 功能：按账号在 accounts 中查找，返回对应 Person*；找不到返回 NULL
Person* MainMenumanage::findAccount(const string& useraccount) {
    //循环函数遍历查找
    for (size_t i = 0; i < accounts.size(); i++) {
        if (accounts[i]->Getusername() == useraccount) return accounts[i];
    }
    return NULL;   // 找不到返回空
}

//------------------查找学生函数
// 功能：按学号在 students 中查找，返回 Student*；找不到返回 NULL
Student* MainMenumanage::findStudent(const string& id) {
    for (size_t i = 0; i < students.size(); i++)
        if (students[i]->Getusername() == id) return students[i];
    return NULL;
}

//----------------------------------提供后续操作需要的返回值但不修改数据的函数-------------------------------------

//-----------------将读取的student容器存储的所有学生信息，按照班级来对应到所求的list
// 返回 vector<Student*>
// 功能：从 students 中筛选出属于 cls 班的学生，返回指针列表（不复制对象）
vector<Student*> MainMenumanage::classStudents(const string& cls) {
    vector<Student*> list;
    for (size_t i = 0; i < students.size(); i++)
        if (students[i]->getClassName() == cls) list.push_back(students[i]);
    return list;
}

//-----------------将读取的学生信息，按照年级放入到所求的list
// 返回 vector<Student*>
// 功能：从 students 中筛选出属于 grade 年级的学生，返回指针列表
vector<Student*> MainMenumanage::gradeStudents(const string& grade) {
    vector<Student*> list;
    for (size_t i = 0; i < students.size(); i++)
        if (students[i]->getGrade() == grade) list.push_back(students[i]);
    return list;
}

//-----------------------------------------------------------------------------------------------
//-------------------------查询与计算辅助（绩点、平均分、排名）----------------------------------

//----------------绩点格式化函数，把绩点限制在两位小数
// 功能：把绩点格式化为固定两位小数的字符串（例如 3.425 → "3.42"）
// 说明：用 ostringstream 转换，不会改变 cout 之后的输出格式
string MainMenumanage::formatGpa(double v) {
    ostringstream oss;
    // setprecision 配合 fixed，固定保留两位小数
    oss << fixed << setprecision(2) << v;
    return oss.str();
}

//----------------绩点计算函数，返回对应分数的绩点
// 功能：把原始分换算成绩点；按 data/gpa.txt 中从高到低排列的门槛找第一个 score >= 门槛的项
double MainMenumanage::calcGpa(double score) {
    // 门槛分和绩点一一对应，读入 gpa.txt 时保持了从高到低的顺序
    for (size_t i = 0; i < gpaScores.size(); i++)
        if (score >= gpaScores[i]) return gpaValues[i];
    // 低于最低门槛（或规则为空）时返回 0.0
    return 0.0;
}

//----------------返回一个学生的平均绩点
// 功能：计算一个学生的平均绩点 = 各科绩点的平均值；没有成绩返回 0
double MainMenumanage::studentAverageGpa(Student* s) {
    // 空指针或成绩为空时直接返回 0，避免除以 0
    if (s == NULL || s->getScores().empty()) return 0.0;
    double sum = 0;
    // 把各科原始分逐个换算成绩点后累加
    for (size_t i = 0; i < s->getScores().size(); i++)
        sum += calcGpa(s->getScores()[i]);
    return sum / s->getScores().size();
}

//----------------返回一个班级的人均平均绩点
// 功能：计算班级人均平均绩点 = 班内每个学生“平均绩点”的平均值；空班返回 0
double MainMenumanage::classAverageGpa(const string& cls) {
    vector<Student*> list = classStudents(cls);
    // 取出本班学生；为空则直接返回 0
    if (list.empty()) return 0.0;
    double sum = 0;
    // 对每个学生调用 studentAverageGpa，再求平均
    for (size_t i = 0; i < list.size(); i++) sum += studentAverageGpa(list[i]);
    return sum / list.size();
}

//----------------返回指定班级的年级
// 功能：由班级名找所属年级；找不到返回空串
string MainMenumanage::gradeOfClass(const string& cls) {
    // 在 classList 中顺序查找同名班级
    for (size_t i = 0; i < classList.size(); i++) {
        if (classList[i].name == cls) return classList[i].grade;
    }
    return "";
}

//---------------返回指定学生的指定科目的成绩（总分或者单科）
//同样的，subject<0代表总分，不为0表示第subject+1门科目成绩
// 功能：取学生的分数：subject < 0 返回总分，否则返回第 subject 科成绩（下标从 0 开始）
double MainMenumanage::scoreOf(Student* s, int subject) {
    // subject 为负表示要总分；否则检查科目下标是否越界
    if (subject < 0) return s->getTotal();
    if (subject < (int)s->getScores().size()) return s->getScores()[subject];
    return 0.0;
}

//---------------计算班级的总分平均分
// 功能：班级总分平均 = 全班学生总分之和 ÷ 学生人数；空班返回 0
double MainMenumanage::classTotalAverage(const string& cls) {
    vector<Student*> list = classStudents(cls);
    // 空班判断，避免除以 0
    if (list.empty()) return 0;
    double sum = 0;
    for (size_t i = 0; i < list.size(); i++) sum += list[i]->getTotal();
    return sum / list.size();
}

//---------------计算班级的某一科的平均分
// 功能：某班某科的平均分 = 该科所有有成绩学生的分数之和 ÷ 有该科成绩人数
double MainMenumanage::subjectClassAverage(const string& cls, int subject) {
    vector<Student*> list = classStudents(cls);
    double sum = 0;
    // 只统计实际有该科成绩的学生，cnt 记录人数
    int cnt = 0;
    for (size_t i = 0; i < list.size(); i++) {
        if (subject < (int)list[i]->getScores().size()) {
            sum += list[i]->getScores()[subject];
            cnt++;
        }
    }
    // cnt 为 0 时返回 0，避免除以 0
    return cnt ? sum / cnt : 0;
}

//---------------返回某一个年级的班级总数
// 功能：统计某个年级在 classList 中共有多少个班级
int MainMenumanage::classCountInGrade(const string& grade) {
    int n = 0;
    for (size_t i = 0; i < classList.size(); i++)
        if (classList[i].grade == grade) n++;
    return n;
}

//--------------------------有返回值的排名函数---------------------------

//---------------返回某一个学生的指定科目（或者总分）的排名
// 在 list 里按分数从高到低排（同分按学号），返回 target 的名次（从 1 开始）
// 功能：在传入的学生列表中按总分或单科成绩排名（同分按学号），返回 target 的名次（从 1 开始）
// 说明：list 是按值传入（复制了一份指针列表），排序不会改变调用方原来的列表
int MainMenumanage::rankOf(vector<Student*> list, Student* target, int subject) {
    // 用 lambda 写比较规则：分数不等时按分数排，分数相等时按学号
    sort(list.begin(), list.end(), [this, subject](Student* a, Student* b) {
        double va = scoreOf(a, subject);
        double vb = scoreOf(b, subject);
        if (va != vb) return va > vb;
        return a->Getusername() < b->Getusername();
        });
    // 在排好序的列表中找到目标学生，下标 + 1 就是名次；找不到返回 0
    for (size_t i = 0; i < list.size(); i++)
        if (list[i] == target) return (int)i + 1;
    return 0;
}

// ---------------班级总分平均分在年级里的排名
// 功能：计算指定班级的总分平均在同年级各班中的名次
int MainMenumanage::classRankInGrade(const string& cls) {
    // 先由班级名找到年级，再取出同年级的所有班级名
    string grade = gradeOfClass(cls);
    vector<string> gradeCls;
    for (size_t i = 0; i < classList.size(); i++)
        if (classList[i].grade == grade) gradeCls.push_back(classList[i].name);
    // 按班级总分平均从高到低排序
    sort(gradeCls.begin(), gradeCls.end(), [this](const string& a, const string& b) {
        return classTotalAverage(a) > classTotalAverage(b);
        });
    for (size_t i = 0; i < gradeCls.size(); i++)
        if (gradeCls[i] == cls) return (int)i + 1;
    return 0;
}

// ---------------某科班级平均分在年级里的排名
// 功能：计算某科班级平均分在同年级各班中的名次
int MainMenumanage::subjectClassRankInGrade(const string& cls, int subject) {
    string grade = gradeOfClass(cls);
    vector<string> gradeCls;
    for (size_t i = 0; i < classList.size(); i++)
        if (classList[i].grade == grade) gradeCls.push_back(classList[i].name);
    // 按该科班级平均分从高到低排序
    sort(gradeCls.begin(), gradeCls.end(), [this, subject](const string& a, const string& b) {
        return subjectClassAverage(a, subject) > subjectClassAverage(b, subject);
        });
    for (size_t i = 0; i < gradeCls.size(); i++)
        if (gradeCls[i] == cls) return (int)i + 1;
    return 0;
}

//----------------某学生的平均绩点名次
// 功能：按“学生平均绩点”在传入列表中排名（同绩点按学号），返回 target 的 1 起名次
int MainMenumanage::gpaRankOf(vector<Student*> list, Student* target) {
    // 比较规则：平均绩点高的在前，绩点相等时按学号
    sort(list.begin(), list.end(), [this](Student* a, Student* b) {
        double va = studentAverageGpa(a);
        double vb = studentAverageGpa(b);
        if (va != vb) return va > vb;
        return a->Getusername() < b->Getusername();
        });
    for (size_t i = 0; i < list.size(); i++)
        if (list[i] == target) return (int)i + 1;
    return 0;
}

//----------------班级的人均绩点在年级名次
// 功能：计算班级人均平均绩点在同年级各班中的名次（同绩点按班级名）
int MainMenumanage::classGpaRankInGrade(const string& cls) {
    string grade = gradeOfClass(cls);
    vector<string> gradeCls;
    for (size_t i = 0; i < classList.size(); i++)
        if (classList[i].grade == grade) gradeCls.push_back(classList[i].name);
    // 按班级人均平均绩点从高到低排序
    sort(gradeCls.begin(), gradeCls.end(), [this](const string& a, const string& b) {
        double va = classAverageGpa(a);
        double vb = classAverageGpa(b);
        if (va != vb) return va > vb;
        return a < b;
        });
    for (size_t i = 0; i < gradeCls.size(); i++)
        if (gradeCls[i] == cls) return (int)i + 1;
    return 0;
}
//----------------------------------------------------------------------------------------------------------------
//-------------------------------------------------菜单与登录函数-------------------------------------------------

//----------主页面菜单
// 功能：输出主菜单的标题和两项选择（登录 / 退出）
void MainMenumanage::show_mainMenu() {
    cout << "-----------学生管理系统-----------" << endl
        << "-------------主页面----------------" << endl
        << "1.登录账号" << endl
        << "0.退出程序" << endl;
}
//---------主菜单退出程序的函数
// 功能：主菜单选择退出时，显示结束语、暂停，最后调用 exit(0) 结束程序
void MainMenumanage::ExitSystem()
{
    cout << "期待下次相见！" << endl;
    pauseScreen();
    exit(0);
}
//---------系统循环运行函数
// 功能：程序主循环：启动时读数据，然后反复显示主菜单并处理登录/退出
void MainMenumanage::run() {
    // 启动先读账号（accounts）文件
    // 数据只在启动时读一次；之后的修改都先在内存中完成，再通过 save... 写回文件
    loadAll();

    //循环主体
    while (true) {
        // 每轮主菜单前先清屏，防止上一轮的菜单和输出堆在屏幕上
        clearScreen();   // 进入主菜单前清屏
        show_mainMenu();
        //调用这个 readInt函数，实际上
        //就是想要输出这个"请输入您想实现的功能序号："
        //同时限制用户只能输入0或者1
        // 限制主菜单只能输入 0 或 1；readInt 在输入结束时会返回 -1
        int choice = readInt("请输入您想实现的功能序号：", 0, 1);
        if (choice == -1)  break;
        // 0 → 退出；-1（输入流结束）也直接结束循环
        if (choice == 0) { ExitSystem(); break; }
        if (choice == 1) {
        // 1 → 登录；登录返回（退出登录）后暂停，让用户看到“已退出登录”
            login();
            pauseScreen();   // 退出登录后暂停，方便看提示
        }
    }
}
//---------登录函数
// 功能：登录流程：读账号 → 检查账号存在/是否被禁用 → 最多 3 次密码 → 成功后进入对应角色菜单
void MainMenumanage::login() {
    //读入用户输入的内容
    // 直接回车（空账号）时不继续；readLine 在输入结束时也返回空串
    string useraccount = readLine("请输入账号：");
    if (useraccount.empty()) return;//这里截断一下没有输入账号的情况
   //接下来先验证账号有没有和有没有被禁用
    // 按账号查找 Person*；找不到时记录失败日志并返回主菜单
    Person* p = findAccount(useraccount);
    if (p == NULL) {
        cout << "账号不存在。" << endl;
        logAction(useraccount, "-", "登录失败：账号不存在");
        return;
    }
    // 账号被禁用时不允许登录，同样记录一条失败日志
    if (!p->isEnabled()) {
        cout << "该账号已被禁用，请联系管理员。" << endl;
        logAction(useraccount, p->getRole(), "登录失败：账号已被禁用");
        return;
    }

    //通过以上检查，表示账号存在
    //那么进入验证密码程序
    // wrong 记录密码输错次数；最多允许 3 次
    int wrong = 0;//这个是密码输出错误次数
    //给三次输入机会
    while (true) {
        // 读密码并与账号密码比较；正确就跳出循环继续登录
        string pwd = readLine("请输入密码：");
        if (pwd == p->Getuserpassword()) break;
        // 密码错误：次数加一、提示剩余次数、写日志
        wrong++;
        cout << "密码错误（第"<< wrong << "次，您还有" << 3-wrong << "次机会。）" << endl;
        logAction(useraccount, p->getRole(), "登录失败：密码错误");
        //输错三次，直接强制退出程序
        // 连续输错 3 次：提示锁定并直接退出整个程序
        if (wrong >= 3) {
            cout << "密码连续输错 3 次，本次程序将对您锁定!" << endl;
            cout << "期待下次相见！" << endl;
            pauseScreen();
            exit(0);
        }
    }
    // 登录成功：输出欢迎信息、记录成功日志
    cout << "登录成功，欢迎 " << p->getName() << "（" << p->getRole() << "）" << endl;
    logAction(useraccount, p->getRole(), "登录成功");
    // currentUser 供操作日志取“当前账号/角色”，学生查看成绩时也会用到
    currentUser = p;
    // 通过基类指针调用虚函数 run：按实际对象类型进入学生/教师/管理员菜单（多态）
    p->run(*this);
    // 从角色菜单返回（退出登录）后补一条退出日志，并清空 currentUser
    logAction(useraccount, p->getRole(), "退出登录");
    currentUser = NULL;
}
//----------------------------------------------------------------------------------------------------------------
//----------------------------------------输出数据但不修改的相关函数----------------------------------------------

//------打印一个学生（成绩、总分、平均、是否有不及格科目）
// 功能：输出一个学生的基本信息、各科原始分与绩点、总分/平均分/平均绩点（教师查看、搜索、改分时复用）
void MainMenumanage::printStudentLine(Student* s) {
    cout << s->Getusername() << "  " << s->getName() << "  " << s->getGender()
        << "  班级:" << s->getClassName() << "  成绩:";
    // 每科输出“科目名:原始分(绩点X)”；subjects 不足时按无科目名处理
    for (size_t i = 0; i < s->getScores().size(); i++) {
        cout << "  ";
        if (i < subjects.size()) cout << subjects[i] << ":";
        cout << s->getScores()[i] << "(绩点" << calcGpa(s->getScores()[i]) << ")";
    }
    // 行尾补总分、平均分、平均绩点；hasFailed() 为真时标记“有不及格”
    cout << "  | 总分:" << s->getTotal() << "  平均:" << s->getAverage()
        << "  平均绩点:" << formatGpa(studentAverageGpa(s))
        << (s->hasFailed() ? "  [有不及格]" : "") << endl;
}

//------单独查询输出指定班级的指定学生的信息
// 功能：按学号/姓名关键字在本班查找并显示匹配学生，同时记录搜索日志
void MainMenumanage::searchStudent(const string& cls) {
    // 读关键字（空串会匹配所有人；输入结束也返回空串）
    string key = readLine("输入学号或姓名关键字：");
    // 日志里带上搜索关键字和班级，便于事后知道“谁搜了什么”
    logAction(currentName(), currentRole(), "搜索本班学生：" + key + "（" + cls + "）");
    vector<Student*> list = classStudents(cls);
    bool found = false;
    // 用 string::find 判断学号或姓名中是否包含关键字
    for (size_t i = 0; i < list.size(); i++) {
        if (list[i]->Getusername().find(key) != string::npos ||
            list[i]->getName().find(key) != string::npos) {
            found = true;
            printStudentLine(list[i]);
        }
    }
    // 整个班都没有匹配项时给出提示
    if (!found) cout << "未找到匹配的学生。" << endl;
}

//----输出科目列表
// 功能：按编号输出科目列表，供用户选择“第几科”前查看
void MainMenumanage::printSubjects() {
    cout << "科目：";
    for (size_t i = 0; i < subjects.size(); i++)
        cout << i + 1 << "." << subjects[i] << "  ";
    cout << endl;
}

//--=--打印班级列表--
// 功能：按序号输出所有班级（供管理员“查看某个班级成绩”前选择）
void MainMenumanage::printClasses() {
    cout << "班级列表：" << endl;
    for (size_t i = 0; i < classList.size(); i++) {
        cout << "  " << i + 1 << ". " << classList[i].grade << "级 "
            << classList[i].name << endl;
    }
}

//-----输出所有的账号
// 功能：管理员查看全部账号：逐个输出账号、姓名、角色、年级班级、电话和启用状态
void MainMenumanage::showAllAccounts() {
    cout << "全部账号：" << endl;
    for (size_t i = 0; i < accounts.size(); i++) {
        Person* p = accounts[i];
        Teacher* t = dynamic_cast<Teacher*>(p);
        Student* st = dynamic_cast<Student*>(p);
        // 默认管理员没有年级班级；教师取负责年级/班级，学生取本人年级/班级
        string gc = "- -";
        if (t != nullptr) gc = t->getGrade() + " " + t->getManagedClass();
        else if (st != nullptr) gc = st->getGrade() + " " + st->getClassName();
        // 输出一行；最后根据 isEnabled() 显示 [正常] 或 [禁用]
        cout << "  " << p->Getusername() << "  " << p->getName() << "  "
            << p->getRole() << "  年级班级:" << gc
            << "  电话:" << p->getPhone()
            << (p->isEnabled() ? "  [正常]" : "  [禁用]") << endl;
    }
    cout << "共 " << accounts.size() << " 个账号。" << endl;
}

//---班级学生平均分分布输出--
// 功能：把某班学生的平均分按 5 个分数段统计，并用 '#' 字符画出柱状图
void MainMenumanage::showBarChart(const string& cls) {
    vector<Student*> list = classStudents(cls);
    if (list.empty()) return;
    // 下标 0~4 分别对应 <60、60-69、70-79、80-89、90-100
    int cnt[5] = { 0, 0, 0, 0, 0 };
    // 逐个学生取平均分，落到对应分段，计数加一
    for (size_t i = 0; i < list.size(); i++) {
        double a = list[i]->getAverage();
        if (a < 60) cnt[0]++;
        else if (a < 70) cnt[1]++;
        else if (a < 80) cnt[2]++;
        else if (a < 90) cnt[3]++;
        else cnt[4]++;
    }
    // 分段名称，与 cnt 数组下标对应
    const char* label[5] = { "<60", "60-69", "70-79", "80-89", "90-100" };
    cout << "===== " << cls << " 平均分分布 =====" << endl;
    // 每一段输出标签、井号（人数）和具体人数
    for (int i = 0; i < 5; i++) {
        cout << setw(7) << label[i] << " |";
        for (int j = 0; j < cnt[i]; j++) cout << '#';
        cout << " " << cnt[i] << endl;
    }
}

//-----打印某个班的所有学生---
// 功能：输出某班全部学生：先显示班级和人数，再逐个调用 printStudentLine
void MainMenumanage::printStudentsOf(const string& cls) {
    vector<Student*> list = classStudents(cls);
    if (list.empty()) { cout << "该班级暂无学生。" << endl; return; }
    cout << "班级：" << cls << "  人数：" << list.size() << endl;
    for (size_t i = 0; i < list.size(); i++) printStudentLine(list[i]);
}

//----输出班级整体学生数据
// 功能：输出某班整体统计：总分/各科的平均、最高、最低、及格情况，并附班级在年级中的排名
void MainMenumanage::showClassStats(const string& cls) {
    vector<Student*> list = classStudents(cls);
    if (list.empty()) { cout << "该班级暂无学生。" << endl; return; }

    // 统计总分：sum 求和、maxv/minv 记录最高/最低、allPass 统计全科及格人数
    double sum = 0, maxv = -1, minv = 1e9;
    int allPass = 0;
    // 遍历全班，统计总分及全科及格人数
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

    // 逐科统计：平均、最高、最低、及格人数；没有该科成绩的学生跳过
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
        // 该科没有任何人有成绩时跳过不输出
        if (cnt == 0) continue;
        cout << setprecision(1) << "  " << subjects[k] << "：平均 " << s / cnt
            << "  最高 " << hi << "  最低 " << lo << "  及格 " << pass << "/" << cnt << endl;
    }
    // 调用排名辅助函数，在末尾追加本班总分平均、各科平均分、本班人均绩点的年级排名
    showClassRankInGrade(cls);   // 本班总分平均在年级的位次
    showClassGpaRankInGrade(cls); // 本班人均平均绩点在年级的位次
}

//---全校的学生和老师统计输出--
// 功能：全校统计：按角色分别统计人数，并统计学生总分平均
void MainMenumanage::showGlobalStats() {
    // 分别统计 student / teacher / admin 的数量
    int sc = 0, tc = 0, ac = 0;
    for (size_t i = 0; i < accounts.size(); i++) {
        string r = accounts[i]->getRole();
        if (r == "student") sc++;
        else if (r == "teacher") tc++;
        else ac++;
    }
    // 学生总分的平均值（没有学生时最后不输出，避免除以 0）
    double sum = 0;
    for (size_t i = 0; i < students.size(); i++) sum += students[i]->getTotal();
    cout << "===== 全校统计 =====" << endl;
    cout << "学生 " << sc << " 人，教师 " << tc << " 人，管理员 " << ac
        << " 人，年级 " << grades.size() << " 个，班级 " << classList.size() << " 个" << endl;
    // 有学生时才输出平均分；fixed 保留 1 位小数
    if (sc > 0)
        cout << fixed << setprecision(1) << "学生总分平均：" << sum / sc << endl;
}

//---------------------------------------排名输出函数-----------------------------------------
// （k，也就是这个subject=-1就是求总分）
//要是不是-1，就是求某一个具体的科目
//如果是具体科目（这里在使用时，要把用户输入的第x科，在传参数时，subject=x-1）

//--------------------学生查看成绩函数（原始分+绩点+绩点排名）
// 功能：学生查看自己的成绩：个人信息、各科原始分与绩点、总分/平均/平均绩点、本人班级/年级平均绩点排名
void MainMenumanage::showStudentDetail(Student* s) {
    // 复用 Person 的虚函数 showuser() 输出学号/姓名/性别/年级/班级/电话
    s->showuser();
    cout << "各科成绩与绩点：" << endl;
    // 逐科输出“科目：原始分  绩点：X”；要求 subjects 和成绩都有效
    for (size_t i = 0; i < s->getScores().size() && i < subjects.size(); i++) {
        cout << "  " << subjects[i] << "：" << s->getScores()[i]
            << "  绩点：" << calcGpa(s->getScores()[i]) << endl;
    }
    cout << "总分：" << s->getTotal() << "  平均分：" << s->getAverage()
        << "  平均绩点：" << formatGpa(studentAverageGpa(s)) << endl;
    // 未分班的学生无法计算班级/年级排名，只有已分班才输出下面的绩点排名
    if (s->getClassName() != "未分班") {
        vector<Student*> clsList = classStudents(s->getClassName());
        vector<Student*> gradeList = gradeStudents(s->getGrade());
        cout << "本班人均平均绩点：" << formatGpa(classAverageGpa(s->getClassName())) << endl;
        cout << "班级平均绩点排名：第 " << gpaRankOf(clsList, s)
            << " 名（共 " << clsList.size() << " 人）" << endl;
        cout << "年级平均绩点排名：第 " << gpaRankOf(gradeList, s)
            << " 名（共 " << gradeList.size() << " 人）" << endl;
    }
}

//--------------------班级学生的平均绩点排名输出
// 功能：输出班级内每个学生的平均绩点排名（按平均绩点从高到低，同绩点按学号）
void MainMenumanage::showGpaRank(const string& cls) {
    vector<Student*> list = classStudents(cls);
    if (list.empty()) { cout << "该班级暂无学生。" << endl; return; }
    // 排序规则：平均绩点高的在前，同绩点按学号
    sort(list.begin(), list.end(), [this](Student* a, Student* b) {
        double va = studentAverageGpa(a);
        double vb = studentAverageGpa(b);
        if (va != vb) return va > vb;
        return a->Getusername() < b->Getusername();
        });
    cout << "===== 班级 " << cls << " 学生平均绩点排名 =====" << endl;
    for (size_t i = 0; i < list.size(); i++) {
        cout << "  第" << setw(2) << i + 1 << "名  " << list[i]->Getusername() << "  "
            << list[i]->getName() << "  平均绩点:" << formatGpa(studentAverageGpa(list[i])) << endl;
    }
}

//--------------------年级学生平均绩点排名输出
// 功能：输出年级内每个学生的平均绩点排名（额外显示所在班级）
void MainMenumanage::showGradeGpaRank(const string& grade) {
    vector<Student*> list = gradeStudents(grade);
    if (list.empty()) { cout << "该年级暂无学生。" << endl; return; }
    // 同班级排名一样，按平均绩点降序、同绩点按学号排序
    sort(list.begin(), list.end(), [this](Student* a, Student* b) {
        double va = studentAverageGpa(a);
        double vb = studentAverageGpa(b);
        if (va != vb) return va > vb;
        return a->Getusername() < b->Getusername();
        });
    cout << "===== " << grade << " 级 学生平均绩点排名 =====" << endl;
    for (size_t i = 0; i < list.size(); i++) {
        cout << "  第" << setw(2) << i + 1 << "名  " << list[i]->Getusername() << "  "
            << list[i]->getName() << "  " << list[i]->getClassName()
            << "  平均绩点:" << formatGpa(studentAverageGpa(list[i])) << endl;
    }
}

//--------------------指定班级的排名情况输出（总分或者单科）
// 功能：输出某个班的总分或单科排名；先询问升/降序，再排序显示
void MainMenumanage::showRank(const string& cls, int subject) {
    vector<Student*> list = classStudents(cls);
    if (list.empty()) { cout << "该班级暂无学生。" << endl; return; }

    // 让用户选择排序方式
    // 1 = 从高到低，2 = 从低到高；输入结束（-1）则直接返回
    int order = readInt("排序方式（1 从高到低，2 从低到高）：", 1, 2);
    if (order == -1) return;
    bool asc = (order == 2);

    // 比较器：按总分或指定科分数排序；asc 控制升/降序，同分按学号
    sort(list.begin(), list.end(), [subject, asc](Student* a, Student* b) {
        double va = (subject < 0) ? a->getTotal()
            : (subject < (int)a->getScores().size() ? a->getScores()[subject] : 0.0);
        double vb = (subject < 0) ? b->getTotal()
            : (subject < (int)b->getScores().size() ? b->getScores()[subject] : 0.0);
        if (va != vb) return asc ? (va < vb) : (va > vb);   // 关键：按 asc 决定方向
        return a->Getusername() < b->Getusername();          // 同分按学号
        });

    // 标题根据 subject 决定：-1 显示“总分”，否则显示科目名；输出排序方向
    string title = (subject < 0) ? "总分" : subjects[subject];
    cout << "班级 " << cls << "  " << title << "排名"
        << (asc ? "（从低到高）" : "（从高到低）") << "：" << endl;
    // 逐行输出名次、学号、姓名；单科排名再额外输出该科分数和总分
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

//-------------------指定年级的整体排名输出（总分或者指定科目）
// 功能：输出某个年级的总分或单科排名（先选择升/降序）
void MainMenumanage::showGradeRank(const string& grade, int subject) {
    vector<Student*> list = gradeStudents(grade);
    if (list.empty()) { cout << "该年级暂无学生。" << endl; return; }

    // 先选择排序方式；-1 表示输入结束
    int order = readInt("排序方式（1 从高到低，2 从低到高）：", 1, 2);
    if (order == -1) return;
    bool asc = (order == 2);

    // 用 scoreOf 取总分或单科分，按 asc 升/降序排序，同分按学号
    sort(list.begin(), list.end(), [this, subject, asc](Student* a, Student* b) {
        double va = scoreOf(a, subject);
        double vb = scoreOf(b, subject);
        if (va != vb) return asc ? (va < vb) : (va > vb);
        return a->Getusername() < b->Getusername();
        });

    // 标题、排序方向、逐行输出（带班级）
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

//-------------------班级的人均平均绩点在年级的排名输出
// 功能：输出本班人均平均绩点及其在年级的排名，并列出同年级各班级人均绩点顺序
void MainMenumanage::showClassGpaRankInGrade(const string& cls) {
    string grade = gradeOfClass(cls);
    // 先找出同年级各班级名
    vector<string> gradeCls;
    for (size_t i = 0; i < classList.size(); i++)
        if (classList[i].grade == grade) gradeCls.push_back(classList[i].name);
    // 按班级人均平均绩点从高到低排序（同绩点按班级名）
    sort(gradeCls.begin(), gradeCls.end(), [this](const string& a, const string& b) {
        double va = classAverageGpa(a);
        double vb = classAverageGpa(b);
        if (va != vb) return va > vb;
        return a < b;
        });
    // 先输出本班的人均绩点和排名，再列全年级班级顺序
    cout << "本班人均平均绩点 " << formatGpa(classAverageGpa(cls))
        << "，在 " << grade << " 级的 " << gradeCls.size() << " 个班中排第 "
        << classGpaRankInGrade(cls) << " 名。" << endl;
    cout << "年级班级人均平均绩点排名：";
    for (size_t i = 0; i < gradeCls.size(); i++) {
        cout << (i ? " > " : "") << (int)i + 1 << "." << gradeCls[i]
            << "(" << formatGpa(classAverageGpa(gradeCls[i])) << ")";
    }
    cout << endl;
}

//-------------------老师查看绩点排名（本班 + 年级班级）
// 功能：教师查看绩点排名：先输出本班学生平均绩点排名，再输出本班人均平均绩点在年级的排名
void MainMenumanage::showTeacherGpaRank(const string& cls) {
    showGpaRank(cls);
    showClassGpaRankInGrade(cls);
}

// ------------------输出本班总分平均分在年级的排名 + 各科班级平均分在年级的排名-----
// 功能：输出本班总分平均的年级排名和同年级班级总分平均顺序，并逐科输出“本班平均分 + 年级排名”
void MainMenumanage::showClassRankInGrade(const string& cls) {
    string grade = gradeOfClass(cls);
    // 取同年级班级列表
    vector<string> gradeCls;
    for (size_t i = 0; i < classList.size(); i++)
        if (classList[i].grade == grade) gradeCls.push_back(classList[i].name);
    // 按总分平均从高到低排序
    sort(gradeCls.begin(), gradeCls.end(), [this](const string& a, const string& b) {
        return classTotalAverage(a) > classTotalAverage(b);
        });

    // 设置一位小数输出；先输出本班总分平均和名次，再列全年级班级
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

    // 对每一科输出本班平均分及在年级中的名次（年级第 x/班级数 名）
    cout << "各科班级平均分年级排名：" << endl;
    for (size_t k = 0; k < subjects.size(); k++) {
        cout << "  " << subjects[k] << "：本班平均 " << subjectClassAverage(cls, (int)k)
            << "，年级第 " << subjectClassRankInGrade(cls, (int)k)
            << "/" << gradeCls.size() << " 名" << endl;
    }
}

//-------------------设置成绩预警函数-------
//不及格和低于班级平均分10分
// 功能：成绩预警：列出不及格科目，以及总分低于班级平均分 10 分以上的学生
void MainMenumanage::showWarning(const string& cls) {
    vector<Student*> list = classStudents(cls);
    if (list.empty()) return;
    // 先算本班总分平均，用于判断“低于平均 10 分以上”
    double avg = 0;
    for (size_t i = 0; i < list.size(); i++) avg += list[i]->getTotal();
    avg /= list.size();
    cout << "===== 成绩预警（" << cls << "）=====" << endl;
    bool any = false;
    // 逐个学生检查：先看各科是否低于 60，再看总分是否低于班级平均 - 10
    for (size_t i = 0; i < list.size(); i++) {
        Student* s = list[i];
        string msg;
        // 收集该学生所有不及格科目，拼成提示信息
        for (size_t k = 0; k < s->getScores().size() && k < subjects.size(); k++) {
            if (s->getScores()[k] < 60) msg += " " + subjects[k] + "不及格";
        }
        // 总分低于班级平均 10 分以上时追加提示
        if (s->getTotal() < avg - 10) msg += " 总分低于班级平均10分以上";
        // msg 不为空说明该学生需要预警，打印学号、姓名和原因
        if (!msg.empty()) {
            any = true;
            cout << "  " << s->Getusername() << " " << s->getName() << ":" << msg << endl;
        }
    }
    if (!any) cout << "  没有需要预警的学生。" << endl;
}
//---------------------------------------------------------------------------------------------------------------
//----------------------------------账号管理（改密、增删、禁用/启用、重置）--------------------------------------

//---改变账号密码的函数
// 功能：修改密码：先验原密码，再检查新密码长度并写回 accounts
void MainMenumanage::changePassword(Person* p) {
    // 读取原密码并与当前密码比较；不一致直接返回
    string oldp = readLine("原密码：");
    if (p->Getuserpassword() != oldp) { cout << "原密码错误。" << endl; return; }
    // 读新密码，长度至少 6 位
    string newp = readLine("新密码（至少6位）：");
    if (newp.size() < 6) { cout << "新密码太短。" << endl; return; }
    // 更新内存中的密码，写回 accounts 文件，并记日志
    p->setPassword(newp);
    saveAccounts();
    logAction(p->Getusername(), p->getRole(), "修改密码");
    cout << "密码修改成功。" << endl;
}
//---添加账号的函数
// 功能：管理员新建账号
// 类型 1/2/3 分别是学生/教师/管理员；学生和教师需要年级班级，学生还必须录入各科成绩
// 新建学生时会同时写 accounts.txt 和对应班级文件，保证两处一致
void MainMenumanage::addAccount() {
    // 选择账号类型（1 学生、2 教师、3 管理员）；输入结束则返回
    int type = readInt("账号类型（1学生 2教师 3管理员）：", 1, 3);
    if (type == -1) return;
    string id = readLine("账号（学号/工号）：");
    if (id.empty()) { cout << "账号不能为空。" << endl; return; }
    if (findAccount(id) != nullptr) { cout << "账号已存在。" << endl; return; }
    string pwd = readLine("密码（至少6位）：");
    if (pwd.size() < 6) { cout << "密码太短。" << endl; return; }
    string name = readLine("姓名：");
    string phone = readLine("联系电话：");

    // 按类型创建对应对象；p 最后统一加入 accounts
    Person* p = nullptr;
    if (type == 1) {
        // 学生：读年级、班级、性别；若班级不在 classList，先登记班级并写回 classes.txt
        string grade = readLine("年级（如 2025）：");
        string cls = readLine("班级（如 C2501）：");
        string gender = readLine("性别（男/女）：");
        // 检查班级是否已存在，同时顺便准备好 classList（供后面写入班级文件用）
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
        // 逐科读成绩（0~100）；输入结束（-1）时按 0 处理，保证成绩数量与科目数一致
        for (size_t i = 0; i < subjects.size(); i++) {
            int v = readInt(subjects[i] + "成绩（0~100）：", 0, 100);
            if (v == -1) v = 0;
            s->addScore((double)v);
        }
        // 学生对象加入 students 和 accounts；马上把班级文件写一次，把该生写进去
        students.push_back(s);
        p = s;
        saveClassFile(cls);   // 写入 data/grades/<年级>/<班级>.txt
    }
    // 教师：读负责年级、负责班级；班级不存在时同样登记到 classList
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
    // 管理员：只需要账号、密码、姓名、电话
    else {
        p = new Supermanager(id, pwd, name, phone);
    }
    // 把新账号加入 accounts，写回账号文件，并记录“新建账号”日志
    accounts.push_back(p);
    groupAccountsByRole(accounts);   // 新账号放到对应角色类别的最后
    saveAccounts();
    logAction(currentName(), currentRole(), "新建账号 " + p->Getusername());
    cout << "账号创建成功。" << endl;
}

//----删除账号的函数
// 功能：管理员删除账号；删除学生时同步从 students 和班级文件中移除
void MainMenumanage::deleteAccount() {
    // 读要删除的账号名；空串直接返回
    string id = readLine("要删除的账号：");
    if (id.empty()) return;
    // 遍历 accounts 找到目标账号
    for (size_t i = 0; i < accounts.size(); i++) {
        if (accounts[i]->Getusername() != id) continue;
        Student* s = dynamic_cast<Student*>(accounts[i]);
        // 学生：先把它从 students 中移除，再 delete 并从 accounts 中移除，最后重写班级文件
        if (s != nullptr) {
            string cls = s->getClassName();
            for (size_t j = 0; j < students.size(); j++) {
                if (students[j] == s) { students.erase(students.begin() + j); break; }
            }
            delete accounts[i];
            accounts.erase(accounts.begin() + i);
            saveClassFile(cls);
        }
        // 教师/管理员：只需要 delete 并从 accounts 中移除
        else {
            delete accounts[i];
            accounts.erase(accounts.begin() + i);
        }
        // 写回账号文件，记录日志，提示成功并结束（只删一个）
        saveAccounts();
        logAction(currentName(), currentRole(), "删除账号 " + id);
        cout << "删除成功。" << endl;
        return;
    }
    // 遍历完都没有找到
    cout << "账号不存在。" << endl;
}
//-----将账号启用或者禁用
// 功能：管理员切换指定账号的启用状态（正常 / 禁用），写回文件并记日志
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
// 功能：管理员重置指定账号的密码（至少 6 位），写回文件并记日志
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
//----------------------------------------------------------------------------------------------------------------
//-----------------------------------------------报表输出函数-----------------------------------------------------

//--------指定学生报表导出
//文件名为"data/reports/export_student_"
// 功能：导出某个学生的个人报表到 data/reports/export_student_<学号>.txt
// 内容：个人信息、各科原始分与绩点、总分/平均/平均绩点、班级/年级总分排名、班级/年级平均绩点排名
void MainMenumanage::exportStudentReport(Student* s) {
    // 拼出报表文件路径并打开；打不开时提示先创建 data/reports 目录
    string file = "data/reports/export_student_" + s->Getusername() + ".txt";
    ofstream fout(file);
    if (!fout) {
        cout << "无法写入报表，请先创建 data/reports/ 文件夹。" << endl;
        return;
    }
    // 报表标题和个人信息
    fout << "学生成绩报表" << endl;
    fout << "学号：" << s->Getusername() << " 姓名：" << s->getName()
        << " 性别：" << s->getGender() << " 年级：" << s->getGrade()
        << " 班级：" << s->getClassName() << " 电话：" << s->getPhone() << endl;
    // 逐科输出“科目：原始分  绩点：X”
    for (size_t i = 0; i < subjects.size() && i < s->getScores().size(); i++) {
        fout << subjects[i] << "：" << s->getScores()[i]
            << "  绩点：" << calcGpa(s->getScores()[i]) << endl;
    }
    // 总分、平均分、平均绩点
    fout << "总分：" << s->getTotal() << "  平均分：" << s->getAverage()
        << "  平均绩点：" << formatGpa(studentAverageGpa(s)) << endl;
    // 取该生所在班和所在年级的学生列表，用来计算总分排名与绩点排名
    // 班级 / 年级总分排名
    vector<Student*> clsList = classStudents(s->getClassName());
    vector<Student*> gradeList = gradeStudents(s->getGrade());
    fout << "班级总分排名：第 " << rankOf(clsList, s, -1) << " 名（共 "
        << clsList.size() << " 人）" << endl;
    fout << "年级总分排名：第 " << rankOf(gradeList, s, -1) << " 名（共 "
        << gradeList.size() << " 人）" << endl;
    // 输出本班人均平均绩点、该生班级平均绩点排名、年级平均绩点排名
    // 班人均绩点 / 绩点排名
    fout << "本班人均平均绩点：" << formatGpa(classAverageGpa(s->getClassName())) << endl;
    fout << "班级平均绩点排名：第 " << gpaRankOf(clsList, s) << " 名（共 "
        << clsList.size() << " 人）" << endl;
    fout << "年级平均绩点排名：第 " << gpaRankOf(gradeList, s) << " 名（共 "
        << gradeList.size() << " 人）" << endl;
    // 关闭文件、记导出日志并提示文件路径
    fout.close();
    logAction(s->Getusername(), "student", "导出个人成绩报表");
    cout << "已导出到 " << file << endl;
}

//---------指定班级报表
// 功能：导出班级报表到 data/reports/export_class_<班级>.txt
// 结构：一、班级基本情况；二、各科班级平均分及年级排名；三、学生成绩明细；
//       四、学生总分排名；五、学生平均绩点排名
void MainMenumanage::exportClassReport(const string& cls) {
    // 拼路径并打开文件，打不开时提示
    string file = "data/reports/export_class_" + cls + ".txt";
    ofstream fout(file);
    if (!fout) {
        cout << "无法写入报表，请先创建 data/reports/ 文件夹。" << endl;
        return;
    }
    // 取年级名和本班学生列表，后面多节都要用
    string grade = gradeOfClass(cls);
    vector<Student*> list = classStudents(cls);

    // 一、班级基本情况：班级、年级、人数、本班总分平均及年级排名、本班人均绩点及年级排名
    fout << "班级成绩单：" << cls << "（" << grade << " 级）" << endl;
    fout << "==============================" << endl;
    fout << "一、班级基本情况" << endl;
    fout << "  班级：" << cls << "  年级：" << grade << "  人数：" << list.size() << endl;
    fout << "  本班总分平均：" << classTotalAverage(cls)
        << "  年级排名：第 " << classRankInGrade(cls) << " 名（共 "
        << classCountInGrade(grade) << " 个班）" << endl;
    fout << "  本班人均平均绩点：" << formatGpa(classAverageGpa(cls))
        << "  年级排名：第 " << classGpaRankInGrade(cls) << " 名（共 "
        << classCountInGrade(grade) << " 个班）" << endl;
    fout << endl;

    // 二、逐科输出班级平均分及它在年级中的排名（括号里注明班级总数）
    fout << "二、各科班级平均分及年级排名" << endl;
    for (size_t k = 0; k < subjects.size(); k++) {
        fout << "  " << subjects[k] << "：" << subjectClassAverage(cls, (int)k)
            << "  年级排名：第 " << subjectClassRankInGrade(cls, (int)k)
            << " 名（共 " << classCountInGrade(grade) << " 个班）" << endl;
    }
    fout << endl;

    // 三、学生成绩明细：每个学生 3 行（学号/姓名/性别、各科分数与绩点、总分/平均/平均绩点）
    fout << "三、学生成绩明细" << endl;
    // 每个学生先输出身份行，再输出各科，最后输出汇总行；学生之间空一行
    for (size_t i = 0; i < list.size(); i++) {
        fout << "  " << list[i]->Getusername() << "  " << list[i]->getName()
            << "  " << list[i]->getGender() << endl;
        fout << "    ";
        for (size_t k = 0; k < list[i]->getScores().size(); k++) {
            if (k > 0) fout << "  ";
            if (k < subjects.size()) fout << subjects[k] << "：";
            fout << list[i]->getScores()[k] << "（绩点"
                << calcGpa(list[i]->getScores()[k]) << "）";
        }
        fout << endl;
        fout << "    总分：" << list[i]->getTotal()
            << "  平均分：" << list[i]->getAverage()
            << "  平均绩点：" << formatGpa(studentAverageGpa(list[i])) << endl;
        fout << endl;
    }

    // 四、学生总分排名：复制一份列表，按总分降序（同分按学号）排序后输出
    fout << "四、学生总分排名" << endl;
    // 复制列表，避免打乱后面按绩点排名时使用的原顺序
    vector<Student*> totalList = list;
    sort(totalList.begin(), totalList.end(), [](Student* a, Student* b) {
        if (a->getTotal() != b->getTotal()) return a->getTotal() > b->getTotal();
        return a->Getusername() < b->Getusername();
        });
    for (size_t i = 0; i < totalList.size(); i++) {
        fout << "  第" << i + 1 << "名  " << totalList[i]->Getusername() << "  "
            << totalList[i]->getName() << "  " << totalList[i]->getGender()
            << "  总分：" << totalList[i]->getTotal()
            << "  平均分：" << totalList[i]->getAverage()
            << "  平均绩点：" << formatGpa(studentAverageGpa(totalList[i])) << endl;
    }
    fout << endl;

    // 五、学生平均绩点排名：按平均绩点降序（同绩点按学号）
    fout << "五、学生平均绩点排名" << endl;
    vector<Student*> gpaList = list;
    sort(gpaList.begin(), gpaList.end(), [this](Student* a, Student* b) {
        double va = studentAverageGpa(a);
        double vb = studentAverageGpa(b);
        if (va != vb) return va > vb;
        return a->Getusername() < b->Getusername();
        });
    for (size_t i = 0; i < gpaList.size(); i++) {
        fout << "  第" << i + 1 << "名  " << gpaList[i]->Getusername() << "  "
            << gpaList[i]->getName() << "  " << gpaList[i]->getGender()
            << "  平均绩点：" << formatGpa(studentAverageGpa(gpaList[i])) << endl;
    }

    // 关闭文件、记录导出日志、提示文件路径
    fout.close();
    logAction(currentName(), currentRole(), "导出班级报表 " + cls);
    cout << "已导出到 " << file << endl;
}

//---------年级报表：班级总分平均表、班级总分平均排名、各科班级平均排名、学生总分排名
// 功能：导出年级报表到 data/reports/export_grade_<年级>.txt
// 结构：一、各班级总分平均与各科平均；二、班级总分平均排名；三、各科班级平均分排名；
//       四、学生总分排名；五、班级人均平均绩点排名；六、学生平均绩点排名
void MainMenumanage::exportGradeReport(const string& grade) {
    // 拼路径并打开文件；打不开时提示先建 data/reports
    string file = "data/reports/export_grade_" + grade + ".txt";
    ofstream fout(file);
    if (!fout) {
        cout << "无法写入报表，请先创建 data/reports/ 文件夹。" << endl;
        return;
    }
    // 先收集本年级的所有班级名（后面各节会反复排序使用）
    vector<string> gradeCls;
    for (size_t i = 0; i < classList.size(); i++)
        if (classList[i].grade == grade) gradeCls.push_back(classList[i].name);

    // 一、输出每个班的人数、总分平均、人均绩点及各科平均
    fout << "年级报表：" << grade << " 级" << endl;
    fout << "==============================" << endl;
    fout << "一、各班级总分平均与各科平均" << endl;
    for (size_t i = 0; i < gradeCls.size(); i++) {
        vector<Student*> list = classStudents(gradeCls[i]);
        fout << "  " << gradeCls[i] << "  人数:" << list.size()
            << "  总分平均:" << classTotalAverage(gradeCls[i])
            << "  人均绩点:" << formatGpa(classAverageGpa(gradeCls[i]));
        fout << "  各科平均:";
        for (size_t k = 0; k < subjects.size(); k++) {
            fout << " " << subjects[k] << ":" << subjectClassAverage(gradeCls[i], (int)k);
        }
        fout << endl;
    }
    // 二、班级总分平均排名（按总分平均降序）
    fout << "二、班级总分平均排名" << endl;
    sort(gradeCls.begin(), gradeCls.end(), [this](const string& a, const string& b) {
        return classTotalAverage(a) > classTotalAverage(b);
        });
    for (size_t i = 0; i < gradeCls.size(); i++) {
        fout << "  第" << i + 1 << "名  " << gradeCls[i] << "  "
            << classTotalAverage(gradeCls[i]) << endl;
    }
    // 三、各科班级平均分排名：逐科复制班级列表、按该科平均分降序、输出名次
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
    // 四、学生总分排名：取全年级学生，按总分降序（同分按学号）
    fout << "四、学生总分排名" << endl;
    // 取全年级所有学生
    vector<Student*> all = gradeStudents(grade);
    sort(all.begin(), all.end(), [](Student* a, Student* b) {
        if (a->getTotal() != b->getTotal()) return a->getTotal() > b->getTotal();
        return a->Getusername() < b->Getusername();
        });
    for (size_t i = 0; i < all.size(); i++) {
        fout << "  第" << i + 1 << "名  " << all[i]->Getusername() << "  "
            << all[i]->getName() << "  " << all[i]->getClassName()
            << "  总分:" << all[i]->getTotal()
            << "  平均绩点:" << formatGpa(studentAverageGpa(all[i])) << endl;
    }
    // 五、班级人均平均绩点排名：按人均绩点降序（同绩点按班级名）
    fout << "五、班级人均平均绩点排名" << endl;
    vector<string> gpaCls = gradeCls;
    sort(gpaCls.begin(), gpaCls.end(), [this](const string& a, const string& b) {
        double va = classAverageGpa(a);
        double vb = classAverageGpa(b);
        if (va != vb) return va > vb;
        return a < b;
        });
    for (size_t i = 0; i < gpaCls.size(); i++) {
        fout << "  第" << i + 1 << "名  " << gpaCls[i] << "  "
            << formatGpa(classAverageGpa(gpaCls[i])) << endl;
    }
    // 六、学生平均绩点排名：取全年级学生，按平均绩点降序（同绩点按学号）
    fout << "六、学生平均绩点排名" << endl;
    vector<Student*> gpaAll = gradeStudents(grade);
    sort(gpaAll.begin(), gpaAll.end(), [this](Student* a, Student* b) {
        double va = studentAverageGpa(a);
        double vb = studentAverageGpa(b);
        if (va != vb) return va > vb;
        return a->Getusername() < b->Getusername();
        });
    for (size_t i = 0; i < gpaAll.size(); i++) {
        fout << "  第" << i + 1 << "名  " << gpaAll[i]->Getusername() << "  "
            << gpaAll[i]->getName() << "  " << gpaAll[i]->getClassName()
            << "  平均绩点:" << formatGpa(studentAverageGpa(gpaAll[i])) << endl;
    }
    // 关闭文件、记导出日志、提示保存路径
    fout.close();
    logAction(currentName(), currentRole(), "导出年级报表 " + grade);
    cout << "已导出到 " << file << endl;
}

//----------------------------------------------------------------------------------------------------------------
//--------------------------------------------学生成绩相关修改函数------------------------------------------------

//--------编辑学生的成绩
// 功能：教师修改本班某学生的某一科成绩；学生必须属于本班，成绩必须在 0~100
void MainMenumanage::editScore(const string& cls) {
    // 读学号并查找学生；找不到或不属于本班都拒绝
    string id = readLine("学生学号：");
    Student* s = findStudent(id);
    if (s == nullptr || s->getClassName() != cls) {
        cout << "未找到该学生，或该生不属于你负责的班级。" << endl;
        return;
    }
    // 先显示该学生当前信息，再输出科目编号供选择
    printStudentLine(s);
    for (size_t i = 0; i < subjects.size(); i++)
        cout << "  " << i + 1 << "." << subjects[i];
    cout << endl;
    // 读取第几科（输入结束则直接返回）
    int k = readInt("选择第几科：", 1, (int)subjects.size());
    if (k == -1) return;
    // 读取新成绩并准备检查
    string line = readLine("新成绩（0~100）：");
    istringstream iss(line);
    double v = 0;
    // 解析失败、或不在 0~100 范围内都算非法
    if (!(iss >> v) || v < 0 || v > 100) {
        cout << "成绩非法。" << endl;
        return;
    }
    // 如果该生成绩数组长度不足科目数，先补 0，保证后面 setScore 下标有效
    while ((int)s->getScores().size() < (int)subjects.size()) s->addScore(0);
    // 设置成绩；成功则写入班级文件、记日志并重新显示学生信息
    if (s->setScore(k - 1, v)) {
        saveClassFile(cls);
        logAction(currentName(), currentRole(), "修改 " + id + " 的 " + subjects[k - 1] + " 为 " + to_string(v));
        cout << "修改成功。" << endl;
        printStudentLine(s);
    }
    // setScore 返回 false（如科目下标越界）时提示失败
    else {
        cout << "修改失败。" << endl;
    }
}
//----------------------------------------------------------------------------------------------------------------
//--------------------------------------------操作日志相关函数----------------------------------------------------

// -------功能：取当前登录账号名；未登录时返回 "-"（给操作日志用）
string MainMenumanage::currentName() {
    if (currentUser == NULL) return "-";
    return currentUser->Getusername();
}

// -------功能：取当前登录角色（student/teacher/admin）；未登录时返回 "-"
string MainMenumanage::currentRole() {
    if (currentUser == NULL) return "-";
    return currentUser->getRole();
}

// -------功能：生成当前时间的字符串，格式为“年-月-日 时:分:秒”，用于日志
string MainMenumanage::getNowTime() {
    time_t t = time(NULL);
    // time() 取时间戳；localtime_s 转成本地时间结构；strftime 按格式写进字符数组
    struct tm tm1;
#ifdef _WIN32
    if (localtime_s(&tm1, &t) != 0) return "";
#else
    if (localtime_r(&t, &tm1) == nullptr) return "";
#endif
    // 格式化缓冲区，固定格式 "%Y-%m-%d %H:%M:%S"
    char buf[32];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tm1);
    return string(buf);
}

// --------功能：把一条日志追加写到 data/log.txt
// 格式：时间 | 账号 | 角色 | 操作（ios::app 追加，不覆盖旧日志）
void MainMenumanage::logAction(const string& who, const string& role, const string& action) {
    // 以追加模式打开；打不开时静默返回，不影响主流程
    ofstream fout("data/log.txt", ios::app);   // ios::app 追加写
    if (!fout) return;
    fout << getNowTime() << " | " << who << " | " << role << " | " << action << endl;
}

//--------功能：管理员查看操作日志；无日志文件时提示并返回 false
bool MainMenumanage::showLog() {
    // 读取日志文件；不存在时不能进入后面的读循环
    ifstream fin("data/log.txt");
    if (!fin) { cout << "暂无操作日志。" << endl; return false; }
    cout << "===== 操作日志 =====" << endl;
    // 逐行读取并显示；去掉 Windows 行尾的 \r
    string line;
    while (getline(fin, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        cout << line << endl;
    }
    return true;
}

//--------功能：清空日志文件，并立刻再记录一条“清空日志”的日志
void MainMenumanage::cleanLog() {
    // ios::trunc 会清空原文件；打不开时提示
    ofstream fout("data/log.txt", ios::out | ios::trunc);  // 覆盖清空
    if (!fout) { cout << "无法打开日志文件，清空失败。" << endl; return; }
    // 清空后立刻写一条清空记录，保证这次清空也能追溯
    fout.close();
    logAction(currentName(), currentRole(), "清空了操作日志文件。");
    cout << "操作日志已清空（本次清空操作会作为第一条新日志保留）。" << endl;
}
