/* Win32 -> браузер: программный GDI, ввод, звук. Без __EMSCRIPTEN__ собирается для проверки. */
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
EM_JS(int,js_w,(void),{return document.getElementById("canvas").clientWidth|0;});
EM_JS(int,js_h,(void),{return document.getElementById("canvas").clientHeight|0;});
EM_JS(int,js_measure,(const unsigned short*s,int n,int h,int wt),{
  var p=arguments[0]>>1, len=arguments[1], str='';
  for(var i=0;i<len;i++)str+=String.fromCharCode(HEAPU16[p+i]);
  return PH.measure(str,arguments[2],arguments[3]);
});
EM_JS(void,js_glyphs,(const unsigned short*s,int n,int h,int wt,int w,int rows,unsigned char*out),{
  var p=arguments[0]>>1, len=arguments[1], str='';
  for(var i=0;i<len;i++)str+=String.fromCharCode(HEAPU16[p+i]);
  PH.glyphs(str,arguments[2],arguments[3],arguments[4],arguments[5],arguments[6]);
});
EM_JS(void,js_snd,(int ch,const short*p,int n,int loop),{
  var c=arguments[0], ptr=arguments[1]>>1, len=arguments[2], lp=arguments[3];
  PH.write(c,HEAP16.slice(ptr,ptr+len),lp);
});
EM_JS(void,js_ctl,(int ch,int op,double v),{
  PH.ctl(arguments[0],arguments[1],arguments[2]);
});
EM_ASYNC_JS(void,js_present,(const uint32_t*p,int w,int h),{
  PH.present(arguments[0],arguments[1],arguments[2]);
  await new Promise(r=>requestAnimationFrame(r));
});
#define now_ms emscripten_get_now
#else
#include <time.h>
static int js_w(void){return 844;}static int js_h(void){return 390;}
static int js_measure(const unsigned short*s,int n,int h,int wt){(void)s;(void)wt;return n*h/2;}
static void js_glyphs(const unsigned short*s,int n,int h,int wt,int w,int rows,unsigned char*o){(void)wt;for(int y=h/4;y<h*3/4&&y<rows;y++)for(int i=0;i<n;i++)if(s[i]!=' ')for(int x=i*h/2+1;x<(i+1)*h/2-1&&x<w;x++)o[y*w+x]=255;}
static void js_snd(int c,const short*p,int n,int l){(void)c;(void)p;(void)n;(void)l;}
static void js_ctl(int c,int o,double v){(void)c;(void)o;(void)v;}
void test_present(const uint32_t*,int,int);
static void js_present(const uint32_t*p,int w,int h){test_present(p,w,h);}
static double fake;static double now_ms(void){return fake+=4;}
#endif
static uint32_t rgb(COLORREF c){return ((c&255)<<16)|(c&0xFF00)|((c>>16)&255);}
static Obj*obj(int type){Obj*o=calloc(1,sizeof*o);o->type=type;return o;}
static Obj*bitmap(int w,int h){Obj*o=obj(1);o->w=w;o->h=h;o->px=calloc((size_t)w*h,4);return o;}
HBITMAP CreateCompatibleBitmap(HDC d,int w,int h){(void)d;return bitmap(w,h);}
HBITMAP CreateBitmap(int w,int h,int p,int b,const void*v){(void)p;(void)b;Obj*o=bitmap(w,h);if(v)memcpy(o->px,v,(size_t)w*h*4);return o;}
HBITMAP CreateDIBSection(HDC d,const BITMAPINFO*bi,int u,void**bits,void*s,int off){(void)d;(void)u;(void)s;(void)off;Obj*o=bitmap(bi->bmiHeader.biWidth,abs(bi->bmiHeader.biHeight));*bits=o->px;return o;}
HFONT CreateFontW(int h,int a,int b,int c,int wt,int e,int f,int g,int i,int j,int k,int q,int l,const wchar_t*n){(void)a;(void)b;(void)c;(void)e;(void)f;(void)g;(void)i;(void)j;(void)k;(void)l;(void)n;Obj*o=obj(2);o->h=h;o->weight=wt;o->quality=q;return o;}
HPEN CreatePen(int s,int w,COLORREF c){Obj*o=obj(3);o->style=s;o->width=w;o->color=c;return o;}
HGDIOBJ GetStockObject(int i){static Obj s[32];s[i].type=i==NULL_PEN?3:4;s[i].stock=i;return &s[i];}
HDC CreateCompatibleDC(HDC d){(void)d;DC*c=calloc(1,sizeof*c);return c;}
HDC GetDC(HWND w){(void)w;DC*c=CreateCompatibleDC(0);c->screen=1;return c;}
HGDIOBJ SelectObject(HDC d,HGDIOBJ o){Obj**s=o->type==1?&d->bm:o->type==2?&d->font:o->type==3?&d->pen:&d->brush;Obj*p=*s;*s=o;return p?p:GetStockObject(0);}
void DeleteObject(HGDIOBJ o){if(o&&!o->stock&&o->type){free(o->px);free(o);}}
void DeleteDC(HDC d){free(d);}void GdiFlush(void){}
void SetBkColor(HDC d,COLORREF c){d->bk=c;}void SetDCBrushColor(HDC d,COLORREF c){d->dcbrush=c;}void SetTextColor(HDC d,COLORREF c){d->text=c;}
void SetBkMode(HDC d,int m){(void)d;(void)m;}void SetTextAlign(HDC d,int a){d->align=a;}void SetStretchBltMode(HDC d,int m){(void)d;(void)m;}
void SetViewportOrgEx(HDC d,int x,int y,POINT*p){(void)p;d->ox=x;d->oy=y;}
static void span(HDC d,int x0,int x1,int y,uint32_t v){Obj*b=d->bm;if(!b)return;x0+=d->ox;x1+=d->ox;y+=d->oy;if(y<0||y>=b->h)return;if(x0<0)x0=0;if(x1>b->w)x1=b->w;for(;x0<x1;x0++)b->px[y*b->w+x0]=v;}
static void fill(HDC d,int x,int y,int w,int h,uint32_t v){for(int j=0;j<h;j++)span(d,x,x+w,y+j,v);}
void ExtTextOut(HDC d,int x,int y,int f,const RECT*r,const void*s,int n,const void*dx){(void)x;(void)y;(void)f;(void)s;(void)n;(void)dx;fill(d,r->left,r->top,r->right-r->left,r->bottom-r->top,rgb(d->bk));}
void PatBlt(HDC d,int x,int y,int w,int h,int op){(void)op;if(!d->screen)fill(d,x,y,w,h,0);}
void Ellipse(HDC d,int l,int t,int r,int b){float a=(r-l)/2.f,c=(b-t)/2.f;if(a<=0||c<=0)return;int br=d->brush&&d->brush->stock!=NULL_BRUSH,pw=d->pen&&d->pen->stock!=NULL_PEN?(d->pen->width?d->pen->width:1):0;
 for(int y=t-pw;y<b+pw;y++)for(int x=l-pw;x<r+pw;x++){float u=x+.5f-l-a,v=y+.5f-t-c,q=sqrtf(u*u/(a*a)+v*v/(c*c));
  if(pw&&fabsf(q-1)*(a<c?a:c)<=pw/2.f)span(d,x,x+1,y,rgb(d->pen->color));else if(br&&q<=1)span(d,x,x+1,y,rgb(d->dcbrush));}}
void Polygon(HDC d,const POINT*p,int n){int lo=p[0].y,hi=p[0].y;for(int i=1;i<n;i++){if(p[i].y<lo)lo=p[i].y;if(p[i].y>hi)hi=p[i].y;}
 for(int y=lo;y<hi;y++){float xs[64];int k=0;float sy=y+.5f;for(int i=0,j=n-1;i<n;j=i++)if((p[i].y>sy)!=(p[j].y>sy)&&k<64){float x=p[i].x+(sy-p[i].y)*(p[j].x-p[i].x)/(float)(p[j].y-p[i].y);int q=k++;while(q&&xs[q-1]>x){xs[q]=xs[q-1];q--;}xs[q]=x;}
  for(int i=0;i+1<k;i+=2)span(d,(int)lroundf(xs[i]),(int)lroundf(xs[i+1]),y,rgb(d->dcbrush));}}
void GetTextExtentPoint32W(HDC d,const wchar_t*s,int n,SIZE*z){z->cy=d->font->h;z->cx=js_measure((const unsigned short*)s,n,d->font->h,d->font->weight);}
static uint32_t mix(uint32_t a,uint32_t b,int t){if(t<0)t=0;if(t>255)t=255;uint32_t r=0;for(int k=0;k<24;k+=8)r|=(((((a>>k)&255)*(255-t)+((b>>k)&255)*t)/255)&255)<<k;return r;}
void TextOutW(HDC d,int x,int y,const wchar_t*s,int n){
  Obj*f=d->font,*b=d->bm;if(!f||!b||n<=0)return;
  SIZE z;GetTextExtentPoint32W(d,s,n,&z);
  int w=z.cx+16,h=f->h*2;if(w<4||h<4)return;
  unsigned char*m=calloc((size_t)w*h,1);
  js_glyphs((const unsigned short*)s,n,f->h,f->weight,w,h,m);
  if(d->align==TA_CENTER)x-=z.cx/2;else if(d->align==TA_RIGHT)x-=z.cx;
  x+=d->ox;y+=d->oy;uint32_t v=rgb(d->text);
  for(int j=0;j<h;j++)for(int i=0;i<w;i++){
    int a=m[j*w+i];if(f->quality==NONANTIALIASED_QUALITY)a=a>110?255:0;
    int X=x+i,Y=y+j;
    if(a&&X>=0&&Y>=0&&X<b->w&&Y<b->h)b->px[Y*b->w+X]=mix(b->px[Y*b->w+X],v,a);
  }
  free(m);
}
/* mode: 0 копия, 1 прозрачный цвет, 2 альфа */
static void blit(HDC d,int x,int y,int w,int h,HDC s,int sx,int sy,int sw,int sh,int mode,uint32_t key,int ca,int pa){Obj*D=d->bm,*S=s->bm;if(!D||!S||w<=0||h<=0)return;x+=d->ox;y+=d->oy;
 for(int j=y<0?-y:0;j<h&&y+j<D->h;j++){int v=sy+j*sh/h;if(v<0||v>=S->h)continue;for(int i=x<0?-x:0;i<w&&x+i<D->w;i++){int u=sx+i*sw/w;if(u<0||u>=S->w)continue;uint32_t c=S->px[v*S->w+u],*o=&D->px[(y+j)*D->w+x+i];
  if(mode==1&&(c&0xFFFFFF)==key)continue;
  if(mode==2){int a=pa?(int)(c>>24)*ca/255:ca;if(pa){uint32_t r=0;for(int k=0;k<24;k+=8){int q=((c>>k)&255)*ca/255+((*o>>k)&255)*(255-a)/255;r|=(uint32_t)(q>255?255:q)<<k;}*o=r;}else *o=mix(*o,c,a);}else *o=c&0xFFFFFF;}}}
void BitBlt(HDC d,int x,int y,int w,int h,HDC s,int sx,int sy,int op){(void)op;blit(d,x,y,w,h,s,sx,sy,w,h,0,0,0,0);}
void TransparentBlt(HDC d,int x,int y,int w,int h,HDC s,int sx,int sy,int sw,int sh,COLORREF k){blit(d,x,y,w,h,s,sx,sy,sw,sh,1,rgb(k),0,0);}
void AlphaBlend(HDC d,int x,int y,int w,int h,HDC s,int sx,int sy,int sw,int sh,BLENDFUNCTION f){blit(d,x,y,w,h,s,sx,sy,sw,sh,2,0,f.SourceConstantAlpha,f.AlphaFormat==AC_SRC_ALPHA);}
static void pump_audio(void);
void StretchBlt(HDC d,int x,int y,int w,int h,HDC s,int sx,int sy,int sw,int sh,int op){if(d->screen){pump_audio();js_present(s->bm->px,s->bm->w,s->bm->h);}else blit(d,x,y,w,h,s,sx,sy,sw,sh,0,0,0,0);(void)op;}
void GetClientRect(HWND w,RECT*r){(void)w;r->left=r->top=0;r->right=js_w();r->bottom=js_h();}
int GetSystemMetrics(int i){return i==SM_CXSCREEN?js_w():js_h();}
void SetWindowLongW(HWND a,int b,long c){(void)a;(void)b;(void)c;}void SetWindowPos(HWND a,HWND b,int c,int d,int e,int f,int g){(void)a;(void)b;(void)c;(void)d;(void)e;(void)f;(void)g;}
void AdjustWindowRect(RECT*r,int a,int b){(void)r;(void)a;(void)b;}
static WNDPROC proc;void RegisterClassW(WNDCLASSW*w){proc=w->lpfnWndProc;}
HWND CreateWindowW(const wchar_t*a,const wchar_t*b,int c,int d,int e,int f,int g,HWND h,void*i,HINSTANCE j,void*k){(void)a;(void)b;(void)c;(void)d;(void)e;(void)f;(void)g;(void)h;(void)i;(void)j;(void)k;return (HWND)1;}
HWND GetForegroundWindow(void){return (HWND)1;}
static MSG q[64];static int qh,qt;
void ph_post(int m,int w,int x,int y){if(qt-qh<64)q[qt++%64]=(MSG){(HWND)1,(UINT)m,(WPARAM)w,(LPARAM)((uint32_t)(x&0xFFFF)|((uint32_t)y<<16))};}
int PeekMessage(MSG*m,HWND h,int a,int b,int c){static int stop;(void)h;(void)a;(void)b;(void)c;if(stop||qh==qt){stop=0;return 0;}*m=q[qh++%64];if(m->message==WM_LBUTTONDOWN)stop=1;return 1;}
void TranslateMessage(MSG*m){(void)m;}void DispatchMessage(MSG*m){proc(m->hwnd,m->message,m->wParam,m->lParam);}
static unsigned char down[256],tapped[256];
void ph_key(int v,int on){v&=255;down[v]=on;if(on)tapped[v]=1;}
int GetAsyncKeyState(int v){int r=down[v]||tapped[v];tapped[v]=0;return r?0x8000:0;}
void Sleep(int ms){
#ifdef __EMSCRIPTEN__
 emscripten_sleep(ms);
#else
 (void)ms;
#endif
}
void QueryPerformanceFrequency(LARGE_INTEGER*f){f->QuadPart=1000000;}void QueryPerformanceCounter(LARGE_INTEGER*c){c->QuadPart=(long long)(now_ms()*1000);}
void timeBeginPeriod(int a){(void)a;}void timeEndPeriod(int a){(void)a;}void SetProcessDPIAware(void){}void PostQuitMessage(int a){(void)a;}
HDC BeginPaint(HWND w,PAINTSTRUCT*p){(void)w;return p->hdc=GetDC(0);}void EndPaint(HWND w,PAINTSTRUCT*p){(void)w;DeleteDC(p->hdc);}
int CopyFileA(const char*a,const char*b,int c){(void)a;(void)b;(void)c;return 0;}
int GetEnvironmentVariableA(const char*n,char*o,int len){(void)n;snprintf(o,len,"/save/.");return 7;}
struct Wave{int ch;WAVEHDR*h;double end;};static struct Wave wv[8];static int nwv;
int waveOutOpen(HWAVEOUT*h,int a,const WAVEFORMATEX*f,int c,int d,int e){(void)a;(void)f;(void)c;(void)d;(void)e;wv[nwv].ch=nwv;*h=&wv[nwv++];return 0;}
int waveOutWrite(HWAVEOUT w,WAVEHDR*h,int n){(void)n;int loop=(h->dwFlags&WHDR_BEGINLOOP)!=0;h->dwFlags|=WHDR_INQUEUE;w->h=loop?0:h;w->end=now_ms()+h->dwBufferLength/44.1;js_snd(w->ch,(const short*)h->lpData,h->dwBufferLength/2,loop);return 0;}
static void pump_audio(void){for(int i=0;i<nwv;i++)if(wv[i].h&&now_ms()>wv[i].end){wv[i].h->dwFlags&=~WHDR_INQUEUE;wv[i].h=0;}}
int waveOutPrepareHeader(HWAVEOUT w,WAVEHDR*h,int n){(void)w;(void)n;h->dwFlags|=WHDR_PREPARED;return 0;}
int waveOutUnprepareHeader(HWAVEOUT w,WAVEHDR*h,int n){(void)w;(void)n;h->dwFlags&=~WHDR_PREPARED;return 0;}
int waveOutPause(HWAVEOUT w){js_ctl(w->ch,0,0);return 0;}int waveOutRestart(HWAVEOUT w){js_ctl(w->ch,1,0);return 0;}
int waveOutReset(HWAVEOUT w){js_ctl(w->ch,2,0);return 0;}int waveOutSetVolume(HWAVEOUT w,DWORD v){js_ctl(w->ch,3,(v&0xFFFF)/65535.0);return 0;}
