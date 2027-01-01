#include "../src/match.h"
#include <cassert>
#include <iostream>
using namespace cc;
void optimalPlay(Game&g,double t){
 g.begin(t);
 for(auto a:g.bnb.steps)assert(g.h.play(g.level,a));
}
int main(){
 for(int id=1;id<=3;id++)for(int seed=0;seed<3;seed++){
  auto l=makeLevel(id,seed);auto a=solve(l,false),b=solve(l,true);
  std::cout<<id<<" seed "<<seed+1<<" DFS "<<a.visited<<" B&B "<<b.visited<<" cuts "<<b.pruned<<" cost "<<b.bestCost<<" time(us) "<<a.micros<<" / "<<b.micros<<std::endl;
  assert(a.found()&&a.bestCost==b.bestCost&&b.visited<a.visited&&b.pruned>0);
  assert(b.rejected.bound>=b.rejected.ceiling);
  for(const auto* solution:{&a,&b}){
   Replay r;r.load(l,*solution);assert(r.frames.back().status(l)=="Exact match");
   assert(r.frames.back().actions==a.bestCost&&r.frames.size()==1+size_t(a.bestCost));
   r.seek(100);assert(r.pos==b.bestCost);r.seek(-5);assert(!r.pos);
  }
  History h;assert(!h.undo()&&!h.redo());
  assert(!h.play(l,{Place,0})&&!h.play(l,{Place,14})&&!h.play(l,{Rotate,5}));
  for(int i=1;i<20;i++)if(l.locked(i))assert(!h.play(l,{Place,i}));
  assert(h.play(l,{Place,1,Straight}));assert(h.board.powered()&2);
  assert(h.play(l,{Rotate,1})&&!(h.board.powered()&2));
  assert(h.undo()&&(h.board.powered()&2)&&h.redo());
  assert(h.undo()&&h.play(l,{Invert,1})==(id==3));
  if(id==3)assert(h.board.voltage(l)==-4&&!h.redo());
  int before=h.board.voltage(l);
  assert(h.play(l,{Modifier,1})==(id>=2));
  if(id>=2)assert(h.board.voltage(l)==before+l.tray[1]);
  while(h.board.actions<l.budget)assert(h.play(l,{Rotate,1}));
  assert(!h.play(l,{Rotate,1})&&h.undo()&&h.play(l,{Rotate,1}));
  auto invalid=grade(l,{},0,0);assert(!invalid.valid&&!invalid.ratio);
  State s;for(auto act:b.steps)assert(s.apply(l,act));
  auto fast=grade(l,s,b.bestCost,0),slow=grade(l,s,b.bestCost,l.timePar);
  assert(fast.score==100&&slow.score==90&&winner(id,fast,slow)==1&&winner(id,slow,slow)==0);
  assert(winner(id,invalid,slow)==2);
  assert(s.apply(l,{Rotate,s.path.front()}));
  assert(!s.connected()||!grade(l,s,b.bestCost,1).valid||s.piece[1]==Tee);
  l.target=999;assert(!solve(l,true).found()&&!solve(l,false).found());
 }
 for(int id=1;id<=3;id++){
  Game g;g.startMatch(id);
  for(int j=0;j<3;j++){
   optimalPlay(g,2);g.submit(10);assert(g.player==2&&g.page==Ready&&!g.h.board.actions);
   g.submit(12);assert(g.page==Ready&&g.current.a.seconds==8);
   optimalPlay(g,100);g.submit(j==1?105:110);
   assert(g.current.won==(j==1?2:1)&&g.page==Results);
   if(j<2){assert(!g.done());g.prepare(id);}
  }
  assert(g.done()&&g.wins[0]==2&&g.wins[1]==1);
 }
 std::cout<<"PASS"<<std::endl;
}
