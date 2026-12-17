#pragma once
#include<iostream>
#include<string>
#include<vector>
#include<sstream>
using namespace std;
class MainMenumanage;

class Person {
public:
	//先建构好构造函数和析构函数
	Person(const string& username, const string& password, const string& role,
		const string& name = "", const string& phone = "")
		: p_username(username), p_password(password), p_role(role),
		p_name(name), p_phone(phone), p_enabled(true) {
	}
	virtual ~Person(){}
	//设置纯虚函数
	virtual void showuser() = 0;
	virtual void showMenu() = 0;
	virtual void run(MainMenumanage& sys) = 0;
	//设置读取函数
	string Getusername() { return p_username; }
	string Getuserpassword() { return p_password; }
	string getRole() { return p_role; }
	string getName() { return p_name; }
	string getPhone() { return p_phone; }
	bool isEnabled() { return p_enabled; }
	
	//设置修改函数
	void setName(const string& name) { p_name = name; }
	void setPassword(const string& pwd) { p_password = pwd; }
	void setEnabled(bool enable) { p_enabled = enable; }
	void setPhone(const string& ph) { p_phone = ph; }

	string p_username;//成员账号
	string p_password;//成员账号对应密码
//保护的权限
protected:
	string p_name;//成员名字
	string p_role;//成员身份
	string p_phone;//成员联系方式
	bool p_enabled;//成员是否禁用
};