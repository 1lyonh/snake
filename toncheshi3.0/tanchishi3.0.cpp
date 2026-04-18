/*#define bool int
#define true 1
#define false 0
#define class struct//这四个是因为graphics这个头文件里面有c++的内容，所以要定义一下，兼容性太差，还是改成cpp*/
#define _CRT_SECURE_NO_WARNINGS
#pragma comment(linker, "/subsystem:windows /entry:mainCRTStartup")//关闭控制台
#include <graphics.h>//这个是旧的，可以兼容旧的，也可以用标准的easyx.h这个头文件
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>  // 添加实时输入支持
#include <windows.h>  // 添加Sleep函数

// 地图大小
#define WIDTH  40
#define HEIGHT 30
#define BLOCK 30// 【你要1024图片，这里改成显示大小：64 = 清晰又不大】
IMAGE img_head, img_body, img_food;
// 蛇的坐标
int snakeX[WIDTH * HEIGHT];
int snakeY[WIDTH * HEIGHT];
int len;

// 食物
int foodX, foodY;

// 方向：w a s d
char dir;

// 游戏结束标记
int gameOver;

// 分数
int score;
// 初始化游戏
void init() {
    gameOver = 0;
    dir = 'd';      // 初始向右
    len = 3;
    score = 0;

    // 初始蛇位置
    snakeX[0] = WIDTH / 2;
    snakeY[0] = HEIGHT / 2;
    snakeX[1] = snakeX[0] - 1;
    snakeY[1] = snakeY[0];
    snakeX[2] = snakeX[0] - 2;
    snakeY[2] = snakeY[0];

    // 随机食物
    srand((unsigned)time(NULL));
    int onSnake = 0;
    do {
        foodX = rand() % WIDTH;
        foodY = rand() % HEIGHT;
        onSnake = 0;
        for (int i = 0; i < len; i++) {
            if (snakeX[i] == foodX && snakeY[i] == foodY) {
                onSnake = 1;
                break;
            }
        }
    } while (onSnake);
}

// 绘制画面（图片版）
void draw() {
    BeginBatchDraw();
    cleardevice();
    // 1. 边框
    setlinecolor(WHITE);
    rectangle(0, 0, WIDTH * BLOCK, HEIGHT * BLOCK);

    // 食物
    putimage(foodX * BLOCK, foodY * BLOCK, &img_food);

    // 蛇身
    for (int i = 1; i < len; i++) {
        putimage(snakeX[i] * BLOCK, snakeY[i] * BLOCK, &img_body);
    }

    // 蛇头
    putimage(snakeX[0] * BLOCK, snakeY[0] * BLOCK, &img_head);

    // 5. 显示分数
    setlinecolor(WHITE);
    settextstyle(16, 0, _T("宋体"));
    TCHAR txt[50];
    _stprintf(txt, _T("得分：%d"), score);
    outtextxy(10, HEIGHT * BLOCK + 5, txt);
    EndBatchDraw();  // 【修复】结束缓冲
}

// 输入控制（实时响应）
/*void input() {
    if (_kbhit()) {//_kbhit 是表示是否有键盘按下，有就是1，没有就是0，_getch是键盘录入
        char op = _getch();
        switch (op) {
        case 'w': case 'W': if (dir != 's') dir = 'w'; break;
        case 's': case 'S': if (dir != 'w') dir = 's'; break;
        case 'a': case 'A': if (dir != 'd') dir = 'a'; break;
        case 'd': case 'D': if (dir != 'a') dir = 'd'; break;
        case 'x': case 'X': gameOver = 1; break;
        }
    }
}*/
void input() {
    if (GetAsyncKeyState('W') && dir != 's') dir = 'w';
    if (GetAsyncKeyState('S') && dir != 'w') dir = 's';
    if (GetAsyncKeyState('A') && dir != 'd') dir = 'a';
    if (GetAsyncKeyState('D') && dir != 'a') dir = 'd';
    if (GetAsyncKeyState('X')) gameOver = 1;
}

// 游戏逻辑
void logic() {
    // 身体跟着动
    for (int i = len - 1; i > 0; i--) {
        snakeX[i] = snakeX[i - 1];
        snakeY[i] = snakeY[i - 1];
    }

    // 移动蛇头
    switch (dir) {
    case 'w': case'W': snakeY[0]--; break;
    case 's': case'S': snakeY[0]++; break;
    case 'a': case'A':  snakeX[0]--; break;
    case 'd': case'D':  snakeX[0]++; break;
    }

    // 撞墙检测
    if (snakeX[0] < 0 || snakeX[0] >= WIDTH ||
        snakeY[0] < 0 || snakeY[0] >= HEIGHT)
        gameOver = 1;

    // 撞自己检测
    for (int i = 1; i < len; i++) {
        if (snakeX[0] == snakeX[i] && snakeY[0] == snakeY[i])
            gameOver = 1;
    }

    // 吃到食物
    if (snakeX[0] == foodX && snakeY[0] == foodY) {
        len++;
        score += 10;
        // 生成新食物（确保不在蛇身上）
        int onSnake = 0;
        do {
            foodX = rand() % WIDTH;
            foodY = rand() % HEIGHT;
            onSnake = 0;
            for (int i = 0; i < len; i++) {
                if (snakeX[i] == foodX && snakeY[i] == foodY) {
                    onSnake = 1;
                    break;
                }
            }
        } while (onSnake);  // 简单处理，实际可添加检查
    }
}
// 高效的输入缓冲区清理
void FlushInputBuffer() {
    // 方案1: 使用Windows API清空键盘消息队列
    MSG msg;
    while (PeekMessage(&msg, NULL, WM_KEYFIRST, WM_KEYLAST, PM_REMOVE)) {
        // 只是移除消息，不需要处理
    }

    // 方案2: 等待所有按键释放（备用方案）
    for (int vk = 0x08; vk <= 0xFF; vk++) {  // 扫描所有虚拟键码
        if (GetAsyncKeyState(vk) & 0x8000) {
            // 等待按键释放
            while (GetAsyncKeyState(vk) & 0x8000) {
                Sleep(10);
            }
        }
    }
}

int main() {
    // 设置控制台和图形窗口编码为UTF-8，解决中文乱码
    SetConsoleOutputCP(65001);
    SetUnhandledExceptionFilter(NULL);
    initgraph(WIDTH * BLOCK, HEIGHT * BLOCK + 30);
    setbkcolor(BLACK);
    cleardevice();
    setbkmode(TRANSPARENT);
    // 加载图片，第二个参数是路径，后面两个是缩放大小
    // 这里自动加载 1024×1024 图片，并缩放到 BLOCK 大小
    loadimage(&img_head, _T("head.png"), BLOCK, BLOCK);
    loadimage(&img_body, _T("body.png"), BLOCK, BLOCK);
    loadimage(&img_food, _T("food.png"), BLOCK, BLOCK);
    HWND hwnd = GetHWnd();
    Sleep(100); // 等待窗口完全创建
    SetForegroundWindow(hwnd); // 让窗口获得焦点
    SetFocus(hwnd);  // 加这行，强制窗口获得输入焦点
    SetActiveWindow(hwnd); // 再加这行，双重保险
    int playAgain = 1;
    while (playAgain) {
        init();
        while (!gameOver) {
            draw();   // 先画
            input();  // 再处理按键
            logic();  // 再更新
            Sleep(100);
        }

        cleardevice();
        TCHAR endTxt[100];
        _stprintf(endTxt, _T("游戏结束！得分：%d"), score);
        settextstyle(16, 0, _T("宋体"));
        outtextxy(100, 100, endTxt);
        outtextxy(100, 130, _T("按任意键继续，X退出"));
        // 修改后的游戏结束处理逻辑
        bool shouldExit = false;
        bool anyKeyPressed = false;

        while (!shouldExit) {
            // 检测X键（退出）
            if (GetAsyncKeyState('X') & 0x8000) {
                shouldExit = true;
                playAgain = 0;
                break;
            }

            // 检测其他任意键（继续）
            for (int vk = 0x41; vk <= 0x5A; vk++) {  // A-Z字母键
                if (GetAsyncKeyState(vk) & 0x8000) {
                    anyKeyPressed = true;
                    break;
                }
            }

            // 扩展检测数字键
            for (int dk = 0x30; dk <= 0x39; dk++) {  // 0-9数字键
                if (GetAsyncKeyState(dk) & 0x8000) {
                    anyKeyPressed = true;
                    break;
                }
            }

            // 检测功能键
            if (GetAsyncKeyState(VK_SPACE) & 0x8000 ||
                GetAsyncKeyState(VK_RETURN) & 0x8000) {
                anyKeyPressed = true;
            }

            // 检测到任意非X键
            if (anyKeyPressed) {
                gameOver = 0;
                shouldExit = true;

                // 清空输入缓冲区（更高效的实现）
                FlushInputBuffer();
                break;
            }

            Sleep(50);  // 降低CPU占用
        }

    }


    closegraph();
    return 0;
}
