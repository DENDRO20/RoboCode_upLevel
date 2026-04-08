#include <MCUFRIEND_kbv.h> 
#include <EEPROM.h>
MCUFRIEND_kbv tft; 
#include <TouchScreen.h> 
const int XP=8,XM=A2,YP=A3,YM=9;
const int TS_LEFT=132,TS_RT=913,TS_TOP=79,TS_BOT=899;

TouchScreen ts = TouchScreen (XP, YP, XM, YM, 300); 
TSPoint tp; 
//240x320

#define MINPRESSURE 200 
#define MAXPRESSURE 1000 
int ID; 
int player = 0, xpos, ypos,pos,finX,finY,score1,score2;
bool win = false, played = false;
bool showMenu = true;
int cols1[3] = {0},rows1[3] = {0},diag1[3] = {0};
int cols2[3] = {0},rows2[3] = {0},diag2[3] = {0};
void setup () { 
Serial.begin(9600);
ID = tft.readID(); 
tft.begin(ID); 
tft.setRotation(1); 
tft.fillScreen(TFT_BLACK);
tft.setTextColor (TFT_WHITE, TFT_BLACK);
}


void play(){
  played = true;
  tft.fillScreen(TFT_BLACK);
  tft.drawFastVLine(106,10,220,TFT_WHITE);
  tft.drawFastVLine(212,10,220,TFT_WHITE);
  tft.drawFastHLine(10,80,300,TFT_WHITE);
  tft.drawFastHLine(10,160,300,TFT_WHITE);
  while (!win){ 
    tp = ts.getPoint(); 
    pinMode(XM, OUTPUT); 
    pinMode(YP, OUTPUT); 
    if (tp.z < MINPRESSURE || tp.z > MAXPRESSURE) 
    continue; 
    ypos = map (tp.x, TS_RT, TS_LEFT, 0, 320);  
    xpos = map (tp.y, TS_TOP, TS_BOT, 0, 240);  
    Serial.println(String(xpos) + " " + String(ypos));
    if(ypos<90 && xpos<77)pos=0;
    if(ypos>90 && ypos<210 && xpos<77)pos=1;
    if(ypos>210 && xpos<77)pos=2;
    if(ypos<90 && xpos>77 && xpos<158)pos=3;
    if(ypos>90 && ypos<210 && xpos>77 && xpos<158)pos=4;
    if(ypos>210 && xpos>77 && xpos<158)pos=5;
    if(ypos<90 && xpos>158)pos=6;
    if(ypos>90 && ypos<210 && xpos>158)pos=7;
    if(ypos>210 && xpos>158)pos=8;
    switch(pos){
      case 0:{
        if(player==0){
        rows1[0]++;
        cols1[0]++;
        diag1[0]++;
        }
        else{
        rows2[0]++;
        cols2[0]++;
        diag2[0]++;
        }
        finY = 40;finX = 55;
        break;
      }      
      case 1:{
        if(player==0){
        rows1[0]++;
        cols1[1]++;
        }
        else{
        rows2[0]++;
        cols2[1]++;
        }
        finY = 120;finX = 55;
        break;
      }      
      case 2:{
        if(player==0){
        rows1[0]++;
        cols1[2]++;
        diag1[1]++;
        }
        else{
        rows2[0]++;
        cols2[2]++;
        diag2[1]++;
        }
        finY = 200;finX = 55;
        break;
      }
      case 3:{
        if(player==0){
        rows1[1]++;
        cols1[0]++;
        }
        else{
        rows2[1]++;
        cols2[0]++;
        }
        finY = 40;finX = 160;
        break;
      }      
      case 4:{
        if(player==0){
        rows1[1]++;
        cols1[1]++;
        diag1[0]++;
        diag1[1]++;
        }
        else{
        rows2[1]++;
        cols2[1]++;
        diag2[0]++;
        diag2[1]++;
        }
        finY = 120;finX = 160;
        break;
      }      
      case 5:{
        if(player==0){
        rows1[1]++;
        cols1[2]++;
        }
        else{
        rows2[1]++;
        cols2[2]++;
        }
        finY = 200;finX = 160;
        break;
      }
      case 6:{
        if(player==0){
        rows1[2]++;
        cols1[0]++;
        diag1[1]++;
        }
        else{
        rows2[2]++;
        cols2[0]++;
        diag2[1]++;
        }
        finY = 40;finX = 260;
        break;
      }
      case 7:{
        if(player==0){
        rows1[2]++;
        cols1[1]++;
        }
        else{
        rows2[2]++;
        cols2[1]++;
        }
        finY = 120;finX = 260;
        break;
      }
      case 8:{
        if(player==0){
        rows1[2]++;
        cols1[2]++;
        diag1[0]++;
        }
        else{
        rows2[2]++;
        cols2[2]++;
        diag2[0]++;
        }
        finY = 200;finX = 260;
        break;
      }
    }
    for(int i = 0;i<3;i++){
      if((rows1[i]==3 or cols1[i]==3 or diag1[i]==3) and player==0){
        score1++;
        tft.fillScreen(TFT_BLACK);
        tft.setTextSize(3);
        tft.setCursor(70,30);
        tft.print("player 1 won");
        EEPROM.update(0,1);
        showMenu = true;
        win = true;
      }
      if((rows2[i]==3 or cols2[i]==3 or diag2[i]==3) and player==1){
        score2++;
        tft.fillScreen(TFT_BLACK);
        tft.setTextSize(3);
        tft.setCursor(70,30);
        tft.print("player 0 won");
        EEPROM.update(0,0);
        showMenu = true;
        win = true;
      }
    }
    switch(player){
      case 0:{
        draw0(finX,finY);
        player = !player;
        delay(1000);
        break;
      }
      case 1:{
        drawX(finX, finY);
        player = !player;
        delay(1000);
        break;
      }
      }
    }
  }

void drawX(int x, int y){
  tft.drawLine(x-25,y-25,x+25,y+25,TFT_WHITE);
  tft.drawLine(x-25,y+25,x+25,y-25,TFT_WHITE); 
  }

void draw0(int x, int y){
  tft.drawCircle(x,y,25,TFT_WHITE);
  }

void menu(){
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor (TFT_BLACK, TFT_WHITE);
  tft.setTextSize(4);
  tft.setCursor(100,30);
  tft.print("PLAY");
  tft.setTextColor (TFT_WHITE, TFT_BLACK);
  tft.setTextSize(3);
  tft.setCursor(70,100);
  tft.print("Last winner:");
  tft.setCursor(90,130);
  tft.print("player" + String(EEPROM.read(0)));
  
}

void rst(){
  win = false;
  player = 0;
  for(int i = 0;i<3;i++){
    rows1[i]=0;
    rows2[i]=0;
    cols1[i]=0;
    cols2[i]=0;
    diag1[i]=0;
    diag2[i]=0;    
  }
}



void loop(){
if(showMenu){
  menu();
  showMenu = false;
}
  tp = ts.getPoint(); 
  pinMode(XM, OUTPUT); 
  pinMode(YP, OUTPUT);
  if (tp.z > MINPRESSURE && tp.z < MAXPRESSURE) { 
  ypos = map (tp.x, TS_RT, TS_LEFT, 0, 320);  
  xpos = map (tp.y, TS_TOP, TS_BOT, 0, 240);
  Serial.println(String(xpos)+" "+String(ypos));
  }
  if(ypos>30 and ypos<70 and xpos>70 and xpos<150 and showMenu==false){
    rst();
    play();
  }
}
