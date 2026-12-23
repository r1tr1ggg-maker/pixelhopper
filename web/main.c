/* Подключает game.c без изменения его логики. */
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "tracks.h"
static size_t ph_len(const wchar_t*s){size_t n=0;while(s[n])n++;return n;}
static wchar_t*ph_cpy(wchar_t*d,const wchar_t*s){memmove(d,s,(ph_len(s)+1)*2);return d;}
static wchar_t*ph_cat(wchar_t*d,const wchar_t*s){ph_cpy(d+ph_len(d),s);return d;}
static int ph_printf(wchar_t*o,const wchar_t*f,...){va_list a;va_start(a,f);wchar_t*p=o;for(;*f;f++){if(*f!='%'){*p++=*f;continue;}f++;if(*f=='s'){const wchar_t*s=va_arg(a,const wchar_t*);while(*s)*p++=*s++;}else if(*f=='d'){char b[16];snprintf(b,16,"%d",va_arg(a,int));for(char*c=b;*c;)*p++=*c++;}else *p++=*f;}*p=0;va_end(a);return (int)(p-o);}
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
EM_JS(void,js_saved,(const char*p),{
  PH.store(UTF8ToString(arguments[0]));
});
#else
static void js_saved(const char*p){(void)p;}
#define EMSCRIPTEN_KEEPALIVE
#endif
static int ph_close(FILE*f){int r=fclose(f);js_saved("/save/.\\PixelHopper.sav");return r;}
#define wcslen ph_len
#define wcscpy ph_cpy
#define wcscat ph_cat
#define wsprintfW ph_printf
#define fclose ph_close
#include "game_web.c"
/* 0 состояние, 1 ввод ника, 2 dev */
EMSCRIPTEN_KEEPALIVE int ph_get(int i){return i==0?state:i==1?editNick:devOn;}
EMSCRIPTEN_KEEPALIVE void ph_nick(void){if(state==ST_SET&&!modal){setfocus=3;editNick=1;}}
EMSCRIPTEN_KEEPALIVE void ph_resize(void){if(hwg)layout();}
#ifndef __EMSCRIPTEN__
#include "test.h"
#else
int main(void){return WinMain(0,0,0,0);}
#endif
