#include "raster.hpp"
#include <iostream>
#include <set>
#include <string>
#include <array>
using namespace raster;
namespace {
int checks=0;
void check(bool ok,const std::string& message) {
    ++checks; if (!ok) throw std::runtime_error(message);
}
using Algorithm=Pixels(*)(Point,Point);
void invariants(Algorithm line,Point a,Point b) {
    auto p=line(a,b); const int dx=b.x-a.x,dy=b.y-a.y;
    check(!p.empty()&&p.front()==a&&p.back()==b,"endpoints");
    check(p.size()==static_cast<std::size_t>(std::max(std::abs(dx),std::abs(dy))+1),"pixel count");
    std::set<std::pair<int,int>> unique;
    for (std::size_t i=0;i<p.size();++i) {
        unique.emplace(p[i].x,p[i].y);
        check(p[i].x>=std::min(a.x,b.x)&&p[i].x<=std::max(a.x,b.x)&&
              p[i].y>=std::min(a.y,b.y)&&p[i].y<=std::max(a.y,b.y),"bounding box");
        if (i) check(std::max(std::abs(p[i].x-p[i-1].x),std::abs(p[i].y-p[i-1].y))==1,"8-connected and no repeated pixels");
        if (std::abs(dx)>=std::abs(dy) && dx!=0)
            check(2*std::llabs(static_cast<long long>(p[i].y-a.y)*dx-static_cast<long long>(p[i].x-a.x)*dy)<=std::abs(dx),"major-axis error <= half pixel");
        else if (dy!=0)
            check(2*std::llabs(static_cast<long long>(p[i].x-a.x)*dy-static_cast<long long>(p[i].y-a.y)*dx)<=std::abs(dy),"major-axis error <= half pixel");
    }
    check(unique.size()==p.size(),"unique pixels");
    auto back=line(b,a);std::reverse(back.begin(),back.end());check(p==back,"direction symmetry");
}
}
int main(){
    for (Algorithm a : std::array<Algorithm,2>{dda,midpoint}) {
        check(a({0,0},{0,0})==Pixels{{0,0}},"point");
        check(a({-2,3},{2,3})==Pixels({{-2,3},{-1,3},{0,3},{1,3},{2,3}}),"horizontal");
        check(a({2,2},{2,-1})==Pixels({{2,2},{2,1},{2,0},{2,-1}}),"vertical");
        check(a({0,0},{3,3})==Pixels({{0,0},{1,1},{2,2},{3,3}}),"diagonal");
        for(int x=-6;x<=6;++x)for(int y=-6;y<=6;++y)for(int u=-6;u<=6;++u)for(int v=-6;v<=6;++v)invariants(a,{x,y},{u,v});
        invariants(a,{-10000,10000},{10000,-10000});
        bool rejected=false;try{a({10001,0},{0,0});}catch(const std::out_of_range&){rejected=true;}
        check(rejected,"coordinate limit");
    }
    check(dda({0,0},{2,1})==Pixels({{0,0},{1,1},{2,1}}),"DDA tie");
    check(midpoint({0,0},{2,1})==Pixels({{0,0},{1,1},{2,1}}),"midpoint tie");
    check(square_viewport(800,600).x==100&&square_viewport(800,600).size==600,"wide viewport");
    check(square_viewport(500,700).y==100&&square_viewport(500,700).size==500,"tall viewport");
    check(square_viewport(0,0).size==0,"zero viewport");
    std::cout<<checks<<" raster invariants passed\n";
}
