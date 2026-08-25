#include <easyx.h>
#include <stdio.h>
#include <mmsystem.h>
#include <windows.h>
#include <algorithm>
#include <string>
#pragma comment(lib,"winmm.lib")

const int MAP_WIDTH = 10;// 定义地图的宽度、高度和格子大小
const int MAP_HEIGHT = 10;
const int CIZE = 40;
int p=0;
HWND hnd;
int layer = 0;// 游戏状态标志和当前图层
bool Hovered = false,Hovered2 = false;// 按钮悬停状态标志
char text1[100],text2[100],text3[100],text4[100],text5[100],text6[100],text7[100],text8[100];
IMAGE img,shuoming_img,qiang,cengshu,shengmingzhi,gongjili,fangyuli,menu,yanjiang,da,xiao,jia,jian,baoshi,button,button2,up,down,
yaoshi,men,_da,_xiao,_yaoshi,jifen,mowang,hei,shi,kulou,bian,chuansong;// 图像变量，用于存储游戏中的各种图像资源

char map[10][MAP_HEIGHT][MAP_WIDTH] = {
    {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', ' ', ' ', 'a', '#', ' ', ' ', 'a', 'a', '#'},
    {'#', ' ', '#', ' ', '#', ' ', '#', '#', ' ', '#'},
    {'#', ' ', '#', '6', ' ', 'b', '2', '#', '2', '#'},
    {'#', ' ', ' ', '#', '#', '#', '#', '#', ' ', '#'},
    {'#', '#', ' ', ' ', ' ', ' ', ' ', ' ', 'a', '#'},
    {'+', 'b', '#', '#', '#', '#', '#', '#', ' ', '#'},
    {'#', ' ', 'a', '#', ' ', 'a', ' ', '#', ' ', '#'},
    {'#', '2', ' ', ' ', ' ', '#', ' ', ' ', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
    },{
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', '1', 'd', ' ', ' ', 'b', ' ', ' ', ' ', '+'},
    {'#', '#', '#', ' ', '2', '#', 'c', '#', '#', '#'},
    {'#', '1', '#', ' ', '#', '#', '#', '2', '1', '#'},
    {'#', 'c', ' ', ' ', ' ', ' ', '#', ' ', '6', '#'},
    {'#', '#', '#', '#', '#', ' ', '#', 'b', ' ', '#'},
    {'-', ' ', 'a', '#', ' ', 'b', '#', 'a', 'b', '#'},
    {'#', 'a', ' ', '0', ' ', ' ', '0', ' ', ' ', '#'},
    {'#', ' ', ' ', '#', '2', ' ', '#', ' ', 'a', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
    },{
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'+', ' ', 'c', ' ', ' ', 'b', 'a', '#', ' ', '-'},
    {'#', 'a', ' ', ' ', ' ', 'b', '1', '#', ' ', '#'},
    {'#', '#', '#', '#', ' ', '#', '#', '#', ' ', '#'},
    {'#', '9', '5', '#', ' ', ' ', 'c', '#', 'c', '#'},
    {'#', '6', '3', '#', ' ', ' ', ' ', '#', ' ', '#'},
    {'#', ' ', '#', '#', 'b', ' ', ' ', '0', ' ', '#'},
    {'#', '#', 'c', '#', '2', 'a', '#', '#', '6', '#'},
    {'#', '2', 'a', ' ', ' ', '#', '1', 'd', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
    },{
    {'#', '#', '#', '#', '#', '#', '#', '+', '#', '#'},
    {'-', ' ', 'b', '#', '6', 'd', '#', ' ', ' ', '#'},
    {'#', ' ', 'c', '#', '6', ' ', ' ', '#', ' ', '#'},
    {'#', ' ', ' ', '2', '#', '0', '#', ' ', ' ', '#'},
    {'#', '#', 'a', ' ', ' ', ' ', ' ', ' ', '#', '#'},
    {'#', '*', '#', '#', '#', ' ', '#', '#', '4', '#'},
    {'#', '*', '#', 'a', '0', ' ', '0', 'd', '1', '#'},
    {'#', '#', '#', ' ', 'a', '#', ' ', 'd', ' ', '#'},
    {'#', '1', ' ', 'b', ' ', '#', '2', '#', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
    },{
    {'#', '+', '#', '#', '#', '#', '#', '-', '#', '#'},
    {'#', ' ', '#', '1', '#', 'b', '#', ' ', 'c', '#'},
    {'#', '1', '#', ' ', '0', 'b', '#', 'b', '6', '#'},
    {'#', 'a', '#', ' ', '#', ' ', '#', 'c', ' ', '#'},
    {'#', ' ', '#', '0', '#', ' ', '#', '#', '0', '#'},
    {'#', ' ', ' ', ' ', '#', ' ', '#', '1', ' ', '#'},
    {'#', '*', '#', 'c', '#', ' ', '#', '2', '2', '#'},
    {'#', '*', '#', ' ', '#', 'a', '#', ' ', '6', '#'},
    {'#', '#', '#', '6', '#', ' ', ' ', ' ', '6', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
    },{
    {'#', '-', '#', '#', '#', '#', '+', '#', '#', '#'},
    {'#', ' ', ' ', ' ', 'c', '#', ' ', 'c', ' ', '#'},
    {'#', '#', '#', '#', ' ', '#', 'c', '2', ' ', '#'},
    {'#', '4', '1', '#', 'a', '#', '#', '#', '0', '#'},
    {'#', '*', 'd', '#', ' ', '#', '1', ' ', ' ', '#'},
    {'#', 'd', '2', '#', ' ', '#', '6', ' ', ' ', '#'},
    {'#', ' ', 'd', '#', ' ', '#', '#', '#', ' ', '#'},
    {'#', 'd', ' ', '0', ' ', '0', ' ', ' ', ' ', '#'},
    {'#', ' ', ' ', '#', 'a', '#', ' ', 'a', 'b', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
    },{
    {'#', '#', '#', '+', '#', '#', '-', '#', '#', '#'},
    {'#', 'b', '2', ' ', '#', '#', ' ', ' ', ' ', '#'},
    {'#', 'b', '#', 'b', '#', '#', ' ', '#', 'b', '#'},
    {'#', ' ', '#', ' ', '#', '#', ' ', '#', ' ', '#'},
    {'#', ' ', ' ', ' ', '#', '#', 'c', ' ', ' ', '#'},
    {'#', ' ', '#', '#', '#', '#', '#', '#', ' ', '#'},
    {'#', ' ', ' ', ' ', ' ', 'b', ' ', ' ', ' ', '#'},
    {'#', 'b', '#', 'd', '#', '#', 'd', '#', ' ', '#'},
    {'#', '6', '#', '5', '#', '#', '2', '#', '2', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
    },{
    {'#', '#', '#', '-', '#', '#', '#', '#', '+', '#'},
    {'#', '6', '#', ' ', 'b', '#', ' ', '0', ' ', '#'},
    {'#', 'd', '#', ' ', 'b', '#', ' ', '#', '#', '#'},
    {'#', ' ', ' ', ' ', '#', 'c', ' ', '#', 'c', '#'},
    {'#', ' ', ' ', '#', '6', 'a', ' ', '0', 'b', '#'},
    {'#', ' ', '#', '1', 'd', '#', ' ', '#', 'd', '#'},
    {'#', ' ', ' ', '#', '#', ' ', ' ', '#', '6', '#'},
    {'#', '#', ' ', '0', ' ', ' ', 'a', ' ', '#', '#'},
    {'#', '2', ' ', '#', ' ', 'a', '*', ' ', '6', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
    },{
    {'#', '#', '#', '#', '#', '#', '#', '#', '-', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', '*', '#', ' ', '#'},
    {'#', 'd', ' ', '#', ' ', '#', '*', '#', ' ', '#'},
    {'#', '4', 'd', '#', 'b', '#', ' ', '#', ' ', '#'},
    {'#', '#', '#', '#', '2', '#', ' ', '0', ' ', '#'},
    {'#', '#', '#', '#', '2', '#', ' ', '#', ' ', '#'},
    {'#', '3', 'd', '#', 'b', '#', ' ', '#', ' ', '#'},
    {'#', 'd', ' ', '#', ' ', '#', ' ', '#', ' ', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', '#', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '+', '#'}
    },{
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', 'd', ' ', 'd', '#', '#', '1', ' ', ' ', '#'},
    {'#', ' ', '#', ' ', ' ', ' ', 'b', '#', ' ', '#'},
    {'#', '*', ' ', 'd', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', 'e', ' ', ' ', '#', '#', ' ', 'b', ' ', '#'},
    {'#', 'd', ' ', ' ', '#', '#', ' ', 'b', ' ', '#'},
    {'#', '*', ' ', 'd', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', '#', ' ', ' ', ' ', 'b', '#', ' ', '#'},
    {'#', 'd', ' ', 'd', '#', '#', '1', ' ', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '-', '#'}}
};
char save_map[10][MAP_HEIGHT][MAP_WIDTH];
// 定义地图数组，包含10个图层
struct Player {
    int x;
    int y;
    int health;
    int health_max;
    int attack;
    int defence;
    int dashu;
    int xiaoshu;
    int score;
    int yaoshi;
};

Player player = {1, 1, 50, 50, 20, 5, 0, 0, 0, 0};

struct guai {
    int health;
    int attack;
    int defence;
    int score;
    bool xixie;
    bool wuran;
    int huihe;
};

guai monsters[5] = {
    {10, 5, 5, 5, false, false, 0}, 
    {16, 8, 8, 8, false, false, 0}, 
    {25, 15, 0, 10, true, false, 0}, 
    {50, 30, 15, 25, false, true, 0}, 
    {100, 25, 15, 100, false, false, 0} 
};

std::string mon[5] = {"史莱姆酱", "骷髅士兵", "吸血蝙蝠", "深渊使徒", "魔王"};

void resetGame() {    // 重置游戏
    player.x = 1;
    player.y = 1;         
    player.health = 50;
    player.health_max = 50;
    player.attack = 20;  
    player.defence = 5;   
    player.dashu = 0;    
    player.xiaoshu = 0;   
    player.score = 0;     
    player.yaoshi = 0;
    layer = 0;
    p=1;
    for(int i=0;i<10;i++)
        for(int j=0;j<MAP_HEIGHT;j++)
            for(int k=0;k<MAP_WIDTH;k++)
                map[i][j][k] = save_map[i][j][k];
}

void X() {        // 显示手册
    int quantity = 0;
    cleardevice();
    setbkcolor(WHITE);
    settextcolor(BLACK);
    settextstyle(18,0,"黑体");
    std::string texing;
    std::string manual = "怪物手册:\n";
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 10; j++)
            for(int k = 0; k < 10; k++)
                if (map[layer][j][k] == 'a'+i)
                {
                    quantity++;
                }               
        outtextxy(20, 50*i+20, manual.c_str());
        manual = "";
        manual += mon[i] + ":\n"; 
        manual += " 血量:" + std::to_string(monsters[i].health);
        manual += " 攻击:" + std::to_string(monsters[i].attack);
        manual += " 防御:" + std::to_string(monsters[i].defence);
        if (monsters[i].xixie)
        {
            texing="吸血";
        }
        else if (monsters[i].wuran)
        {
                texing="精神污染";
        }
        else
        {
            texing="无";
        }
        manual += " 特性:" + texing + "\n";
        manual += " 分数:" + std::to_string(monsters[i].score);
        manual += " 数量:" + std::to_string(quantity);
        quantity = 0;
    }
    outtextxy(20, 270, manual.c_str());
    while (true) {
        if (GetAsyncKeyState('Z')) {       
            return;
        }
    }
}

void dakai() {
    if (GetAsyncKeyState('X')) {       
        X();
    }
}

void death(){    // 死亡处理
    
    if(player.health <= 0){
        std::string message = "胜败乃兵家常事，大侠请重新来过!\n你的分数为" + std::to_string(player.score) + "\n请问是否重试?";
        int isok = MessageBox(hnd, message.c_str(), "游戏结束", MB_OKCANCEL);
        if(isok == IDOK){
            resetGame();
        }
        else if(isok == IDCANCEL){
            exit(0);
        }
    }
}

void battle(guai &monster) {     // 战斗处理
    
    while (player.health > 0 && monster.health > 0) {
        if (monster.wuran) {
            monster.huihe++;
            if (monster.huihe % 3 == 0) { 
                MessageBox(hnd, "受到精神污染，暂时无法攻击！", "精神污染", MB_OK);
                continue;
            }
        }
        int damageToMonster = player.attack - monster.defence;
        if (damageToMonster > 0) {
            monster.health -= damageToMonster;
        }
        if (monster.health <= 0) {
            player.score += monster.score;
            MessageBox(hnd, "击败了怪物！获得分数！", "战斗结果", MB_OK);
            return;
        }
        int damageToPlayer = monster.attack - player.defence;
        if (damageToPlayer > 0) {
            player.health -= damageToPlayer;
        }
        if (player.health <= 0) {
            int isok = MessageBox(hnd, "你被怪物攻击，濒临死亡！是否使用血瓶继续战斗？", "战斗结果", MB_OKCANCEL);
            if (isok == IDCANCEL) {
            death();
            if(p==1){
                p=0;
                return;
            }
        }
        else if (isok == IDOK) {
            if (player.dashu > 0) {
                player.health = 25;
                player.dashu--;
                MessageBox(hnd, "使用了大血瓶,恢复了25点生命值!", "恢复生命值", MB_OK);
            }
            else if (player.xiaoshu > 0) {
                player.health = 10;
                player.xiaoshu--;
                MessageBox(hnd, "使用了小血瓶,恢复了10点生命值!", "恢复生命值", MB_OK);
            }
            else {
                MessageBox(hnd, "没有足够的血瓶，无法继续战斗！", "战斗结果", MB_OK);
                death();
                if(p==1){
                    p=0;
                    return;
                }
            }
        }
    }
        if (monster.xixie) {
            monster.health = std::min(monster.health+damageToPlayer, 25);
        }
    }
}


void drawButton() {    // 绘制开始按钮
    if (Hovered) {
        loadimage(&button,"./img/button_press.png",200,50);
    } else {
        loadimage(&button,"./img/button.png",200,50);
    }
    putimage(200,270,&button);
    settextcolor(BLACK);
    settextstyle(32,0,"黑体");
    outtextxy(235,277, "开始游戏");
    FlushBatchDraw();
}

bool isMouseOverButton() {   // 判断鼠标是否在按钮上
    POINT mouse_pos;
    GetCursorPos(&mouse_pos);
    ScreenToClient(GetConsoleWindow(), &mouse_pos);
    
    return (mouse_pos.x >= 200 && mouse_pos.x <= 400 &&
            mouse_pos.y >= 295 && mouse_pos.y <= 345);
}

void drawButton2() {    // 绘制操作说明按钮
    if (Hovered2) {
        loadimage(&button2,"./img/button_press.png",100,40);
    } else {
        loadimage(&button2,"./img/button.png",100,40);
    }
    putimage(470,20,&button2);
    settextcolor(BLACK);
    settextstyle(16,0,"宋体");
    outtextxy(490,32, "操作说明");
    FlushBatchDraw();
}

bool isMouseOverButton2() {  // 判断鼠标是否在按钮上
    POINT mouse_pos;
    GetCursorPos(&mouse_pos);
    ScreenToClient(GetConsoleWindow(), &mouse_pos);
    
    return (mouse_pos.x >= 470 && mouse_pos.x <= 570 &&
            mouse_pos.y >= 45 && mouse_pos.y <= 85);
}

void drawMap() {        // 绘制地图
    for (int i = 0; i < MAP_HEIGHT; ++i) {
        for (int j = 0; j < MAP_WIDTH; ++j) {
            if (map[layer][i][j] == '#') {
                putimage(j*CIZE,i*CIZE,&qiang);
            }
            if (map[layer][i][j] == '*') {
                putimage(j*CIZE,i*CIZE,&yanjiang);
            }
            if (map[layer][i][j] == '+') {
                putimage(j*CIZE,i*CIZE,&up);
            }
            if (map[layer][i][j] == '-') {
                putimage(j*CIZE,i*CIZE,&down);
            }
            if (map[layer][i][j] == '1') {
                putimage(j*CIZE+5,i*CIZE+5,&da);
            }
            if (map[layer][i][j] == '2') {
                putimage(j*CIZE+5,i*CIZE+5,&xiao);
            }
            if (map[layer][i][j] == '3') {
                putimage(j*CIZE+5,i*CIZE+5,&jia);
            }
            if (map[layer][i][j] == '4') {
                putimage(j*CIZE+5,i*CIZE+5,&jian);
            }
            if (map[layer][i][j] == '5') {
                putimage(j*CIZE+5,i*CIZE+5,&baoshi);
            }
            if (map[layer][i][j] == '6') {
                putimage(j*CIZE,i*CIZE,&yaoshi);
            }
            if (map[layer][i][j] == 'a') {
                putimage(j*CIZE,i*CIZE,&shi);
            }
            if (map[layer][i][j] == 'b') {
                putimage(j*CIZE,i*CIZE,&kulou);
            }
            if (map[layer][i][j] == 'c') {
                putimage(j*CIZE,i*CIZE,&bian);
            }
            if (map[layer][i][j] == 'd') {
                putimage(j*CIZE,i*CIZE,&hei);
            }
            if (map[layer][i][j] == 'e') {
                putimage(j*CIZE,i*CIZE,&mowang);
            }
            if (map[layer][i][j] == '0') {
                putimage(j*CIZE,i*CIZE,&men);
            }
            if (map[layer][i][j] == '9') {
                putimage(j*CIZE,i*CIZE,&chuansong);
            }
        }    
    }
}

void drawImformation(){            // 绘制信息面板
	putimage(415,10,&cengshu);
	putimage(415,50,&shengmingzhi);
	putimage(420,100,&gongjili);
	putimage(420,140,&fangyuli);
    putimage(420,180,&_da);
    putimage(420,215,&_xiao);
    putimage(420,250,&_yaoshi);
    putimage(420,285,&jifen);
    sprintf(text1,"生命值:%d/%d",player.health,player.health_max);
    sprintf(text2,"攻击力:%d",player.attack);
    sprintf(text3,"防御力:%d",player.defence);
    sprintf(text4,"大血瓶数:%d",player.dashu);
    sprintf(text5,"小血瓶数:%d",player.xiaoshu);
    sprintf(text6,"分数:%d",player.score);
    sprintf(text7,"钥匙数:%d",player.yaoshi);
    sprintf(text8,"层数:%d",layer+1);
    settextcolor(BLACK);
    settextstyle(20,0,"黑体");
    outtextxy(450,60,text1);
    outtextxy(450,103,text2);
    outtextxy(450,143,text3);
    outtextxy(450,183,text4);
    outtextxy(450,223,text5);
    outtextxy(450,287,text6);
    outtextxy(450,254,text7);
    outtextxy(450,20,text8);
    FlushBatchDraw();
}

void drawPlayer(const Player& player) {                // 绘制角色
    putimage(player.x*CIZE,player.y*CIZE,&img);  
}

void move(Player &player) {            // 角色移动以及交战
    int newX = player.x;
    int newY = player.y;
    
    if (GetAsyncKeyState('X')) {
        X();
    }
    if (GetAsyncKeyState('W')) newY--; 
    else if (GetAsyncKeyState('S')) newY++; 
    else if (GetAsyncKeyState('A')) {
		newX--; 
		loadimage(&img,"./img/player1.png",40,40);
	}
    else if (GetAsyncKeyState('D')) {
		newX++;
		loadimage(&img,"./img/player.png",40,40);
	}
    else if (GetAsyncKeyState(VK_UP)) newY--;
    else if (GetAsyncKeyState(VK_DOWN)) newY++;
    else if (GetAsyncKeyState(VK_LEFT))  {
		newX--; 
		loadimage(&img,"./img/player1.png",40,40);
	}
    else if (GetAsyncKeyState(VK_RIGHT)) {
		newX++;
		loadimage(&img,"./img/player.png",40,40);
	}
    else if (GetAsyncKeyState(VK_ESCAPE)) exit(0);
    if (newX >= 0 && newX < MAP_WIDTH && newY >= 0 && newY < MAP_HEIGHT && map[layer][newY][newX] != '#'&& map[layer][newY][newX] != '+'&& map[layer][newY][newX] != '-'&& map[layer][newY][newX] != '0') {
        player.x = newX;
        player.y = newY;
    }
    if (map[layer][newY][newX] == '+'){
        layer++;
    } 
    else if (map[layer][newY][newX] == '-'){
        layer--;
    }
    if (map[layer][newY][newX]=='*'){
        player.health -= 20;
        layer--;
        MessageBox(hnd,"你掉进了岩浆,生命值减少20点!","掉入岩浆",MB_OK);
        death();
    }
    if (map[layer][newY][newX]=='1'){
        player.dashu+=1;
        map[layer][newY][newX]=' ';
    }
    if (map[layer][newY][newX]=='2'){
        player.xiaoshu+=1;
        map[layer][newY][newX]=' ';
    }
    if (map[layer][newY][newX]=='3'){
        player.defence+=10;
        map[layer][newY][newX]=' ';
        MessageBox(hnd,"发现了板甲,防御力提升10点!","板甲",MB_OK);
    }
    if (map[layer][newY][newX]=='4'){
        player.attack+=20;
        map[layer][newY][newX]=' ';
        MessageBox(hnd,"发现了铁剑,攻击力提升20点!","铁剑",MB_OK);
    }
    if (map[layer][newY][newX]=='5'){
        player.health_max+=50;
        player.health = player.health_max;
        map[layer][newY][newX]=' ';
        MessageBox(hnd,"发现了生命之石,生命上限提升50点,生命值恢复到最大值!","生命之石",MB_OK);
    }
    if (map[layer][newY][newX]=='6'){
        player.yaoshi+=1;
        map[layer][newY][newX]=' ';
    }
    if (map[layer][newY][newX]=='9'){
        layer=0;
        player.x = 1;
        player.y = 1;
        MessageBox(hnd,"你回到了起点","传送门",MB_OK);
    }
    if (map[layer][newY][newX]=='0'){
        if(player.yaoshi>0){
            player.yaoshi--;
            player.x = newX;
            player.y = newY;    
            map[layer][newY][newX]=' ';
        }
        else{
            MessageBox(hnd,"你没有钥匙!","钥匙",MB_OK);
        }
    }
    if (map[layer][newY][newX]=='a') { 
        guai monster = monsters[0];
        battle(monster);
        map[layer][newY][newX]=' ';
    }
    if (map[layer][newY][newX]=='b') { 
        guai monster = monsters[1];
        battle(monster);
        map[layer][newY][newX]=' ';
    }
    if (map[layer][newY][newX]=='c') { 
        guai monster = monsters[2];
        MessageBox(hnd,"你遇到了吸血蝙蝠,具有100%的吸血能力!","吸血蝙蝠",MB_OK);
        battle(monster);
        map[layer][newY][newX]=' ';
    }
    if (map[layer][newY][newX]=='d') { 
        guai monster = monsters[3];
        MessageBox(hnd,"你遇到了深渊使徒,精神污染使你每三回合无法攻击一次!","深渊使徒",MB_OK);
        battle(monster);
        map[layer][newY][newX]=' ';
    }
    if (map[layer][newY][newX]=='e') { 
        guai monster = monsters[4];
        MessageBox(hnd,"你遇到了魔王!","魔王",MB_OK);
        battle(monster);
        map[layer][newY][newX]=' ';
        std::string message = "你击败了魔王!\n你的分数为" + std::to_string(player.score);
        MessageBox(hnd, message.c_str(), "游戏结束", MB_OK);
        exit(0);
    }
}

void shuoming(){    // 操作说明
    cleardevice();
    putimage(0,0,&shuoming_img);
    ExMessage msg;
    while (true) {
        if (peekmessage(&msg)) { 
            if (msg.message == WM_KEYDOWN) {
                cleardevice();
                putimage(0,0,&menu);
                return;
            }
        }
    }
}

void start_menu() {         // 开始菜单
    cleardevice();
    putimage(0,0,&menu);
    ExMessage Msg;
    while (1) {
        Hovered = isMouseOverButton();
        Hovered2 = isMouseOverButton2();
        drawButton2();
        drawButton();
        FlushBatchDraw();
        if (peekmessage(&Msg)) {
            if (Msg.message == WM_LBUTTONUP) {
                if (Msg.x >= 200 && Msg.x <= 400 && Msg.y >= 270 && Msg.y <= 320) {
                    return; 
                }
                if (Msg.x >= 470 && Msg.x <= 570 && Msg.y >= 20 && Msg.y <= 60) { 
                    shuoming(); 
                }
            }
        }
        if (GetAsyncKeyState(VK_ESCAPE)) {
            exit(0);
        }
    }
}

void Da(){            // 大血瓶
    
    if (GetAsyncKeyState('1')){
        if(player.dashu>0){
            player.health =(player.health<=player.health_max-25)?player.health+25:player.health_max;
            MessageBox(hnd,"你使用了大血瓶,生命值回复25点!","回血",MB_OK);
            player.dashu--;
        }
    }
}

void Xiao(){             // 小血瓶
    
    if (GetAsyncKeyState('2')){
        if(player.xiaoshu>0){
            player.health =(player.health<=player.health_max-10)?player.health+10:player.health_max;
            MessageBox(hnd,"你使用了小血瓶,生命值回复10点!","回血",MB_OK);
            player.xiaoshu--;
        }
    }
}

void BGM() {            // 背景音乐
    mciSendString("open \"./Dragonborn.mp3\" type mpegvideo alias BGM", 0, 0, 0);
    mciSendString("play BGM repeat", 0, 0, 0);
}

void load(){    // 加载图片
    loadimage(&img,"./img/player.png",40,40);
	loadimage(&qiang,"./img/yuanshi.png",40,40);
	loadimage(&yanjiang,"./img/yanjiang.jpg",40,40);
	loadimage(&cengshu,"./img/cengshu.jpg",40,40);
	loadimage(&shengmingzhi,"./img/shengmingzhi.jpg",40,40);
	loadimage(&gongjili,"./img/gongjili.jpg",30,30);
	loadimage(&fangyuli,"./img/fangyuli.jpg",30,30);
	loadimage(&baoshi,"./img/baoshi.jpg",30,30);
	loadimage(&xiao,"./img/xiao.jpg",30,30);
	loadimage(&da,"./img/da.jpg",30,30);
	loadimage(&jian,"./img/jian.jpg",30,30);
	loadimage(&jia,"./img/jia.jpg",30,30);
	loadimage(&menu,"./img/menu.jpg",600,400);
    loadimage(&shuoming_img,"./img/shuoming.png",600,400);
    loadimage(&button,"./img/button.png",200,50);
    loadimage(&up,"./img/up.png",40,40);
    loadimage(&down,"./img/down.png",40,40);
    loadimage(&yaoshi,"./img/yaoshi.jpg",40,40);
    loadimage(&men,"./img/men.jpg",40,40);
    loadimage(&_da,"./img/da.jpg",30,30);
    loadimage(&_xiao,"./img/xiao.jpg",30,30);
    loadimage(&_yaoshi,"./img/yaoshi.jpg",30,30);
    loadimage(&jifen,"./img/jifen.jpg",30,30);
    loadimage(&button2,"./img/button.png",100,40);
    loadimage(&shi,"./img/shi.png",40,40);
    loadimage(&kulou,"./img/kulou.jpg",40,40);
    loadimage(&hei,"./img/hei.png",40,40);
    loadimage(&bian,"./img/bian.jpg",40,40);
    loadimage(&mowang,"./img/mowang.jpg",40,40);
    loadimage(&chuansong,"./img/chuansong.png",40,40);
}

int main() {
    for(int i_=0;i_<10;i_++)
        for(int j_=0;j_<MAP_HEIGHT;j_++)
            for(int k_=0;k_<MAP_WIDTH;k_++)
                save_map[i_][j_][k_] = map[i_][j_][k_];
	load();
    initgraph(600,400);
    setbkmode(TRANSPARENT);
    setbkcolor(WHITE); 
    cleardevice();
    hnd = GetHWnd();
    start_menu();

    BGM();

    while (1) {
        cleardevice();
        drawMap();
        drawImformation();
        drawPlayer(player);
        move(player);
        FlushBatchDraw();
        Da();
        Xiao();
        Sleep(200);// 帧率
    }

    closegraph();
    return 0;
}