// Phase 1 regression suite for Open World Asset Streaming Engine.
// Build as a separate executable with the engine source files (excluding main.cpp).
#include "world.hpp"
#include <array>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>
#include <limits>

namespace {
using namespace WorldConstants;
using Address = std::uintptr_t;
struct Point { int x, y; };
std::size_t checks = 0, transitions = 0, spawns = 0, moves = 0;
void check(bool condition, const char* message) {
    ++checks;
    if (!condition) throw std::runtime_error(message);
}
bool inside(Point p) {return p.x >= 0 && p.x < CHUNKS_PER_AXIS && p.y >= 0 && p.y < CHUNKS_PER_AXIS;}
// Reference model: count chunks from the lower-left and reflect the row index.
Point chunkOf(Point p) {
    return {(p.x + WORLD_SIZE / 2) / CHUNK_SIZE,
            CHUNKS_PER_AXIS - 1 - (p.y + WORLD_SIZE / 2) / CHUNK_SIZE};
}
Point originOf(Point p) {
    return {WORLD_MIN + p.x * CHUNK_SIZE,
            WORLD_MIN + (CHUNKS_PER_AXIS - 1 - p.y) * CHUNK_SIZE + CHUNK_SIZE - 1};
}
bool same(Point a, Point b) {return a.x == b.x && a.y == b.y;}
bool same(ChunkPosition a, Point b) {return a.getX() == b.x && a.getY() == b.y;}
bool same(WorldPosition a, Point b) {return a.getX() == b.x && a.getY() == b.y;}
Point next(Point p, char d) {
    Point q=p;
    switch(d){case 'w':q.y+=PLAYER_SPEED;break;case 's':q.y-=PLAYER_SPEED;break;case 'a':q.x-=PLAYER_SPEED;break;case 'd':q.x+=PLAYER_SPEED;break;default:return p;}
    if(q.x<WORLD_MIN || q.x>=WORLD_MAX || q.y<WORLD_MIN || q.y>=WORLD_MAX) return p;
    return q;
}
void window(const World& world, Point p) {
    Point c=chunkOf(p);
    for(int i=0;i<ACTIVE_REGION_WIDTH;++i) for(int j=0;j<ACTIVE_REGION_WIDTH;++j){
        Point expected{c.x+i-CHUNK_LOAD_RADIUS,c.y+j-CHUNK_LOAD_RADIUS};
        const Chunk* slot=world.getLoadedChunk(i,j);
        check((slot!=nullptr)==inside(expected),"window occupancy mismatch");
        if(slot){
            check(same(slot->getPos(),expected),"window coordinate mismatch");
            check(slot->getID()==expected.y*CHUNKS_PER_AXIS+expected.x,"window chunk ID mismatch");
        }
    }
}
using Snapshot=std::array<std::array<Address,ACTIVE_REGION_WIDTH>,ACTIVE_REGION_WIDTH>;
Snapshot snapshot(const World& w) {
    Snapshot result{};
    for(int i=0;i<ACTIVE_REGION_WIDTH;++i) for(int j=0;j<ACTIVE_REGION_WIDTH;++j)
        if(const auto* ptr=w.getLoadedChunk(i,j)) result[i][j]=reinterpret_cast<Address>(ptr);
    return result;
}
void step(World& world, Point& p, char d) {
    const Point before=chunkOf(p);
    const auto old=snapshot(world);
    p=next(p,d);
    world.move(d);
    ++moves;
    const Point after=chunkOf(p);
    if(!same(before,after)) ++transitions;
    window(world,p);
    // Compare addresses only for chunks that must remain resident. Never dereference
    // an unloaded pointer. This checks retained object identity, not allocation counts.
    for(int i=0;i<ACTIVE_REGION_WIDTH;++i) for(int j=0;j<ACTIVE_REGION_WIDTH;++j){
        const int oldI=i+after.x-before.x, oldJ=j+after.y-before.y;
        if(oldI>=0 && oldI<ACTIVE_REGION_WIDTH && oldJ>=0 && oldJ<ACTIVE_REGION_WIDTH && old[oldI][oldJ]){
            const auto* ptr=world.getLoadedChunk(i,j);
            check(reinterpret_cast<Address>(ptr)==old[oldI][oldJ],"retained object address changed");
        }
    }
}
template<class F> void rejects(F f){bool thrown=false;try{f();}catch(const std::out_of_range&){thrown=true;}check(thrown,"invalid position was not rejected");}
void coordinates(){
    World w(WorldPosition(0,0));
    std::vector<bool> seen(TOTAL_CHUNKS,false);
    for(int x=0;x<CHUNKS_PER_AXIS;++x)for(int y=0;y<CHUNKS_PER_AXIS;++y){
        ChunkPosition cp(x,y); Chunk chunk(cp);
        const auto org=w.Chunk2WorldOrigin(cp); const auto ref=originOf({x,y});
        check(same(org,ref),"chunk origin mismatch");
        check(w.World2Chunk(org)==cp,"round trip mismatch");
        check(same(w.World2Chunk(WorldPosition(ref.x+CHUNK_SIZE-1,ref.y-CHUNK_SIZE+1)),Point{x,y}),"opposite chunk corner mismatch");
        const int id=chunk.getID();
        check(id==y*CHUNKS_PER_AXIS+x,"ID mismatch");
        check(id>=0 && id<TOTAL_CHUNKS && !seen[id],"invalid or duplicate chunk ID");seen[id]=true;
        check(w.borderChunk(chunk)==(x==0||y==0||x==CHUNKS_PER_AXIS-1||y==CHUNKS_PER_AXIS-1),"border detection mismatch");
    }
    for(int v=WORLD_MIN;v<WORLD_MAX;++v){
        check(same(w.World2Chunk(WorldPosition(v,0)),chunkOf({v,0})),"X axis mismatch");
        check(same(w.World2Chunk(WorldPosition(0,v)),chunkOf({0,v})),"Y axis mismatch");
    }
    for(int v:{WORLD_MIN-1,WORLD_MAX,std::numeric_limits<int>::min(),std::numeric_limits<int>::max()}){
        rejects([&]{WorldPosition p(v,0);});rejects([&]{WorldPosition p(0,v);});
    }
    for(int v:{-1,CHUNKS_PER_AXIS,std::numeric_limits<int>::min(),std::numeric_limits<int>::max()}){
        rejects([&]{ChunkPosition p(v,0);});rejects([&]{ChunkPosition p(0,v);});
    }
    check(!w.getLoadedChunk(-1,0)&&!w.getLoadedChunk(0,-1)&&!w.getLoadedChunk(ACTIVE_REGION_WIDTH,0)&&!w.getLoadedChunk(0,ACTIVE_REGION_WIDTH),"invalid slot lookup");
    std::cout<<"Coordinate, ID, border and invalid-input checks passed\n";
}
void playerTests(){
    for(int x:{WORLD_MIN,0,WORLD_MAX-1})for(int y:{WORLD_MIN,0,WORLD_MAX-1})for(char d: {'w','s','a','d','q'}){
        const Point p{x,y};const Point q=next(p,d); Player player{WorldPosition(x,y)};
        check(player.movement(d)==!same(p,q),"Player movement return mismatch");
        check(same(player.getPosition(),q),"Player position mismatch");
    }
    static_assert(!std::is_convertible_v<ChunkPosition,Chunk>);
    static_assert(!std::is_copy_constructible_v<World> || !std::is_copy_assignable_v<World>, "World must not be copyable");
    std::cout<<"Standalone Player checks passed\n";
}
void spawnAndCross(bool quick){
    {World w;window(w,{0,0});++spawns;}
    const int stride=quick? (CHUNKS_PER_AXIS>16?CHUNKS_PER_AXIS/8:1):1;
    for(int x=0;x<CHUNKS_PER_AXIS;++x)for(int y=0;y<CHUNKS_PER_AXIS;++y){
        if(quick && x!=CHUNKS_PER_AXIS-1 && y!=CHUNKS_PER_AXIS-1 && (x%stride!=0||y%stride!=0))continue;
        const Point top=originOf({x,y});
        {World w(WorldPosition(top.x,top.y));window(w,top);++spawns;}
        {Player p(WorldPosition(top.x,top.y));World w(p);window(w,top);++spawns;}
        for(char d:{'w','s','a','d'}){
            Point p=top;
            if(d=='d')p.x+=CHUNK_SIZE-1;
            if(d=='s')p.y-=CHUNK_SIZE-1;
            World w(WorldPosition(p.x,p.y));++spawns;window(w,p);step(w,p,d);
            // Reverse direction, checking restoration or rejected boundary input.
            step(w,p,d=='w'?'s':d=='s'?'w':d=='a'?'d':'a');
        }
    }
    std::cout<<"Spawn and adjacent-crossing checks passed\n";
}
void stress(bool quick){
    Point p{0,0};World w;std::mt19937 rng(2027);
    const char keys[]={'w','s','a','d','q'};
    const int iterations=quick?10000:100000;
    for(int n=0;n<iterations;++n)step(w,p,keys[rng()%5]);
    // Walk the full perimeter and return, with the model preserving the world limits.
    if(!quick){
        p={WORLD_MIN,WORLD_MIN}; World edge(WorldPosition(p.x,p.y));++spawns;
        const int axisMoves=(WORLD_SIZE-1)/PLAYER_SPEED+1;
        for(char d:{'w','d','s','a'})for(int n=0;n<axisMoves;++n)step(edge,p,d);
    }
    // Deliberate repeated crossings near the origin's X and Y boundaries.
    Point b{0,0};World repeat; ++spawns;
    for(int n=0;n<iterations/10;++n){step(repeat,b,'a');step(repeat,b,'d');step(repeat,b,'s');step(repeat,b,'w');}
    std::cout<<"Seeded random, repeated-crossing and applicable perimeter checks passed\n";
}
}
int main(int argc,char** argv){
    try{
        const bool quick=argc>1 && std::string(argv[1])=="--quick";
        coordinates();playerTests();spawnAndCross(quick);stress(quick);
        std::cout<<"PASS: "<<checks<<" assertions; "<<spawns<<" spawn scenarios; "<<moves<<" World::move calls; "<<transitions<<" model chunk transitions\n";
        return EXIT_SUCCESS;
    }catch(const std::exception& e){std::cerr<<"FAIL: "<<e.what()<<" after "<<checks<<" checks\n";return EXIT_FAILURE;}
}
