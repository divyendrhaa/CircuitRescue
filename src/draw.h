#pragma once
#include <cmath>
#include <string>
#include <vector>
#include <algorithm>
#include <sstream>
#include <iomanip>
using std::string;
using std::vector;
using std::to_string;
struct Pt {float x,y;};
using ColorCode=unsigned;
constexpr float PI=3.14159265f;
inline Pt polar(float x,float y,float r,float a){return {x+r*std::cos(a),y+r*std::sin(a)};}
inline string num(double v,int digits=2){
 std::ostringstream os;os<<std::fixed<<std::setprecision(digits)<<v;return os.str();
}
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <windowsx.h>
#include <gdiplus.h>
struct Canvas {
 Gdiplus::Graphics& g;
 Gdiplus::Image* image;
 static Gdiplus::Color col(unsigned c){return Gdiplus::Color(0xff000000|c);}
 void poly(const vector<Pt>&ps,unsigned fill,unsigned edge,float w){
  vector<Gdiplus::PointF> v;
  for(auto p:ps)v.emplace_back(p.x,p.y);
  Gdiplus::SolidBrush b(col(fill));g.FillPolygon(&b,v.data(),int(v.size()));
  if(w){Gdiplus::Pen pen(col(edge),w);g.DrawPolygon(&pen,v.data(),int(v.size()));}
 }
 void line(Pt a,Pt b,unsigned c,float w=1){
  Gdiplus::Pen p(col(c),w);g.DrawLine(&p,a.x,a.y,b.x,b.y);
 }
 void dot(float x,float y,float r,unsigned c){
  Gdiplus::SolidBrush b(col(c));g.FillEllipse(&b,x-r,y-r,2*r,2*r);
 }
 void label(float x,float y,string s,float size,unsigned c,bool bold=false,bool center=false){
  std::wstring ws(s.begin(),s.end());
  Gdiplus::Font f(L"Segoe UI",size,bold?Gdiplus::FontStyleBold:0,Gdiplus::UnitPixel);
  Gdiplus::StringFormat fmt;fmt.SetAlignment(center?Gdiplus::StringAlignmentCenter:Gdiplus::StringAlignmentNear);
  fmt.SetLineAlignment(Gdiplus::StringAlignmentCenter);
  Gdiplus::SolidBrush b(col(c));g.DrawString(ws.c_str(),-1,&f,Gdiplus::PointF(x,y),&fmt,&b);
 }
 Gdiplus::GraphicsState saved{};
 void turn(float x,float y,float angle){saved=g.Save();g.TranslateTransform(x,y);g.RotateTransform(angle);g.TranslateTransform(-x,-y);}
 void restore(){g.Restore(saved);}
 void plan(){g.DrawImage(image,112,94,1056,598);}
#else
#include <fstream>
// The portable test renderer records the exact same primitives as SVG.
struct Canvas {
 std::ofstream out;
 Canvas(string path):out(path){out<<"<svg xmlns='http://www.w3.org/2000/svg' width='1280' height='760'>";}
 ~Canvas(){out<<"</svg>";}
 string col(unsigned c){std::ostringstream o;o<<"#"<<std::hex<<std::setfill('0')<<std::setw(6)<<c;return o.str();}
 void poly(const vector<Pt>&ps,unsigned f,unsigned e,float w){
  out<<"<polygon points='";for(auto p:ps)out<<p.x<<","<<p.y<<" ";
  out<<"' fill='"<<col(f)<<"' stroke='"<<col(e)<<"' stroke-width='"<<w<<"'/>";
 }
 void line(Pt a,Pt b,unsigned c,float w=1){
  out<<"<path d='M"<<a.x<<" "<<a.y<<" L"<<b.x<<" "<<b.y<<"' stroke='"<<col(c)<<"' stroke-width='"<<w<<"'/>";
 }
 void dot(float x,float y,float r,unsigned c){
  out<<"<circle cx='"<<x<<"' cy='"<<y<<"' r='"<<r<<"' fill='"<<col(c)<<"'/>";
 }
 void label(float x,float y,string s,float size,unsigned c,bool bold=false,bool center=false){
  for(size_t i=0;(i=s.find('&',i))!=string::npos;i+=5)s.replace(i,1,"&amp;");
  out<<"<text x='"<<x<<"' y='"<<y+.34*size<<"' font-family='Liberation Sans' font-size='"<<size<<"' font-weight='"<<(bold?700:400)<<"' text-anchor='"<<(center?"middle":"start")<<"' fill='"<<col(c)<<"'>"<<s<<"</text>";
 }
 void turn(float x,float y,float angle){out<<"<g transform='rotate("<<angle<<" "<<x<<" "<<y<<")'>";}
 void restore(){out<<"</g>";}
 void plan(){}
#endif
 void box(float x,float y,float w,float h,unsigned f,unsigned edge=0,float cut=0){
  poly({{x+cut,y},{x+w,y},{x+w,y+h-cut},{x+w-cut,y+h},{x,y+h},{x,y+cut}},f,edge,edge?1:0);
 }
 void hex(float x,float y,float r,unsigned f,unsigned edge,float w=1,float angle=0){
  vector<Pt> pts;
  for(int i=0;i<6;i++)pts.push_back(polar(x,y,r,angle-PI/2+i*PI/3));
  poly(pts,f,edge,w);
 }
};
struct Viewport {
 float scale=1,ox=0,oy=0;
 void fit(float width,float height){
  scale=std::min(width/1280.f,height/760.f);
  ox=(width-1280*scale)/2;oy=(height-760*scale)/2;
 }
 Pt logical(float x,float y)const{return {(x-ox)/scale,(y-oy)/scale};}
};
