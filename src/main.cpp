#include "ui.h"
#include "history.h"
#include <chrono>
#include <memory> 

namespace {
cc::UI game;
std::unique_ptr<Gdiplus::Image> plan;
Viewport viewport;
double clockTime(){
 using namespace std::chrono;
 static auto zero=steady_clock::now();
 return duration<double>(steady_clock::now()-zero).count();
}
void paint(HWND hwnd){
 PAINTSTRUCT ps;HDC dc=BeginPaint(hwnd,&ps);
 RECT r;GetClientRect(hwnd,&r);
 if(r.right>0&&r.bottom>0){
  viewport.fit(r.right,r.bottom);

  HDC mem=CreateCompatibleDC(dc);
  HBITMAP bm=CreateCompatibleBitmap(dc,r.right,r.bottom);
  auto old=SelectObject(mem,bm);
  {
   Gdiplus::Graphics g(mem);g.Clear(Gdiplus::Color(6,16,33));
   g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
   g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
   g.TranslateTransform(viewport.ox,viewport.oy);g.ScaleTransform(viewport.scale,viewport.scale);
   Canvas c{g,plan.get()};game.render(c,clockTime());
  }
  BitBlt(dc,0,0,r.right,r.bottom,mem,0,0,SRCCOPY);
  SelectObject(mem,old);DeleteObject(bm);DeleteDC(mem);
 }
 EndPaint(hwnd,&ps);
}
LRESULT CALLBACK windowProc(HWND w,UINT m,WPARAM wp,LPARAM lp){
 switch(m){
 case WM_GETMINMAXINFO:{
  auto p=reinterpret_cast<MINMAXINFO*>(lp);p->ptMinTrackSize={800,520};return 0;}
 case WM_ERASEBKGND:return 1;
 case WM_PAINT:paint(w);return 0;
 case WM_TIMER:case WM_SIZE:InvalidateRect(w,nullptr,FALSE);return 0;
 case WM_CAPTURECHANGED:game.pointer(4,{},clockTime());return 0;
 case WM_MOUSEMOVE:case WM_LBUTTONDOWN:case WM_LBUTTONUP:case WM_RBUTTONDOWN:{
  Pt p=viewport.logical(GET_X_LPARAM(lp),GET_Y_LPARAM(lp));
  if(m==WM_LBUTTONDOWN)SetCapture(w);
  auto roundsBefore=game.rounds.size();
  game.pointer(m==WM_MOUSEMOVE?0:m==WM_LBUTTONDOWN?1:m==WM_LBUTTONUP?2:3,p,clockTime());
  if(m==WM_LBUTTONUP&&GetCapture()==w)ReleaseCapture();
  if(m==WM_LBUTTONUP&&game.stage&&game.page==cc::Results&&game.cleared())game.saveFailed=!cc::saveProgress(game);
  if(game.rounds.size()>roundsBefore&&!cc::saveRound(game))game.notice="CSV unavailable. Check folder permissions.";
  SetCursor(LoadCursorW(nullptr,MAKEINTRESOURCEW(game.hover||game.dragging?32649:32512)));
  if(game.quit){DestroyWindow(w);return 0;}
  if(m!=WM_MOUSEMOVE||game.dragging){InvalidateRect(w,nullptr,FALSE);UpdateWindow(w);}
  return 0;}
 case WM_KEYDOWN:
  if(wp==VK_ESCAPE){
   if(game.held){ReleaseCapture();return 0;}
   using namespace cc;
   game.click(game.page==Play?Abandon:game.page==Confirm||game.page==Leave?Cancel:
     game.page==Audit||game.page==Watch?Resume:Menu,false,clockTime());
   InvalidateRect(w,nullptr,FALSE);UpdateWindow(w);
  }
  return 0;
 case WM_DESTROY:KillTimer(w,1);PostQuitMessage(0);return 0;
 }
 return DefWindowProcW(w,m,wp,lp);
}
}
int WINAPI WinMain(HINSTANCE inst,HINSTANCE,LPSTR,int){
 SetProcessDPIAware();
 Gdiplus::GdiplusStartupInput input;ULONG_PTR token;
 if(Gdiplus::GdiplusStartup(&token,&input,nullptr)!=Gdiplus::Ok)return 1;
 wchar_t file[32768];GetModuleFileNameW(nullptr,file,32768);
 std::wstring dir(file);dir.resize(dir.find_last_of(L"\\/"));
 SetCurrentDirectoryW(dir.c_str());
 cc::loadProgress(game);
 plan.reset(Gdiplus::Image::FromFile((dir+L"\\..\\assets\\plan.png").c_str()));
 if(!plan||plan->GetLastStatus()!=Gdiplus::Ok){MessageBoxW(nullptr,L"Extract the complete ZIP including assets and bin.",L"Missing review image",MB_ICONERROR);plan.reset();Gdiplus::GdiplusShutdown(token);return 3;}
 WNDCLASSW wc{};wc.lpfnWndProc=windowProc;wc.hInstance=inst;wc.lpszClassName=L"CircuitClash";
 wc.hCursor=LoadCursorW(nullptr,MAKEINTRESOURCEW(32512));RegisterClassW(&wc);
 HWND w=CreateWindowW(wc.lpszClassName,L"Circuit Clash  |  Voltage Duel",WS_OVERLAPPEDWINDOW,
  CW_USEDEFAULT,CW_USEDEFAULT,1100,700,nullptr,nullptr,inst,nullptr);
 if(!w){MessageBoxW(nullptr,L"Cannot create the game window.",L"Circuit Clash",MB_ICONERROR);return 2;}
 SetTimer(w,1,40,nullptr);ShowWindow(w,SW_SHOWMAXIMIZED);UpdateWindow(w);
 MSG msg;while(GetMessageW(&msg,nullptr,0,0)>0){TranslateMessage(&msg);DispatchMessageW(&msg);}
 plan.reset();Gdiplus::GdiplusShutdown(token);return 0;
}
