#include "readFile.h"
#include "graphics.h"

int readFile(int a, S* shapes, int* cnt)
{
    if (a == '1') {
        cleardevice();

        *cnt = loadFromFile(shapes);
        xyprintf(100, 100, "已读取文件");

        delay_ms(1000);
        return 1;
    }
    else if (a == '2') {
        cleardevice();
        xyprintf(100, 100, "未读取文件");
        delay_ms(1000);
        return 0;
    }
    return 0;
}