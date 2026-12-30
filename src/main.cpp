#include "raster.hpp"
#include <GL/freeglut.h>
#include <fstream>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include <stdexcept>

namespace {
using raster::Point;
enum class Mode { DDA, Midpoint, Compare, House };
Mode mode=Mode::Compare;
Point start{6,10}, finish{55,41};
bool choose_start=true;
int width=720,height=720;
std::string snapshot;
constexpr int cells=64;
void color(float r,float g,float b) { glColor3f(r,g,b); }
void quad(float a,float b,float c,float d) {
    glBegin(GL_QUADS);glVertex2f(a,b);glVertex2f(c,b);glVertex2f(c,d);glVertex2f(a,d);glEnd();
}
void label(float x,float y,std::string_view s) {
    glRasterPos2f(x,y);
    for (unsigned char ch:s) glutBitmapCharacter(GLUT_BITMAP_8_BY_13,ch);
}
void pixel(Point p) {quad(p.x+0.10f,p.y+0.10f,p.x+0.90f,p.y+0.90f);}
void pixels(const raster::Pixels& points) {for(auto p:points)pixel(p);}
void grid() {
    color(0.12f,0.17f,0.22f);quad(0,0,64,64);
    color(0.23f,0.30f,0.37f);glBegin(GL_LINES);
    for(int i=0;i<=64;++i){glVertex2i(i,0);glVertex2i(i,64);glVertex2i(0,i);glVertex2i(64,i);}glEnd();
}
void draw_line_scene() {
    grid();
    const auto dda=raster::dda(start,finish), mid=raster::midpoint(start,finish);
    if(mode!=Mode::Midpoint){color(.18f,.82f,.76f);pixels(dda);}
    if(mode!=Mode::DDA){color(1.f,.64f,.20f);pixels(mid);}
    if(mode==Mode::Compare){
        color(.85f,.90f,.98f);
        for(auto p:dda)if(std::find(mid.begin(),mid.end(),p)!=mid.end())pixel(p);
    }
    color(.98f,.29f,.43f);pixel(start);pixel(finish);
    color(.92f,.95f,1.f);
    label(1,62, mode==Mode::DDA?"DDA":mode==Mode::Midpoint?"MIDPOINT / BRESENHAM":"COMPARE: teal DDA | orange midpoint | pale both");
    label(1,59,"Click endpoints | D / M / C / H | R reset | Esc exit");
    label(1,1,"("+std::to_string(start.x)+","+std::to_string(start.y)+") to ("+std::to_string(finish.x)+","+std::to_string(finish.y)+")");
}
void draw_house(){
    color(.31f,.57f,.76f);quad(0,0,64,64);
    color(.32f,.64f,.39f);quad(0,0,64,15);
    color(.86f,.70f,.48f);quad(19,14,48,37);
    color(.71f,.52f,.35f);quad(10,14,19,37);
    color(.71f,.19f,.23f);
    glBegin(GL_QUADS);glVertex2i(19,37);glVertex2i(48,37);glVertex2i(42,51);glVertex2i(15,51);glEnd();
    color(.56f,.13f,.19f);glBegin(GL_TRIANGLES);glVertex2i(10,37);glVertex2i(19,37);glVertex2i(15,51);glEnd();
    color(.20f,.24f,.31f);quad(29,14,36,29);
    color(.22f,.40f,.53f);quad(22,26,27,33);quad(40,26,45,33);
    color(.89f,.88f,.72f);quad(24,26,25,33);quad(22,29,27,30);quad(42,26,43,33);quad(40,29,45,30);
    color(.95f,.86f,.45f);quad(34.6f,20,35.2f,20.6f);
    color(.97f,.99f,1.f);label(2,61,"2D HOUSE | triangles, quadrilaterals and orthographic projection");
    label(2,58,"D / M / C to return to rasterization | Esc exit");
}
void write_frame(const std::string& path) {
    std::vector<unsigned char> buffer(static_cast<std::size_t>(width)*height*3);
    glReadBuffer(GL_BACK);glPixelStorei(GL_PACK_ALIGNMENT,1);
    glReadPixels(0,0,width,height,GL_RGB,GL_UNSIGNED_BYTE,buffer.data());
    if(glGetError()!=GL_NO_ERROR)throw std::runtime_error("OpenGL framebuffer read failed");
    std::ofstream out(path,std::ios::binary);
    out<<"P6\n"<<width<<' '<<height<<"\n255\n";
    for(int row=height-1;row>=0;--row)out.write(reinterpret_cast<const char*>(buffer.data()+static_cast<std::size_t>(row)*width*3),static_cast<std::streamsize>(width)*3);
    if(!out)throw std::runtime_error("frame save failed");
}
void reshape(int w,int h){
    width=std::max(1,w);height=std::max(1,h);
    auto vp=raster::square_viewport(width,height);glViewport(vp.x,vp.y,vp.size,vp.size);
    glMatrixMode(GL_PROJECTION);glLoadIdentity();glOrtho(0,64,0,64,-1,1);
    glMatrixMode(GL_MODELVIEW);glLoadIdentity();
}
void display(){
    glClearColor(.035f,.055f,.08f,1.f);glClear(GL_COLOR_BUFFER_BIT);glLoadIdentity();
    if(mode==Mode::House)draw_house();else draw_line_scene();
    if(!snapshot.empty()){
        glFinish();
        try{write_frame(snapshot);}catch(const std::exception& e){std::cerr<<e.what()<<'\n';std::exit(2);}
        glutLeaveMainLoop();
    }
    glutSwapBuffers();
}
void key(unsigned char k,int,int){
    switch(k){
    case 'd':case 'D':mode=Mode::DDA;break;
    case 'm':case 'M':mode=Mode::Midpoint;break;
    case 'c':case 'C':mode=Mode::Compare;break;
    case 'h':case 'H':mode=Mode::House;break;
    case 'r':case 'R':start={6,10};finish={55,41};choose_start=true;break;
    case 27:case 'q':case 'Q':glutLeaveMainLoop();return;
    default:return;
    }
    glutPostRedisplay();
}
void mouse(int button,int state,int x,int y){
    if(button!=GLUT_LEFT_BUTTON||state!=GLUT_DOWN||mode==Mode::House)return;
    auto vp=raster::square_viewport(width,height);
    const int py=height-1-y;
    if(x<vp.x||x>=vp.x+vp.size||py<vp.y||py>=vp.y+vp.size)return;
    Point p{(x-vp.x)*cells/vp.size,(py-vp.y)*cells/vp.size};
    if(choose_start)start=p;else finish=p;
    choose_start=!choose_start;glutPostRedisplay();
}
}
int main(int argc,char** argv){
    for(int i=1;i<argc;++i){
        std::string arg=argv[i];
        if(arg=="--snapshot"&&i+1<argc)snapshot=argv[++i];
        else if(arg=="--house")mode=Mode::House;
        else if(arg=="--dda")mode=Mode::DDA;
        else if(arg=="--midpoint")mode=Mode::Midpoint;
        else {std::cerr<<"Usage: raster_lab [--dda | --midpoint | --house] [--snapshot file.ppm]\n";return 2;}
    }
    int glut_argc=1;glutInit(&glut_argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGB);
    glutInitWindowSize(width,height);glutCreateWindow("Rasterization Lab");
    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE,GLUT_ACTION_GLUTMAINLOOP_RETURNS);
    glutDisplayFunc(display);glutReshapeFunc(reshape);glutKeyboardFunc(key);glutMouseFunc(mouse);
    reshape(width,height);glutMainLoop();return 0;
}
