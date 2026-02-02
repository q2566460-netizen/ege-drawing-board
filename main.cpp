#include<stdio.h>
#include<math.h>
#include <string.h>
#include <windows.h>
#include "graphics.h"
#include "readFile.h"
#include "menu.h"

int main(void) {
	int a = 0;
	int d = 0;
	initgraph(640, 480);
	
		rectprintf(100, 100, 800, 500, "欢迎您进入画板，请根据菜单选择您想进行的操作:\n1.读取文件\n2.不读取文件\n请输入您的选择：");
		a = getch();
		d = (a == '1') ? 1 : 0;
		cleardevice();
		menu(d);
		return 0;
}