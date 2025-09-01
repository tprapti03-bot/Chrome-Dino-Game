#include<stdlib.h>
#include<time.h>
#include<math.h>
#include<stdbool.h>
#include<windows.h>
#include <mmsystem.h>
#include "iGraphics.h"

#define JUMPLIMIT 139
#define MAX_SPEED 30.0
#define FIREBALL_SPEED 6
#define INITIAL_DELAY 17
#define BALL_DELAY 15
#define LEVITATE_HEIGHT 155
#define LEVITATE_TIME 22

void drawHomePage();
void drawStartPage();
void drawHtpPage();
void drawAboutPage();
void drawGameOverPage();
void drawFireball();
void fireballCollision();
void dinoOnWood();

void startButtonClick();
void HtpButtonClick();
void aboutButtonClick();
void backButtonClick();

void collision();

int startButton=0;
int HtpButton=0;
int aboutButton=0;
int leadButton=0;

int homepage=1;
int startPage=0;
int htpPage=0;
int aboutPage=0;
int leadPage=0;
int gameOverPage=0;

char background[50][100]={"background\\row-1-column-1.bmp", "background\\row-1-column-2.bmp", "background\\row-1-column-3.bmp", "background\\row-1-column-4.bmp", "background\\row-1-column-5.bmp", "background\\row-1-column-6.bmp", "background\\row-1-column-7.bmp", "background\\row-1-column-8.bmp", "background\\row-1-column-9.bmp", "background\\row-1-column-10.bmp", 
"background\\row-1-column-11.bmp", "background\\row-1-column-12.bmp", "background\\row-1-column-13.bmp", "background\\row-1-column-14.bmp", "background\\row-1-column-15.bmp", "background\\row-1-column-16.bmp", "background\\row-1-column-17.bmp", "background\\row-1-column-18.bmp", "background\\row-1-column-19.bmp", "background\\row-1-column-20.bmp", 
"background\\row-1-column-21.bmp", "background\\row-1-column-22.bmp", "background\\row-1-column-23.bmp", "background\\row-1-column-24.bmp", "background\\row-1-column-25.bmp", "background\\row-1-column-26.bmp", "background\\row-1-column-27.bmp", "background\\row-1-column-28.bmp", "background\\row-1-column-29.bmp", "background\\row-1-column-30.bmp", 
"background\\row-1-column-31.bmp", "background\\row-1-column-32.bmp", "background\\row-1-column-33.bmp", "background\\row-1-column-34.bmp", "background\\row-1-column-35.bmp", "background\\row-1-column-36.bmp", "background\\row-1-column-37.bmp", "background\\row-1-column-38.bmp", "background\\row-1-column-39.bmp", "background\\row-1-column-40.bmp", 
"background\\row-1-column-41.bmp", "background\\row-1-column-42.bmp", "background\\row-1-column-43.bmp", "background\\row-1-column-44.bmp", "background\\row-1-column-45.bmp", "background\\row-1-column-46.bmp", "background\\row-1-column-47.bmp", "background\\row-1-column-48.bmp", "background\\row-1-column-49.bmp", "background\\row-1-column-50.bmp"
};


int dinoWidth=100,dinoHeight=139;
int rockWidth=50,rockHeight=60;
int dinoX=300,dinoY=120,dinoIndex=0;
int rockX1=999,rockX2=1600,rockY1=120,rockY2=120;

char tiles[100]= "ground tile forest.bmp";
char dinoIdle[100]="idle1.bmp";
char dinoWalk[6][100]={ "Walk (2).bmp", "Walk (3).bmp", "Walk (4).bmp", "Walk (5).bmp", "Walk (6).bmp", "Walk (7).bmp"};
char dinoJump[2][100]={"Jump1.bmp","Jump2.bmp"};
char obstacle[2][100]={"rock.bmp","fireball.bmp"};

bool musicOn=false;
bool jump=false, jumpUp=false;
bool levitate=false;
bool fireballActive=false;

bool woodVisible=false;
bool onWood=false;

int h=0, high=0; //jumping height
float c=7.0, rockSpeed=5.0,speadIncrease=0.03;
int r1=0,r2=0; //for moving rocks
int fireballX=1000, fireballY=600,fireballWidth=55,fireballHeight=59;
int elapsedTime=0,fireballStartTime=0;

int woodX=dinoX+220, woodY=200;
int score=0,second;  
char strScore[10];

// SHOWING HIGHSCORE
int highscore=0;
char strHighscore[50];
bool gamePaused = false;

void loadHighScore() 
{
    FILE *file = fopen("highscore.txt", "r");
    if (file != NULL)
     {
        fscanf(file, "%d", &highscore);
        fclose(file);
    }
}

void saveHighscore() 
{
    FILE *file = fopen("highscore.txt", "w");
    if (file != NULL)
     {
        fprintf(file, "%d", highscore);
        fclose(file);
    }
}
void updateHighScore()
{
    if(score > highscore) 
    {
        highscore = score; 
        saveHighscore();
    }
}

void changeTime()
{
    if(startPage==1){
        score++;
    }
}

void moveFireball()
{
   // fireballActive=true;
    if(fireballActive)
    {
        int dx =fireballX-100;
        int dy =fireballY-0;
        int fireballSpeed=FIREBALL_SPEED+c;
        float distance = sqrt(dx * dx + dy * dy);

        // move diagonally
        if (distance>0) 
        {
            fireballX -=(dx / distance)*fireballSpeed;
            fireballY -=(dy / distance)*fireballSpeed;
        }
        if(fireballY==0)
        {
           fireballActive=false;
            fireballX=1000;
            fireballY=600;
        }
}
}

void drawFireball()
{
       if(fireballActive)
       {
        iShowBMP2(fireballX, fireballY, "fireball.bmp", 0);
        //iShowBMP2(dinoX, 180, "wood.bmp", 0);
       }
}

void fireballTime()
{
    elapsedTime++; 
    if(elapsedTime>=INITIAL_DELAY && !fireballActive && (elapsedTime-fireballStartTime>=BALL_DELAY))
    {
        fireballActive= true;
        fireballStartTime=elapsedTime;
    }
}

// for background rendering 

int backgroundX=0,backgroundX2=1000;
void backgroundRendering()
{
    // first background tile
       for(int i=0;i<50; i++)
       {
          iShowBMP2(backgroundX + i*20, 0, background[i], 0);
       }
    //second background tile
      for(int i=0;i<50; i++)
       {
          iShowBMP2(backgroundX2 + i*20, 0, background[i], 0);
       } 
}

void updateBackground()
{
    backgroundX-=c;
    backgroundX2-=c;

     if (backgroundX <= -1000)
     {
        backgroundX = backgroundX2 + 1000;
     }
    if (backgroundX2 <= -1000)
     {
        backgroundX2 = backgroundX + 1000;
     }
}

void iDraw(){
    iClear();
    
    if(homepage==1)
    {
        drawHomePage();
    }
    else if(startPage==1)
    {
        if(gamePaused)
        {
            iShowBMP2(150,200,"idle1.bmp",0);
             iSetColor(255, 0, 0);
            iText(450, 300, "Game Paused", GLUT_BITMAP_TIMES_ROMAN_24);
            iText(400,250,"Press 'r' to resume the game",GLUT_BITMAP_TIMES_ROMAN_24);
        }
        else
        {
        drawStartPage();
        drawFireball();
        moveFireball();
        fireballCollision();
        if(jump && (!levitate))
        {
             if(jumpUp)
             {
                 iShowBMP2(dinoX, dinoY+h, dinoJump[0], 0);
             }
             else
             {
                iShowBMP2(dinoX, dinoY+h, dinoJump[1], 0);
             }
        }
       
        else if(levitate && (!jump))
        {
            if(second<=LEVITATE_TIME)
            iShowBMP2(dinoX, dinoY+h, dinoJump[0], 0);
            else 
            {
                 levitate=false;
                 second=0;
            }
           
        }
         else
        { //normal dino running 
            iShowBMP2(dinoX, dinoY, dinoWalk[dinoIndex], 0);
        }

    // moving obstacles 
    
    iShowBMP2(rockX1,120, "rock.bmp", 0);
    iShowBMP2(rockX2,120, "rock.bmp", 0);
        rockX1=rockX1-c;
        if(rockX1<=0 && r1==0)
        {
            rockX1=1600;
            r1=1;
        }  
         if(rockX1<=0 && r1==1)
         {
            rockX1=999;
            r1=0;
        }  
       rockX2=rockX2-c;
       if(rockX2<=0 && r2==0 )
       {
          rockX2=999;
          r2=1;
       } 
       if(rockX2<=0 && r2==1 )
       {
          rockX2=1600;
          r2=0;
       }  collision();
       //wood appear
       if(woodVisible)
       {
        iShowBMP2(woodX, woodY, "wood.bmp", 0);
       }
    // Score printing
       sprintf(strScore,"%d", score);
       iSetColor(82, 5, 99);
       iText(700, 560, "Score: ", GLUT_BITMAP_TIMES_ROMAN_24);
       iText(780, 560, strScore, GLUT_BITMAP_TIMES_ROMAN_24); 
    }
    }
    else if(htpPage==1)
    {
        drawHtpPage();
    }
    else if(aboutPage==1)
    {
        drawAboutPage();
    }
    else if(gameOverPage==1)
    {
        drawGameOverPage();
    } 
   
}
void dinoOnWood()
{
     iShowBMP2(dinoX,woodY+80,dinoWalk[dinoIndex] , 0);
}
float highJumpSpeed=0;
float jumpSpeed=0;
//////////////////////////////////////////////CHANGE FUNCTION /////////////////////////////////////////////////
void change()
{
    //if (gamePaused) return;
   if (c < MAX_SPEED) 
    {
    c = c + speadIncrease;
    }

    jumpSpeed+=speadIncrease;
    dinoIndex++;

    if(dinoIndex>=6)
    {
        dinoIndex=0;
    }
    if(jump)
    {
        if(jumpUp)
        {
            h=h+15+jumpSpeed;
            if(h>=JUMPLIMIT)
            {
                jumpUp=false;
            }
        }
        else
        {
            h=h-13-jumpSpeed;
            if(h<0)
            {
                h=0;
                jump=false;
            }
        }
    }
    if(levitate)
    {
        second++;
         h=h+20+jumpSpeed;
        if(h>=LEVITATE_HEIGHT)
        {
             h=LEVITATE_HEIGHT;
        }
        if(second>=LEVITATE_TIME)
        {
            h=0; 
        }
         
    }
    if(woodVisible)
    {
       woodX-=c;
        if(woodX<=0)
        {
           woodX=dinoX+220;
           woodVisible=false;
        }
         
    }

}

void fireballCollision()
{
       if (fireballActive)
        {

       if((fireballX + fireballWidth >= dinoX && fireballX <= dinoX + dinoWidth) && (!levitate))
         {
             updateHighScore();
            homepage = 0;
            startPage = 0;
            htpPage = 0;
            aboutPage = 0;
            leadPage = 0;
            gameOverPage = 1;
            fireballActive = false;

        }
    }
}

void collision()
{

     if ((rockX1 + rockWidth >= dinoX && rockX1 <= dinoX + dinoWidth) && (!jump) &&(!levitate) )
      {
     updateHighScore();
    homepage=0;
    startPage=0;
    htpPage=0;
    aboutPage=0;
    leadPage=0;
    gameOverPage=1;
    }
    if ((rockX2 + rockWidth >= dinoX && rockX2 <= dinoX + dinoWidth) &&(!jump) && (!levitate) )
    {
    homepage=0;
    startPage=0;
    htpPage=0;
    aboutPage=0;
    leadPage=0;
    gameOverPage=1;
    }

}
void iMouseMove(int mx, int my){


}

void iMouse(int button, int state, int mx, int my)
{
    if(button== GLUT_LEFT_BUTTON && state==GLUT_DOWN)
    {
         printf("x=%d  y=%d\n",mx,my);
         if(homepage==1 && (mx>=414 && mx<=584) && (my>=307 && my<=347))
         {
            startButtonClick();
         }
         else if (homepage==1 && (mx>=414 && mx<=584) && (my>=206 && my<=248))
         {
             HtpButtonClick();
         }
         else if(homepage==1 && (mx>=414 && mx<=584) && (my>=108 && my<=147))
         {
            aboutButtonClick();
         }
        else if((startPage==1 || htpPage==1 || aboutPage==1 || leadPage==1|| gameOverPage==1) && (mx>=20 && mx<=70) && (my>=20 && my<=70))
        {
           backButtonClick();
         }
         
    }
    if(button== GLUT_RIGHT_BUTTON && state==GLUT_DOWN){
    }
}

void iKeyboard(unsigned char key)
{
    if (key=='q')
    {
        exit(0);
    }
    if(key=='w')
    {
          woodVisible=!woodVisible;
    }
    if(key==' ')
    {
       levitate=true;
     
    }
    if(key=='p')
    {
        gamePaused=true;
    }
    if(key=='r')
    {
        gamePaused=false;
    }
}
void iSpecialKeyboard(unsigned char key)
{
    if(key==GLUT_KEY_END)
    {
        exit(0);
    }
    if(key==GLUT_KEY_UP)
    {
        
            jump=true; 
            jumpUp=true;  
    }
    if(key==GLUT_KEY_RIGHT)
    {
         if (woodVisible && !onWood && dinoX + dinoWidth >= woodX && dinoX <= woodX + 100) {
            onWood = true;
           dinoY = woodY+75; 
        } else if (onWood) {
            onWood = false;
            dinoY = 120;
        }
    }
      if(key==GLUT_KEY_F1)
      {
    if(musicOn)
        {
            musicOn = false;
            PlaySound(0, 0, 0);
        }
        else
        {
            musicOn = true;
            PlaySoundA("menumusic.wav", NULL, SND_LOOP | SND_ASYNC);
          
        }
        
        }
    
}

void drawHomePage()
{
    
    iSetColor(128,128,128);
    iFilledRectangle(0,0,1000,600);
    iShowBMP2(0,0,"home1.bmp",0);

    iShowBMP2(400,50, "button.bmp",0);
    iShowBMP2(400,150, "button.bmp",0);
    iShowBMP2(400,250, "button.bmp",0);

    iSetColor(9, 121, 105);
    iText(460,120,"ABOUT", GLUT_BITMAP_TIMES_ROMAN_24);
    
    iSetColor(9, 121, 105);
    iText(415,220,"HOW TO PLAY", GLUT_BITMAP_TIMES_ROMAN_24);
    
    iSetColor(9, 121, 105);
    iText(460,320,"START", GLUT_BITMAP_TIMES_ROMAN_24);

}
void drawGameOverPage()
{
    updateHighScore();
    iShowBMP2(0, 0, "sky.bmp", 0);
    iShowBMP2(180,190,"gameover.bmp",0);
    iShowBMP2(20, 20,"backbutton.bmp", 0);

    iSetColor(247, 252, 249);
    iText(420,410,"GAME OVER!",GLUT_BITMAP_TIMES_ROMAN_24);
    iText(330,330,"SCORE: ",GLUT_BITMAP_TIMES_ROMAN_24);
    iText(430,330, strScore, GLUT_BITMAP_TIMES_ROMAN_24);
    sprintf(strHighscore, "%d", highscore);
    iText(330,260,"HIGHEST SCORE: ",GLUT_BITMAP_TIMES_ROMAN_24);
    iText(550, 260, strHighscore, GLUT_BITMAP_TIMES_ROMAN_24);

}

void drawStartPage()
{    
     iShowBMP2(0, 0, "dinobackground.bmp", 0);
        updateBackground();
        backgroundRendering();

    iSetColor(12, 11, 46);
    iText(20,550,"Press 'p' to pause the game.",GLUT_BITMAP_HELVETICA_18);
    iShowBMP2(20,20,"backbutton.bmp", 0);

    iSetColor(138, 235, 162);
    iText(400,70,"Press 'UP' to jump.", GLUT_BITMAP_HELVETICA_18) ;
    iText(350,35,"Press 'Spacebar' to escape Fireball.", GLUT_BITMAP_HELVETICA_18) ;
}

void drawHtpPage()
{
    iFilledRectangle(0, 0, 1000, 600);
    iShowBMP2(0, 0, "dino3.bmp",0);
    iShowBMP2(20,20,"backbutton.bmp", 0);
   
     iSetColor(11, 61, 23);
    iText(500, 550, "How to Play", GLUT_BITMAP_TIMES_ROMAN_24);
    iText(350, 480, "1. Press the up button to make the dino jump.", GLUT_BITMAP_TIMES_ROMAN_24);
    iText(350, 440, "2. Press the spacebar to levitate the dino for a short time.",GLUT_BITMAP_TIMES_ROMAN_24);
    iText(350, 400, "3. If the dino collides with any obstacle, the game is over.",GLUT_BITMAP_TIMES_ROMAN_24);
    iText(350, 360, "4. Avoid collision and aim for the highscore.",GLUT_BITMAP_TIMES_ROMAN_24);
    iText(350, 310, "5. Adapt quickly to the increasing speed to keep the dino safe.",GLUT_BITMAP_TIMES_ROMAN_24);
    iText(350, 270, "6. Press 'P' to pause and 'R' to resume the game.",GLUT_BITMAP_TIMES_ROMAN_24);
}

void drawAboutPage()
{
    iFilledRectangle(0, 0, 1000, 600);
    iShowBMP2(0, 0, "sky.bmp",0);
    iSetColor(11, 61, 23);
    iText(80,500,"This game is developed under CSE102 iGraphics Project.", GLUT_BITMAP_TIMES_ROMAN_24);
    iText(120,400,"Developer: Tanzila Prapti",GLUT_BITMAP_TIMES_ROMAN_24);
    iText(120,350,"Student ID: 2305179",GLUT_BITMAP_TIMES_ROMAN_24);
    iText(120,300,"BUET CSE'23",GLUT_BITMAP_TIMES_ROMAN_24);
    iText(120,250,"Advisor: Abdur Rashid Tushar",GLUT_BITMAP_TIMES_ROMAN_24);
    iShowBMP2(20,20,"backbutton.bmp", 0);
}

void  backButtonClick()
{
    homepage=1;
    startPage=0;
    htpPage=0;
    aboutPage=0;
    leadPage=0;
    gameOverPage=0;
   }

void aboutButtonClick()
{
    homepage=0;
    startPage=0;
    htpPage=0;
    gameOverPage=0;
    aboutPage=1;
}

void HtpButtonClick()
{
    homepage=0;
    startPage=0;
    htpPage=1;
    gameOverPage=0;
}

void  startButtonClick()
{
    homepage=0;
    startPage=1;
    gameOverPage=0;
    //resetting variables
    fireballX = 1000;
    fireballY = 600;
    fireballActive = false;
    elapsedTime = 0;
    fireballStartTime = 0;
    rockX1=999; 
    rockX2=1600; 
    dinoX=300;
    dinoY=120;
    jump=false;
    jumpUp=false;
    levitate=false;
    h=0;
    score=0;
    c=7.0;
    jumpSpeed=0;
    second=0;
   
}

int main()
{
    loadHighScore();

     if(!gamePaused)
    {
    iSetTimer(30,change);
    iSetTimer(1000,changeTime);
    iSetTimer(800,fireballTime);
    }
     iInitialize(1000,600, "demo");
     if(musicOn)
      { 
         PlaySoundA("menumusic.wav", NULL, SND_LOOP | SND_ASYNC);
      }
    
}