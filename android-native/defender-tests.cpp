#define main dama_cli_entrypoint
#include "engine.cpp"
#undef main
#include <cassert>
int main(){
 Board start;start.n=10;
 for(int i=0;i<100;i++){int r=i/10,c=i%10;if((r+c)%2)start.a[i]=(r<3?-1:r>=7?1:0);}
 start.bits();
 const auto fixed=Defender::chooseParallel(start,1,4000,1,6,false);
 assert(fixed.result.depth==6);
 for(int n:{2,4}){
  auto parallel=Defender::chooseParallel(start,1,4000,n,6,false);
  assert(parallel.result.depth==6);
  assert(parallel.result.score==fixed.result.score);
  auto legal=moves(start,1);
  assert(any_of(legal.begin(),legal.end(),[&](const Move&m){return TrapMaster::moveKey(m)==TrapMaster::moveKey(parallel.result.best);}));
 }
 for(int n:{1,2,4}){
  auto begin=Clock::now();
  auto r=Defender::chooseParallel(start,1,650,n,64,true);
  auto elapsed=chrono::duration_cast<chrono::milliseconds>(Clock::now()-begin).count();
  assert(r.result.depth>0&&elapsed<950);
  cout<<"Opening "<<n<<" requested, "<<r.workers<<" actual, depth "<<r.result.depth<<", nodes "<<r.result.nodes<<", "<<elapsed<<"ms\n";
 }
 Board forced;forced.n=8;forced.a[42]=1;forced.a[35]=-1;forced.a[21]=-1;forced.bits();
 auto begin=Clock::now();
 auto r=Defender::chooseParallel(forced,1,10000,4,64,true);
 assert(r.workers==1&&r.result.best.caps.size()==2);
 assert(Clock::now()-begin<chrono::milliseconds(100));
 cout<<"PASS forced capture returns immediately, no extra search\n";
 Board clear;clear.n=8;
 for(auto [i,p]:vector<pair<int,int>>{{21,1},{30,2},{37,-1},{40,1},{46,2},{49,-1},{62,-2}})clear.a[i]=p;
 clear.bits();begin=Clock::now();
 auto obvious=Defender::chooseParallel(clear,1,10000,2,64,true);
 assert(obvious.result.depth>=6&&obvious.result.best.from==46&&obvious.result.best.to==56);
 assert(Clock::now()-begin<chrono::milliseconds(1000));
 cout<<"PASS strong stable choice exits in less than one second in the local test\n";
 // A quiet move offering a counter can win; thermal/worker policies may not
 // change the mandatory capture rules or authorize a shorter partial search.
 Board trap;trap.n=8;for(int x:{3,19,23,26,30,49})trap.a[x]=-1;for(int x:{17,60})trap.a[x]=1;trap.a[24]=2;trap.bits();
 for(int n:{1,2,4}){
  auto r=Defender::chooseParallel(trap,1,3000,n,7,true);
  assert(r.result.best.from==17&&r.result.best.to==10);
 }
 cout<<"PASS Defender sacrifice with 1, 2 and 4 workers\n";
}
