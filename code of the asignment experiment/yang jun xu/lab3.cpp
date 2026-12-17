#include<iostream>
#include<string>
#include<iomanip>
using namespace std;

//类与对象：构造、拷贝构造、析构、静态成员
class Student{
public:
    Student();
    Student(string id, string name, int cpp, int math, int english);
    Student(const Student &s);
    ~Student();

    void setScore(int index, int score);
    int getTotal();
    double getAverage();
    void show();
    static int getCount();

private:
    string m_id;
    string m_name;
    int *m_scores;       //用 new 申请三科成绩，析构时要自己 delete[]
    static int m_count;  //记录当前有几个学生对象
};

int Student::m_count = 0;

Student::Student(){
    m_id = "0000000";
    m_name = "未知";
    m_scores = new int[3];
    for(int i = 0; i < 3; i++){
        m_scores[i] = 0;
    }
    m_count++;
    cout<<"调用无参构造函数："<<m_name<<endl;
}

Student::Student(string id, string name, int cpp, int math, int english){
    m_id = id;
    m_name = name;
    m_scores = new int[3];
    m_scores[0] = cpp;
    m_scores[1] = math;
    m_scores[2] = english;
    m_count++;
    cout<<"调用有参构造函数："<<m_name<<endl;
}

//拷贝构造：成绩数组要重新申请空间再复制，不能直接写 m_scores = s.m_scores
Student::Student(const Student &s){
    m_id = s.m_id;
    m_name = s.m_name;
    m_scores = new int[3];
    for(int i = 0; i < 3; i++){
        m_scores[i] = s.m_scores[i];
    }
    m_count++;
    cout<<"调用拷贝构造函数："<<m_name<<endl;
}

Student::~Student(){
    cout<<"调用析构函数："<<m_name<<endl;
    delete [] m_scores;
    m_scores = NULL;
    m_count--;
}

void Student::setScore(int index, int score){
    if(index < 0 || index > 2){
        cout<<"科目下标不对"<<endl;
        return;
    }
    if(score < 0 || score > 100){
        cout<<"分数要在 0 到 100 之间"<<endl;
        return;
    }
    m_scores[index] = score;
}

int Student::getTotal(){
    return m_scores[0] + m_scores[1] + m_scores[2];
}

double Student::getAverage(){
    return getTotal() / 3.0;
}

void Student::show(){
    cout<<"学号："<<m_id<<"  姓名："<<m_name<<endl;
    cout<<"C++："<<m_scores[0]<<"  数学："<<m_scores[1]<<"  英语："<<m_scores[2]<<endl;
    cout<<"总分："<<getTotal()<<"  平均分："<<fixed<<setprecision(1)<<getAverage()<<endl;
}

int Student::getCount(){
    return m_count;
}

void showMenu(){
    cout<<endl;
    cout<<"=========== 学生类演示 ==========="<<endl;
    cout<<"  1. 录入一个学生" <<endl;
    cout<<"  2. 用拷贝构造函数复制一个学生" <<endl;
    cout<<"  3. 显示全部学生" <<endl;
    cout<<"  4. 查看当前对象个数（静态成员）" <<endl;
    cout<<"  5. 局部对象与匿名对象演示" <<endl;
    cout<<"  6. 删除一个学生" <<endl;
    cout<<"  0. 退出" <<endl;
    cout<<"=================================="<<endl;
}

//演示局部对象的析构顺序：先构造的后析构
void demoTemp(){
    cout<<"进入 demoTemp 函数"<<endl;
    Student a("2401091", "局部对象A", 70, 75, 80);
    Student b("2401092", "局部对象B", 66, 72, 68);
    cout<<"函数里现在有 "<<Student::getCount()<<" 个对象"<<endl;
    cout<<"离开 demoTemp 函数，看析构顺序"<<endl;
}

int main(){
    Student *list[10];
    int n = 0;
    int choice;

    showMenu();
    while(true){
        cout<<endl<<"请选择(0-6)：";
        if(!(cin>>choice)){
            if(cin.eof()) break;
            cin.clear();
            cin.ignore(1024, '\n');
            cout<<"请输入数字"<<endl;
            continue;
        }

        if(choice == 1){
            if(n >= 10){
                cout<<"最多只能放 10 个学生"<<endl;
                continue;
            }
            string id, name;
            int c, m, e;
            cout<<"学号：";
            cin>>id;
            cout<<"姓名：";
            cin>>name;
            cout<<"C++ 成绩：";
            cin>>c;
            cout<<"数学成绩：";
            cin>>m;
            cout<<"英语成绩：";
            cin>>e;
            //用 new 创建对象，构造函数自动执行
            list[n] = new Student(id, name, c, m, e);
            n++;
        }
        else if(choice == 2){
            if(n == 0){
                cout<<"还没有学生"<<endl;
                continue;
            }
            int k;
            cout<<"要复制第几个学生(1-"<<n<<")：";
            cin>>k;
            if(k < 1 || k > n){
                cout<<"序号不对"<<endl;
                continue;
            }
            if(n >= 10){
                cout<<"最多只能放 10 个学生"<<endl;
                continue;
            }
            //用已有对象初始化新对象，会调用拷贝构造函数
            list[n] = new Student(*list[k - 1]);
            n++;
        }
        else if(choice == 3){
            if(n == 0){
                cout<<"还没有学生"<<endl;
                continue;
            }
            for(int i = 0; i < n; i++){
                cout<<"---- 第 "<<i + 1<<" 个 ----"<<endl;
                list[i]->show();
            }
        }
        else if(choice == 4){
            cout<<"当前对象个数："<<Student::getCount()<<endl;
            cout<<"list 数组里放了 "<<n<<" 个"<<endl;
        }
        else if(choice == 5){
            demoTemp();
            cout<<"下面是匿名对象，这一行结束后马上析构："<<endl;
            Student("2401093", "匿名对象", 60, 60, 60);
            cout<<"这一行已经执行完了"<<endl;
        }
        else if(choice == 6){
            if(n == 0){
                cout<<"还没有学生"<<endl;
                continue;
            }
            int k;
            cout<<"要删除第几个学生(1-"<<n<<")：";
            cin>>k;
            if(k < 1 || k > n){
                cout<<"序号不对"<<endl;
                continue;
            }
            delete list[k - 1];   //delete 会自动调用析构函数
            for(int i = k - 1; i < n - 1; i++){
                list[i] = list[i + 1];
            }
            n--;
            cout<<"删除完成，还剩 "<<n<<" 个"<<endl;
        }
        else if(choice == 0){
            break;
        }
        else{
            cout<<"没有这个选项"<<endl;
            showMenu();
        }
    }

    //程序结束前把剩下的对象都释放掉
    for(int i = 0; i < n; i++){
        delete list[i];
    }
    cout<<"程序结束"<<endl;
    return 0;
}
