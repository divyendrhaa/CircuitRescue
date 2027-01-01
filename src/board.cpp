#include "ui.h"
namespace cc {
namespace {
constexpr unsigned live=0x9cff74,ice=0x72e9ef,dim=0x255465,steel=0x4a899a;
constexpr float dx[]={1,0,-1,0},dy[]={0,1,0,-1};
Pt center(int i){return {400.f+120*(i%5),222.f+120*(i/5)};}
void oct(Canvas&c,float x,float y,float r,unsigned fill,unsigned edge,float w=1){
 vector<Pt> a;
 for(int j=0;j<8;j++)a.push_back(polar(x,y,r*1.08239f,PI*(.125f+.25f*j)));
 c.poly(a,fill,edge,w);
}
void bracket(Canvas&c,float x,float y,float w,float h,unsigned color){
 for(int i:{-1,1})for(int j:{-1,1}){
  Pt p{x+(i>0?w:0),y+(j>0?h:0)};
  c.line(p,{p.x-12*i,p.y},color,2);c.line(p,{p.x,p.y-12*j},color,2);
 }
}
void socket(Canvas&c,float x,float y,int mask,float r,unsigned edge,bool on,float phase,int incoming=-1){
 oct(c,x,y,r,on?0x17423e:0x0e3040,edge,1.6f);
 oct(c,x,y,r*.90f,on?0x0a3032:0x092335,dim);
 for(int d=0;d<4;d++){
  auto pt=[&](float a,float b=0.f){return Pt{x+r*(dx[d]*a-dy[d]*b),y+r*(dy[d]*a+dx[d]*b)};};
  for(float side:{-1.f,1.f}){
   c.line(pt(.81f,.32f*side),pt(.6f,.32f*side),steel,1);
   c.line(pt(.6f,.32f*side),pt(.42f,.50f*side),steel,1);
   Pt q=pt(.42f,.50f*side);c.dot(q.x,q.y,r*.035f,edge);
  }
  if(!(mask&(1<<d))){
   c.line(pt(.72f),pt(.88f),steel,2);continue;
  }
  c.line({x,y},pt(1.08f),edge,.38f*r);
  c.line({x,y},pt(1.08f),0x051c2a,.32f*r);
  if(on)c.line({x,y},pt(1.08f),0x32835f,.19f*r);
  c.line({x,y},pt(1.08f),on?live:edge,.075f*r);
  c.line(pt(.88f,-.14f),pt(.88f,.14f),on?live:edge,2);
  if(on){
   float f=std::fmod(phase,1.f);
   Pt q=pt(d==incoming?1-f:f);
   c.dot(q.x,q.y,3.1,ink);
  }
 }
 c.dot(x,y,r*.31f,edge);c.dot(x,y,r*.275f,0x061c2a);
 c.dot(x,y,r*.17f,on?live:edge);c.dot(x,y,r*.085f,on?ink:0x092335);
}
void terminal(Canvas&c,float x,float y,bool start,bool on,int mask,float phase){
 unsigned a=start?live:gold;
 oct(c,x,y,56,start?0x174734:0x413522,a,2);
 oct(c,x,y,49,0x071e29,a);
 for(int d=0;d<4;d++)if(mask&(1<<d)){
  Pt b{x+61*dx[d],y+61*dy[d]};
  c.line({x,y},b,0x265858,14);
  c.line({x,y},b,on?live:a,4);
  if(on){
   float v=std::fmod(phase,1.f);
   float t=29+30*(start?v:1-v);
   c.dot(x+dx[d]*t,y+dy[d]*t,3.4,ink);
  }
 }
 for(int i:{-1,1})for(int j:{-1,1}){
  c.line({x+31*i,y+51*j},{x+51*i,y+31*j},ink,3);
  c.dot(x+41*i,y+41*j,4,a);
 }
 c.box(x-28,y-28,56,56,0x102a30,a,6);
 if(start)c.poly({{x+4,y-20},{x-14,y+3},{x-2,y+3},{x-5,y+20},{x+14,y-4},{x+2,y-4}},a,0,0);
 else c.label(x,y,"OUT",19,on?live:a,true,true);
}
const string names[]={"","Straight","Elbow","T-junction"};
}
void UI::showcase(Canvas&c){
 float t=float(std::fmod(now-demoStart,6.));
 bool linked=t>=3;
 float phase=motion*1.6f;
 for(int i=0;i<5;i++){
  float y=184+i*92;
  for(int side:{-1,1}){
   float x=928+side*236;
   c.line({x,y},{x+side*31,y},dim,2);
   c.line({x+side*31,y},{x+side*53,y+22},dim,2);
   c.dot(x+side*53,y+22,4,side==1?gold:accent);
  }
 }
 c.box(635,146,584,467,0x052030,dim,29);
 bracket(c,653,164,548,431,steel);
 c.label(928,196,"LIVE CIRCUIT    /    04 V",17,ice,true,true);
 for(int j=0;j<3;j++)for(int i=0;i<4;i++){
  float x=748+i*120,y=266+j*120;
  oct(c,x,y,55,0x082a37,dim);
  c.dot(x,y,3,dim);
 }
 terminal(c,748,266,true,true,1,phase);
 socket(c,868,266,6,56,live,true,phase,2);
 socket(c,868,386,9,56,live,true,phase,3);
 float anim=std::min(1.f,std::fmod(t,3.f)*5);
 c.turn(988,386,-90*(1-anim)*(1-anim));
 socket(c,988,386,linked?5:10,56,linked?live:ice,linked,phase,2);
 c.restore();
 bracket(c,933,331,110,110,hover==TryWire?ink:accent);
 hits.push_back({TryWire,988,386,57,0,true});
 socket(c,1108,386,6,56,linked?live:steel,linked,phase,2);
 terminal(c,1108,506,false,linked,8,phase);
 c.label(928,646,linked?"POWER ONLINE":"Click the highlighted wire to rotate",21,linked?live:ink,true,true);
}
void UI::board(Canvas&c,const State&s){
 int powered=s.powered();
 // Follow the actual port graph to orient the moving light pulses.
 int parent[20]={},q[20]={},n=1,seen=1,ends=0;
 for(int k=0;k<n;k++){
  int i=q[k],m=i?ports(s.piece[i],s.rotation[i]):1;
  for(int d=0;d<4;d++){
   int j=neighbor(i,d),rev=(d+2)%4;
   if(j<0||!(m&(1<<d)))continue;
   if(j==output){ends|=1<<rev;continue;}
   if(!(seen&(1<<j))&&(ports(s.piece[j],s.rotation[j])&(1<<rev))){
    seen|=1<<j;parent[j]=rev;q[n++]=j;
   }
  }
 }
 for(int i=0;i<20;i++){
  auto [x,y]=center(i);
  bool hot=hover==Cell+i,on=powered&(1<<i);
  if(i==source||i==output){
   terminal(c,x,y,i==source,on,i==source?1:ends,motion*1.6f);continue;
  }
  if(level.locked(i)){
   oct(c,x,y,57,0x0e2632,0x244353);
   for(int j=-2;j<=2;j++)c.line({x-24+9*j,y+24+9*j},{x+24+9*j,y-24+9*j},0x203946,4);
   c.dot(x,y-7,11,steel);c.dot(x,y-7,7,0x0e2632);c.box(x-15,y-4,30,22,steel,0,3);
   c.dot(x,y+6,3,bg);continue;
  }
  if(page==Play)hits.push_back({Cell+i,x,y,58,0,true});
  if(s.has(i)){
   bool turn=rotating==i&&now-rotateAt<.16;
   if(turn){float a=1-float(now-rotateAt)/.16f;c.turn(x,y,-90*a*a);}
   socket(c,x,y,ports(s.piece[i],s.rotation[i]),56,hot?ink:on?live:steel,on,motion*1.6f,parent[i]);
   if(turn)c.restore();
   if(s.inverter==i){c.dot(x,y,15,red);c.label(x,y-1,"-",25,bg,true,true);}
   if(hot)bracket(c,x-54,y-54,108,108,ice);
  }else{
   bool feed=false;
   for(int d=0;d<4;d++){
    int j=neighbor(i,d);
    if(j>=0&&j!=output&&(powered&(1<<j))&&((j==0?1:ports(s.piece[j],s.rotation[j]))&(1<<((d+2)%4))))feed=true;
   }
   oct(c,x,y,57,hot?0x174754:feed?0x103b41:0x092735,hot?ink:feed?accent:dim,feed||hot?2:1);
   if(hot&&!dragging&&s.remaining(level,selected)>0)
    socket(c,x,y,ports(selected,0),46,accent,false,0);
   else{
    c.line({x-6,y},{x+6,y},feed?accent:dim,2);c.line({x,y-6},{x,y+6},feed?accent:dim,2);
    if(feed)bracket(c,x-47,y-47,94,94,accent);
   }
  }
 }
}
void UI::gameplay(Canvas&c){
 bool demo=page==Watch;
 const auto&s=demo?replay.frames[replay.pos]:h.board;
 string status=s.status(level);bool exact=status=="Exact match";
 int actual=s.voltage(level),error=actual-level.target;
 unsigned tone=error?gold:live;
 c.label(323,40,(stage?"Lv "+to_string(stage):"0"+to_string(level.id))+"   /   "+level.name,21,ink,true);
 c.label(632,40,demo?"REFERENCE PATH":stage?(pairMode?"PLAYER "+to_string(player):"SOLO"):"PLAYER "+to_string(player)+"     /     ROUND 0"+to_string(rounds.size()+1),17,accent,true);
 c.box(0,81,1280,679,0x031923);
 for(int i=0;i<18;i++){
  float x=284+i*42;
  c.line({x,153},{x,651},0x082332);
 }
 for(int side:{-1,1})for(int k=0;k<4;k++){
  float x=640+side*301,y=222+120*k;
  for(int j=-1;j<=1;j++){
   float v=y+12*j;
   c.line({x,v},{x+side*14,v},dim);
   c.line({x+side*14,v},{x+side*34,v+20*j},dim);
   c.dot(x+side*34,v+20*j,2.6,steel);
  }
 }
 c.box(278,94,724,57,0x092937,dim,7);bracket(c,278,94,724,57,steel);
 c.label(297,122,"ACTUAL",15,muted,true);c.label(419,121,to_string(actual)+" V",27,tone,true,true);
 c.label(858,121,to_string(level.target)+" V",27,ink,true,true);c.label(910,122,"TARGET",15,muted,true);
 for(int i=-7;i<=7;i++){
  bool lit=i==0||(i*error>0&&abs(i)<=abs(error));
  c.box(634+i*16,107,11,19,lit?tone:dim);
 }
 c.label(640,138,error?"ADJUST  "+to_string(-error)+" V":"VOLTAGE MATCHED",13,tone,true,true);
 c.label(136,125,"WIRE TRAY",18,ice,true,true);
 for(int p=1;p<=3;p++){
  float y=160+(p-1)*127;
  int id=Tray+p-1,left=s.remaining(level,p);bool active=!demo&&selected==p;
  unsigned col=active?accent:hover==id?ink:steel;
  c.box(24,y,224,115,active?0x0d3842:0x082531,col,12);
  if(active)bracket(c,24,y,224,115,accent);
  socket(c,80,y+57,ports(p,0),38,col,false,0);
  c.label(136,y+40,names[p],17,ink,true);
  c.label(136,y+74,to_string(left)+" left",17,left?col:red,true);
  if(!demo)hits.push_back({id,24,y,224,115});
 }
 c.label(32,565,"Drag to place",18,ink,true);
 c.label(32,593,"Click to rotate",17,muted);
 c.label(32,620,"Drag back to remove",17,muted);
 board(c,s);
 c.label(1141,125,level.id==1?"POWER RELAY":"VOLTAGE CARDS",17,ice,true,true);
 if(level.id==1){
  c.box(1030,160,226,238,0x082531,dim,12);
  c.label(1143,191,"SIGNAL",15,muted,true,true);
  for(int i=0;i<32;i++){
   auto y=[&](int j){return 242.f+24*std::sin(.36f*j+motion*3)*std::cos(.14f*j);};
   c.line({1051.f+i*5.7f,y(i)},{1051.f+(i+1)*5.7f,y(i+1)},s.connected()?live:ice,2);
  }
  c.label(1143,296,s.connected()?"CONNECTED":"OPEN CIRCUIT",18,s.connected()?live:gold,true,true);
  c.label(1143,337,"Link the green bolt",16,ink,false,true);
  c.label(1143,362,"to the gold output.",16,ink,false,true);
 }else{
  for(int i=0;i<4;i++){
   float x=1030+i%2*117,y=160+i/2*80;
   unsigned a=i%2?red:ice;
   c.box(x,y,108,69,s.used[i]?a:panel,hover==Deck+i?ink:a,9);
   c.label(x+54,y+25,(i%2?"":"+")+to_string(level.tray[i])+" V",22,s.used[i]?bg:a,true,true);
   c.label(x+54,y+51,s.used[i]?"ACTIVE":i%2?"DRAIN":"BOOST",12,s.used[i]?bg:ink,true,true);
   if(!demo)hits.push_back({Deck+i,x,y,108,69});
  }
  c.label(1034,340,s.drain()?"Drain active":"Use one red drain",17,s.drain()?live:red,true);
  c.label(1034,374,level.id==3?(s.flip()?"Inverter active":"Right-click to invert"):"Click cards to tune",17,ink);
 }
 c.line({1030,419},{1256,419},dim);
 c.label(1033,451,demo?"REPLAY":"TIME",15,muted,true);
 c.label(1163,450,demo?to_string(replay.pos)+" / "+to_string(bnb.bestCost):num(elapsed(now),1)+" s",20,ink,true);
 c.label(1033,497,"MOVES",15,muted,true);c.label(1163,497,to_string(s.actions)+" / "+to_string(level.budget),20,ink,true);
 if(stage){
  c.label(1033,546,"PROGRESS",15,muted,true);
  c.label(1033,589,to_string(completed)+" / 9 complete",21,accent,true);
 }else{
 c.label(1033,546,"ROUND WINS",15,muted,true);c.label(1033,589,"P1    "+to_string(wins[0])+"      :      "+to_string(wins[1])+"    P2",22,accent,true);
 }
 string message=demo?"Optimal route   /   Your turn stays unchanged":exact?"Power restored! Submit your circuit.":status;
 if(!demo&&!notice.empty())message=notice;
 if(!demo&&!exact&&s.actions>=level.budget)message="Move limit reached. Undo or reset.";
 c.label(640,669,message,18,exact?live:ink,true,true);
 if(!demo){
  button(c,Undo,24,693,107,"Undo",false,!h.past.empty());button(c,Redo,141,693,107,"Redo",false,!h.future.empty());
  button(c,Reset,307,693,155,"Reset");button(c,Stats,478,693,155,"DAA audit");button(c,Demo,649,693,218,"Optimal replay");
  button(c,Send,1030,688,226,stage&&!pairMode?"Finish level":"Submit circuit   >",true,!stage||pairMode||exact,56);
 }else{
  button(c,Restart,40,693,165,"Restart");button(c,Prev,217,693,164,"Previous",false,replay.pos>0);
  button(c,Toggle,393,693,243,replay.running?"Pause":"Play",true);
  button(c,Forward,648,693,175,"Next step",false,replay.pos<bnb.bestCost);button(c,Resume,948,693,304,"Return");
 }
 if(dragging){
  int m=held>=Cell?ports(s.piece[held-Cell],s.rotation[held-Cell]):ports(selected,0);
  bool valid=hover>=Cell&&s.available(level,hover-Cell);
  Pt p=valid?center(hover-Cell):mouse;
  socket(c,p.x,p.y,m,valid?54:42,valid?live:ice,false,0);
 }
}
}
