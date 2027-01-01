#include "ui.h"
namespace cc {
static string cell(int i){return string(1,char('A'+i/5))+to_string(i%5+1);}
static string path(const Sample&s){
 string str="IN";for(int i:s.route)str+=" "+cell(i);return str;
}
void UI::audit(Canvas&c){
 c.label(330,40,"ALGORITHM AUDIT    /    "+level.name,19,accent,true);
 c.label(50,127,"Same seed, same legal moves, same minimum cost",32,ink,true);
 for(int i=0;i<2;i++){
  const SearchResult&r=i?bnb:dfs;
  float x=46+605*i;
  unsigned a=i?accent:blue;
  c.box(x,175,582,438,panel,border,18);
  c.label(x+24,213,i?"Branch and Bound":"DFS Backtracking",26,a,true);
  string keys[]={"Nodes visited","Branches cut","Failed leaves","Search time","Minimum cost"};
  string vals[]={to_string(r.visited),to_string(r.pruned),to_string(r.failed),num(r.micros,1)+" us",to_string(r.bestCost)+" moves"};
  for(int k=0;k<5;k++){
   c.label(x+24,258+32*k,keys[k],18,muted);
   c.label(x+321,258+32*k,vals[k],18,ink,true);
  }
  c.line({x+24,422},{x+558,422},border);
  c.label(x+24,451,"TRACE   /   "+to_string(r.visited)+" calls",15,muted,true);
  c.line({x+40,486},{x+40,562},border,3);
  c.dot(x+40,486,7,ink);
  c.line({x+40,486},{x+73,486},border,3);
  c.line({x+40,562},{x+73,562},border,3);
  c.dot(x+73,486,6,red);c.dot(x+73,562,6,accent);
  c.label(x+94,484,string(i?"CUT     ":"FAIL    ")+path(r.rejected),16,red,true);
  auto z=r.rejected;
  c.label(x+94,511,i?"Cost "+to_string(z.cost)+" + required "+to_string(z.bound-z.cost)+" = "+to_string(z.bound)+"   /   cutoff "+to_string(z.ceiling):
    "Rejected leaf    /    cost "+to_string(z.cost)+"    /    sum "+to_string(z.sum)+" V",16,muted);
  c.label(x+94,560,"BEST    "+path(r.best)+" OUT",16,accent,true);
  c.label(x+94,587,to_string(r.best.sum)+" V    /    "+to_string(r.best.cost)+" actions",16,muted);
 }
 c.label(48,642,"Bound = cost so far + minimum remaining wires + required drain and inversion.",18,ink);
 c.label(48,676,"A branch is cut if it cannot beat the best cost or would exceed the move limit.",18,muted);
 c.label(48,710,"The trace shows one rejected branch and the optimal route from each run.",17,muted);
 button(c,Resume,957,661,270,"Return",true);
}
static string outcome(int win){return win?"Player "+to_string(win)+" wins":"Draw";}
void UI::results(Canvas&c){
 if(stage){
  c.label(330,40,"Lv "+to_string(stage)+"   /   "+level.name,19,accent,true);
  c.label(640,149,cleared()?stage==9?"All nine levels complete":"Level complete":"Try again",42,ink,true,true);
  string sub=pairMode?outcome(current.won):"Optimal cost   /   "+to_string(bnb.bestCost)+" moves";
  c.label(640,211,sub,23,accent,true,true);
  for(int i=0;i<(pairMode?2:1);i++){
   float x=pairMode?132+i*526:395;
   const auto&r=i?current.b:current.a;
   c.box(x,259,490,276,panel,border,18);
   c.label(x+30,299,pairMode?"PLAYER "+to_string(i+1):"YOUR CIRCUIT",19,i?gold:accent,true);
   string keys[]={"Output","Moves / wires","Time","Optimality","Efficiency"};
   string vals[]={to_string(r.voltage)+" V   /   "+(r.valid?"Exact":"Unsolved"),to_string(r.cost)+" / "+to_string(r.tiles),num(r.seconds)+" s",num(100*r.ratio,1)+"%",num(r.score)+" / 100"};
   for(int k=0;k<5;k++){
    c.label(x+30,343+k*39,keys[k],18,muted);
    c.label(x+255,343+k*39,vals[k],19,ink,true);
   }
  }
  c.label(640,574,saveFailed?"Could not save progress. Check folder permissions.":to_string(completed)+" of 9 levels complete",19,saveFailed?red:accent,true,true);
  button(c,Stats,85,640,170,"DAA audit");button(c,Demo,270,640,200,"Optimal replay");
  button(c,Choose,485,640,190,"Select level");
  button(c,RetryStage,690,640,166,"Replay level");
  bool advance=cleared()&&stage<9;
  button(c,advance?AdvanceStage:cleared()?Choose:RetryStage,871,633,321,advance?"Next level   >":cleared()?"Level map":"Try again",true,true,62);
  return;
 }
 c.label(330,40,level.name+"    /    ROUND "+to_string(rounds.size()),19,accent,true);
 c.label(52,135,(done()?"Match complete    /    "+outcome(wins[0]==wins[1]?0:wins[0]>wins[1]?1:2):"Round complete    /    "+outcome(current.won)),35,ink,true);
 c.label(950,135,"P1   "+to_string(wins[0])+"     :     "+to_string(wins[1])+"   P2",26,accent,true);
 string keys[]={"Circuit","Voltage / error","Relays placed","Moves / total cost","Elapsed","Optimality ratio","Efficiency"};
 c.box(52,196,765,408,panel,border,15);
 c.label(80,231,"ROUND REPORT",17,muted,true);
 for(int k=0;k<7;k++)c.label(80,286+44*k,keys[k],19,muted);
 for(int i=0;i<2;i++){
  const auto&r=i?current.b:current.a;float x=363+i*224;
  c.label(x,231,"PLAYER "+to_string(i+1),18,i?gold:accent,true);
  string v[]={r.valid?"Exact":"Unsolved",to_string(r.voltage)+" V  /  "+to_string(r.error)+" V",to_string(r.tiles),
  to_string(r.cost),num(r.seconds)+" s",num(100*r.ratio,1)+"%",num(r.score)+" / 100"};
  for(int k=0;k<7;k++)c.label(x,286+44*k,v[k],19,k==6?accent:ink,true);
 }
 c.label(860,220,"MATCH HISTORY",18,muted,true);
 for(size_t j=0;j<rounds.size();j++)c.label(860,263+41*j,"0"+to_string(j+1)+"     "+outcome(rounds[j].won),21,ink,true);
 c.label(860,408,"SCORING",17,muted,true);
 c.label(860,449,"50 accuracy + 30 ratio + 20 speed",18,ink);
 c.label(860,486,"Ratio = optimal cost / moves",18,ink);
 c.label(860,523,"Optimal cost    "+to_string(bnb.bestCost),18,accent,true);
 c.label(860,566,level.id==1?"Fastest exact circuit wins.":"Highest valid efficiency wins.",18,gold,true);
 if(notice.find("CSV")==0)c.label(52,626,notice,16,red);
 button(c,Stats,52,657,200,"DAA audit");button(c,Demo,266,657,228,"Optimal replay");
 if(done())button(c,First+level.id-1,510,657,207,"Rematch");
 button(c,done()?Duel:Next,860,650,365,done()?"Local Duel":"Next round",true,true,61);
}
}
