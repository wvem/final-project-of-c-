#include"mainMenumanage.h"//由于这个主菜单功能类头文件包含了，不必再添加额外头文件
using namespace std;
int main() {
	MainMenumanage mm;//这个是我们整体的菜单类
	mm.run();
	system("pause");
	return 0;
}