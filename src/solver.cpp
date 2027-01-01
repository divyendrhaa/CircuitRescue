#include "core.h"
#include <chrono>
namespace cc {
namespace {
// Every winning network contains a simple conducting path. Removing branches
// and putting the single inverter on that path cannot increase its cost.
struct Search {
 const Level& l;
 bool bounded;
 SearchResult result;
 vector<Action> plan;
 vector<int> path;
 int stock[4]{},sum=4;
 int cost()const{return int(plan.size());}
 Sample sample(int lb)const{return {path,sum,cost(),lb,result.bestCost?result.bestCost:l.budget+1};}
 bool cut(int remaining){
  ++result.visited;
  int lb=cost()+remaining;
  if(cost()>l.budget||(bounded&&(lb>l.budget||(result.found()&&lb>=result.bestCost)))){
   if(!result.pruned||(remaining&&result.found()&&result.rejected.ceiling>l.budget))
    result.rejected=sample(lb);
   ++result.pruned;return true;
  }
  return false;
 }
 void fail(){
  if(!result.failed&&(!bounded||!result.pruned))result.rejected=sample(cost());
  ++result.failed;
 }
 void cards(int j,bool drain){
  if(cut(l.id>1&&!drain))return;
  if(l.id>1&&j<4){
   cards(j+1,drain);
   plan.push_back({Modifier,j});sum+=l.tray[j];
   cards(j+1,drain||l.tray[j]<0);
   sum-=l.tray[j];plan.pop_back();return;
  }
  if(sum!=l.target||(l.id>1&&!drain)){fail();return;}
  if(!result.found()||cost()<result.bestCost){
   result.bestCost=cost();result.steps=plan;result.best=sample(cost());
  }
 }
 void visit(int i,int entry,int seen){
  int dist=abs(i%5-output%5)+abs(i/5-output/5);
  if(cut(dist+(l.id>1)+(l.id==3)))return;
  if(i==output){
   if(l.id==3){plan.push_back({Invert,path.front()});sum=-4;}
   cards(0,false);
   if(l.id==3){plan.pop_back();sum=4;}
   return;
  }
  bool extended=false;
  for(int d=0;d<4;d++){
   int j=neighbor(i,d);
   if(j<0||l.locked(j)||(seen&(1<<j)))continue;
   int need=(1<<entry)|(1<<d);
   for(int p=1;p<=3;p++)if(stock[p]){
    // For these two ports only the cheapest rotation can improve the optimum.
    int r=0;while(r<4&&(ports(p,r)&need)!=need)++r;
    if(r==4)continue;
    extended=true;stock[p]--;path.push_back(i);plan.push_back({Place,i,p});
    for(int k=0;k<r;k++)plan.push_back({Rotate,i});
    visit(j,(d+2)%4,seen|(1<<j));
    plan.resize(plan.size()-r-1);path.pop_back();stock[p]++;
   }
  }
  if(!extended)fail();
 }
};
}
SearchResult solve(const Level&l,bool bounded){
 auto start=std::chrono::steady_clock::now();
 Search s{l,bounded,{},{},{}};
 std::copy(l.stock.begin(),l.stock.end(),s.stock);
 if(!l.locked(1))s.visit(1,2,3);
 s.result.micros=std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-start).count();
 return s.result;
}
}
