#pragma once
#include "match.h"
#include <fstream>
namespace cc {
inline void loadProgress(Game&g){
 std::ifstream file("CircuitClash-progress.txt");
 int n=0;
 if(file>>n&&n>=0&&n<=9)g.completed=n;
}
inline bool saveProgress(const Game&g){
 std::ofstream file("CircuitClash-progress.txt");
 file<<g.completed<<std::endl;
 return bool(file);
}
inline bool saveRound(const Game&g){
 std::ofstream f("CircuitClash-history.csv",std::ios::app);
 if(!f)return false;
 f.seekp(0,std::ios::end);
 if(f.tellp()==0)f<<"level,round,target,p1_volts,p1_cost,p1_tiles,p1_seconds,p1_efficiency,p1_valid,p2_volts,p2_cost,p2_tiles,p2_seconds,p2_efficiency,p2_valid,round_winner,p1_wins,p2_wins,optimal,dfs_nodes,bnb_nodes,bnb_pruned\n";
 f<<g.level.id<<','<<g.rounds.size()<<','<<g.level.target;
 for(const Record&r:{g.current.a,g.current.b})
  f<<','<<r.voltage<<','<<r.cost<<','<<r.tiles<<','<<r.seconds<<','<<r.score<<','<<r.valid;
 f<<','<<g.current.won<<','<<g.wins[0]<<','<<g.wins[1]<<','<<g.bnb.bestCost<<','<<g.dfs.visited<<','<<g.bnb.visited<<','<<g.bnb.pruned<<std::endl;
 return bool(f);
}
}
