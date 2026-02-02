#include "menu.h"
#include "graphics.h"
#include<stdio.h>
#include <math.h>
#include <string.h>
#include <windows.h>
using namespace std;
//枚举表示图形形状和颜色
typedef enum { Line, RectShape, Circle, Pologon }SHAPE;
typedef enum { white, red, blue, yellow, green }COLOR;
//数组存储图形信息
typedef struct {
	SHAPE shape;
	COLOR color;
	int data[20];
}S;

//此函数用来画一个存储在结构体里的图形
void drawOne(const S& s) {
	setcolor(s.color);

	switch (s.shape) {
	case Line:
		line(s.data[0], s.data[1], s.data[2], s.data[3]);
		break;

	case RectShape:
		rectangle(s.data[0], s.data[1], s.data[2], s.data[3]);
		break;

	case Circle:
		circle(s.data[0], s.data[1], s.data[2]);
		break;

	case Pologon: {
		int* pts = const_cast<int*>(&s.data[1]);
		fillpoly(s.data[0],pts);
	}
		
		break;
	}
}
//调用drawOne函数实现重画最后一个图形
void redraw(S *shapes, int cnt) {
	cleardevice();
	for (int i = 0; i < cnt; i++) {
		drawOne(shapes[i]);
	}
}
//把结构体中的图形信息保存在文件中
void saveToFile(S* shapes, int cnt)
{
	FILE* fp = fopen("draw.txt", "w");
	if (!fp) return;

	fprintf(fp, "%d\n", cnt);

	for (int i = 0; i < cnt+1; i++) {
		fprintf(fp, "%d %d ", shapes[i].shape, shapes[i].color);

		for (int j = 0; j < 20; j++) {
			fprintf(fp, "%d ", shapes[i].data[j]);
		}
		fprintf(fp, "\n");
	}

	fclose(fp);
}
//从文件中读取图形信息，实现文件读取
int loadFromFile(S* shapes)
{
	FILE* fp = fopen("draw.txt", "r");
	if (!fp) return 0;

	int cnt = 0;
	fscanf(fp, "%d", &cnt);

	for (int i = 0; i < cnt+1; i++) {
		fscanf(fp, "%d %d",
			&shapes[i].shape,
			&shapes[i].color);

		for (int j = 0; j < 20; j++) {
			fscanf(fp, "%d", &shapes[i].data[j]);
		}
	}

	fclose(fp);
	return cnt;
}


//菜单函数以实现画图功能
void menu(int d) {
	int b = 0;
	int c = 0;
	int cnt = 0;
	S lastmoved;
	bool hasUndo = false;
	S shapes[20];
	if (d == 1) {
		cnt = loadFromFile(shapes);
		redraw(shapes, cnt+1);
	}
	while (1) {
		if (d == 1)
		{
			rectprintf(100, 100, 800, 500, "欢迎您进入画板，请根据菜单选择您想进行的操作:\n1.清除屏幕\n2.作画\n3.退出\n4.重画\n请输入您的选择：");
		}
		else {
			rectprintf(100, 100, 800, 500, "欢迎您进入画板，请根据菜单选择您想进行的操作:\n1.清除屏幕\n2.作画\n3.退出\n请输入您的选择：");
		}
		b = getch();
		switch (b) {

		case '1':
			cleardevice();
			rectprintf(100, 100, 800, 500, "已执行清屏，按任意键返回菜单");
			getch();
			cleardevice();
			continue;
		case '2': {
			cleardevice();
			while (1) {
				rectprintf(100, 100, 800, 500, "您的作画内容为：\n颜色：1.白色2.红色3.蓝色4.黄色5.绿色\n图案：6.线段7.矩形8.圆形9.多边形\n操作：u.撤销r.重画s.查询f.保存到文件\n请输入您的选择：");
				c = getch();
				switch (c) {
				case '1':
					setcolor(WHITE);
					continue;
				case '2':
					setcolor(RED);
					continue;
				case '3':
					setcolor(BLUE);
					continue;
				case '4':
					setcolor(YELLOW);
					continue;
				case '5':
					setcolor(GREEN);
					continue;
				case '6': {
					cnt++;

					int mouse_x1 = 0, mouse_y1 = 0;
					int mouse_x2 = 0, mouse_y2 = 0;
					mouse_msg msg = { 0 };
					while (1) {
						msg = getmouse();
						if (msg.is_left() == 1) {
							mousepos(&mouse_x1, &mouse_y1);
							shapes[cnt].shape = Line;
							shapes[cnt].color = static_cast<COLOR>(getcolor());
							shapes[cnt].data[0] = mouse_x1;
							shapes[cnt].data[1] = mouse_y1;
							while (1) {
								msg = getmouse(); if (msg.is_left() == 0)break;
								Sleep(16);
							}break;
						}Sleep(16);
					}
					while (1) {
						msg = getmouse();
						if (msg.is_left() == 1) {
							mousepos(&mouse_x2, &mouse_y2);
							shapes[cnt].data[2] = mouse_x2;
							shapes[cnt].data[3] = mouse_y2;
							line(mouse_x1, mouse_y1, mouse_x2, mouse_y2);
							while (1) {
								msg = getmouse();
								if (msg.is_left() == 0)break;
								Sleep(16);
							}break;
						}Sleep(16);
					}

				}continue;
				case '7': {
					cnt++;

					int mouse_x1 = 0, mouse_y1 = 0;
					int mouse_x2 = 0, mouse_y2 = 0;
					mouse_msg msg = { 0 };
					while (1) {
						msg = getmouse();
						if (msg.is_left() == 1) {
							mousepos(&mouse_x1, &mouse_y1);
							shapes[cnt].shape = RectShape;
							shapes[cnt].color = static_cast<COLOR>(getcolor());
							shapes[cnt].data[0] = mouse_x1;
							shapes[cnt].data[1] = mouse_y1;
							while (1) {
								msg = getmouse();
								if (msg.is_left() == 0) break;
								Sleep(16);
							}break;
						}Sleep(16);
					}

					while (1) {
						msg = getmouse();
						if (msg.is_left() == 1) {
							mousepos(&mouse_x2, &mouse_y2);
							shapes[cnt].data[2] = mouse_x2;
							shapes[cnt].data[3] = mouse_y2;
							rectangle(mouse_x1, mouse_y1, mouse_x2, mouse_y2);
							while (1) {
								msg = getmouse();
								if (msg.is_left() == 0) break;
								Sleep(16);
							}break;
						}Sleep(16);
					}
				} continue;
				case '8': {
					cnt++;

					int mouse_x1 = 0, mouse_y1 = 0;
					int mouse_x2 = 0, mouse_y2 = 0;
					mouse_msg msg = { 0 };
					while (1) {
						msg = getmouse();
						if (msg.is_left() == 1) {
							mousepos(&mouse_x1, &mouse_y1);
							shapes[cnt].shape = Circle;
							shapes[cnt].color = static_cast<COLOR>(getcolor());
							shapes[cnt].data[0] = mouse_x1;
							shapes[cnt].data[1] = mouse_y1;
							while (1) {
								msg = getmouse();
								if (msg.is_left() == 0) break;
								Sleep(16);
							}break;
						}Sleep(16);
					}

					while (1) {
						msg = getmouse();
						if (msg.is_left() == 1) {
							mousepos(&mouse_x2, &mouse_y2);
							double  dx = double(mouse_x1 - mouse_x2);
							double  dy = double(mouse_y1 - mouse_y2);
							int r = int(sqrt(dx * dx + dy * dy));
							shapes[cnt].data[2] = r;
							circle(mouse_x1, mouse_y1, r);
							while (1) {
								msg = getmouse();
								if (msg.is_left() == 0) break;
								Sleep(16);
							}break;
						}Sleep(16);
					}
				}continue;
				case '9': {
					cnt++;

					char points[20] = { 0 };
					int coord[20] = { 0 };
					shapes[cnt].shape = Pologon;
					shapes[cnt].color = static_cast<COLOR>(getcolor());
					inputbox_getline("多边形顶点输入框：", "请输入顶点坐标，并以逗号、空格或分号隔开\n输入完毕按回车键确认", points, 100);
					char* token = strtok(points, ",; ");
					int count = 0;
					int idx = 1;
					while (token != NULL) {
						shapes[cnt].data[idx++] = atoi(token);
						token = strtok(NULL, ",; ，；");
						count++;
					}
					shapes[cnt].data[0] = count / 2;
					fillpoly(shapes[cnt].data[0],&shapes[cnt].data[1]);
				}continue;
				
				case 'u': {
					if (cnt > 0) {
						cnt--;
					
						hasUndo = true;
						cleardevice();
						redraw(shapes, cnt+1);
					}
				}continue;
				case 'r': {
					if (hasUndo) {
						
						drawOne(shapes[cnt+1]);
						cnt++;
						hasUndo = false;
					}
				}continue;
				case 's': {
					bool flag = false;
					for (int i = 0; i <= cnt; i++) {
						if (shapes[i].shape == Line) {
							rectprintf(50,50,800,500,"存在线段");
							flag = true;
						}
						if (shapes[i].shape == Circle) {
							rectprintf(125,50,800,500,"存在圆形");
							flag = true;
						}
						if (shapes[i].shape == RectShape) {
							rectprintf(200,50,800,500,"存在矩形");
							flag = true;
						}
							if (shapes[i].shape == Pologon) {
								rectprintf(275,50,800,500,"存在多边形");
								flag = true;
						}
					}if (flag == false)
						rectprintf(275,50,800,500,"不存在图形");
				}continue;
				case 'f': {
					saveToFile(shapes, cnt);
				}continue;
				default:
					continue;
				}
			}
		}break;
		case '3': {
			closegraph();
			return;
		}break;
		case '4': {
			if (d == 1) {
				cleardevice();
				rectprintf(100, 100, 800, 500, "已执行重画，按任意键返回菜单");
				getch();
				cleardevice();
				continue;
			}
		}break;
		default:
			break;
		}
	}
}