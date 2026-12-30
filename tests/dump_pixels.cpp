#include "raster.hpp"
#include <iostream>
void print(const raster::Pixels& p) {
    std::cout<<"[";
    for(std::size_t i=0;i<p.size();++i){
        if(i)std::cout<<",";
        std::cout<<"["<<p[i].x<<","<<p[i].y<<"]";
    }
    std::cout<<"]";
}
int main() {
    raster::Point a{},b{};
    while(std::cin>>a.x>>a.y>>b.x>>b.y){
        std::cout<<"[";print(raster::dda(a,b));std::cout<<",";print(raster::midpoint(a,b));std::cout<<"]\n";
    }
}
