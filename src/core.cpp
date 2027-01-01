#include "core.h"
#include <stdexcept>
namespace cc {
Level makeLevel(int id,int seed){
 if(id<1||id>3)throw std::invalid_argument("Unknown level");
 Level l{id,id==1?4:id==2?5+seed:-1-seed,id==1?30:id==2?23:18,30+15*id,10,seed,
         id==1?"Power Relay":id==2?"Calibration":"Neural Chip"};
 const int blocks[3][3][5]={
  {{7,12,-1,-1,-1},{3,11,-1,-1,-1},{4,6,17,-1,-1}},
  {{2,7,13,-1,-1},{3,8,11,-1,-1},{6,8,12,-1,-1}},
  {{2,7,12,4,-1},{3,7,11,13,-1},{4,6,8,11,-1}}};
 for(int i:blocks[id-1][seed%3])if(i>=0)l.walls|=1<<i;
 if(id==3)l.stock={0,4,5,2},l.limit=11;
 return l;
}
// Clockwise bit order: east, south, west, north.
int neighbor(int i,int d){
 switch(d){case 0:return i%5==4?-1:i+1;case 1:return i>=15?-1:i+5;
 case 2:return i%5==0?-1:i-1;default:return i<5?-1:i-5;}
}
int ports(int p,int r){
 const int pattern[]={0,5,6,7};int m=pattern[p];
 return ((m<<r)|(m>>(4-r)))&15;
}
int State::remaining(const Level&l,int p)const{
 return l.stock[p]-std::count(piece.begin(),piece.end(),p);
}
bool State::available(const Level&l,int i)const{
 return i>0&&i<20&&i!=output&&!l.locked(i)&&!has(i);
}
int State::powered()const{
 int seen=1,q[20]={},n=1;
 for(int k=0;k<n;k++){
  int i=q[k],m=i==source?1:ports(piece[i],rotation[i]);
  for(int d=0;d<4;d++){
   int j=neighbor(i,d);
   if(j<0||!(m&(1<<d))||(seen&(1<<j)))continue;
   if(j==output||(ports(piece[j],rotation[j])&(1<<((d+2)%4)))){
    seen|=1<<j;if(j!=output)q[n++]=j;
   }
  }
 }
 return seen;
}
int State::voltage(const Level&l)const{
 int v=flip()?-4:4;
 for(int j=0;j<4;j++)if(used[j])v+=l.tray[j];
 return v;
}
string State::status(const Level&l)const{
 if(!connected())return "Join the green source to the gold output.";
 if(l.id>=2&&!drain())return "Switch on at least one red drain.";
 if(l.id==3&&!flip())return "Right-click a powered tile to invert.";
 if(voltage(l)!=l.target)return "Adjust the voltage cards to reach the target.";
 return "Exact match";
}
bool State::apply(const Level&l,Action a){
 if(actions>=l.budget)return false;
 int i=a.index,p=a.arg;
 switch(a.type){
 case Place:
  if(!available(l,i)||p<1||p>3||remaining(l,p)<=0)return false;
  path.push_back(i);piece[i]=p;break;
 case Rotate:if(!has(i))return false;rotation[i]=(rotation[i]+1)%(piece[i]==Straight?2:4);break;
 case Move:
  if(!has(i)||!available(l,p))return false;
  std::swap(piece[p],piece[i]);std::swap(rotation[p],rotation[i]);
  if(inverter==i)inverter=p;
  std::replace(path.begin(),path.end(),i,p);break;
 case Remove:
  if(!has(i))return false;
  piece[i]=rotation[i]=0;if(inverter==i)inverter=-1;
  path.erase(std::find(path.begin(),path.end(),i));break;
 case Invert:if(l.id!=3||!has(i))return false;inverter=inverter==i?-1:i;break;
 case Modifier:if(l.id<2||i<0||i>=4)return false;used[i]=!used[i];break;
 default:return false;
 }
 ++actions;return true;
}
bool History::play(const Level&l,Action a){
 State s=board;if(!s.apply(l,a))return false;
 past.push_back(board);board=s;future.clear();return true;
}
bool History::undo(){
 if(past.empty())return false;
 future.push_back(board);board=past.back();past.pop_back();return true;
}
bool History::redo(){
 if(future.empty())return false;
 past.push_back(board);board=future.back();future.pop_back();return true;
}
Record grade(const Level&l,const State&s,int opt,double t){
 int v=s.voltage(l),e=abs(v-l.target);
 bool ok=s.status(l)=="Exact match";
 double ratio=ok&&s.actions>0?std::clamp(double(opt)/s.actions,0.,1.):0;
 double accuracy=s.connected()?std::max(0.,50.-8*e):0;
 double speed=20*std::max(0.,1.-t/(2*l.timePar));
 double score=ok?accuracy+30*ratio+speed:std::min(49.,accuracy);
 return {v,int(s.path.size()),s.actions,e,t,ratio,round(score*100)/100,ok};
}
int winner(int id,const Record&a,const Record&b){
 if(a.valid!=b.valid)return a.valid?1:2;
 if(!a.valid)return 0;
 if(id!=1&&a.score!=b.score)return a.score>b.score?1:2;
 if(a.seconds!=b.seconds)return a.seconds<b.seconds?1:2;
 if(a.tiles!=b.tiles)return a.tiles<b.tiles?1:2;
 return 0;
}
void Replay::load(const Level&l,const SearchResult&r){
 frames={State{}};pos=0;running=false;
 for(auto a:r.steps){
  State s=frames.back();
  if(!s.apply(l,a))throw std::logic_error("Invalid replay action");
  frames.push_back(s);
 }
}
void Replay::seek(int i){
 pos=std::clamp(i,0,int(frames.size())-1);
 if(pos+1==int(frames.size()))running=false;
}
}
