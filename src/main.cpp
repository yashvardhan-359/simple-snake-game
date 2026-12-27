#include<iostream>
#include<conio.h>
#include<ctime>
#include<windows.h>
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"
#define PURPLE "\033[35m"
using namespace std;
bool gameover;
const int hieght=20;
const int width=20;
int level;
int speed;
  int x;
 int y;
 int fruitx;
 int fruity;
 int score;
 int tailx[100],taily[100],ntail;
enum direction{
    stop=0,RIGHT,LEFT,UP,DOWN
};
direction dir;
void setup()
{speed=150;
    level=1;
gameover=false;
ntail=0;
dir=stop;
x=hieght/2;
y=width/2;
fruitx=rand()%width;
fruity=rand()%hieght;
score=0;
}
void draw()
{ COORD pos={0,0};
 SetConsoleCursorPosition(
        GetStdHandle(STD_OUTPUT_HANDLE), pos
    );
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
CONSOLE_CURSOR_INFO cursorInfo;

GetConsoleCursorInfo(console, &cursorInfo);
cursorInfo.bVisible = FALSE;
SetConsoleCursorInfo(console, &cursorInfo);
        for(int i=0;i<=width+2;i++)
    {
        cout<<"\033[36m"<<"*";
        cout<<"\033[0m";
    }cout<<endl;
for(int k=0;k<hieght;k++)
{
    for(int j=0;j<=width;j++)
{
    if(j==0)
    {
        cout<<"\033[36m"<<"*";
        cout<<"\033[0m";
    }
    if(k==y&&j==x)
    {cout<<"\033[31m"<<"O";
         cout<<"\033[0m";
    }
    else if(k==fruity&&j==fruitx)
    {cout<<"\033[32m"<<'f';}
    else{bool print=false;
        for(int t=0;t<ntail;t++)

        {
            if(tailx[t]==j&&taily[t]==k)
        {cout<<"\033[32m"<<'o';
             cout<<"\033[0m";
         print=true;}
           
        }
        
    if(!print)
        {
        cout<<" ";}
        }
     if(j==width)
     {
         cout<<"\033[36m"<<"*";
          cout<<"\033[0m";
     }
}
cout<<endl;
}
for(int j=0;j<=width+2;j++)
{
    cout<<"\033[36m"<<"*";
     cout<<"\033[0m";
}
cout<<endl;
cout<<PURPLE<<"score"<<score<<RESET<<endl;

}
void input()
{
    if(kbhit())
    {
        switch (getch())
        {
            case 'a':
          
         dir = LEFT;
            break;
            case 'd':
        
            dir = RIGHT;
            break;
            case 'w':
           
            dir = UP;
            break;
            case 's':
            dir = DOWN;
            break;
            case 'x':
            gameover=true;
            break;
        }

    }
}
void logic()
{
    
    int PREVTX=tailx[0];
    int PREVTY=taily[0];
    tailx[0]=x;
    taily[0]=y;
    int prev2x,prev2y;
    for(int i=1;i<ntail;i++)
    {
        prev2x=tailx[i];
        prev2y=taily[i];
        tailx[i]=PREVTX;
        taily[i]=PREVTY;
        PREVTX=prev2x;
        PREVTY=prev2y;

    }
     switch (dir)
{
case RIGHT:
    x++;
    break;
    case LEFT:
    x--;
    break;
    case UP:
    y--;
    break;
    case DOWN:
    y++;
    break;

default:
    break;}

    if(x>=width||x<0||y>=hieght||y<0)
    {
        gameover=true;
        
    }
    if(x==fruitx&&y==fruity)
    {score+=10;
        ntail++;
    fruitx=rand()%width;
fruity=rand()%hieght;
 if(score>=50&&level<3)
 {level=3;
    cout<<PURPLE<<"level 3"<<RESET;
speed=90;}
else if(score>=20&&level<2)
{level=2;
cout<<PURPLE<<"level 2"<<RESET;
speed=120;
}
}
for(int i=0;i<ntail;i++)
{
    if (tailx[i]==x&&taily[i]==y)
    {
        gameover=true;
    }

 

}



}
void end()
{
    system("cls");
    cout<<endl ;
    for(int i=0;i<width;i++)
    {cout<<"#";}
    cout<<endl;
    cout<<RED<<"GAME OVER TRY AGAIN "<<RESET;
      cout<<endl;
     for(int i=0;i<width;i++)
    {cout<<"#";}
    cout<<endl;
    
    cout<<"score"<<score;
}
int main()
{setup();
   while(!gameover)
    
       { draw();
        logic();
        input();
        Sleep(speed);
       }
    end();
}