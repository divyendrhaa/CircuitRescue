#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <string>
#include <vector>
namespace cc {
using std::vector;
using std::string;
constexpr int source=0,output=14;
enum Piece {Empty,Straight,Elbow,Tee};
struct Level {
 int id,target,budget,timePar,limit,seed;
 string name;
 std::array<int,4> stock{0,4,4,2};
 std::array<int,4> tray{5,-2,3,-1};
 int walls=0;
 bool locked(int i)const{return walls&(1<<i);}
};
Level makeLevel(int id,int seed=0);
int neighbor(int i,int direction);
int ports(int piece,int rotation);
enum Kind {Place,Rotate,Invert,Modifier,Move,Remove};
struct Action {Kind type;int index;int arg=Straight;};
struct State {
 vector<int> path;
 std::array<int,20> piece{},rotation{};
 std::array<bool,4> used{};
 int actions=0,inverter=-1;
 bool has(int i)const{return i>=0&&i<20&&piece[i]!=Empty;}
 int remaining(const Level&,int)const;
 int powered()const;
 bool connected()const{return powered()&(1<<output);}
 bool available(const Level&,int)const;
 int voltage(const Level&)const;
 bool drain()const{return used[1]||used[3];}
 bool flip()const{return inverter>=0&&(powered()&(1<<inverter));}
 string status(const Level&)const;
 bool apply(const Level&,Action);
};
struct History {
 State board;
 vector<State> past,future;
 bool play(const Level&,Action);
 bool undo();
 bool redo();
};
struct Record {
 int voltage,tiles,cost,error;
 double seconds,ratio,score;
 bool valid;
};
Record grade(const Level&,const State&,int optimal,double seconds);
int winner(int id,const Record&,const Record&);
struct Sample {vector<int> route;int sum=0,cost=0,bound=0,ceiling=0;};
struct SearchResult {
 long long visited=0,pruned=0,failed=0;
 int bestCost=0;
 double micros=0;
 vector<Action> steps;
 Sample rejected,best;
 bool found()const{return bestCost>0;}
};
SearchResult solve(const Level&,bool bounded);
struct Replay {
 vector<State> frames;
 int pos=0;
 bool running=false;
 void load(const Level&,const SearchResult&);
 void seek(int);
};
}
