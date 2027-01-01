#include "../src/ui.h"
#include "../src/history.h"
#include <cassert>
using namespace cc;
int main(){
 for(auto size:vector<Pt>{{800,520},{1366,768},{1920,1080},{2560,1600},{1024,768}}){
  Viewport v;v.fit(size.x,size.y);assert(v.ox>=-.01f&&v.oy>=-.01f);
  Pt p=v.logical(294*v.scale+v.ox,244*v.scale+v.oy);assert(std::abs(p.x-294)<.01f&&std::abs(p.y-244)<.01f);
 }
 UI u;
 auto draw=[&](string name,double t=1.){Canvas c(name+".svg");u.render(c,t);};
 auto press=[&](float x,float y,double t=1.){
  assert(u.pick(x,y));u.pointer(1,{x,y},t);u.pointer(2,{x,y},t);
 };
 auto drag=[&](Pt p,Pt q){
  u.pointer(1,p,12);u.pointer(0,q,12);assert(u.dragging);u.pointer(2,q,12);
 };
 draw("home");press(400,500);assert(u.page==Campaign);
 draw("map");assert(u.pick(750,290)==None);
 press(422,289);assert(u.stage==1&&u.page==Ready);
 for(int n=1;n<=9;n++){
  assert(u.stage==n&&u.page==Ready&&u.bnb.found());
  draw("soloReady");press(550,580,2);draw("solo");
  assert(u.pick(1100,709)==None&&u.page==Play);
  for(auto a:u.bnb.steps)assert(u.h.play(u.level,a));
  draw("soloExact",8);press(1110,710,9);assert(u.page==Results&&u.completed==n);
  assert(saveProgress(u));UI other;loadProgress(other);assert(other.completed==n);
  draw("soloReport",10);
  if(n==4){u.click(Choose,false,10);draw("progress");u.click(StageBtn+3,false,10);u.begin(11);
   for(auto a:u.bnb.steps)assert(u.h.play(u.level,a));
   u.submit(19);draw("report4",20);}
  press(999,661,22);
 }
 assert(u.page==Campaign);
 draw("cleared");press(1135,131);draw("paired");press(433,290);
 for(int i=1;i<=2;i++){
  assert(u.player==i&&u.page==Ready);u.begin(10);
  for(auto a:u.bnb.steps)assert(u.h.play(u.level,a));
  u.submit(10+i);
 }
 assert(u.page==Results&&u.current.won==1&&u.completed==9);
 draw("pairedReport");press(999,40);draw("home");press(420,40);assert(u.page==Levels);
 draw("levels");press(951,472);assert(u.page==Ready);
 draw("ready");press(600,580,10);assert(u.page==Play);
 draw("board",11);drag({82,341},{520,222});assert(u.h.board.piece[1]==Elbow);
 draw("placed",13);drag({520,222},{520,342});assert(u.h.board.piece[6]==Elbow);
 draw("move",13);drag({520,342},{80,314});assert(!u.h.board.has(6));
 draw("empty",13);press(81,470);press(520,222);assert(u.h.board.piece[1]==Tee);
 press(520,222);assert(u.h.board.rotation[1]==1);
 u.pointer(3,{520,222},13);assert(u.h.board.flip());
 draw("inv",13);press(542,710,14);assert(u.page==Audit);
 draw("audit",15);press(1050,685,16);assert(u.page==Play);
 draw("return",17);press(750,710,18);
 draw("watch",19);press(550,710,20);draw("replay",21);assert(u.replay.pos==1);
 press(550,710,21);draw("paused",24);assert(u.replay.pos==1);
 press(775,710,25);draw("step",26);assert(u.replay.pos==2);
 press(275,710,27);draw("previous",28);assert(u.replay.pos==1);
 press(100,710,29);draw("restart",30);assert(!u.replay.pos);
 press(1000,710,31);assert(u.page==Play&&u.h.board.actions==6);
 draw("resumed",32);press(370,710,33);assert(u.h.board.actions==0);
 draw("reset",34);press(1080,710,35);assert(u.page==Confirm);
 draw("confirm",36);press(799,578,37);assert(u.page==Ready&&u.player==2);
 draw("handoff",38);press(600,580,80);assert(u.elapsed(82)==2);
 for(auto a:u.bnb.steps)assert(u.h.play(u.level,a));
 draw("solved",90);press(1080,710,91);assert(u.current.won==2);
 assert(saveRound(u));
 draw("results",92);press(1010,685,94);assert(u.page==Ready&&u.level.seed==1);
 u.page=Help;draw("help");u.page=Home;draw("home");press(444,645);assert(u.quit);
 u.startMatch(1);u.begin(1);draw("start",1);
 for(auto a:u.bnb.steps)assert(u.h.play(u.level,a));
 draw("first",7);
}
