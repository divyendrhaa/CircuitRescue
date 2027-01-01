#pragma once
#include "core.h"
namespace cc {
enum Screen {Home,Campaign,Levels,Help,Plan,Ready,Play,Audit,Watch,Results,Leave,Confirm};
struct Round {
 Record a{},b{};
 int won=0;
};
struct Game {
 Screen page=Home,back=Home;
 Level level=makeLevel(1);
 History h;
 SearchResult dfs,bnb;
 Replay replay;
 int player=1,wins[2]{};
 Round current;
 vector<Round> rounds;
 double start=0,tick=0;
 string notice;
 // Stage zero is the independent best-of-three mode.
 int stage=0,completed=0;
 bool pairMode=false,saveFailed=false;
 bool cleared()const{return current.a.valid||current.b.valid;}
 static Level puzzle(int n){
  constexpr int seeds[]={0,1,2,2,1,0,2,0,1};
  return makeLevel(1+(n-1)/3,seeds[n-1]);
 }
 void startStage(int n){
  if(n<1||n>9||n>completed+1)return;
  stage=n;wins[0]=wins[1]=0;rounds.clear();prepare(1+(n-1)/3);
 }
 void finishStage(){
  if(cleared())completed=std::max(completed,stage);
  page=Results;
 }
 bool done()const{return wins[0]==2||wins[1]==2||rounds.size()==3;}
 void prepare(int id){
  level=stage?puzzle(stage):makeLevel(id,int(rounds.size()));
  dfs=solve(level,false);bnb=solve(level,true);
  if(!bnb.found()||dfs.bestCost!=bnb.bestCost){
   notice="Solver check failed. Choose another level.";page=stage?Campaign:Levels;return;
  }
  current={};player=1;h={};notice.clear();page=Ready;
 }
 void startMatch(int id){stage=0;wins[0]=wins[1]=0;rounds.clear();prepare(id);}
 void begin(double now){
  if(page!=Ready)return;
  start=now;page=Play;h={};notice.clear();
 }
 double elapsed(double now)const{return std::round((now-start)*100)/100;}
 void submit(double now){
  if(page!=Play&&page!=Confirm)return;
  Record r=grade(level,h.board,bnb.bestCost,elapsed(now));
  notice.clear();if(!r.valid&&page!=Confirm){page=Confirm;return;}
  if(stage&&!pairMode){
   if(!r.valid){page=Play;notice=h.board.status(level);return;}
   current.a=r;finishStage();return;
  }
  if(player==1){
   current.a=r;player=2;h={};page=Ready;return;
  }
  current.b=r;current.won=winner(level.id,current.a,current.b);
  if(stage){finishStage();return;}
  if(current.won)++wins[current.won-1];
  rounds.push_back(current);page=Results;
 }
 void view(Screen s,double now){
  back=page;page=s;
  if(s==Watch){replay.load(level,bnb);tick=now;}
 }
 void update(double now){
  if(page==Watch&&replay.running&&now-tick>=.85){
   replay.seek(replay.pos+1);tick=now;
  }
 }
};
}
