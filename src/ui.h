#pragma once
#include "draw.h"
#include "match.h"
namespace cc {
constexpr unsigned bg=0x061021,panel=0x0c1d32,border=0x224460,ink=0xeffaff,muted=0x9fbad2,
 mint=0x51ffd1,blue=0x61caff,gold=0xffcc65,red=0xff728b,violet=0xb5a0ff;
enum Command {None,Start,Choose,Guide,Review,Quit,Menu,First,Second,Third,Go,Send,Cancel,
 Undo,Redo,Reset,Stats,Demo,Resume,Next,Restart,Prev,Forward,Toggle,Abandon,Theme,Info,TryWire,
 Duel,Solo,Pair,RetryStage,AdvanceStage,StageBtn=60,Tray=90,Deck=100,Cell=200};
struct Hit {int id;float x,y,w,h;bool hex=false;
 bool contains(float a,float b)const{
  if(!hex)return a>=x&&a<=x+w&&b>=y&&b<=y+h;
  a=std::abs(a-x);b=std::abs(b-y);
  return a<=w&&b<=w&&a+b<=1.42f*w;
 }
};
struct UI:Game {
 vector<Hit> hits;
 int hover=0;
 int selected=Straight,held=0;
 Pt mouse{},origin{};bool dragging=false;
 void pointer(int event,Pt p,double t);
 bool purple=false,quit=false;
 unsigned accent=mint;
 float motion=0;
 double now=0,rotateAt=-1,demoStart=0;int rotating=-1;
 int pick(float x,float y)const{
  for(auto &h:hits)if(h.contains(x,y))return h.id;
  return None;
 }
 void click(int id,bool right,double t);
 void render(Canvas&,double t);
 void button(Canvas&,int,float,float,float,string,bool primary=false,bool active=true,float h=48);
 void background(Canvas&);
 void home(Canvas&);
 void showcase(Canvas&);
 void board(Canvas&,const State&);
 void gameplay(Canvas&);
 void audit(Canvas&);
 void results(Canvas&);
 void levels(Canvas&);
 void campaign(Canvas&);
 void instructions(Canvas&);
 void interlude(Canvas&);
};
}
