#include "ui.h"
namespace cc {
// 0 move, 1 press, 2 release, 3 secondary click, 4 cancel capture.
void UI::pointer(int event,Pt p,double t){
 mouse=p;hover=pick(p.x,p.y);
 if(event==4){held=0;dragging=false;return;}
 if(event==3){if(!held)click(hover,true,t);return;}
 if(event==1){
  origin=p;held=hover;dragging=false;
  if(held>=Tray&&held<Tray+3)selected=held-Tray+1;
  return;
 }
 if(held&&page==Play&&((held>=Tray&&held<Tray+3)||(held>=Cell&&h.board.has(held-Cell)))
    &&std::hypot(p.x-origin.x,p.y-origin.y)>5)dragging=true;
 if(event!=2)return;
 int from=held;held=0;bool drag=dragging;dragging=false;
 if(!drag){if(from==hover)click(from,false,t);return;}
 if(page!=Play)return;
 bool ok=false;
 if(hover>=Cell){
  int dest=hover-Cell;
  ok=from>=Cell?h.play(level,{Move,from-Cell,dest}):h.play(level,{Place,dest,selected});
 }else if(from>=Cell&&p.x<245&&p.y>150&&p.y<625)ok=h.play(level,{Remove,from-Cell});
 notice=ok?"":"Drop on an empty socket, or drag back to the tray.";
}
void UI::click(int id,bool right,double t){
 if(!id||(right&&id<Cell))return;
 if(page==Play&&id>=Tray&&id<Tray+3){selected=id-Tray+1;notice.clear();return;}
 if(id>=Cell&&page==Play){
  int i=id-Cell;
  if(!right&&h.board.has(i)&&h.board.actions<level.budget){rotating=i;rotateAt=t;}
  if(!h.play(level,{right?Invert:h.board.has(i)?Rotate:Place,i,selected}))
   notice=right?"Right-click a relay in Neural Chip.":"No pieces left. Pick another shape or undo.";
  else notice.clear();
  return;
 }
 if(id>=Deck&&id<Deck+4&&page==Play){
  h.play(level,{Modifier,id-Deck});notice.clear();return;
 }
 if(id>=StageBtn&&id<StageBtn+9&&page==Campaign){
  startStage(id-StageBtn+1);hits.clear();hover=None;return;
 }
 switch(id){
 case TryWire:demoStart=t-(std::fmod(t-demoStart,6.)<3?3:0);break;
 case Start:startStage(std::min(9,completed+1));break;
 case Duel:page=Levels;notice.clear();break;
 case Solo:pairMode=false;break;
 case Pair:pairMode=true;break;
 case RetryStage:startStage(stage);break;
 case AdvanceStage:startStage(stage+1);break;
 case Choose:page=Campaign;notice.clear();break;
 case First:case Second:case Third:startMatch(id-First+1);break;
 case Go:selected=Straight;begin(t);break;
 case Menu:page=Home;break;
 case Guide:page=Help;break;
 case Review:page=Plan;break;
 case Quit:quit=true;break;
 case Info:startMatch(1);page=Home;view(Audit,t);break;
 case Theme:purple=!purple;break;
 case Send:submit(t);break;
 case Cancel:page=Play;break;
 case Abandon:page=Leave;break;
 case Undo:h.undo();notice.clear();break;
 case Redo:h.redo();notice.clear();break;
 case Reset:selected=Straight;h={};notice.clear();break;
 case Stats:view(Audit,t);break;
 case Demo:view(Watch,t);break;
 case Resume:page=back;break;
 case Next:prepare(level.id);break;
 case Prev:case Forward:case Restart:
  replay.running=false;replay.seek(id==Restart?0:replay.pos+(id==Prev?-1:1));break;
 case Toggle:
  if(replay.pos+1==int(replay.frames.size()))replay.seek(0);
  replay.running=!replay.running;tick=t;break;
 }
 hover=None;hits.clear();
}
void UI::button(Canvas&c,int id,float x,float y,float w,string s,bool primary,bool active,float height){
 bool hot=active&&id==hover;
 unsigned fill=primary?accent:panel;
 if(hot)fill=primary?ink:0x1b4055;
 c.box(x,y,w,height,active?fill:bg,active?(hot||primary?accent:border):border,9);
 c.label(x+w/2,y+height/2,s,17,active?(primary?bg:hot?accent:ink):0x547087,true,true);
 if(active)hits.push_back({id,x,y,w,height});
}
static void bolt(Canvas&c,float x,float y,float r,unsigned color){
 c.poly({{x+.16f*r,y-r},{x-.66f*r,y+.16f*r},{x-.1f*r,y+.16f*r},
 {x-.24f*r,y+r},{x+.68f*r,y-.18f*r},{x+.08f*r,y-.18f*r}},color,0,0);
}
void UI::background(Canvas&c){
 c.box(0,0,1280,760,bg);
 for(float x=0;x<1280;x+=40)c.line({x,0},{x,760},0x0b1a2d);
 for(float y=0;y<760;y+=40)c.line({0,y},{1280,y},0x0b1a2d);
 for(float x=40;x<1280;x+=120)for(float y=40;y<760;y+=120)c.dot(x,y,1.5,border);
 c.box(0,0,1280,80,0x081528);
 c.line({0,80},{1280,80},border);
 c.hex(56,40,24,0x103447,accent,2,motion*.15f);bolt(c,56,40,14,accent);
 c.label(94,39,"CIRCUIT CLASH",23,ink,true);
 button(c,Theme,1090,19,153,purple?"Teal theme":"Violet theme",false,true,41);
 if(page!=Home){
  int cmd=page==Watch||page==Audit?Resume:page==Play?Abandon:page==Leave||page==Confirm?Cancel:Menu;
  button(c,cmd,944,19,132,cmd==Menu?"Main menu":cmd==Abandon?"Leave":"Back",false,true,41);
 }
}
void UI::home(Canvas&c){
 button(c,Duel,321,18,218,"Local Duel",false,true,44);
 showcase(c);
 c.label(78,168,"9 LEVELS     /     SOLO + LOCAL DUEL",17,accent,true);
 c.label(71,247,"CIRCUIT",98,ink,true);c.label(71,342,"CLASH",106,accent,true);
 c.label(78,429,"Build a path. Match the voltage. Beat your rival.",22,muted);
 button(c,Start,78,485,246,completed==9?"Replay Lv 9":completed?"Continue Lv "+to_string(completed+1):"Start Lv 1",true,true,58);button(c,Choose,338,485,208,"Select level",false,true,58);
 button(c,Duel,78,559,246,"Local Duel");button(c,Guide,338,559,208,"How to play");
 button(c,Info,78,622,173,"DAA audit");button(c,Review,264,622,162,"Review plan");button(c,Quit,439,622,107,"Exit");
}
void UI::campaign(Canvas&c){
 c.label(62,139,"Select Level",43,ink,true);
 c.label(64,194,"Complete a circuit to unlock the next level. Replay any cleared level.",19,muted);
 button(c,Solo,876,119,142,"Solo",!pairMode);
 button(c,Pair,1031,119,184,"Two players",pairMode);
 c.label(882,194,to_string(completed)+" of 9 complete",18,accent,true);
 for(int i=0;i<9;i++)c.box(1040+i*20,187,16,13,i<completed?accent:border);
 string chapters[]={"Power Relay","Calibration","Neural Chip"};
 string skills[]={"Route the power","Balance voltage","Invert polarity"};
 for(int r=0;r<3;r++){
  float y=237+r*144;
  c.label(63,y+44,chapters[r],24,ink,true);
  c.label(63,y+81,skills[r],17,muted);
  c.line({295,y+62},{1204,y+62},border,3);
  for(int j=0;j<3;j++){
   int i=3*r+j,n=i+1;
   auto l=puzzle(n);
   bool open=n<=completed+1,clear=n<=completed,hot=open&&hover==StageBtn+i;
   float x=307+j*307,b=y-(hot?4:0);
   unsigned a=clear?accent:open?gold:muted;
   c.box(x,b,292,124,hot?0x153748:open?panel:0x091527,open?a:border,14);
   c.label(x+18,b+30,"Lv "+to_string(n),25,open?ink:muted,true);
   c.label(x+18,b+65,clear?"CLEARED":open?"PLAY":"LOCKED",15,a,true);
   c.label(x+18,b+97,to_string(l.target)+" V   /   "+to_string(l.budget)+" moves",15,muted);
   for(int k=0;k<20;k++){
    float u=x+180+19*(k%5),v=b+26+19*(k/5);
    c.box(u,v,16,16,k==0?mint:k==output?gold:l.locked(k)?0x486075:0x153145,0,3);
    if(l.locked(k))c.line({u+4,v+12},{u+12,v+4},muted);
   }
   if(open)hits.push_back({StageBtn+i,x,b,292,124});
  }
 }
 c.label(64,699,saveFailed?"Progress could not be saved. Extract to a writable folder.":!notice.empty()?notice:pairMode?"Take turns on the same puzzle. One exact solution unlocks the next level.":"Solo play   /   Submit a valid circuit to finish the level.",18,saveFailed?red:muted);
 button(c,Duel,1015,674,197,"Local Duel");
}
void UI::levels(Canvas&c){
 c.label(60,148,"Local Duel",45,ink,true);
 c.label(60,201,"Choose a circuit. Both players take turns on the same laptop. Best of three.",20,muted);
 string tier[]={"STARTER","INTERMEDIATE","EXPERT"};
 string desc[]={"Connect wires and turn corners.","Balance boosts and red drains.","Invert polarity under a move cap."};
 for(int i=0;i<3;i++){
  float x=54+397*i,y=262-(hover==First+i?8:0);
  unsigned a=i==0?accent:i==1?red:gold;
  auto l=makeLevel(i+1);
  c.box(x,y,376,380,panel,hover==First+i?a:border,23);
  c.label(x+27,y+40,"0"+to_string(i+1)+"    /    "+tier[i],16,a,true);
  for(int j=0;j<3;j++){
   float u=x+119+j*68,v=y+121+(j==1?-14:0);
   c.hex(u,v,38,bg,a,2);
   c.label(u,v,j==1?(i==0?"+1":i==1?"-2":"+/-"):j==0?"IN":"OUT",17,a,true,true);
  }
  c.label(x+26,y+202,l.name,32,ink,true);
  c.label(x+26,y+250,desc[i],18,muted);
  c.label(x+26,y+290,to_string(l.budget)+" moves     /     "+to_string(l.limit)+" pieces",17,muted);
  button(c,First+i,x+26,y+315,324,"Start duel",true);
  hits.push_back({First+i,x,y,376,380});
 }
 c.label(60,695,notice,18,red);
}
void UI::instructions(Canvas&c){
 c.label(75,145,"How to play",44,ink,true);
 string rows[][2]={{"01    Place","Drag a piece from the left tray to a socket, or select a shape and click an empty socket."},
 {"02    Rotate","Click a placed piece to turn it clockwise. Line up the ports to carry green power to OUT."},
 {"03    Move","Drag a tile to another socket or back to the tray. Undo refunds one move."},
 {"04    Calibrate","The source supplies 4 V. From Lv 4, use voltage cards on the right including a red drain."},
 {"05    Invert","Neural Chip requires a right-click on a powered tile. This changes the supply from +4 V to -4 V."},
 {"06    Submit","Connect OUT and match the target. Submit to finish solo or pass the laptop to Player 2."},
 {"07    Win","Power Relay rewards speed. Calibration and Neural Chip reward efficiency. Hints use time."}};
 for(int i=0;i<7;i++){
  float y=224+62*i;c.line({75,y-31},{1205,y-31},border);
  c.label(75,y,rows[i][0],20,accent,true);c.label(270,y,rows[i][1],18,ink);
 }
 button(c,Choose,75,660,280,"Choose level",true);button(c,Review,370,660,240,"Project review plan");
}
void UI::interlude(Canvas&c){
 bool ready=page==Ready,leave=page==Leave;
 if(ready&&stage&&!pairMode){
  c.hex(640,214,82,panel,accent,2,motion*.15f);
  c.label(640,214,"Lv "+to_string(stage),38,accent,true,true);
  c.label(640,354,level.name,44,ink,true,true);
  c.label(640,427,to_string(level.target)+" V target    /    "+to_string(level.budget)+" moves",23,accent,true,true);
  c.label(640,481,level.id==1?"Connect the green source to OUT.":level.id==2?"Use a red drain and match the voltage.":"Right-click a powered wire to invert. Include a red drain.",21,muted,false,true);
  button(c,Go,488,550,304,"Begin level",true,true,60);
  button(c,Choose,488,627,304,"Select level");return;
 }
 c.hex(640,214,82,panel,accent,2,motion*.15f);
 c.label(640,214,ready?"P"+to_string(player):"!",48,accent,true,true);
 c.label(640,345,stage?"Lv "+to_string(stage)+"    /    "+level.name:level.name+"    /    Round "+to_string(rounds.size()+1)+" of 3",23,muted,true,true);
 c.label(640,415,ready?player==1?"Player 1, ready?":"Pass to Player 2":leave?"Leave this match?":"Submit an unfinished circuit?",47,ink,true,true);
 c.label(640,481,ready?player==1?"Your clock starts when you press Begin.":"Player 1 is locked in. Begin when you have the laptop.":leave?"Your current match will be lost.":h.board.status(level)+" This turn cannot win.",21,muted,false,true);
 if(ready)button(c,Go,488,550,304,"Begin turn",true,true,60);
 else {button(c,Cancel,379,550,250,"Keep playing",true);button(c,leave?Menu:Send,651,550,250,leave?"Leave match":"Submit anyway");}
}
void UI::render(Canvas&c,double t){
 now=t;motion=float(fmod(t,40*PI));update(t);hits.clear();accent=purple?0xc7a5ff:mint;
 background(c);
 switch(page){
 case Home:home(c);break;
 case Campaign:campaign(c);break;
 case Levels:levels(c);break;
 case Help:instructions(c);break;
 case Plan:c.plan();break;
 case Play:case Watch:gameplay(c);break;
 case Audit:audit(c);break;
 case Results:results(c);break;
 default:interlude(c);
 }
}
}
