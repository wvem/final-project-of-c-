#include <algorithm>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>
#define MAXOFSCORE 100
#define SCOREOFFAIL 60
using namespace std;

struct Student {
    string idnum;            
    string name;
	string gender;           
    string className;       
    string phonenum;
    vector<double> scores;  
};
double Scoresum(const Student& stu) {
    return accumulate(stu.scores.begin(), stu.scores.end(), 0.0);
}
//输出个人的平均分 
double averageScore(const Student& stu) {
    if (stu.scores.empty()) return 0.0;
    return Scoresum(stu) / stu.scores.size();
}
void showaverageScoreofstu(const vector<Student>& students){
	if  (students.empty()) {
        cout << "当前没有学生数据。\n";
        return;
    }//判断整体数据是否为空 
    cout<<"请输入你想要查看的学生的学号：\n";
    string searchidnum;
    cin>>searchidnum; 
	for(const auto& s : students){
		if(s.idnum==searchidnum) {
		 cout<<"该学生总分为："<<Scoresum(s)<<"，平均分为："<<averageScore(s);
		 return;
		}
}
cout << "未找到学号为 " << searchidnum << " 的学生。\n";
}
//输出班级的平均分 
void  averageScore(const vector<Student>& students,const string& classname){
	if  (students.empty()) {
        cout << "当前没有学生数据。\n";
        return;
    }//判断整体数据是否为空 
	 double sumofclass=0.0;
	 double averofall=0.0;
	 int countofclass=0;
	for(const auto& stu : students){
		if(stu.className==classname){
			sumofclass+=Scoresum(stu);
			averofall+=averageScore(stu); 
			countofclass++;
		}
	}//遍历累加总分和班级人数 
	if(countofclass!=0){
		cout<<classname<<"的班级人数为："<<countofclass<<"，总分为："<<sumofclass<<"，班级平均分为：" <<averofall/countofclass<<endl; 
	}
	else cout<<"未找到该班级学生"<<endl; 
}
void showavergeofscoreofclass(const vector<Student>& students){
	string targetclass;
	cout<<"请输入想要查询的班级的名字：\n";
	cin>>targetclass;
	if  (students.empty()) {
        cout << "当前没有学生数据。\n";
        return;
    }//判断整体数据是否为空 
   averageScore(students,targetclass);
}
//输出整体全部学生的平均分
void avergeScore(const vector<Student>& students){
	if  (students.empty()) {
        cout << "当前没有学生数据。\n";
        return;
    }//判断整体数据是否为空 
    double sumofall=0.0;
	 for(const auto& stu: students){
	 	sumofall+=averageScore(stu);
	 }
	 cout<<"全体学生平均分为："<<sumofall/static_cast<double>(students.size())<<endl; 
}                                          
//输出结构体 
void print(const Student& stu) {
    cout << "学号: " << stu.idnum 
         << "  姓名: " << stu.name
         <<"  性别："<<stu.gender
		 << "  班级: " << stu.className
         <<"  手机号："<<stu.phonenum //以上都是直接输出字符串 
		 << "  成绩: ";
    for (double s : stu.scores) {
        cout << s << " ";
    }
    cout << " 总分: " << Scoresum(stu)<< "  平均分: "<< averageScore(stu) << endl;
}//设置分数的输出 

//输出整体学生名单 
void print(const vector<Student>& students) {
    if (students.empty()) {
        cout << "当前没有学生数据。\n";
        return;
    }//空容器判断 
    for (const auto& stu : students) {
        print(stu);
    }//调用函数输出 
}

//检验成绩输入 
double inputScore() {
    double v;
    while (1) {
        cin >> v;
        if (v < 0 || v > MAXOFSCORE) {
            cout << "成绩必须在0- "<<MAXOFSCORE<< "之间，请重新输入: ";
            continue;
        }//判断是不是在分数范围（可以设置最大值） 
        return v;
    }
}
//修改指定学生的成绩 
bool setScore(Student& stu, size_t i, double newscore) {
    if (i >= stu.scores.size()) return false;
    if(newscore<0||newscore>MAXOFSCORE) {
        cout << "成绩必须在0- "<<MAXOFSCORE<< "之间\n ";
        return false;	
	}
	else stu.scores[i]=newscore;
	return true;
}

// 按学号修改 vector 中某个学生的某科成绩
bool setScore(vector<Student>& students, const string& targetidnum,
              size_t i, double newscore) {
    for (auto& s : students) {
        if (s.idnum ==targetidnum) {
            return setScore(s, i, newscore);   
        }
    }
    return false;   // 没找到
}
void setscoreofstu(vector<Student>& students){
	size_t i,Idx;
	string targetidnum;
	double newscore;
	cout<<"请输入你想要修改的学生学号：";
	cin>> targetidnum;
	for(size_t indx=0;indx<students.size();indx++){
		if(students[indx].idnum==targetidnum) {
		  Idx=indx;
		  break;
		}
		else {
			cout<<"未找到该学号学生。\n";
			return ;
		}
	}
		cout<<"你想要修改的科目是科目";
		cin>>i;
		if(i<0||i>students[Idx].scores.size()) {
			cout<<"越界错误。\n";
			return ;
		}
		cout<<"\n你想要修改为:";
		cin>>newscore; 
		if(setScore(students, targetidnum,i-1, newscore)){
			cout<<"修改成功，学生新内容如下：\n" ;
		    print(students[Idx]);
		}
		else{
			cout<<"修改失败。\n";
		}
		return;
}

//判断输入的ID是不是已经有了 
int findstubyidnum(const vector<Student>& students,string newidnum){
	for(const auto&stu: students){
		if(stu.idnum==newidnum) {
		 return 1;//如果有，返回一 
		}
	}
	return 0;
}


//添加结构体 
void addStudent(vector<Student>& students) {
    Student stu;	
	cout << "请输入学号: ";
    cin >> stu.idnum; 
    if (findstubyidnum(students,stu.idnum)==1 ){
        cout << "学号已存在，录入失败。\n";
        return;
    }//检验是否已存在 
	

    cout << "请输入姓名: ";
    cin >> stu.name;
    cout<<"请输入性别：";
    cin>>stu.gender;
	cout << "请输入班级: ";
    cin >> stu.className;
    cout<<"请输入你的联系电话：";
    cin>>stu.phonenum;
   int n;  
   while(1){
    cout << "请输入科目数量: ";
    cin >> n;
    if (n <= 0) {
        cout << "科目数量必须大于 0，录入失败。\n";
        continue;
    }//判断科目数量是否符合要求 
    break;
	}

    for (int i = 0; i < n; ++i) {
        cout << "第 " << i + 1 << " 科成绩: ";
        stu.scores.push_back(inputScore()); 
    }

    students.push_back(stu); 
    cout << "录入成功。\n";//反馈输入成功 
}

//依靠学号去查询并且输出学生的内容 
void findbyidnumAndshow(const vector<Student>& students) {
    if (students.empty()) {
        cout << "当前没有学生数据。\n";
        return;
    }//判断是否为空 
	string id;
    cout << "请输入要查找的学号: ";
    cin >> id;
    for(const auto& s : students){
		if(s.idnum==id) {
		 print(s);
		 return;
		}
}
 cout << "未找到学号为 " << id << " 的学生。\n";
}

//删除学生 
void deleteStudent(vector<Student>& students) {
    if (students.empty()) {
        cout << "当前没有学生数据。\n";
        return;
    }//判断是否为空 
     string id;
    cout << "请输入要删除的学号: ";
    cin >> id;

    auto it = find_if(students.begin(), students.end(),
                      [&](const Student& s) { return s.idnum == id; });

    if (it == students.end()) {
        cout << "未找到学号为 " << id << " 的学生。\n";
        return;
    }

    students.erase(it);
    cout << "删除成功。\n";
}
//对学生按照总分从大到小排序 
void sortBysumofscore(vector<Student>& students) {
    if (students.empty()) {
        cout << "当前没有学生数据。\n";
        return;
    }
    sort(students.begin(), students.end(),
         [](const Student& a, const Student& b) {
             return Scoresum(a) > Scoresum(b);  
         });
    cout << "已按总分从高到低排序：\n";
    print(students);
}

//统计函数 
void showStatistics(const vector<Student>& students) {
    if (students.empty()) {
        cout << "当前没有学生数据，无法统计。\n";
        return;
    }

    double maxT = -1.0;
    double minT = 1e18;
    double sumT = 0.0;

    for (const auto& s : students) {
        double t = Scoresum(s);
        maxT = max(maxT, t);
        minT = min(minT, t);
        sumT += t;
    }
    cout << "===== 班级成绩统计 =====\n";
    cout << "学生人数: " << students.size() << "\n";
    cout << "总分平均: " << sumT / students.size() << "\n";
    cout << "总分最高: " << maxT << "\n";
    cout << "总分最低: " << minT << "\n";
}
//筛选不及格学生 
void showFailed(const vector<Student>& students) {
    if (students.empty()) {
        cout << "当前没有学生数据。\n";
        return;
    }//判断是否为空 

    bool found = false;
    for (const auto& s : students) {
        vector<int> failstus;
        for (size_t i = 0; i < s.scores.size(); ++i) {
            if (s.scores[i] < SCOREOFFAIL) {
                failstus.push_back(static_cast<int>(i) + 1);
            }
        }//将不及格学生添加到vector中 
        if (!failstus.empty()) {
            found = true;
            cout << "学号: " << s.idnum << "  姓名: " << s.name
                 << "  不及格科目: ";
            for (int idx : failstus) {
                cout << "第" << idx << "科 ";
            }
            cout << "\n";
        }//输出不及格学生内容 
    }

    if (!found) {
        cout << "没有不及格学生。\n";
    }
}

// ===================== 主菜单 =====================
int main() {
    vector<Student> students;
    while (true) {
        cout << "\n===== 学生成绩单管理（实验1） =====\n"
             << "1. 录入学生\n"
             << "2. 显示全部学生\n"
             << "3. 按学号查找\n"
             << "4. 删除学生\n"
             << "5. 按总分降序排序\n"
             << "6. 班级成绩统计\n"
             << "7. 筛选不及格学生\n"
             << "8. 输出平均分\n" 
             << "9. 修改已录入学生的成绩\n"
             << "0. 退出\n"
             << "请通过输入数字选择: ";

        int choice;
        if (cin >> choice) {
        switch (choice) {
            case 1: addStudent(students);      break;
            case 2: print(students);        break;
            case 3: findbyidnumAndshow(students);     break;
            case 4: deleteStudent(students);   break;
            case 5: sortBysumofscore(students); break;
            case 6: showStatistics(students);  break;
            case 7: showFailed(students);      break;
            case 8: {int choice2;
            cout<<"\n===== 平均分输出（实验1） =====\n"
                <<"1. 输出指定学生的平均分\n"
                <<"2. 输出指定班级的平均分\n"
                <<"3. 输出全体学生的平均分\n"
                <<"0. 返回总菜单\n"
                <<"请通过输入数字选择：";  
		    	if(cin>>choice2){
				switch(choice2){
					case 1:
					showaverageScoreofstu(students);
					 break;
					case 2:
					showavergeofscoreofclass(students);
					break;
					case 3:
					avergeScore(students);
					break;
					case 0:
					cout<<"返回成功。\n";
					break;
					default:
				    cout << "无效选项，请重新选择。\n";
				}
			} 
			} break;
			case 9:setscoreofstu(students); break;
            case 0:
                cout << "程序退出。\n";
                return 0;
            default:
                cout << "无效选项，请重新选择。\n";
        }
    }
}
return 0;
}
