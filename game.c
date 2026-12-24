#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0601
#include <windows.h>
#include <mmsystem.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define TG_URL "https://t.me/+_KQLwRhJ1L5kYzc0"
#ifdef __EMSCRIPTEN__
EM_JS(void,openTg,(void),{var u="https://t.me/+_KQLwRhJ1L5kYzc0",w=window.open(u,"_blank");if(w)w.opener=null;else location.href=u;});
#elif defined(_WIN32)
#include <shellapi.h>
static void openTg(void){ShellExecuteA(NULL,"open",TG_URL,NULL,NULL,SW_SHOWNORMAL);}
#else
static void openTg(void){}
#endif
/* настройка экранных кнопок есть только в версии для браузера */
#ifdef __EMSCRIPTEN__
EM_JS(void,openPad,(void),{PH.editPad();});
#define SF_BACK 7
EM_JS(void,webLang,(int l),{PH.lang(arguments[0]);});
#define RSTX (MOX+70)
#else
static void openPad(void){}
#define SF_BACK 6
static void webLang(int l){(void)l;}
#define RSTX (MOX+190)
#endif
#define STB_VORBIS_NO_STDIO
#define STB_VORBIS_NO_PUSHDATA_API
#include "stb_vorbis.c"
#undef L
#undef C
#undef R
#define TS 32
#define BW 640
#define BH 480
static int VW=640,VH=480;
#define W VW
#define H VH
#define LW 300
#define AWAKE 268
#define BL 274
#define BR 294
#define FLAGC 296
#define LH 15
#define SR 22050
enum{ST_MENU,ST_PLAY,ST_SHOP,ST_TITLE,ST_SET,ST_MUS};
typedef struct{COLORREF s0,s1,h1,h2,g1,g2,dr,bk,hz,ep,eh,ed;int wv;}Th;
static const Th TH[10]={
{RGB(70,150,255),RGB(200,235,255),RGB(150,205,190),RGB(95,175,115),RGB(70,185,72),RGB(40,128,52),RGB(112,74,42),RGB(150,90,200),RGB(30,20,50),RGB(220,70,170),RGB(250,140,215),RGB(130,25,100),0},
{RGB(255,170,80),RGB(255,235,170),RGB(240,200,130),RGB(225,175,95),RGB(235,205,110),RGB(200,165,80),RGB(205,160,90),RGB(200,120,70),RGB(60,40,25),RGB(40,170,160),RGB(130,230,215),RGB(15,95,100),0},
{RGB(120,170,230),RGB(225,240,255),RGB(200,220,240),RGB(170,200,230),RGB(240,250,255),RGB(170,205,235),RGB(120,150,190),RGB(110,170,220),RGB(20,40,90),RGB(235,120,60),RGB(255,190,130),RGB(140,60,20),1},
{RGB(30,90,70),RGB(150,210,140),RGB(60,130,90),RGB(35,100,65),RGB(110,200,60),RGB(55,130,40),RGB(90,60,35),RGB(170,110,60),RGB(15,25,20),RGB(230,200,60),RGB(255,240,140),RGB(140,110,20),0},
{RGB(60,10,20),RGB(230,90,40),RGB(110,35,35),RGB(75,25,30),RGB(95,85,95),RGB(55,50,60),RGB(70,55,65),RGB(140,60,50),RGB(255,110,20),RGB(110,200,255),RGB(190,235,255),RGB(30,100,170),1},
{RGB(20,10,45),RGB(70,40,120),RGB(70,45,110),RGB(50,30,85),RGB(130,90,200),RGB(80,55,140),RGB(60,45,95),RGB(60,150,200),RGB(10,5,25),RGB(90,230,150),RGB(170,255,205),RGB(20,130,80),0},
{RGB(20,90,170),RGB(110,220,230),RGB(60,150,190),RGB(40,120,160),RGB(240,220,150),RGB(200,175,110),RGB(190,160,110),RGB(240,120,120),RGB(10,60,120),RGB(250,130,60),RGB(255,200,140),RGB(160,60,20),1},
{RGB(5,5,25),RGB(45,20,85),RGB(50,40,90),RGB(35,30,70),RGB(150,160,185),RGB(90,100,130),RGB(75,80,105),RGB(70,120,170),RGB(0,0,10),RGB(140,255,100),RGB(210,255,170),RGB(50,140,30),0},
{RGB(10,15,40),RGB(60,60,110),RGB(45,50,85),RGB(30,35,65),RGB(95,115,95),RGB(60,75,65),RGB(65,55,70),RGB(90,90,130),RGB(10,10,20),RGB(240,240,255),RGB(255,255,255),RGB(150,150,190),0},
{RGB(255,170,215),RGB(190,235,255),RGB(255,205,230),RGB(240,170,205),RGB(255,130,190),RGB(220,90,150),RGB(205,150,90),RGB(120,200,160),RGB(150,70,50),RGB(120,70,220),RGB(180,140,255),RGB(70,30,140),1}};
static const wchar_t*LN[10]={L"Зелёный луг",L"Жаркая пустыня",L"Ледяные горы",L"Грибной лес",L"Огненный вулкан",L"Кристальная пещера",L"Подводный риф",L"Космос",L"Призрачный замок",L"Конфетная страна"};
static const wchar_t*BN[10]={L"Король слизней",L"Каменный скарабей",L"Снежный йети",L"Грибной король",L"Лавовый краб",L"Летучий король",L"Рыба-шар",L"Пришелец",L"Король призраков",L"Пончик-великан"};
static const int BK[10]={1,2,0,1,2,3,3,3,3,1};
static const float BS[10]={1.6f,1.8f,1.4f,1.6f,1.6f,1.9f,1.6f,2.2f,1.8f,1.8f};
static int bosshp(int L){return 5+(L*7+4)/9;}
/* способности босса: на уровнях 1 и 3 поменяны; скин и имя идут по номеру уровня */
static int bossid(int L){return L==0?2:L==2?0:L;}
/* переводы: русский = українська */
static int lang; /* 0 русский, 1 українська */
static const wchar_t*TR[][2]={
 {L"Мирная",L"Мирна"},
 {L"Средняя",L"Середня"},
 {L"Хард",L"Хард"},
 {L"Зелёный луг",L"Зелений луг"},
 {L"Жаркая пустыня",L"Спекотна пустеля"},
 {L"Ледяные горы",L"Крижані гори"},
 {L"Грибной лес",L"Грибний ліс"},
 {L"Огненный вулкан",L"Вогняний вулкан"},
 {L"Кристальная пещера",L"Кришталева печера"},
 {L"Подводный риф",L"Підводний риф"},
 {L"Космос",L"Космос"},
 {L"Призрачный замок",L"Примарний замок"},
 {L"Конфетная страна",L"Цукеркова країна"},
 {L"Король слизней",L"Король слимаків"},
 {L"Каменный скарабей",L"Кам’яний скарабей"},
 {L"Снежный йети",L"Сніговий єті"},
 {L"Грибной король",L"Грибний король"},
 {L"Лавовый краб",L"Лавовий краб"},
 {L"Летучий король",L"Летючий король"},
 {L"Рыба-шар",L"Риба-куля"},
 {L"Пришелец",L"Прибулець"},
 {L"Король призраков",L"Король привидів"},
 {L"Пончик-великан",L"Пончик-велетень"},
 {L"Сердце",L"Серце"},
 {L"+1 сердце: переживёшь удар",L"+1 серце: переживеш удар"},
 {L"Двойной прыжок",L"Подвійний стрибок"},
 {L"Второй прыжок прямо в воздухе",L"Другий стрибок просто в повітрі"},
 {L"Магнит",L"Магніт"},
 {L"Кристаллы летят к тебе",L"Кристали летять до тебе"},
 {L"Сапоги скорости",L"Чоботи швидкості"},
 {L"Бежишь быстрее",L"Біжиш швидше"},
 {L"Пружины",L"Пружини"},
 {L"Прыгаешь выше",L"Стрибаєш вище"},
 {L"Золотой кошелёк",L"Золотий гаманець"},
 {L"+25% монет за уровень",L"+25% монет за рівень"},
 {L"Молот",L"Молот"},
 {L"Двойной урон по боссу",L"Подвійна шкода босу"},
 {L"Каска",L"Каска"},
 {L"Прыгай по мобам с шипами сколько угодно",L"Стрибай по мобах із шипами скільки завгодно"},
 {L"Звуковая волна",L"Звукова хвиля"},
 {L"Прыжок на врага создаёт звуковую волну во все стороны",L"Стрибок на ворога пускає звукову хвилю в усі боки"},
 {L"Всё идёт по плану",L"Все йде за планом"},
 {L"Спасение при падении в яму (возвращает на платформу)",L"Порятунок у ямі (повертає на платформу)"},
 {L"Обычный",L"Звичайний"},
 {L"Военный",L"Військовий"},
 {L"Скрипач",L"Скрипаль"},
 {L"Гитарист",L"Гітарист"},
 {L"Баянист",L"Баяніст"},
 {L"Егор Летов",L"Єгор Лєтов"},
 {L"Всё идёт по плану!",L"Все йде за планом!"},
 {L"Режим разработчика: ВКЛ",L"Режим розробника: УВІМК"},
 {L"Режим разработчика: ВЫКЛ",L"Режим розробника: ВИМК"},
 {L"+%d монет с мобов",L"+%d монет з мобів"},
 {L"Прогресс сброшен",L"Прогрес скинуто"},
 {L"Прогресс сохранён",L"Прогрес збережено"},
 {L"Жизни: %d",L"Життя: %d"},
 {L"Каска: %d",L"Каска: %d"},
 {L"Уровень %d · Esc — меню",L"Рівень %d · Esc — меню"},
 {L"Контрольная точка!",L"Контрольна точка!"},
 {L"Босс: %s",L"Бос: %s"},
 {L"Уровень пройден!",L"Рівень пройдено!"},
 {L"+%d монет",L"+%d монет"},
 {L"Ты прошёл все уровни!",L"Ти пройшов усі рівні!"},
 {L"Enter — в меню",L"Enter — у меню"},
 {L"Упс! Возвращаемся…",L"Ой! Повертаємось…"},
 {L"Жизни кончились! Уровень заново…",L"Життя скінчились! Рівень спочатку…"},
 {L"Играть",L"Грати"},
 {L"Сохраниться",L"Зберегтися"},
 {L"Выйти из игры",L"Вийти з гри"},
 {L"Магазин",L"Крамниця"},
 {L"Настройка игры",L"Налаштування гри"},
 {L"в ТГ канале",L"в ТГ каналі"},
 {L"Стрелки — выбор · Enter — подтвердить · мышь",L"Стрілки — вибір · Enter — підтвердити · миша"},
 {L"Выбор уровня",L"Вибір рівня"},
 {L"Назад",L"Назад"},
 {L"Уровень %d — %s",L"Рівень %d — %s"},
 {L"Закрыто",L"Закрито"},
 {L"Пройди предыдущий уровень, чтобы открыть",L"Пройди попередній рівень, щоб відкрити"},
 {L"Стрелки / мышь — выбор · Enter — играть · Esc — назад",L"Стрілки / миша — вибір · Enter — грати · Esc — назад"},
 {L"Улучшения",L"Покращення"},
 {L"Способности",L"Здібності"},
 {L"Скины",L"Скіни"},
 {L"Макс",L"Макс"},
 {L"Купить %d",L"Купити %d"},
 {L"Меняет только внешний вид персонажа",L"Змінює лише вигляд персонажа"},
 {L"Выбрано",L"Вибрано"},
 {L"Выбрать",L"Вибрати"},
 {L"Купить 75",L"Купити 75"},
 {L"←→ вкладки · ↑↓ выбор · Enter — купить/выбрать · Esc — назад",L"←→ вкладки · ↑↓ вибір · Enter — купити/вибрати · Esc — назад"},
 {L"Настройки",L"Налаштування"},
 {L"версия 11.6",L"версія 11.3"},
 {L"Экран",L"Екран"},
 {L"Частота",L"Частота"},
 {L"Громкость музыки",L"Гучність музики"},
 {L"Никнейм",L"Нікнейм"},
 {L"Приближение",L"Наближення"},
 {L"Весь экран",L"Весь екран"},
 {L"%d Гц",L"%d Гц"},
 {L"(без ника)",L"(без ніка)"},
 {L"Сбросить прогресс",L"Скинути прогрес"},
 {L"Кнопки",L"Кнопки"},
 {L"Ник: до 16 символов, кириллица и латиница · ↑↓ строки · ←→ значение",L"Нік: до 16 символів, кирилиця й латиниця · ↑↓ рядки · ←→ значення"},
 {L"Егор Летов, «Моя оборона»",L"Єгор Лєтов, «Моя оборона»"},
 {L"Музыка меню",L"Музика меню"},
 {L"Играет по кругу",L"Грає по колу"},
 {L"↑↓ выбор · Enter / клик — включить · Esc — назад",L"↑↓ вибір · Enter / клік — увімкнути · Esc — назад"},
 {L"Точно хотите покинуть игру?",L"Точно хочете покинути гру?"},
 {L"Сбросить весь прогресс?",L"Скинути весь прогрес?"},
 {L"Уровни, монеты, покупки и скины будут удалены",L"Рівні, монети, покупки й скіни буде видалено"},
 {L"Да",L"Так"},
 {L"Нет",L"Ні"},
 {L"Громкость: %d / 10",L"Гучність: %d / 10"},
};
static const wchar_t*tr(const wchar_t*s){if(!lang)return s;for(int i=0;i<(int)(sizeof TR/sizeof TR[0]);i++){const wchar_t*a=TR[i][0],*b=s;while(*a&&*a==*b){a++;b++;}if(*a==*b)return TR[i][1];}return s;}
static void lvname(int lv,wchar_t*o,int boss){static const wchar_t*suf[4]={L"",L" II",L" III",L" IV"};wcscpy(o,tr(boss?BN[lv%10]:LN[lv%10]));wcscat(o,suf[(lv/10)%4]);}
typedef struct{const wchar_t*n,*d;int mx,p[5];COLORREF c;}It;
static const It IT[10]={
{L"Сердце",L"+1 сердце: переживёшь удар",3,{100,250,500},RGB(230,60,80)},
{L"Двойной прыжок",L"Второй прыжок прямо в воздухе",1,{350},RGB(120,200,255)},
{L"Магнит",L"Кристаллы летят к тебе",1,{250},RGB(220,70,90)},
{L"Сапоги скорости",L"Бежишь быстрее",3,{100,200,400},RGB(90,220,120)},
{L"Пружины",L"Прыгаешь выше",3,{100,200,400},RGB(255,200,60)},
{L"Золотой кошелёк",L"+25% монет за уровень",2,{150,400},RGB(255,215,0)},
{L"Молот",L"Двойной урон по боссу",1,{1600},RGB(190,190,210)},
{L"Каска",L"Прыгай по мобам с шипами сколько угодно",1,{400},RGB(110,140,90)},
{L"Звуковая волна",L"Прыжок на врага создаёт звуковую волну во все стороны",3,{250,250,250},RGB(255,120,220)},
{L"Всё идёт по плану",L"Спасение при падении в яму (возвращает на платформу)",1,{600},RGB(160,160,175)}};
static const wchar_t*SKN[6]={L"Обычный",L"Военный",L"Скрипач",L"Гитарист",L"Баянист",L"Егор Летов"};
static int up[10],coins,php,pinv,dj,gain,shsel,rconf;
static int skinown,skinsel,mtrack,hzi,devOn,modal,modalSel,toast,tab,setfocus,editNick,musSel,tfocus,prevState,hcharge,planUsed,haveSafe;
static const wchar_t*toastT=L"";
static wchar_t nick[17];static wchar_t chq[16];static int chn;
static const int HZ[6]={60,75,100,120,144,165};
static const int ZM[6]={80,100,125,150,175,200};static int zi=1; /* приближение камеры, % */
static int sv_coins,sv_unl,sv_best[10],sv_up[10],sv_own,sv_sel,devprev;
static float A=1.f,ppx,ppy,lsx,lsy;
static HDC mdc;static HBITMAP bbm;
static char L[LH][LW+1];
static float px,py,vx,vy;static int onground,face=1,score,total,dead,won,tick,mute,state,cur,sel,unl=1,best[10],vol=7,winT,banner,volT;
typedef struct{float x,y,vx,x0,y0,ox,oy;int alive,type,t,fall;float fvy;int peace;}E;static E en[96];static int ne,encap=60;
/* сложность: 0 мирная, 1 средняя, 2 хард */
static int diff=1;
/* у каждой сложности свои открытые уровни и рекорды; здесь лежат неактивные.
   Монеты, улучшения, способности и скины тоже свои (wal). В основных полях файла всегда прогресс средней. */
static int dunl[3]={1,1,1},dbest[3][10];
typedef struct{float x,y,w,x0,x1,dx,sp,ox;}MP;static MP mp[24];static int nmp,standing=-1;
typedef struct{float x,y,vx,vy,ox,oy;int life,arc;}Pj;static Pj pj[24];
typedef struct{float x,y,ox,oy;int t;}FG;static FG fg[96];
static int chkc[3]={85,170,255},chkr=-1,lives=5,cpT;
typedef struct{float x,y,vx,vy;int life;COLORREF c;}Pt;static Pt pt[200];
typedef struct{float x,y,vx,vy,spd,ox,oy;int hp,mhp,inv,t,alive,awake,kind,type,ft;}B;static B bs;
typedef struct{HBITMAP b;int w,h;}Spr;
static HDC sdc,gdc;static HWND hwg;static HBITMAP skybm,menubm,hdef;static HFONT fB,fM,fS,fT,fX,fP;
static Spr rblob[12][2][2];
static Spr hero[2][3],blob[2][2],gem,tDirt,tGrass,tBrick;
static COLORREF eP,eL,eD;
static int mx,my,mdown,mclick,mmove,msave,pr[256],kd[256];
static int scr,nm,modes[6],lastw,savedmode=150,dx,dy,dw=640,dh=480,musid=-1;
/* ---------- helpers ---------- */
static int ctr;static Th cth;
static COLORREF tc(COLORREF c,int m){int r=GetRValue(c),g=GetGValue(c),b=GetBValue(c);switch(m){case 1:return RGB(b,g,r);case 2:return RGB(g,b,r);case 3:return RGB(b,r,g);}return c;}
static Th thfor(int lv){Th t=TH[lv%10];int m=(lv/10)%4;if(m){COLORREF*p=&t.s0;for(int i=0;i<12;i++)p[i]=tc(p[i],m);}return t;}
static void rect(HDC d,int x,int y,int w,int h,COLORREF c){RECT r={x,y,x+w,y+h};SetBkColor(d,ctr?tc(c,ctr):c);ExtTextOut(d,0,0,ETO_OPAQUE,&r,NULL,0,NULL);}
static void ell(HDC d,int x,int y,int w,int h,COLORREF c){SelectObject(d,GetStockObject(DC_BRUSH));SelectObject(d,GetStockObject(NULL_PEN));SetDCBrushColor(d,ctr?tc(c,ctr):c);Ellipse(d,x,y,x+w,y+h);}
static void poly3(HDC d,int x1,int y1,int x2,int y2,int x3,int y3,COLORREF c){POINT p[3]={{x1,y1},{x2,y2},{x3,y3}};SelectObject(d,GetStockObject(DC_BRUSH));SelectObject(d,GetStockObject(NULL_PEN));SetDCBrushColor(d,ctr?tc(c,ctr):c);Polygon(d,p,3);}
static void star(HDC d,int cx,int cy,int r,COLORREF c){POINT p[10];for(int i=0;i<10;i++){float a=-1.5708f+i*0.6283f,rr=(i%2)?r*0.45f:(float)r;p[i].x=cx+(int)(cosf(a)*rr);p[i].y=cy+(int)(sinf(a)*rr);}
 SelectObject(d,GetStockObject(DC_BRUSH));SelectObject(d,GetStockObject(NULL_PEN));SetDCBrushColor(d,c);Polygon(d,p,10);}
static int cl(int v){return v<0?0:v>255?255:v;}
static COLORREF lerp(COLORREF a,COLORREF b,float f){return RGB((int)(GetRValue(a)+(GetRValue(b)-GetRValue(a))*f),(int)(GetGValue(a)+(GetGValue(b)-GetGValue(a))*f),(int)(GetBValue(a)+(GetBValue(b)-GetBValue(a))*f));}
static COLORREF br(COLORREF c,int k){return RGB(cl(GetRValue(c)+k),cl(GetGValue(c)+k),cl(GetBValue(c)+k));}
static void txt(HDC d,HFONT f,int x,int y,const wchar_t*s,COLORREF c){s=tr(s);SelectObject(d,f);SetTextColor(d,RGB(15,15,40));TextOutW(d,x+2,y+2,s,(int)wcslen(s));SetTextColor(d,c);TextOutW(d,x,y,s,(int)wcslen(s));}
/* ---------- sprites ---------- */
static COLORREF pc(char c){switch(c){
case 'B':return RGB(60,130,240);case 'D':return RGB(30,70,170);case 'L':return RGB(150,205,255);
case 'W':return RGB(255,255,255);case 'K':return RGB(20,20,40);case 'Y':return RGB(255,215,0);
case 'P':return eP;case 'p':return eL;case 'd':return eD;case 'O':return RGB(230,150,0);
case 'a':return RGB(88,108,62);case 'i':return RGB(130,155,92);case 'v':return RGB(52,68,40);case 'x':return RGB(125,84,48);
case 'm':return RGB(98,104,116);case 'k':return RGB(28,28,38);case 'c':return RGB(240,236,216);case 'r':return RGB(205,48,58);
case 'w':return RGB(168,74,46);case 'z':return RGB(104,46,30);case 'q':return RGB(204,104,58);case 'h':return RGB(112,74,44);
case 'n':return RGB(22,22,28);case 'e':return RGB(64,86,60);case 'u':return RGB(62,62,74);case 'f':return RGB(196,40,52);case 't':return RGB(208,178,118);}return RGB(255,0,255);}
static DWORD bgr(COLORREF c){return(GetRValue(c)<<16)|(GetGValue(c)<<8)|GetBValue(c);}
static Spr mk(const char**r,int w,int h,int s,int flip){Spr o;o.w=w*s;o.h=h*s;DWORD*d=malloc(o.w*o.h*4);
 for(int y=0;y<o.h;y++)for(int x=0;x<o.w;x++){int sx=x/s;if(flip)sx=w-1-sx;d[y*o.w+x]=bgr(pc(r[y/s][sx]));}
 o.b=CreateBitmap(o.w,o.h,1,32,d);free(d);return o;}
static Spr tile(int t,const Th*h){Spr o;o.w=o.h=32;DWORD*d=malloc(4096);
 for(int y=0;y<32;y++)for(int x=0;x<32;x++){unsigned q=(x*73856093u)^(y*19349663u)^(t*83492791u);q^=q>>7;q*=2654435761u;int n=(q>>24)&15;COLORREF c;
  if(t==2){int by=y%16,bx=(x+((y/16)%2)*16)%32;c=br(h->bk,n-6);
   if(by<2||bx<2)c=br(h->bk,-70);else if(by==2)c=br(h->bk,55);else if(by>13)c=br(h->bk,-25);}
  else{c=br(h->dr,n-8);if(n==0)c=br(h->dr,-35);if(n==15)c=br(h->dr,30);
   if(t==1){if(y<6)c=br(h->g1,n*2-8);else if(y<8)c=h->g2;else if(y<10&&(x%4==1))c=h->g2;}}
  d[y*32+x]=bgr(c);}
 o.b=CreateBitmap(32,32,1,32,d);free(d);return o;}
#define HB ".....YY.....",".....DD.....","..LLLLLLLL..",".LBBBBBBBBD.",".BBWKBBWKBBD",".BBBBBBBBBBD","..DDDDDDDD..","..BBBLLBBB..",".DBBBLLBBBD.",".DBBBBBBBBD.","..DDDDDDDD.."
#define EB "....PPPPPP....","..PPppppppPP..",".PPpppppppPPP.",".PPPPPPPPPPPP.","PPPWWPPPPWWPPP","PPPWKPPPPWKPPP","PPPPPPPPPPPPPP","PPPPddddddPPPP",".PPPPPPPPPPPP."
static const char*h0[14]={HB,"..DD....DD..","..DD....DD..",".KKK....KKK."};
static const char*h1[14]={HB,"...DD..DD...","...DD..DD...","..KKK..KKK.."};
static const char*h2[14]={HB,"..DD....DD..",".DD......DD.",".KK......KK."};
static const char*e0[10]={EB,"..ddd....ddd.."};static const char*e1[10]={EB,".ddd......ddd."};
static const char*gg[8]={"...YY...","..YWYY..",".YWYYYO.","YWYYYYYO","YYYYYYOO",".YYYYOO.","..YYOO..","...OO..."};
static void mkonce(void){const char**hs[3]={h0,h1,h2};for(int f=0;f<2;f++)for(int i=0;i<3;i++)hero[f][i]=mk(hs[i],12,14,2,f);gem=mk(gg,8,8,3,0);}
static const char*SKR[5][11]={
{".......YY.......","....aiaiaiai....","...vaiaiaiaiav..","..vvvvvvvvvvvv..","...BBWKBBWKBBD..","m..BBBBBBBBBBD..","m...DDDDDDDD....","m...aiaiaiai....","m..BaiaiaiaiB...","m..BxxxxxxxxB...","x...aiaiaiai...."},
{".......YY.......","......kkkk......",".....kkkkkk.....","....kkkkkkkk....","...BBWKBBWKBBD..","...BBBBBBBBBBD..","....DDDrrDDD....","....kcccccck.ww.","...Bkcccccckwzz.","...Bkcccccckwwz.","....kkkkkkkk.tt."},
{".......YY.......","......rrrr......","....rrrrrrrr....","...LBBBBBBBBD...","...BBWKBBWKBBD..","...BBBBBBBBBBD.z","....DDDDDDDD..z.","....uBBBBBBu.z..",".qqqqqqqqqqqzB..",".qqwwqqqqqqqB...","..qqqqqqqqqq...."},
{".......YY.......",".......DD.......","....LLLLLLLL....","...LBBBBBBBBD...","...BBWKBBWKBBD..","...BBBBBBBBBBD..","....DDDDDDDD....","..ffuWuWuWuuff..","..ffuuuuuuuuff..","..BffuWuWuWufB..","..ffuuuuuuuuff.."},
{".......YY.......",".....hhhhhh.....","...hhhhhhhhhh...","..hhBBBBBBBBhh..","..hhnnnBBnnnhh..","..hhBhhhhhhBhh..","..hhhhhhhhhhhh..","..eeeekkkkeeee.m","..eeeekkkkeeeeBu","..eeeekkkkeeee.u","...eeeeeeeeee..."}};
static const char SKL[5]={'a','k','D','D','u'};
static const char*CLEF[40]={
"......................",
"...........##.........",
"...........##.........",
"...........###........",
".........#####........",
"........######........",
".......########.......",
"......###.#####.......",
"......##..##.###......",
".....###..##.###......",
".....###..##..##......",
".....##...##..##......",
".....##...##..##......",
".....###..##..##......",
".....###..##..##......",
".....###..##.###......",
"......##..##.###......",
"......#########.......",
".......#######........",
"........#####.........",
".......#####..........",
"......#######.........",
".....###.#####........",
"....###..######.......",
"....###..######.......",
"....##...###.##.......",
"....##...###.##.......",
"....###..###.##.......",
"....###..######.......",
".....###.#####........",
".....#########........",
".......######.........",
".........###..........",
"..........#...........",
"....##................",
"....###..##...........",
"....#######...........",
".....#####............",
"......###.............",
"......................"};
static const char*LGS[3][3]={{"....DD....DD....","....DD....DD....","...KKK....KKK..."},{".....DD..DD.....",".....DD..DD.....","....KKK..KKK...."},{"....DD....DD....","...DD......DD...","...KK......KK..."}};
static Spr skn[5][2][3];
static void mkskins(void){for(int k=0;k<5;k++)for(int fr=0;fr<3;fr++){char g[14][17];const char*rows[14];
  for(int r=0;r<11;r++)strcpy(g[r],SKR[k][r]);
  for(int r=0;r<3;r++){strcpy(g[11+r],LGS[fr][r]);if(SKL[k]!='D')for(char*q=g[11+r];*q;q++)if(*q=='D')*q=SKL[k];}
  for(int r=0;r<14;r++)rows[r]=g[r];
  for(int f=0;f<2;f++)skn[k][f][fr]=mk(rows,16,14,2,f);}}
static Spr*heroSpr(int skin,int flip,int fr){return skin?&skn[skin-1][flip][fr]:&hero[flip][fr];}
static void mksky(void){const Th*h=&cth;if(skybm)DeleteObject(skybm);skybm=CreateCompatibleBitmap(gdc,VW,VH);HDC t=CreateCompatibleDC(gdc);HBITMAP o=(HBITMAP)SelectObject(t,skybm);
 for(int y=0;y<VH;y+=4)rect(t,0,y,VW,4,lerp(h->s0,h->s1,(float)y/VH));SelectObject(t,o);DeleteDC(t);}
static void theme(int lv){cth=thfor(lv);const Th*h=&cth;const char**es[2]={e0,e1};SelectObject(sdc,hdef);
 eP=h->ep;eL=h->eh;eD=h->ed;
 for(int f=0;f<2;f++)for(int i=0;i<2;i++){if(blob[f][i].b)DeleteObject(blob[f][i].b);blob[f][i]=mk(es[i],14,10,2,f);}
 /* радужные кадры мирных мобов */
 {static const COLORREF rc[12]={RGB(240,60,60),RGB(245,130,40),RGB(245,200,40),RGB(180,220,40),RGB(70,200,70),RGB(40,200,150),RGB(40,200,220),RGB(50,140,240),RGB(90,90,235),RGB(150,80,230),RGB(215,70,210),RGB(240,65,135)};
  for(int c=0;c<12;c++){eP=rc[c];eL=br(rc[c],60);eD=br(rc[c],-70);for(int f=0;f<2;f++)for(int i=0;i<2;i++){if(rblob[c][f][i].b)DeleteObject(rblob[c][f][i].b);rblob[c][f][i]=mk(es[i],14,10,2,f);}}
  eP=h->ep;eL=h->eh;eD=h->ed;}
 if(tDirt.b)DeleteObject(tDirt.b);if(tGrass.b)DeleteObject(tGrass.b);if(tBrick.b)DeleteObject(tBrick.b);
 tDirt=tile(0,h);tGrass=tile(1,h);tBrick=tile(2,h);
 mksky();}
static void spr(HDC d,Spr*s,int x,int y){SelectObject(sdc,s->b);TransparentBlt(d,x,y,s->w,s->h,sdc,0,0,s->w,s->h,RGB(255,0,255));}
static void til(HDC d,Spr*s,int x,int y){SelectObject(sdc,s->b);BitBlt(d,x,y,32,32,sdc,0,0,SRCCOPY);}
/* ---------- sound ---------- */
static short*snd[6];static int sn[6];static short*mus;static int mn;
enum{S_JUMP,S_GEM,S_STOMP,S_DIE,S_WIN,S_HURT};
static HWAVEOUT wo[6],wm;static WAVEHDR wh[6],mh;
static short*nb(int n){return calloc(n,2);}
static float hz(float n){return 440.f*powf(2.f,n/12.f);}
static int add(short*b,int pos,float dur,float f0,float f1,float v,int w){int len=(int)(dur*SR);float ph=0;
 for(int i=0;i<len;i++){float t=(float)i/len,f=f0+(f1-f0)*t;ph+=f/SR;ph-=floorf(ph);
  float s=w==0?(ph<.5f?1.f:-1.f):w==1?(4*fabsf(ph-.5f)-1):((rand()%2000)/1000.f-1);
  int o=b[pos+i]+(int)(s*v*(1-t)*32000.f);if(o>32767)o=32767;if(o<-32767)o=-32767;b[pos+i]=(short)o;}return pos+len;}
static void mksnd(void){
 sn[5]=SR/5;snd[5]=nb(sn[5]);add(snd[5],0,.15f,300,110,.3f,0);
 sn[0]=SR/4;snd[0]=nb(sn[0]);add(snd[0],0,.18f,320,760,.25f,0);
 sn[1]=SR/3;snd[1]=nb(sn[1]);{int p=add(snd[1],0,.07f,988,988,.22f,0);add(snd[1],p,.2f,1319,1319,.22f,0);}
 sn[2]=SR/4;snd[2]=nb(sn[2]);add(snd[2],0,.12f,420,90,.3f,1);add(snd[2],0,.1f,0,0,.15f,2);
 sn[3]=SR;snd[3]=nb(sn[3]);add(snd[3],0,.7f,520,70,.35f,1);
 sn[4]=SR;snd[4]=nb(sn[4]);{int p=0;p=add(snd[4],p,.12f,523,523,.25f,0);p=add(snd[4],p,.12f,659,659,.25f,0);p=add(snd[4],p,.12f,784,784,.25f,0);add(snd[4],p,.45f,1047,1047,.25f,0);}}
__asm__(".section .rdata,\"dr\"\n.global trk1_s\ntrk1_s:\n.incbin \"music/2_kalyna.ogg\"\n.global trk1_e\ntrk1_e:\n.byte 0\n.global trk2_s\ntrk2_s:\n.incbin \"music/3_melanie_tribute.ogg\"\n.global trk2_e\ntrk2_e:\n.byte 0\n.global trk3_s\ntrk3_s:\n.incbin \"music/4_moya_oborona.ogg\"\n.global trk3_e\ntrk3_e:\n.byte 0\n.text\n");
extern const unsigned char trk1_s[],trk1_e[],trk2_s[],trk2_e[],trk3_s[],trk3_e[];
static int menumus(void){return mtrack==0?100:199+mtrack;}
static void loadtrack(int k){const unsigned char*b=k==0?trk1_s:k==1?trk2_s:trk3_s;int len=(int)((k==0?trk1_e:k==1?trk2_e:trk3_e)-b);int ch=0,sr=0;short*o=NULL;
 int n=stb_vorbis_decode_memory(b,len,&ch,&sr,&o);
 if(n<=0||!o||ch<1||sr<1000){mn=SR;mus=nb(mn);if(o)free(o);return;}
 int outn=(int)((double)n*SR/sr);if(outn<1)outn=1;short*m=nb(outn);
 for(int i=0;i<outn;i++){double pos=(double)i*sr/SR;int i0=(int)pos;if(i0>=n)i0=n-1;int i1=i0+1<n?i0+1:i0;double fr=pos-i0,a=0,c=0;
  for(int q=0;q<ch;q++){a+=o[i0*ch+q];c+=o[i1*ch+q];}a/=ch;c/=ch;m[i]=(short)(a+(c-a)*fr);}
 free(o);mus=m;mn=outn;}
typedef struct{int bpm,root[4],q[4],bass,lw,arp,perc;int lead[32];}Song;
#define RS -99
static const Song SG[12]={
{140,{-21,-26,-24,-28},{0,0,1,0},0,0,1,2,{7,RS,10,15,10,7,3,7, 14,RS,10,14,17,14,10,14, 12,RS,15,12,7,RS,12,15, 8,10,12,8,15,12,10,8}},
{125,{-19,-18,-19,-24},{1,0,1,1},1,0,0,1,{12,RS,13,12,10,RS,8,10, 13,RS,10,13,6,RS,10,13, 12,RS,13,12,10,RS,8,10, 12,RS,15,12,7,RS,12,8}},
{110,{-28,-31,-23,-21},{0,1,0,0},3,1,1,1,{20,RS,RS,15,RS,12,RS,15, 17,RS,RS,12,RS,17,RS,20, 17,RS,13,RS,17,RS,20,RS, 19,RS,15,RS,19,RS,22,RS}},
{150,{-19,-24,-26,-24},{0,0,0,0},1,0,0,2,{5,RS,9,5,12,RS,9,12, 12,RS,16,12,9,RS,7,9, 10,RS,14,10,5,RS,10,14, 12,RS,9,12,16,RS,12,9}},
{160,{-29,-29,-21,-19},{1,1,0,0},2,0,2,2,{19,19,RS,17,14,RS,12,14, 19,19,RS,17,14,RS,17,19, 15,15,RS,12,10,RS,12,15, 17,17,RS,14,10,RS,14,17}},
{120,{-29,-21,-26,-19},{1,0,0,0},3,1,1,0,{19,RS,14,RS,10,RS,14,RS, 19,RS,15,RS,19,RS,22,RS, 14,RS,10,RS,14,RS,17,RS, 17,RS,21,RS,17,RS,14,RS}},
{100,{-26,-29,-21,-19},{0,1,0,0},3,1,0,1,{14,RS,10,14,17,RS,14,10, 14,RS,10,RS,7,RS,10,14, 15,RS,19,15,22,RS,19,15, 17,RS,14,17,21,RS,17,14}},
{170,{-24,-28,-26,-29},{1,0,0,1},2,0,2,2,{12,RS,12,15,RS,19,RS,15, 8,RS,8,12,RS,15,RS,12, 10,RS,10,14,RS,17,RS,14, 7,RS,7,10,RS,14,RS,10}},
{90,{-24,-28,-29,-24},{1,0,0,1},3,0,0,3,{12,RS,RS,RS,15,RS,13,12, 8,RS,RS,RS,12,RS,11,8, 11,RS,RS,RS,14,RS,12,11, 12,RS,15,RS,19,RS,RS,RS}},
{156,{-21,-26,-28,-21},{0,0,0,0},4,0,1,2,{10,RS,10,7,7,RS,3,7, 14,RS,14,10,10,RS,7,10, 12,RS,12,8,8,RS,12,15, 10,RS,7,3,7,RS,10,RS}},
{105,{-24,-28,-21,-26},{1,0,0,0},3,1,1,1,{15,RS,12,RS,7,RS,12,RS, 12,RS,8,RS,12,RS,15,RS, 15,RS,10,RS,15,RS,19,RS, 17,RS,14,RS,10,RS,14,RS}},
{175,{-29,-29,-21,-22},{1,1,0,0},2,0,2,2,{19,17,14,17,19,17,14,12, 19,17,14,17,19,22,19,17, 15,19,22,19,15,19,22,19, 14,18,21,18,14,18,21,18}}};
#undef RS
static void mkmus(int id){
 if(id>=200){loadtrack(id-200);return;}
 static const int BP[5][8]={{0,7,12,7,0,7,12,7},{0,12,7,12,0,12,7,12},{0,0,12,0,0,0,12,0},{0,99,7,99,12,99,7,99},{0,99,7,99,0,99,7,99}};
 static const int CT[2][3]={{0,4,7},{0,3,7}};
 int sid=(id==100)?10:(id==101)?11:id%10;const Song*g=&SG[sid];int sh=(id==101)?(cur%4)-1:(id<100?(id/10)*2:0);int bpm=g->bpm+(id<100?(id/10)*8:0);
 int step=(int)(30.f/bpm*SR);mn=step*32;mus=nb(mn);float dur=step/(float)SR;
 for(int k=0;k<32;k++){int pos=k*step,c=k/8,rt=g->root[c]+sh,q=g->q[c],b=BP[g->bass][k%8];
  if(b!=99){float f=hz((float)(rt+b));add(mus,pos,dur*.95f,f,f,.16f,1);}
  if(g->lead[k]>-90){float l=hz((float)(g->lead[k]+sh));add(mus,pos,dur*.9f,l,l,g->lw?.1f:.07f,g->lw);}
  if(g->arp==1&&k%2==0){float f=hz((float)(rt+24+CT[q][(k/2)%3]));add(mus,pos,dur*.6f,f,f,.03f,0);}
  if(g->arp==2)for(int h=0;h<2;h++){float f=hz((float)(rt+24+CT[q][(k*2+h)%3]));add(mus,pos+h*(step/2),dur*.45f,f,f,.03f,0);}
  if(g->perc==1&&k%2)add(mus,pos,.03f,0,0,.05f,2);
  if(g->perc==2){if(k%4==0)add(mus,pos,.09f,160,45,.28f,1);if(k%2)add(mus,pos,.03f,0,0,.05f,2);}
  if(g->perc==3&&k%8==0)add(mus,pos,.12f,140,40,.3f,1);}}
static void openwav(HWAVEOUT*h){WAVEFORMATEX f={WAVE_FORMAT_PCM,1,SR,SR*2,2,16,0};if(waveOutOpen(h,WAVE_MAPPER,&f,0,0,CALLBACK_NULL)!=MMSYSERR_NOERROR)*h=0;}
static void play(int id){for(int i=0;i<6;i++){if(!wo[i]||(wh[i].dwFlags&WHDR_INQUEUE))continue;
 if(wh[i].dwFlags&WHDR_PREPARED)waveOutUnprepareHeader(wo[i],&wh[i],sizeof(WAVEHDR));
 memset(&wh[i],0,sizeof(WAVEHDR));wh[i].lpData=(LPSTR)snd[id];wh[i].dwBufferLength=sn[id]*2;
 waveOutPrepareHeader(wo[i],&wh[i],sizeof(WAVEHDR));waveOutWrite(wo[i],&wh[i],sizeof(WAVEHDR));return;}}
static void setvol(void){DWORD v=(DWORD)(vol*0xFFFF/10);v|=v<<16;DWORD sf=0xCCCC;sf|=sf<<16;for(int i=0;i<6;i++)if(wo[i])waveOutSetVolume(wo[i],sf);if(wm)waveOutSetVolume(wm,v);}
static void startmus(int id){musid=id;mkmus(id);if(!wm)return;memset(&mh,0,sizeof mh);mh.lpData=(LPSTR)mus;mh.dwBufferLength=mn*2;mh.dwFlags=WHDR_BEGINLOOP|WHDR_ENDLOOP;mh.dwLoops=1000000;
 waveOutPrepareHeader(wm,&mh,sizeof(WAVEHDR));waveOutWrite(wm,&mh,sizeof(WAVEHDR));if(mute)waveOutPause(wm);}
static void setmusic(int id){if(wm){waveOutRestart(wm);waveOutReset(wm);waveOutUnprepareHeader(wm,&mh,sizeof(WAVEHDR));}free(mus);startmus(id);}
static void usemus(int id){if(musid!=id)setmusic(id);}
static void startaudio(void){mksnd();for(int i=0;i<6;i++)openwav(&wo[i]);openwav(&wm);setvol();startmus(menumus());}
/* ---------- save ---------- */
static void spath(char*p){p[0]=0;GetEnvironmentVariableA("APPDATA",p,200);strcat(p,"\\PixelHopper.sav");}
#define MAGIC 0x50483337
static int migrated;
/* ПРАВИЛА СОХРАНЕНИЯ, чтобы у игроков не пропадал прогресс:
   - не менять путь к файлу, MAGIC, порядок и размер уже записанных полей;
   - новые данные дописывать только в конец (после zi) и читать перед tail;
   - best[] и up[] в файле всегда по 10 чисел: дополнительные уровни и способности писать в конец;
   - новые скины добавлять в конец списка (старые номера не менять) и увеличить SKINS. */
#define SKINS 6
typedef struct{int c,up[10],own,sel;}Wal;static Wal wal[3];static int haveW;
static void wget(Wal*w){w->c=coins;memcpy(w->up,up,sizeof up);w->own=skinown;w->sel=skinsel;}
static void wput(const Wal*w){coins=w->c;memcpy(up,w->up,sizeof up);skinown=w->own;skinsel=w->sel;}
static unsigned char tail[1024];static int tailn; /* данные более новой версии сохраняются как есть */
static int goodsave(const char*p){FILE*f=fopen(p,"rb");if(!f)return 0;char b[88];int mg=0,n=(int)fread(b,1,88,f);fclose(f);memcpy(&mg,b,4);return n==88&&(mg==MAGIC||mg==0x50483336);}
static void save(void){char p[260],q[270];spath(p);strcpy(q,p);strcat(q,".bak");if(goodsave(p))CopyFileA(p,q,FALSE);FILE*f=fopen(p,"wb");if(!f)return;
 int mg=MAGIC,sm=modes[scr],c=devOn?sv_coins:coins,u=devOn?sv_unl:unl,own=devOn?sv_own:skinown,ssel=devOn?sv_sel:skinsel;
 int*bb=devOn?sv_best:best,*uu=devOn?sv_up:up;
 int au=u,*ab=bb;Wal r,m;r.c=c;memcpy(r.up,uu,sizeof r.up);r.own=own;r.sel=ssel;m=diff==1?r:wal[1];c=m.c;uu=m.up;own=m.own;ssel=m.sel;if(diff!=1){u=dunl[1];bb=dbest[1];}
 fwrite(&mg,4,1,f);fwrite(&u,4,1,f);fwrite(bb,4,10,f);fwrite(&vol,4,1,f);fwrite(&sm,4,1,f);fwrite(&c,4,1,f);fwrite(uu,4,10,f);
 fwrite(&own,4,1,f);fwrite(&ssel,4,1,f);fwrite(&mtrack,4,1,f);fwrite(&hzi,4,1,f);fwrite(nick,2,17,f);fwrite(&zi,4,1,f);fwrite(&lang,4,1,f);fwrite(&diff,4,1,f);for(int k=0;k<3;k+=2){int ku=diff==k?au:dunl[k];fwrite(&ku,4,1,f);fwrite(diff==k?ab:dbest[k],4,10,f);}for(int k=0;k<3;k+=2)fwrite(diff==k?&r:&wal[k],sizeof(Wal),1,f);fwrite(tail,1,tailn,f);fclose(f);}
static int readsave(const char*p){FILE*f=fopen(p,"rb");if(!f)return 0;haveW=0;for(int k=0;k<3;k++){dunl[k]=1;memset(dbest[k],0,sizeof dbest[k]);}int first=0,done=0;
 if(fread(&first,4,1,f)==1){
  if(first==MAGIC||first==0x50483336){int ver=(first==MAGIC),u=1,b[10]={0},v=7,sm=150,c=0,uu[10]={0},nu=ver?10:7;
   int ok=fread(&u,4,1,f)==1&&fread(b,4,10,f)==10&&fread(&v,4,1,f)==1&&fread(&sm,4,1,f)==1&&fread(&c,4,1,f)==1&&(int)fread(uu,4,nu,f)==nu;
   if(ok){done=1;if(u>=1)unl=u>10?10:u;if(v>=0&&v<=10)vol=v;memcpy(best,b,sizeof b);savedmode=sm;if(c>=0)coins=c;
    for(int i=0;i<10;i++)up[i]=uu[i]<0?0:uu[i]>IT[i].mx?IT[i].mx:uu[i];
    if(ver){int own=0,ssel=0,mt=0,hz=0;wchar_t nk[17]={0};
     if(fread(&own,4,1,f)==1&&fread(&ssel,4,1,f)==1&&fread(&mt,4,1,f)==1&&fread(&hz,4,1,f)==1&&fread(nk,2,17,f)==17){
      if(own>=0)skinown=own&~1;if(ssel>=0&&ssel<SKINS&&(ssel==0||(skinown&(1<<ssel))))skinsel=ssel;
      if(mt>=0&&mt<=3)mtrack=mt;if(hz>=0&&hz<6)hzi=hz;nk[16]=0;wcscpy(nick,nk);
      {int z=1;if(fread(&z,4,1,f)==1){if(z>=0&&z<6)zi=z;int lg=0;if(fread(&lg,4,1,f)==1){lang=lg==1;int df=1;if(fread(&df,4,1,f)==1){if(df>=0&&df<=2)diff=df;for(int k=0;k<3;k+=2){int ku=1,kb[10];if(fread(&ku,4,1,f)!=1||fread(kb,4,10,f)!=10)break;dunl[k]=ku<1?1:ku>10?10:ku;memcpy(dbest[k],kb,sizeof kb);}{Wal a[2];if(fread(a,sizeof(Wal),2,f)==2){haveW=1;for(int k=0;k<2;k++){Wal*w=&a[k];if(w->c<0)w->c=0;for(int i=0;i<10;i++)w->up[i]=w->up[i]<0?0:w->up[i]>IT[i].mx?IT[i].mx:w->up[i];w->own=w->own<0?0:w->own&~1;if(w->sel<0||w->sel>=SKINS||(w->sel&&!(w->own&(1<<w->sel))))w->sel=0;wal[k*2]=*w;}}}tailn=(int)fread(tail,1,sizeof tail,f);}}}}}}}}
  else if(first==0x50483335||(first>=1&&first<=10)){int u=first,b[35]={0},v=7,sm=150;
   if(first==0x50483335){fread(&u,4,1,f);fread(b,4,35,f);}else fread(b,4,10,f);
   if(fread(&v,4,1,f)==1&&fread(&sm,4,1,f)==1){if(v>=0&&v<=10)vol=v;savedmode=sm;}
   migrated=1;}}
 fclose(f);
 if(migrated){char q[270];strcpy(q,p);strcat(q,".bak");CopyFileA(p,q,FALSE);}
 return done||migrated;}
/* если основной файл повреждён или неизвестен, откладываем его копию и берём резервную */
/* после чтения: если выбрана не средняя, делаем активным её прогресс */
static void usediff(void){
 /* старое сохранение: всё накопленное получает каждая сложность, ничего не пропадает */
 if(!haveW){Wal w;wget(&w);wal[0]=wal[1]=wal[2]=w;}
 if(diff==1)return;wget(&wal[1]);wput(&wal[diff]);dunl[1]=unl;memcpy(dbest[1],best,sizeof best);unl=dunl[diff];memcpy(best,dbest[diff],sizeof best);}
static void loadsave(void){char p[260],q[270];spath(p);if(readsave(p)){usediff();return;}
 strcpy(q,p);strcat(q,".bad");CopyFileA(p,q,FALSE);strcpy(q,p);strcat(q,".bak");if(readsave(q))usediff();}
/* все монеты с мобов остаются, если выйти из непройденного уровня */
static int mobc;
static int keepmobs(void){int k=(state==ST_PLAY&&!won)?mobc:0;mobc=0;if(k>0){coins+=k;save();}return k;}
/* ---------- level ---------- */
/* 5 вариантов карты на каждый уровень; 0 — исходная. Арена босса (с колонки 262) одинакова во всех */
#define LVARS 5
static int lvar,lvprev[10];
static unsigned rs;static int rnd(int n){rs=rs*1103515245u+12345u;return(int)((rs>>16)%n);}
static void emit(float x,float y,int n,COLORREF c){for(int i=0;i<n;i++)for(int k=0;k<200;k++)if(pt[k].life<=0){
 pt[k].x=x;pt[k].y=y;pt[k].vx=(rand()%100-50)/15.f;pt[k].vy=-(rand()%100)/18.f;pt[k].life=25+rand()%20;pt[k].c=c;break;}}
static int solid(int tx,int ty){if(tx<0||tx>=LW)return 1;if(ty<0||ty>=LH)return 0;return L[ty][tx]=='#'||L[ty][tx]=='B';}
static int hit(float x,float y,float w,float h){int x0=(int)floorf(x/TS),x1=(int)floorf((x+w-1)/TS),y0=(int)floorf(y/TS),y1=(int)floorf((y+h-1)/TS);
 for(int a=y0;a<=y1;a++)for(int b=x0;b<=x1;b++)if(solid(b,a))return 1;return 0;}
typedef struct{int type,t,life,val,fl,fr,et;float x,y;}Fx;static Fx fxs[48];
typedef struct{float x,y,vx,vy;int life,max,kind;float r;COLORREF c;}Pf;static Pf pf[160];
static void snapshot(void){ppx=px;ppy=py;for(int i=0;i<ne;i++){en[i].ox=en[i].x;en[i].oy=en[i].y;}for(int i=0;i<nmp;i++)mp[i].ox=mp[i].x;bs.ox=bs.x;bs.oy=bs.y;
 for(int q=0;q<24;q++){pj[q].ox=pj[q].x;pj[q].oy=pj[q].y;}for(int q=0;q<96;q++){fg[q].ox=fg[q].x;fg[q].oy=fg[q].y;}}
static void addEn(int c,int type,int lv){if(ne>=encap)return;E*e=&en[ne++];memset(e,0,sizeof*e);e->x=(float)(c*TS);e->x0=e->x;e->y=(float)(13*TS-20);e->y0=326;e->alive=1;e->type=type;e->t=rand()%100;
 e->vx=(type==1)?((rand()%2)?1.f:-1.f)*(1.2f+0.04f*lv):-(1.5f+0.06f*lv);}
static int flatc(int c0,int c1){for(int c=c0;c<=c1;c++){if(c<0||c>=LW||L[13][c]!='#'||L[12][c]=='#'||L[12][c]=='S'||L[11][c]=='#'||L[11][c]=='B')return 0;}return 1;}
static void rmmp(int i){MP*m=&mp[i];int c0=(int)(m->x0/TS),c1=(int)((m->x1+96)/TS);
 for(int c=c0;c<=c1&&c<LW;c++){if(c<0)continue;L[13][c]='#';L[14][c]='#';for(int y=6;y<=12;y++)if(L[y][c]=='o')L[y][c]='.';}mp[i]=mp[--nmp];}
static void flatten(int c0,int c1){
 for(int i=0;i<nmp;i++)if(mp[i].x1+96>=c0*TS&&mp[i].x0<=(c1+1)*TS){rmmp(i);i--;}
 for(int c=c0;c<=c1;c++){if(c<0||c>=LW)continue;for(int y=0;y<=12;y++)L[y][c]='.';L[13][c]='#';L[14][c]='#';}
 for(int i=0;i<ne;i++)if(en[i].x>=c0*TS&&en[i].x<=(c1+1)*TS){en[i]=en[--ne];i--;}}
static void gen(int lv){
 rs=lv*7919u+17u+lvar*104729u;memset(L,'.',sizeof L);for(int y=0;y<LH;y++)L[y][LW]=0;
 for(int x=0;x<LW;x++){L[13][x]='#';L[14][x]='#';}
 ne=0;nmp=0;int d=lv,x=12;
 while(x<262){
  int w[9]={4,3,3,1,2,1+d/2,d>=1?1+d/3:0,d>=2?1+d/4:0,1+d/2},tot=0,t=0;
  for(int i=0;i<9;i++)tot+=w[i];int r=rnd(tot);while(r>=w[t]){r-=w[t];t++;}
  switch(t){
  case 0:{int n=1+(rnd(10)<d);for(int k=0;k<n;k++){int pw=3+rnd(2);for(int c=x;c<x+pw;c++){L[13][c]='.';L[14][c]='.';}
    for(int i=0;i<pw;i++)L[(i==0||i==pw-1)?10:9][x+i]='o';x+=pw+(k<n-1?5:0);}break;}
  case 1:{int k=1+rnd(2);for(int q=0;q<k;q++){int h=(d>=2&&rnd(3)==0)?3:2;for(int y=13-h;y<=12;y++){L[y][x]='#';L[y][x+1]='#';}
    L[12-h][x]='o';L[12-h][x+1]='o';x+=2+(q<k-1?5:0);}break;}
  case 2:{if(rnd(2)){int n=4+rnd(3);for(int i=0;i<n;i++){L[10][x+i]='B';L[9][x+i]='o';}x+=n;}
    else{for(int i=0;i<4;i++){L[10][x+i]='B';L[9][x+i]='o';}for(int i=0;i<3;i++){L[8][x+5+i]='B';L[7][x+5+i]='o';}for(int i=0;i<3;i++){L[6][x+9+i]='B';L[5][x+9+i]='o';}x+=12;}break;}
  case 3:{int n=6+rnd(3);for(int i=0;i<n;i++){L[12][x+i]='o';if(i%2==0)L[10][x+i]='o';}x+=n;break;}
  case 4:{int h=3+(d>=5),cols=2*h+2;for(int i=0;i<cols;i++){int ht=i<h?i+1:(i<h+2?h:cols-1-i);for(int y=13-ht;y<=12;y++)L[y][x+i]='#';}
    L[12-h][x+h]='o';L[12-h][x+h+1]='o';x+=cols;break;}
  case 5:{int n=2+rnd(2);for(int i=0;i<n;i++){L[12][x+i]='S';L[10][x+i]='o';}x+=n;
    if(d>=5&&rnd(2)){x+=4;for(int i=0;i<2;i++){L[12][x+i]='S';L[10][x+i]='o';}x+=2;}break;}
  case 6:{int pw=7+rnd(3);for(int c=x;c<x+pw;c++){L[13][c]='.';L[14][c]='.';}
    if(nmp<24){MP*m=&mp[nmp++];m->x0=(float)((x-1)*TS);m->x1=(float)((x+pw+1)*TS-96);m->x=m->x0;m->y=360;m->w=96;m->sp=1.3f+0.08f*d;m->dx=0;}
    for(int i=1;i<pw;i+=2)L[9][x+i]='o';x+=pw;break;}
  case 7:{addEn(x+3,1,lv);addEn(x+8,1,lv);if(d>=6)addEn(x+5,1,lv);for(int i=0;i<4;i++)L[9][x+2+i*2]='o';x+=12;break;}
  default:{for(int k=0;k<3;k++)addEn(x+2+k*4,(rnd(100)<d*5)?2:0,lv);for(int i=5;i<=8;i++){L[10][x+i]='B';L[9][x+i]='o';}x+=14;break;}
  }
  x+=3+rnd(2);}
 for(int k=0;k<3;k++)flatten(chkc[k]-3,chkc[k]+4);
 flatten(262,LW-1);
 for(int c=1;c<262;c++){if(L[13][c]!='#'||L[13][c-1]!='#')continue;int h=0,p=0;for(int y=12;y>=0&&L[y][c]=='#';y--)h++;for(int y=12;y>=0&&L[y][c-1]=='#';y--)p++;
  if(h>p+3){for(int y=13-h;y<=12-(p+3);y++)L[y][c]='.';if(L[12-h][c]=='o')L[12-h][c]='.';}}
 for(int i=0;i<4;i++){L[10][278+i]='B';L[9][278+i]='o';L[10][286+i]='B';L[9][286+i]='o';}
 for(int i=0;i<3;i++)L[12][270+i*2]='o';
 for(int c=14;c<262;c+=7+rnd(5)-d/3)if(flatc(c-3,c+3))addEn(c,(rnd(100)<d*4)?2:0,lv);
 for(int k=0;k<d/3;k++)addEn(272+k*7,0,lv);
 if(lv==2||lv==6||lv==7||lv==8)for(int i=0;i<ne;i++)if(en[i].type==2&&en[i].x0>=230*TS){en[i]=en[--ne];i--;}
 /* хард: ещё +19% мобов на свободных ровных местах, не у босса и не у контрольных точек */
 if(diff==2){int want=(ne*19+50)/100,added=0;encap=96;
  for(int q=0;q<2000&&added<want&&ne<encap;q++){int c=16+rnd(212),bad=!flatc(c-2,c+2);
   for(int k=0;k<3;k++)if(c>chkc[k]-8&&c<chkc[k]+8)bad=1;
   for(int i=0;i<ne;i++)if(fabsf(en[i].x-(float)(c*TS))<(q<1000?3*TS:TS))bad=1;
   if(bad)continue;int type=ne?en[rnd(ne)].type:0;addEn(c,type==1?0:type,lv);added++;}
  encap=60;}
 /* мирная: каждый второй моб радужный и не наносит урон, боссы не меняются */
  if(diff==0)for(int i=0;i<ne;i+=2)en[i].peace=1;
 total=0;for(int y=0;y<LH;y++)for(int c=0;c<LW;c++)if(L[y][c]=='o')total++;}
static int diffhp(int h){if(diff==0){h=(h*35+50)/100;return h<2?2:h;}return diff==2?(h*115+50)/100:h;}
/* интервал стрельбы: на мирной стреляет на 65% реже, на харде на 15% чаще */
static int diffiv(int iv){return diff==0?iv*100/35:diff==2?iv*100/115:iv;}
static void reset(void){gen(cur);memset(pt,0,sizeof pt);memset(pj,0,sizeof pj);memset(fg,0,sizeof fg);
 php=1+up[0];pinv=0;dj=1;gain=0;mobc=0;lives=5;chkr=-1;standing=-1;cpT=0;
 px=64;py=13*TS-28;vx=vy=0;face=1;score=0;dead=0;won=0;winT=0;banner=0;
 B*b=&bs;memset(b,0,sizeof*b);b->type=bossid(cur);b->kind=BK[b->type];b->hp=b->mhp=diffhp(bosshp(cur));b->x=(float)(BR*TS-48-60);b->y=(float)(b->kind==3?356:372);b->vx=-1;b->alive=1;
 b->spd=fminf(BS[b->type]*1.3f+0.05f*cur,3.2f);b->ft=cur==8?210:diffiv(cur==7?180:120);hcharge=up[7];planUsed=0;haveSafe=0;memset(fxs,0,sizeof fxs);memset(pf,0,sizeof pf);snapshot();}
static void respawn(void){php=1+up[0];pinv=90;dj=1;vx=vy=0;standing=-1;memset(pj,0,sizeof pj);memset(fg,0,sizeof fg);
 px=(chkr>=0)?(float)(chkc[chkr]*TS+4):64.f;py=13*TS-28;dead=0;
 B*b=&bs;if(b->alive&&b->awake){b->awake=0;b->hp=b->mhp;b->x=(float)(BR*TS-48-60);b->vx=-1;b->inv=0;b->t=0;b->ft=cur==8?210:diffiv(cur==7?180:120);}haveSafe=0;snapshot();}
static void pickvar(int n){LARGE_INTEGER t;QueryPerformanceCounter(&t);int r=(int)((unsigned)(t.QuadPart/997+rand()+tick)&0x7fffffff);
 /* не повторяем вариант, который был в прошлый раз */
 lvar=lvprev[n%10]?(lvprev[n%10]-1+1+r%(LVARS-1))%LVARS:r%LVARS;lvprev[n%10]=lvar+1;}
static void startlevel(int n){pickvar(n);cur=n;theme(n);reset();setmusic(n);state=ST_PLAY;mclick=0;}
static void kill(void){if(dead||devOn)return;dead=1;play(S_DIE);emit(px+12,py+14,30,RGB(90,160,255));}
static void hurt(void){if(pinv>0||dead||devOn)return;if(--php<=0){php=0;kill();return;}pinv=80;vy=-6;play(S_HURT);emit(px+12,py+14,10,RGB(255,90,90));}
static void volchg(int d){int v=vol+d;if(v<0)v=0;if(v>10)v=10;if(v!=vol){vol=v;setvol();save();}volT=70;}
static void keys(void){if(GetForegroundWindow()!=hwg){memset(kd,0,sizeof kd);memset(pr,0,sizeof pr);return;}
 for(int v=8;v<256;v++){int n=(GetAsyncKeyState(v)&0x8000)!=0;pr[v]=n&&!kd[v];kd[v]=n;}}
static void addfx(int type,float x,float y,int val,int life,int fl,int fr,int et){for(int i=0;i<48;i++)if(fxs[i].life<=0){fxs[i]=(Fx){type,0,life,val,fl,fr,et,x,y};return;}}
static void puff(float x,float y,float vx,float vy,int life,float r,COLORREF c,int kind){for(int i=0;i<160;i++)if(pf[i].life<=0){pf[i]=(Pf){x,y,vx,vy,life,life,kind,r,c};return;}}
static void killEn(E*e){e->alive=0;score+=2;mobc+=2;addfx(1,e->x,e->y,2,70,e->vx>0,(tick/10)%2,e->type);
 for(int k=0;k<6;k++)puff(e->x+14+(k<3?-9:9),e->y+17,(k<3?-1:1)*(0.5f+0.3f*(k%3)),-0.4f-0.15f*(k%2),26,5.f,RGB(214,190,150),0);play(S_STOMP);}
static void waveAt(float cx,float cy,float R){for(int i=0;i<ne;i++){E*q=&en[i];if(!q->alive)continue;float ddx=q->x+14-cx,ddy=q->y+10-cy;if(ddx*ddx+ddy*ddy<=R*R)killEn(q);}addfx(2,cx,cy,(int)R,24,0,0,0);}
static void pitfall(void){if(devOn||(up[9]>0&&!planUsed)){if(!devOn)planUsed=1;px=haveSafe?lsx:64.f;py=haveSafe?lsy:(float)(13*TS-28);vx=vy=0;pinv=90;standing=-1;
  emit(px+12,py+14,16,RGB(160,220,255));play(S_GEM);if(!devOn){toast=110;toastT=L"Всё идёт по плану!";}snapshot();}else kill();}
static void fxupdate(void){
 for(int i=0;i<48;i++)if(fxs[i].life>0){Fx*f=&fxs[i];f->t++;
  if(f->type==1&&f->t>=14&&f->t<=46&&f->t%3==0){for(int k=0;k<2;k++)puff(f->x+14+(float)(rand()%14-7),f->y+8,(rand()%100-50)/120.f,-0.5f-(rand()%50)/100.f,34,(float)(4+rand()%4),RGB(245,185,215),1);
   if(f->t%6==0)puff(f->x+14+(float)(rand()%20-10),f->y+6,(rand()%100-50)/40.f,-1.2f-(rand()%60)/50.f,24,2.f,RGB(255,255,255),2);}
  if(f->t>=f->life)f->life=0;}
 for(int i=0;i<160;i++)if(pf[i].life>0){Pf*p=&pf[i];p->x+=p->vx;p->y+=p->vy;if(p->kind==0){p->vx*=0.94f;p->vy*=0.94f;}else if(p->kind==1)p->vy*=0.97f;else p->vy+=0.05f;p->life--;}}
static void toggleDev(void){if(!devOn){sv_coins=coins;sv_unl=unl;memcpy(sv_best,best,sizeof best);memcpy(sv_up,up,sizeof up);sv_own=skinown;sv_sel=skinsel;devOn=1;coins=9999;unl=10;toast=160;toastT=L"Режим разработчика: ВКЛ";}
 else{coins=sv_coins;unl=sv_unl;memcpy(best,sv_best,sizeof best);memcpy(up,sv_up,sizeof up);skinown=sv_own;skinsel=sv_sel;devOn=0;toast=160;toastT=L"Режим разработчика: ВЫКЛ";}}
static void bossupd(void){B*b=&bs;if(!b->alive)return;
 if(!b->awake){if(px>AWAKE*TS){b->awake=1;banner=170;usemus(101);}else return;}
 b->t++;if(b->inv>0)b->inv--;
 float sp=b->spd+(b->mhp-b->hp)*1.2f/b->mhp,dir=b->vx>=0?1.f:-1.f;
 if(b->kind==2&&b->inv==0&&fabsf(px-b->x)<260){dir=px>b->x?1.f:-1.f;sp*=1.6f;}
 b->x+=dir*sp;float lo=(float)(BL*TS),hi=(float)(BR*TS-48);
 if(b->x<lo){b->x=lo;dir=1;}if(b->x>hi){b->x=hi;dir=-1;}b->vx=dir;
 if(b->kind==1){if(b->y>=372&&b->t%70==0)b->vy=-9.5f;b->vy+=0.5f;b->y+=b->vy;if(b->y>=372){b->y=372;b->vy=0;}}
 else if(b->kind==3)b->y=356+sinf(b->t*.07f)*16;else b->y=372;
 if(--b->ft<=0){int iv=150-9*cur-(b->mhp-b->hp)*3;if(iv<48)iv=48;if(cur==2)iv=iv*3/2;if(cur==7)iv=180;b->ft=cur==8?210:diffiv(iv); /* Король призраков: раз в 3,5 с */int n=1+(cur>=4)+(cur>=8);
  for(int k=0;k<n;k++)for(int q=0;q<24;q++)if(pj[q].life<=0){Pj*p=&pj[q];p->x=b->x+24;p->y=b->y+20;float sd=px>b->x?1.f:-1.f;
   p->vx=sd*(2.6f+0.15f*cur)*(1.f-0.18f*k);p->arc=(b->kind!=3);p->vy=p->arc?-5.5f-k*1.5f:(k-(n-1)*.5f)*0.9f;p->life=300;p->ox=p->x;p->oy=p->y;break;}
  play(S_STOMP);}
 if(b->inv==0&&px+24>b->x&&px<b->x+48&&py+28>b->y&&py<b->y+44){
  if(vy>0&&py+28<b->y+20){b->hp-=up[6]?2:1;b->inv=60;vy=-10;play(S_STOMP);emit(b->x+24,b->y+10,18,RGB(255,255,255));
   if(b->hp<=0){b->alive=0;usemus(cur);play(S_WIN);memset(pj,0,sizeof pj);for(int i=0;i<6;i++)emit(b->x+24,b->y+22,14,RGB(rand()%200+55,rand()%200+55,rand()%200+55));}}
  else hurt();}}
static void toTitle(void){state=ST_TITLE;theme(0);tfocus=0;usemus(menumus());}
static void goLevels(void){state=ST_MENU;usemus(menumus());}
static void updplay(void){
 if(pr[VK_ESCAPE]){static wchar_t msg[48];int k=keepmobs();if(k){wsprintfW(msg,tr(L"+%d монет с мобов"),k);toast=140;toastT=msg;}sel=cur;goLevels();return;}
 if(banner>0)banner--;if(pinv>0)pinv--;if(cpT>0)cpT--;
 if(dead){if(++dead>70){lives--;if(lives<=0)reset();else respawn();usemus(cur);}return;}
 if(won){winT++;if(winT>170||pr[VK_RETURN]||pr[VK_SPACE]){sel=cur<9?cur+1:cur;goLevels();}return;}
 int l=kd[VK_LEFT]||kd['A'],r=kd[VK_RIGHT]||kd['D'],j=kd[VK_SPACE]||kd[VK_UP]||kd['W'];
 int pjmp=pr[VK_SPACE]||pr[VK_UP]||pr['W'];float spd=4+0.5f*up[3];
 for(int i=0;i<nmp;i++){MP*m=&mp[i];float o=m->x;m->x+=m->sp;if(m->x>m->x1){m->x=m->x1;m->sp=-fabsf(m->sp);}else if(m->x<m->x0){m->x=m->x0;m->sp=fabsf(m->sp);}m->dx=m->x-o;}
 if(standing>=0&&onground){px+=mp[standing].dx;if(hit(px,py,24,28))px-=mp[standing].dx;}
 vx=0;if(l){vx=-spd;face=-1;}if(r){vx=spd;face=1;}
 if(onground)dj=1;
 if(j&&onground){vy=-(11.5f+0.75f*up[4]);play(S_JUMP);emit(px+12,py+28,6,RGB(240,240,240));}
 else if(pjmp&&!onground&&dj&&up[1]){dj=0;vy=-10.5f;play(S_JUMP);emit(px+12,py+28,8,RGB(160,220,255));}
 if(!j&&vy<-4)vy=-4;
 vy+=0.55f;if(vy>12)vy=12;
 int s=vx<0?-1:1;for(int i=0;i<fabsf(vx);i++){if(!hit(px+s,py,24,28))px+=s;else break;}
 float pv=vy,feet0=py+28;onground=0;standing=-1;int n=(int)ceilf(fabsf(vy));if(n<1)n=1;float st=vy/n;
 for(int i=0;i<n;i++){if(!hit(px,py+st,24,28))py+=st;else{if(vy>0){onground=1;if(pv>7)emit(px+12,py+28,6,RGB(240,240,240));}vy=0;break;}}
 {float f1=py+28;for(int i=0;i<nmp;i++){MP*m=&mp[i];if(pv>=0&&feet0<=m->y+4&&f1>=m->y&&px+24>m->x&&px<m->x+m->w){py=m->y-28;vy=0;onground=1;standing=i;break;}}}
 if(onground&&standing<0){int rr=(int)((py+29)/TS);if(solid((int)((px-6)/TS),rr)&&solid((int)((px+12)/TS),rr)&&solid((int)((px+30)/TS),rr)){lsx=px;lsy=py;haveSafe=1;}}
 int tx=(int)((px+12)/TS),ty=(int)((py+14)/TS);
 {int R=up[2]?5:1;for(int yy=ty-R;yy<=ty+R;yy++)for(int xx=tx-R;xx<=tx+R;xx++){if(xx<0||xx>=LW||yy<0||yy>=LH||L[yy][xx]!='o')continue;
   float ddx=(float)(xx*TS+16)-(px+12),ddy=(float)(yy*TS+16)-(py+14),dd=ddx*ddx+ddy*ddy;
   if(dd<24.f*24.f){L[yy][xx]='.';score++;play(S_GEM);emit((float)(xx*TS+16),(float)(yy*TS+16),10,RGB(255,220,60));addfx(0,(float)(xx*TS+16),(float)(yy*TS+8),1,45,0,0,0);}
   else if(up[2]&&dd<150.f*150.f){L[yy][xx]='.';for(int q=0;q<96;q++)if(fg[q].t<=0){fg[q].x=(float)(xx*TS+16);fg[q].y=(float)(yy*TS+16);fg[q].ox=fg[q].x;fg[q].oy=fg[q].y;fg[q].t=1;break;}}}}
 for(int q=0;q<96;q++)if(fg[q].t>0){FG*g=&fg[q];float ddx=(px+12)-g->x,ddy=(py+14)-g->y,dd=sqrtf(ddx*ddx+ddy*ddy);float sp=6.f+g->t*0.5f;if(sp>16)sp=16;g->t++;
   if(dd<sp+10){g->t=0;score++;play(S_GEM);emit(g->x,g->y,6,RGB(255,220,60));addfx(0,g->x,g->y-8,1,45,0,0,0);}else{g->x+=ddx/dd*sp;g->y+=ddy/dd*sp;}}
 {int sx0=(int)((px+4)/TS),sx1=(int)((px+20)/TS);if(py+28>12*TS+14&&py<13*TS)for(int c=sx0;c<=sx1;c++)if(c>=0&&c<LW&&L[12][c]=='S')hurt();}
 for(int k=0;k<3;k++)if(chkr<k&&px>chkc[k]*TS){chkr=k;cpT=100;play(S_GEM);emit(px+12,py,14,RGB(120,255,140));}
 for(int i=0;i<ne;i++){E*e=&en[i];if(!e->alive)continue;e->t++;
  if(e->type==1){e->x+=e->vx;if(fabsf(e->x-e->x0)>90)e->vx=-e->vx;e->y=e->y0+sinf(e->t*.06f)*26;}
  else{float nx=e->x+e->vx;int ahead=(int)((e->vx>0?nx+28:nx)/TS);int wall=solid(ahead,(int)((e->y+8)/TS)),pit=!solid(ahead,(int)((e->y+22)/TS));
   /* шипастый моб у края ямы с шансом 50% идёт дальше и падает */
   if(!e->fall&&e->type==2&&pit&&!wall&&rand()%2)e->fall=1;
   if(e->fall){if(!wall)e->x=nx;if(!solid((int)((e->x+14)/TS),(int)((e->y+22)/TS))){e->fvy+=0.5f;e->y+=e->fvy;if(e->y>LH*TS){e->alive=0;continue;}}}
   else if(wall||pit)e->vx=-e->vx;else e->x=nx;}
  if(px+24>e->x&&px<e->x+28&&py+28>e->y&&py<e->y+20){
   int top=(vy>0&&py+28<e->y+14);
   if(top&&(e->peace||e->type!=2||hcharge>0)){float ex=e->x+14,ey=e->y+10;killEn(e);vy=-8;if(up[8])waveAt(ex,ey,90.f+55.f*up[8]);}
   else if(!e->peace)hurt();}}
 for(int q=0;q<24;q++)if(pj[q].life>0){Pj*p=&pj[q];p->x+=p->vx;p->y+=p->vy;if(p->arc)p->vy+=0.22f;p->life--;
  if(solid((int)(p->x/TS),(int)(p->y/TS))||p->y>LH*TS)p->life=0;
  else if(px+24>p->x-6&&px<p->x+6&&py+28>p->y-6&&py<p->y+6){p->life=0;hurt();}}
 bossupd();
 if(py>LH*TS+60)pitfall();
 if(!dead&&!bs.alive&&px>FLAGC*TS-10){won=1;winT=0;for(int i=0;i<5;i++)emit(px+12,py,12,RGB(rand()%200+55,rand()%200+55,rand()%200+55));
  int first=(best[cur]==0);gain=(int)((score+(first?40+10*cur:15+4*cur))*(1.f+0.25f*up[5]));
  coins+=gain;if(score+1>best[cur])best[cur]=score+1;if(cur<9&&unl<cur+2)unl=cur+2;save();}}
/* ---------- menu ---------- */
#define MOX ((VW-640)/2)
#define MOY ((VH-480)/2)
#define CX(i) (MOX+36+((i)%5)*116)
#define CY(i) (MOY+96+((i)/5)*112)
#define RY(i) (MOY+92+(i)*44)
static int pressT,pressDy;
static int inr(int x,int y,int w,int h){return mx>=x&&mx<x+w&&my>=y&&my<y+h;}
static int bw(int i){int m=modes[i];return m==0?106:m==1920?96:m==200?86:78;}
static int sbx(int i){int x=MOX+170;for(int k=0;k<i;k++)x+=bw(k)+6;return x;}
static void mkmenubg(void){if(menubm)DeleteObject(menubm);menubm=CreateCompatibleBitmap(gdc,VW,VH);HDC t=CreateCompatibleDC(gdc);HBITMAP o=(HBITMAP)SelectObject(t,menubm);
 for(int y=0;y<VH;y+=4)rect(t,0,y,VW,4,lerp(RGB(20,25,70),RGB(90,45,120),(float)y/VH));
 for(int k=0;k<110;k++){int sz=1+((k*7)%5==0);rect(t,(k*89+k*k*3)%VW,(k*47+k*13)%VH,sz+1,sz+1,RGB(200,210,255));}
 SelectObject(t,o);DeleteDC(t);}
static void rebuf(void){if(bbm){SelectObject(mdc,hdef);DeleteObject(bbm);}bbm=CreateCompatibleBitmap(gdc,VW,VH);SelectObject(mdc,bbm);SetStretchBltMode(mdc,COLORONCOLOR);mkmenubg();mksky();}
static void layout(void){RECT c;GetClientRect(hwg,&c);if(c.right<=0||c.bottom<=0)return;float asp=(float)c.right/c.bottom;int nw,nh;
 if(asp>=4.f/3){nh=BH;nw=(int)(BH*asp+.5f);if(nw>1800)nw=1800;}else{nw=BW;nh=(int)(BW/asp+.5f);if(nh>900)nh=900;}
 dw=c.right;dh=c.bottom;dx=0;dy=0;if(nw!=VW||nh!=VH){VW=nw;VH=nh;rebuf();}}
static void applysize(void){int sm=modes[scr];int sw=GetSystemMetrics(SM_CXSCREEN),sh=GetSystemMetrics(SM_CYSCREEN);
 if(sm==0){SetWindowLongW(hwg,GWL_STYLE,WS_POPUP|WS_VISIBLE);SetWindowPos(hwg,HWND_TOP,0,0,sw,sh,SWP_FRAMECHANGED|SWP_SHOWWINDOW);}
 else if(sm==1920){SetWindowLongW(hwg,GWL_STYLE,WS_POPUP|WS_VISIBLE);SetWindowPos(hwg,HWND_TOP,(sw-1920)/2,(sh-1080)/2,1920,1080,SWP_FRAMECHANGED|SWP_SHOWWINDOW);}
 else{DWORD st=WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX;RECT r={0,0,BW*sm/100,BH*sm/100};AdjustWindowRect(&r,st,0);int ww=r.right-r.left,wh=r.bottom-r.top,x=(sw-ww)/2,y=(sh-wh)/2;if(y<0)y=0;
  SetWindowLongW(hwg,GWL_STYLE,st|WS_VISIBLE);SetWindowPos(hwg,HWND_TOP,x,y,ww,wh,SWP_FRAMECHANGED|SWP_SHOWWINDOW);}
 layout();RECT c;GetClientRect(hwg,&c);PatBlt(gdc,0,0,c.right,c.bottom,BLACKNESS);}
static void setscr(int i){if(i<0||i>=nm)return;if(modes[i])lastw=i;scr=i;applysize();save();}
static void resetprog(void){if(devOn)toggleDev();for(int k=0;k<3;k++){dunl[k]=1;memset(dbest[k],0,sizeof dbest[k]);}unl=1;memset(best,0,sizeof best);coins=0;memset(up,0,sizeof up);skinown=0;skinsel=0;memset(wal,0,sizeof wal);sel=0;save();toast=140;toastT=L"Прогресс сброшен";}
/* title screen */
static void trect(int i,int*x,int*y,int*w,int*h){int t=MOY;*w=260;*h=40;
 switch(i){case 0:*x=VW/2-130;*y=t+322;break;case 1:*x=VW/2-130;*y=t+368;break;case 2:*x=VW/2-130;*y=t+414;break;case 6:*x=VW/2+138;*y=t+322;*w=160;break;
  case 3:*x=14;*y=14;*w=130;*h=38;break;case 4:*x=VW-14-48-56;*y=56;*w=48;*h=48;break;default:*x=VW-14-48;*y=56;*w=48;*h=48;}}
static void titleact(int i){switch(i){
 case 0:state=ST_MENU;sel=unl-1>9?9:unl-1;break;
 case 1:save();toast=140;toastT=L"Прогресс сохранён";break;
 case 2:modal=1;modalSel=1;break;
 case 3:prevState=ST_TITLE;state=ST_SHOP;tab=0;shsel=0;break;
 case 4:state=ST_MUS;musSel=mtrack;break;
 case 6:openTg();break;
 default:state=ST_SET;setfocus=0;editNick=0;break;}}
static void updtitle(void){
 if(pr[VK_DOWN])tfocus=tfocus==6?1:(tfocus+1)%6;if(pr[VK_UP])tfocus=tfocus==6?5:(tfocus+5)%6;
 if(pr[VK_RIGHT]&&tfocus==0)tfocus=6;else if(pr[VK_LEFT]&&tfocus==6)tfocus=0;
 if(pr[VK_RIGHT]&&tfocus>=3&&tfocus<6)tfocus=3+(tfocus-3+1)%3;if(pr[VK_LEFT]&&tfocus>=3&&tfocus<6)tfocus=3+(tfocus-3+2)%3;
 if(pr[VK_RETURN]||pr[VK_SPACE]){titleact(tfocus);return;}
 if(mmove){for(int i=0;i<7;i++){int x,y,w,h;trect(i,&x,&y,&w,&h);if(inr(x,y,w,h))tfocus=i;}mmove=0;}
 if(mclick){for(int i=0;i<7;i++){int x,y,w,h;trect(i,&x,&y,&w,&h);if(inr(x,y,w,h)){tfocus=i;mclick=0;titleact(i);return;}}mclick=0;}}
/* level select */
static void setdiff(int n){if(n==diff)return;int*u=devOn?&sv_unl:&unl,*b=devOn?sv_best:best;
 int o=diff;dunl[diff]=*u;memcpy(dbest[diff],b,sizeof best);diff=n;*u=dunl[n];
 if(devOn){wal[o].c=sv_coins;memcpy(wal[o].up,sv_up,sizeof sv_up);wal[o].own=sv_own;wal[o].sel=sv_sel;sv_coins=wal[n].c;memcpy(sv_up,wal[n].up,sizeof sv_up);sv_own=wal[n].own;sv_sel=wal[n].sel;}
 else{wget(&wal[o]);wput(&wal[n]);}memcpy(b,dbest[n],sizeof best);
 if(sel>unl-1)sel=unl-1;save();}
static void updmenu(void){
 if(pr[VK_ESCAPE]){toTitle();return;}
 if(pr[VK_RIGHT]&&sel<9)sel++;if(pr[VK_LEFT]&&sel>0)sel--;if(pr[VK_UP]&&sel>=5)sel-=5;if(pr[VK_DOWN]&&sel<5)sel+=5;
 if(pr['S']){prevState=ST_MENU;state=ST_SHOP;tab=0;shsel=0;return;}
 if(pr[VK_TAB])setdiff((diff+1)%3);
 if((pr[VK_RETURN]||pr[VK_SPACE])&&sel<unl){startlevel(sel);return;}
 if(mmove){for(int i=0;i<10;i++)if(inr(CX(i),CY(i),104,96))sel=i;mmove=0;}
 if(mclick){
  if(inr(14,14,120,38)){toTitle();mclick=0;return;}
  if(inr(144,14,130,38)){prevState=ST_MENU;state=ST_SHOP;tab=0;shsel=0;mclick=0;return;}
  for(int i=0;i<3;i++)if(inr(VW/2-235+i*160,MOY+376,150,36)){setdiff(i);mclick=0;return;}
  for(int i=0;i<10;i++)if(inr(CX(i),CY(i),104,96)){sel=i;if(i<unl){startlevel(i);return;}}mclick=0;}}
/* shop */
static int price(int i){return up[i]<IT[i].mx?IT[i].p[up[i]]:-1;}
static int shopn(void){return tab==0?7:tab==1?3:6;}
static void shopact(int row){
 if(tab<2){int i=tab==0?row:7+row;int c=price(i);if(c<0||coins<c){play(S_HURT);return;}coins-=c;up[i]++;play(S_GEM);save();return;}
 int k=row;if(k==0||(skinown&(1<<k))){skinsel=k;play(S_GEM);save();return;}
 if(coins<75){play(S_HURT);return;}coins-=75;skinown|=1<<k;skinsel=k;play(S_GEM);save();}
static void updshop(void){
 if(pr[VK_ESCAPE]){state=prevState;return;}
 if(pr[VK_RIGHT]){tab=(tab+1)%3;shsel=0;}if(pr[VK_LEFT]){tab=(tab+2)%3;shsel=0;}
 int n=shopn();if(pr[VK_DOWN]&&shsel<n-1)shsel++;if(pr[VK_UP]&&shsel>0)shsel--;
 if(pr[VK_RETURN]||pr[VK_SPACE])shopact(shsel);
 if(mmove){for(int i=0;i<n;i++)if(inr(MOX+28,RY(i),584,40))shsel=i;mmove=0;}
 if(mclick){
  for(int i=0;i<3;i++)if(inr(MOX+28+i*196,MOY+52,190,30)){tab=i;shsel=0;mclick=0;return;}
  if(inr(VW/2-90,MOY+426,180,38)){state=prevState;mclick=0;return;}
  for(int i=0;i<n;i++)if(inr(MOX+28+584-116,RY(i)+6,108,28)){shsel=i;shopact(i);mclick=0;return;}
  mclick=0;}
 msave=0;}
/* settings */
static int validNick(wchar_t c){return (c>='0'&&c<='9')||(c>='A'&&c<='Z')||(c>='a'&&c<='z')||(c>=0x410&&c<=0x44F)||c==0x401||c==0x451||c==0x404||c==0x454||c==0x406||c==0x456||c==0x407||c==0x457||c==0x490||c==0x491||c==' '||c=='_'||c=='-';}
static void updset(void){
 if(editNick){for(int q=0;q<chn;q++){wchar_t c=chq[q];int n=(int)wcslen(nick);if(c==8){if(n>0)nick[n-1]=0;}else if(validNick(c)&&n<16){nick[n]=c;nick[n+1]=0;}}}
 chn=0;
 if(editNick){if(pr[VK_ESCAPE]||pr[VK_RETURN]){editNick=0;save();return;}
  if(mclick&&!inr(MOX+190,MOY+246,260,36)){editNick=0;save();}else{mclick=0;mmove=0;return;}}
 if(pr[VK_ESCAPE]){state=ST_TITLE;return;}
 if(pr[VK_DOWN]&&setfocus<SF_BACK)setfocus++;if(pr[VK_UP]&&setfocus>-1)setfocus--;
 int dl=(pr[VK_RIGHT]?1:0)-(pr[VK_LEFT]?1:0);
 if((setfocus==-1&&(dl||pr[VK_RETURN]||pr[VK_SPACE]))||(mclick&&inr(VW-144,10,130,36))){lang^=1;webLang(lang);mclick=0;save();return;}
 if(dl){if(setfocus==0)setscr((scr+dl+nm)%nm);else if(setfocus==1){hzi=(hzi+dl+6)%6;save();}
  else if(setfocus==2){int v=vol+dl;if(v<0)v=0;if(v>10)v=10;if(v!=vol){vol=v;setvol();save();}}
  else if(setfocus==4){int v=zi+dl;if(v<0)v=0;if(v>5)v=5;if(v!=zi){zi=v;save();}}}
 if(pr[VK_RETURN]||pr[VK_SPACE]){if(setfocus==3)editNick=1;else if(setfocus==5){modal=2;modalSel=1;}else if(setfocus==SF_BACK){state=ST_TITLE;return;}else if(setfocus==6){openPad();return;}}
 if(mclick){
  for(int i=0;i<nm;i++)if(inr(sbx(i),MOY+74,bw(i),34)){setfocus=0;setscr(i);mclick=0;return;}
  for(int i=0;i<6;i++)if(inr(MOX+170+i*70,MOY+134,64,34)){setfocus=1;hzi=i;save();mclick=0;return;}
  if(inr(MOX+190,MOY+246,260,36)){setfocus=3;editNick=1;mclick=0;return;}
  for(int i=0;i<6;i++)if(inr(MOX+170+i*70,MOY+298,64,34)){setfocus=4;zi=i;save();mclick=0;return;}
  if(SF_BACK==7&&inr(MOX+310,MOY+352,220,38)){setfocus=6;mclick=0;openPad();return;}
  if(inr(RSTX,MOY+352,220,38)){setfocus=5;modal=2;modalSel=1;mclick=0;return;}
  if(inr(VW/2-90,MOY+412,180,40)){state=ST_TITLE;mclick=0;return;}
  mclick=0;}
 if(mdown&&inr(MOX+170,MOY+194,290,34)){int v=(mx-(MOX+190)+12)/24;if(v<0)v=0;if(v>10)v=10;setfocus=2;if(v!=vol){vol=v;setvol();}}
 if(msave){save();msave=0;}}
/* music */
static void updmus(void){
 if(pr[VK_ESCAPE]){state=ST_TITLE;return;}
 if(pr[VK_DOWN]&&musSel<3)musSel++;if(pr[VK_UP]&&musSel>0)musSel--;
 if(pr[VK_RETURN]||pr[VK_SPACE]){mtrack=musSel;save();setmusic(menumus());}
 if(mmove){for(int i=0;i<4;i++)if(inr(VW/2-250,MOY+92+i*66,500,58))musSel=i;mmove=0;}
 if(mclick){for(int i=0;i<4;i++)if(inr(VW/2-250,MOY+92+i*66,500,58)){musSel=i;mtrack=i;save();mclick=0;setmusic(menumus());return;}
  if(inr(VW/2-90,MOY+416,180,40)){state=ST_TITLE;mclick=0;return;}mclick=0;}
 msave=0;}
/* confirmation dialog */
static void updmodal(void){
 if(pr[VK_LEFT]||pr[VK_RIGHT]||pr[VK_TAB])modalSel^=1;
 if(pr[VK_ESCAPE]){modal=0;return;}
 int yes=0,no=0;
 if(pr[VK_RETURN]||pr[VK_SPACE]){if(modalSel==0)yes=1;else no=1;}
 if(mclick){if(inr(VW/2-150,VH/2+16,130,40))yes=1;else if(inr(VW/2+20,VH/2+16,130,40))no=1;mclick=0;}
 mmove=0;
 if(no)modal=0;
 if(yes){int m=modal;modal=0;if(m==1){keepmobs();save();DestroyWindow(hwg);}else resetprog();}}
/* ---------- boss drawing ---------- */
static void eye(HDC d,int x,int y,int f){rect(d,x,y,9,10,RGB(255,255,255));rect(d,x+(f>0?4:1),y+3,4,5,RGB(20,20,40));}
static void drawBoss(HDC d,int ty,int X,int Y,int f,int t){
 switch(ty){
 case 0:ell(d,X,Y+10,48,34,RGB(60,190,80));ell(d,X+6,Y+14,18,10,RGB(140,235,150));eye(d,X+11,Y+18,f);eye(d,X+28,Y+18,f);rect(d,X+16,Y+34,16,3,RGB(20,70,30));
  rect(d,X+12,Y+2,24,8,RGB(255,215,0));rect(d,X+12,Y-4,5,6,RGB(255,215,0));rect(d,X+21,Y-6,6,8,RGB(255,215,0));rect(d,X+31,Y-4,5,6,RGB(255,215,0));break;
 case 1:for(int i=0;i<3;i++)rect(d,X+6+i*14,Y+38,4,6+((t/6+i)%2)*2,RGB(70,45,15));
  ell(d,X,Y+8,48,34,RGB(190,140,40));ell(d,X+4,Y+10,40,26,RGB(230,180,60));rect(d,X+23,Y+10,2,26,RGB(120,80,20));
  ell(d,X+(f>0?30:2),Y+14,16,16,RGB(100,70,20));rect(d,X+(f>0?42:4),Y+4,4,12,RGB(240,230,200));rect(d,X+(f>0?36:8),Y+19,5,5,RGB(255,255,255));break;
 case 2:ell(d,X-4,Y+16,14,24,RGB(220,235,250));ell(d,X+38,Y+16,14,24,RGB(220,235,250));ell(d,X+2,Y+4,44,40,RGB(235,245,255));
  ell(d,X+9,Y+12,30,22,RGB(70,110,170));eye(d,X+11,Y+15,f);eye(d,X+27,Y+15,f);rect(d,X+16,Y+30,16,3,RGB(240,250,255));
  poly3(d,X+10,Y+6,X+14,Y-4,X+18,Y+6,RGB(150,210,250));poly3(d,X+30,Y+6,X+34,Y-4,X+38,Y+6,RGB(150,210,250));break;
 case 3:ell(d,X+10,Y+16,28,28,RGB(250,235,200));ell(d,X,Y,48,28,RGB(220,50,60));ell(d,X+7,Y+5,11,8,RGB(255,255,255));ell(d,X+28,Y+7,12,9,RGB(255,255,255));ell(d,X+19,Y+1,8,6,RGB(255,255,255));
  eye(d,X+14,Y+24,f);eye(d,X+25,Y+24,f);rect(d,X+18,Y+37,12,3,RGB(110,60,40));break;
 case 4:for(int i=0;i<3;i++){rect(d,X+8+i*12,Y+38,3,6,RGB(160,50,20));}
  rect(d,X+14,Y+4,3,12,RGB(200,60,20));rect(d,X+31,Y+4,3,12,RGB(200,60,20));
  ell(d,X+6,Y+14,36,28,RGB(240,90,30));ell(d,X-6,Y+8,20,18,RGB(255,140,40));ell(d,X+34,Y+8,20,18,RGB(255,140,40));
  rect(d,X+12,Y+2,7,7,RGB(255,255,255));rect(d,X+29,Y+2,7,7,RGB(255,255,255));rect(d,X+15,Y+4,3,4,RGB(20,20,40));rect(d,X+32,Y+4,3,4,RGB(20,20,40));
  rect(d,X+21,Y-2-(t/3%4)*2,6,8+(t/3%4)*2,RGB(255,220,60));break;
 case 5:{int fl=(t/5%2)*6;ell(d,X-10,Y+8-fl,28,18,RGB(80,40,130));ell(d,X+30,Y+8-fl,28,18,RGB(80,40,130));
  ell(d,X+10,Y+8,28,34,RGB(120,70,170));rect(d,X+13,Y,6,12,RGB(120,70,170));rect(d,X+29,Y,6,12,RGB(120,70,170));
  rect(d,X+15,Y+18,6,6,RGB(255,60,60));rect(d,X+27,Y+18,6,6,RGB(255,60,60));rect(d,X+18,Y+30,3,5,RGB(255,255,255));rect(d,X+27,Y+30,3,5,RGB(255,255,255));break;}
 case 6:{int sx[8]={22,22,-2,44,4,40,4,40},sy[8]={-3,41,20,20,2,2,36,36};for(int i=0;i<8;i++)rect(d,X+sx[i],Y+sy[i]+3,5,5,RGB(190,110,30));
  ell(d,X+(f>0?-6:42),Y+16,12,16,RGB(240,140,40));ell(d,X+2,Y+4,44,40,RGB(250,190,50));ell(d,X+8,Y+26,32,16,RGB(255,235,160));
  eye(d,X+(f>0?27:12),Y+12,f);rect(d,X+(f>0?34:8),Y+30,8,3,RGB(160,70,20));break;}
 case 7:ell(d,X+12,Y,24,22,RGB(170,230,250));ell(d,X+18,Y+5,12,15,RGB(120,230,90));rect(d,X+20,Y+10,3,4,RGB(20,20,40));rect(d,X+26,Y+10,3,4,RGB(20,20,40));
  ell(d,X,Y+14,48,22,RGB(150,155,170));ell(d,X+6,Y+16,36,8,RGB(200,205,220));
  for(int i=0;i<3;i++)rect(d,X+10+i*13,Y+28,6,4,(t/8%3==i)?RGB(255,230,80):RGB(70,70,90));break;
 case 8:ell(d,X+4,Y,40,34,RGB(235,240,255));rect(d,X+4,Y+16,40,20,RGB(235,240,255));
  for(int i=0;i<5;i++)ell(d,X+4+i*8,Y+30+((t/6+i)%2)*3,8,12,RGB(235,240,255));
  ell(d,X+12,Y+10,9,13,RGB(30,30,60));ell(d,X+28,Y+10,9,13,RGB(30,30,60));ell(d,X+20,Y+27,9,7,RGB(30,30,60));break;
 case 9:ell(d,X,Y,48,44,RGB(230,170,100));ell(d,X+3,Y+2,42,36,RGB(255,120,190));ell(d,X+17,Y+14,14,12,RGB(255,235,245));
  {COLORREF sc[4]={RGB(255,255,255),RGB(90,200,255),RGB(255,230,70),RGB(120,220,120)};for(int i=0;i<8;i++)rect(d,X+8+(i*11)%32,Y+6+(i*7)%26,5,2,sc[i%4]);}
  eye(d,X+6,Y+10,f);eye(d,X+33,Y+10,f);rect(d,X+18,Y+32,12,3,RGB(130,40,80));break;}}
static void drawBossL(HDC d,int lv,int X,int Y,int f,int t){ctr=(lv/10)%4;drawBoss(d,lv%10,X,Y,f,t);ctr=0;}
static void heart(HDC d,int x,int y,int sz,COLORREF c){ell(d,x,y,sz/2+1,sz/2+2,c);ell(d,x+sz/2-1,y,sz/2+1,sz/2+2,c);poly3(d,x,y+sz/3,x+sz,y+sz/3,x+sz/2,y+sz,c);}
static void icon(HDC d,int i,int x,int y){rect(d,x,y,32,32,RGB(20,22,55));COLORREF c=IT[i].c;
 switch(i){case 0:heart(d,x+4,y+5,24,c);break;
 case 1:poly3(d,x+16,y+3,x+4,y+15,x+28,y+15,c);poly3(d,x+16,y+15,x+4,y+27,x+28,y+27,c);break;
 case 2:rect(d,x+4,y+4,8,18,c);rect(d,x+20,y+4,8,18,c);ell(d,x+4,y+12,24,18,c);ell(d,x+12,y+14,8,8,RGB(20,22,55));rect(d,x+4,y+4,8,5,RGB(240,240,240));rect(d,x+20,y+4,8,5,RGB(240,240,240));break;
 case 3:rect(d,x+8,y+3,12,18,c);rect(d,x+8,y+19,22,10,c);rect(d,x+8,y+27,22,3,RGB(255,255,255));break;
 case 4:for(int k=0;k<4;k++)rect(d,x+5,y+4+k*6,22,3,c);rect(d,x+5,y+27,22,3,RGB(255,255,255));break;
 case 5:ell(d,x+3,y+3,26,26,c);ell(d,x+8,y+8,16,16,RGB(210,160,0));rect(d,x+14,y+11,4,10,c);break;
 case 6:rect(d,x+14,y+10,4,20,RGB(150,100,50));rect(d,x+5,y+3,22,10,c);rect(d,x+5,y+3,22,3,RGB(240,240,250));break;
 case 7:ell(d,x+3,y+6,26,22,RGB(88,112,70));rect(d,x+1,y+19,30,7,RGB(60,80,48));rect(d,x+3,y+19,26,2,RGB(120,150,95));star(d,x+16,y+14,6,RGB(255,215,0));break;
 case 8:ell(d,x+9,y+19,9,7,RGB(255,120,220));rect(d,x+16,y+7,2,16,RGB(255,120,220));rect(d,x+16,y+7,8,3,RGB(255,120,220));
  rect(d,x+3,y+13,2,8,RGB(110,230,255));rect(d,x+6,y+11,2,12,RGB(110,230,255));rect(d,x+26,y+13,2,8,RGB(110,230,255));rect(d,x+23,y+15,2,4,RGB(110,230,255));break;
 default:ell(d,x+2,y+11,13,13,RGB(150,150,165));ell(d,x+4,y+13,9,9,RGB(20,22,55));ell(d,x+17,y+11,13,13,RGB(150,150,165));ell(d,x+19,y+13,9,9,RGB(20,22,55));rect(d,x+14,y+16,4,2,RGB(150,150,165));break;}}
/* ---------- scenery ---------- */
static void cloud(HDC d,int x,int y,COLORREF c){ell(d,x,y+10,90,34,c);ell(d,x+20,y,50,34,c);ell(d,x+45,y+8,60,30,c);}
static int wrap(int i,int sp,int n,float f,int ox){int P=sp*n;return(((i*sp-(int)(ox*f))%P)+P)%P-90;}
static void farl(HDC d,int ox,int lv){
 switch(lv){
 case 0:case 9:for(int i=0;i<6;i++)cloud(d,wrap(i,330,6,.1f,ox),40+(i%3)*45,lv?RGB(255,240,250):RGB(255,255,255));break;
 case 1:ell(d,470,40,90,90,RGB(255,235,140));ell(d,482,52,66,66,RGB(255,248,190));break;
 case 2:for(int i=0;i<VW/260+3;i++){int x=wrap(i,260,VW/260+3,.15f,ox),o=(i%2)*40;poly3(d,x,430,x+130,150+o,x+260,430,RGB(205,225,245));poly3(d,x+100,205+o,x+130,150+o,x+160,205+o,RGB(255,255,255));}break;
 case 4:{int x=wrap(1,420,3,.15f,ox);poly3(d,x,430,x+160,170,x+320,430,RGB(70,25,30));ell(d,x+130,162,60,24,RGB(255,120,30));}break;
 case 7:case 8:for(int k=0;k<(lv==7?60:30);k++){int s=1+((tick/20+k)%7==0);rect(d,(k*89)%W,(k*47)%300,s+1,s+1,RGB(255,255,255));}
  if(lv==7){ell(d,80,70,90,90,RGB(200,120,90));ell(d,60,104,130,16,RGB(230,200,160));ell(d,440,120,50,50,RGB(120,170,230));}
  else ell(d,480,36,80,80,RGB(250,250,215));break;}}
static void nearl(HDC d,int ox,int lv){
 int NN=VW/170+3;for(int i=0;i<NN;i++){int x=wrap(i,170,NN,.45f,ox)+10,g=416;
  switch(lv){
  case 0:ell(d,x,g-26,50,34,RGB(75,170,95));break;
  case 1:rect(d,x,g-60,14,60,RGB(60,140,70));rect(d,x-10,g-42,10,6,RGB(60,140,70));rect(d,x-10,g-52,6,16,RGB(60,140,70));rect(d,x+14,g-34,10,6,RGB(60,140,70));rect(d,x+18,g-46,6,16,RGB(60,140,70));break;
  case 2:rect(d,x+20,g-8,5,8,RGB(90,60,40));poly3(d,x,g-6,x+22,g-70,x+44,g-6,RGB(50,120,110));poly3(d,x+12,g-45,x+22,g-70,x+32,g-45,RGB(255,255,255));break;
  case 3:rect(d,x+16,g-40,10,40,RGB(90,60,35));ell(d,x,g-90,44,60,RGB(30,110,55));ell(d,x+10,g-110,30,40,RGB(45,140,65));break;
  case 4:poly3(d,x,g,x+20,g-60,x+40,g,RGB(55,35,45));poly3(d,x+30,g,x+45,g-40,x+60,g,RGB(65,40,50));break;
  case 5:poly3(d,x,g,x+14,g-70,x+28,g,RGB(90,220,240));poly3(d,x+20,g,x+36,g-45,x+50,g,RGB(220,110,240));break;
  case 6:for(int j=0;j<3;j++)rect(d,x+j*10+(int)(sinf((tick+j*9)*.07f)*2),g-(40+j*10),5,40+j*10,RGB(40,160,90));break;
  case 7:rect(d,x,g-70,16,70,RGB(90,100,130));rect(d,x-6,g-76,28,8,RGB(120,130,165));rect(d,x+6,g-90,3,14,RGB(150,150,170));rect(d,x+4,g-94,7,5,((tick/20+i)%2)?RGB(255,80,80):RGB(110,40,40));break;
  case 8:rect(d,x,g-34,26,34,RGB(110,115,140));ell(d,x,g-46,26,24,RGB(110,115,140));rect(d,x+11,g-30,4,16,RGB(70,75,95));rect(d,x+6,g-25,14,4,RGB(70,75,95));break;
  case 9:rect(d,x+10,g-60,4,60,RGB(250,250,250));ell(d,x-6,g-100,40,40,RGB(255,90,150));ell(d,x+2,g-92,24,24,RGB(255,230,240));ell(d,x+8,g-86,12,12,RGB(255,90,150));break;}}}
static void amb(HDC d,int lv){
 for(int k=0;k<44;k++){int x=(k*97+(int)(sinf(tick*.02f+k)*20)+W*4)%W,y=(k*53+tick*(1+k%3))%H;
  switch(lv){
  case 2:rect(d,x,y,3,3,RGB(255,255,255));break;
  case 3:if((tick/10+k)%4)rect(d,x,150+(k*37)%250+(int)(sinf(tick*.03f+k)*10),3,3,RGB(255,240,120));break;
  case 4:rect(d,x,H-1-y,3,3,(k%2)?RGB(255,150,40):RGB(255,220,80));break;
  case 5:if((tick/12+k)%5==0)rect(d,(k*131)%W,(k*71)%400,3,3,RGB(220,200,255));break;
  case 6:ell(d,x,H-1-y,8,8,RGB(190,235,250));break;
  case 9:{COLORREF c[4]={RGB(255,255,255),RGB(90,200,255),RGB(255,230,70),RGB(120,220,120)};rect(d,x,y,3,6,c[k%4]);}break;}}}
/* ---------- draw ---------- */
#define LP(o,c) ((o)+((c)-(o))*A)
/* ---------- helpers for UI drawing ---------- */
static void ctext(HDC d,HFONT f,int cx,int y,const wchar_t*t,COLORREF c){SetTextAlign(d,TA_CENTER);txt(d,f,cx,y,t,c);SetTextAlign(d,TA_LEFT);}
static void ttxt(HDC d,HFONT f,int cx,int y,const wchar_t*t,COLORREF c,COLORREF o,int th){t=tr(t);SelectObject(d,f);SetTextAlign(d,TA_CENTER);SetTextColor(d,o);
 for(int a=-th;a<=th;a+=th)for(int b=-th;b<=th;b+=th)if(a||b)TextOutW(d,cx+a,y+b,t,(int)wcslen(t));
 SetTextColor(d,c);TextOutW(d,cx,y,t,(int)wcslen(t));SetTextAlign(d,TA_LEFT);}
static void btn(HDC d,int x,int y,int w,int h,const wchar_t*t,int sl,int prim){
 pressDy=((mdown||pressT>0)&&inr(x,y,w,h))?2:0;if(pressDy){x+=1;y+=2;w-=2;h-=2;}
 rect(d,x,y,w,h,sl?RGB(255,215,0):RGB(95,110,150));
 rect(d,x+2,y+2,w-4,h-4,(prim&&sl)?RGB(50,120,230):sl?RGB(70,100,175):RGB(46,60,96));
 rect(d,x+2,y+h-5,w-4,3,(prim&&sl)?RGB(35,90,190):RGB(34,45,76));
 if(t&&t[0])ctext(d,h>=36?fM:fS,x+w/2,y+(h-(h>=36?30:20))/2,t,RGB(255,255,255));}
static void drawcoins(HDC d){wchar_t b[24];wsprintfW(b,L"%d",coins);SelectObject(d,fM);SIZE z;GetTextExtentPoint32W(d,b,(int)wcslen(b),&z);
 int x=VW-14-z.cx;spr(d,&gem,x-30,10);SetTextAlign(d,TA_LEFT);txt(d,fM,x,12,b,RGB(255,215,0));}
static void clefIcon(HDC d,int x,int y,COLORREF c){for(int r=0;r<40;r++){int q=0;while(q<22){if(CLEF[r][q]=='#'){int e=q;while(e<22&&CLEF[r][e]=='#')e++;rect(d,x+q,y+r,e-q,1,c);q=e;}else q++;}}}
static void gearIcon(HDC d,int cx,int cy,int r,COLORREF c,COLORREF bg){POINT p[32];int n=0;static const float o[4]={-0.30f,-0.17f,0.17f,0.30f},rr[4]={0.72f,1.f,1.f,0.72f};
 for(int i=0;i<8;i++){float a=i*0.785398f;for(int k=0;k<4;k++){p[n].x=cx+(int)(cosf(a+o[k])*r*rr[k]);p[n].y=cy+(int)(sinf(a+o[k])*r*rr[k]);n++;}}
 SelectObject(d,GetStockObject(DC_BRUSH));SelectObject(d,GetStockObject(NULL_PEN));SetDCBrushColor(d,c);Polygon(d,p,n);ell(d,cx-r/3,cy-r/3,2*(r/3),2*(r/3),bg);}
static void drawHero(HDC d,int x,int y,int flip,int fr){Spr*s=heroSpr(skinsel,flip,fr);spr(d,s,x-(skinsel?4:0),y);}
static void drawHeroBig(HDC d,int cx,int feet,int k){Spr*s=heroSpr(skinsel,0,0);int w=s->w*k,h=s->h*k;SelectObject(sdc,s->b);TransparentBlt(d,cx-w/2,feet-h,w,h,sdc,0,0,s->w,s->h,RGB(255,0,255));}
/* ---------- effects drawing ---------- */
#define FXW 96
#define FXH 72
static HDC fxdc,bdc;static HBITMAP fxbm,bblk;static DWORD*fxp;
static void fxinit(void){BITMAPINFO bi;memset(&bi,0,sizeof bi);bi.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);bi.bmiHeader.biWidth=FXW;bi.bmiHeader.biHeight=-FXH;bi.bmiHeader.biPlanes=1;bi.bmiHeader.biBitCount=32;bi.bmiHeader.biCompression=BI_RGB;
 fxdc=CreateCompatibleDC(gdc);fxbm=CreateDIBSection(gdc,&bi,DIB_RGB_COLORS,(void**)&fxp,NULL,0);SelectObject(fxdc,fxbm);SetBkMode(fxdc,TRANSPARENT);SetStretchBltMode(fxdc,COLORONCOLOR);
 bdc=CreateCompatibleDC(gdc);DWORD z=0;bblk=CreateBitmap(1,1,1,32,&z);SelectObject(bdc,bblk);}
static void fxclear(int w,int h){GdiFlush();for(int j=0;j<h;j++)for(int i=0;i<w;i++)fxp[j*FXW+i]=0x00FF00FF;}
static void fxblit(HDC d,int x,int y,int w,int h,int a){GdiFlush();for(int j=0;j<h;j++)for(int i=0;i<w;i++){DWORD*p=&fxp[j*FXW+i];DWORD v=*p&0xFFFFFF;*p=(v==0xFF00FF)?0:(0xFF000000|v);}
 BLENDFUNCTION bf;bf.BlendOp=AC_SRC_OVER;bf.BlendFlags=0;bf.SourceConstantAlpha=(BYTE)(a<0?0:a>255?255:a);bf.AlphaFormat=AC_SRC_ALPHA;AlphaBlend(d,x,y,w,h,fxdc,0,0,w,h,bf);}
static void coinIcon(HDC d,int x,int y,int w,int h){ell(d,x,y,w,h,RGB(170,110,0));ell(d,x+1,y+1,w-2,h-2,RGB(255,205,40));ell(d,x+w/2-2,y+h/2-4,4,8,RGB(205,145,0));rect(d,x+3,y+4,2,h/2,RGB(255,240,150));}
static void popup(HDC d,int sx,int sy,int val,int a){wchar_t b[8];wsprintfW(b,L"+%d",val);int tx=(val==2)?16:12;
 fxclear(64,44);SelectObject(fxdc,fP);SetTextColor(fxdc,RGB(95,62,0));TextOutW(fxdc,tx+1,1,b,(int)wcslen(b));SetTextColor(fxdc,RGB(255,222,70));TextOutW(fxdc,tx,0,b,(int)wcslen(b));
 if(val==2){coinIcon(fxdc,6,22,16,20);coinIcon(fxdc,38,12,16,20);}else coinIcon(fxdc,24,22,16,20);
 fxblit(d,sx,sy,64,44,a);}
static void mobfx(HDC d,Fx*f,int ox){int t=f->t,a=255;float sy=0.38f,sx=1.35f;
 if(t<12){float k=t/12.f;sy=1-0.62f*k;sx=1+0.35f*k;}else if(t>=18)a=255-(t-18)*255/28;
 if(a<=0)return;Spr*s=&blob[f->fl][f->fr];int dw2=(int)(s->w*sx),dh2=(int)(s->h*sy);if(dh2<2)dh2=2;
 fxclear(64,40);SelectObject(sdc,s->b);TransparentBlt(fxdc,32-dw2/2,38-dh2,dw2,dh2,sdc,0,0,s->w,s->h,RGB(255,0,255));
 fxblit(d,(int)f->x+14-32-ox,(int)f->y+20-38,64,40,a);}
static void ring(HDC d,int cx,int cy,int r,int w,COLORREF c){HPEN p=CreatePen(PS_SOLID,w,c);HGDIOBJ op=SelectObject(d,p),ob=SelectObject(d,GetStockObject(NULL_BRUSH));Ellipse(d,cx-r,cy-r,cx+r,cy+r);SelectObject(d,op);SelectObject(d,ob);DeleteObject(p);}
static void drawfxworld(HDC d,int ox){
 for(int i=0;i<48;i++)if(fxs[i].life>0){Fx*f=&fxs[i];int t=f->t;
  if(f->type==0){int a=t<20?255:255*(f->life-t)/(f->life-20);popup(d,(int)f->x-ox-32,(int)f->y-34-(int)(t*0.8f),1,a);}
  else if(f->type==1){mobfx(d,f,ox);if(t>=3){int rise=t<40?t:40;int a=t<36?255:255*(64-t)/28;if(a>0)popup(d,(int)f->x+14-ox-32,(int)f->y-56-(int)(rise*0.9f),2,a);}}
  else{float k=t/16.f;if(k>1)k=1;int r=(int)(f->val*k);if(r>2){ring(d,(int)f->x-ox,(int)f->y,r,4,RGB(110,230,255));if(r>10)ring(d,(int)f->x-ox,(int)f->y,r-8,3,RGB(255,120,220));}}}
 for(int i=0;i<160;i++)if(pf[i].life>0){Pf*p=&pf[i];float k=(float)p->life/p->max;int X=(int)p->x-ox,Y=(int)p->y;
  if(p->kind==0){int r=(int)(p->r*k)+1;ell(d,X-r,Y-r,r*2,r*2,p->c);}
  else if(p->kind==1){float g=(k<0.35f)?k/0.35f:1.f;int r=(int)(p->r*(1.2f-0.6f*k)*g)+1;ell(d,X-r,Y-r,r*2,r*2,lerp(p->c,RGB(255,240,248),1-k));}
  else if(p->life>12||((p->life/3)%2)){rect(d,X-1,Y-4,2,8,p->c);rect(d,X-4,Y-1,8,2,p->c);}}}
/* ---------- gameplay drawing ---------- */
static HDC wdc;static HBITMAP wbm;static int wbw,wbh;static float camY,viewH;static int camT,camL=-1;
static void drawplay(HDC scr_){HDC d=scr_;
 const Th*th=&cth;
 float ipx=LP(ppx,px),ipy=LP(ppy,py);
 int sw=VW,sh=VH,z=ZM[zi],hy_=VH>BH?VH-BH:0;
 /* камера всегда стоит на нижнем краю уровня: земля видна, по вертикали не прыгает.
    Если герой забрался высоко, вид плавно отдаляется. */
 {float base=sh*100.f/z,to=base;
  if(base<BH){float need=BH-(ipy-140);if(need>BH)need=BH;if(need>to)to=need;}
  int n=tick-camT;if(base>=BH||n<0||n>10||camL!=cur)viewH=to;
  else while(n-->0){if(to>viewH)viewH+=(to-viewH)*0.10f;else if(onground)viewH+=(to-viewH)*0.04f;}
  camT=tick;camL=cur;}
 VH=(int)(viewH+.5f);VW=(int)(viewH*sw/sh+.5f);
 camY=(float)(BH-VH);
 if(VW!=sw||VH!=sh){
  if(!wdc)wdc=CreateCompatibleDC(gdc);
  if(VW>wbw||VH>wbh){if(wbm){SelectObject(wdc,hdef);DeleteObject(wbm);}if(VW>wbw)wbw=VW;if(VH>wbh)wbh=VH;wbm=CreateCompatibleBitmap(gdc,wbw,wbh);SelectObject(wdc,wbm);SetStretchBltMode(wdc,COLORONCOLOR);}
  d=wdc;}
 float cx=ipx-VW*0.42f;if(cx<0)cx=0;if(cx>LW*TS-VW)cx=(float)(LW*TS-VW);int ox=(int)cx;
 int oy=-(int)camY;
 HDC t=CreateCompatibleDC(d);SelectObject(t,skybm);StretchBlt(d,0,0,VW,VH,t,0,0,sw,sh,SRCCOPY);DeleteDC(t);
 SetBkMode(d,TRANSPARENT);SetViewportOrgEx(d,0,oy,NULL);
 farl(d,ox,cur);
 {int o=(int)(ox*.2f)%420;for(int i=-1;i<VW/420+3;i++)ell(d,i*420-o,290,440,300,th->h1);}
 {int o=(int)(ox*.45f)%340;for(int i=-1;i<VW/340+3;i++)ell(d,i*340-o,345,360,260,th->h2);}
 nearl(d,ox,cur);
 for(int y=0;y<LH;y++)for(int x=ox/TS;x<=ox/TS+VW/TS+1&&x<LW;x++){char c=L[y][x];int X=x*TS-ox,Y=y*TS;
  if(c=='#'){if(y==0||!solid(x,y-1))til(d,&tGrass,X,Y);else til(d,&tDirt,X,Y);}
  else if(c=='B')til(d,&tBrick,X,Y);
  else if(c=='o'){int b=(int)(sinf((tick+x*7)*0.1f)*3);spr(d,&gem,X+4,Y+4+b);}
  else if(c=='S'){rect(d,X,Y+28,TS,4,RGB(90,95,115));poly3(d,X+1,Y+30,X+8,Y+12,X+15,Y+30,RGB(215,220,235));poly3(d,X+17,Y+30,X+24,Y+12,X+31,Y+30,RGB(215,220,235));}
  else if(y>=13){if(th->wv){if(y==13){rect(d,X,Y+8,TS,24,th->hz);rect(d,X,Y+8+(int)(sinf(tick*.12f+x*.8f)*2),TS,3,br(th->hz,70));}else rect(d,X,Y,TS,TS,br(th->hz,-25));}else rect(d,X,Y,TS,TS,th->hz);}}
 for(int k=0;k<3;k++){int X=chkc[k]*TS-ox;if(X>-60&&X<VW+60){rect(d,X,9*TS,4,4*TS,RGB(220,220,230));rect(d,X+4,9*TS+4,26,16,chkr>=k?RGB(80,220,110):RGB(140,140,150));}}
 for(int i=0;i<nmp;i++){MP*m=&mp[i];int X=(int)LP(m->ox,m->x)-ox,Y=(int)m->y;rect(d,X,Y,(int)m->w,12,br(th->bk,-30));rect(d,X,Y,(int)m->w,4,br(th->bk,60));rect(d,X+6,Y+12,6,5,RGB(80,80,95));rect(d,X+(int)m->w-12,Y+12,6,5,RGB(80,80,95));}
 if(!bs.alive){int X=FLAGC*TS-ox;rect(d,X,6*TS,5,7*TS,RGB(235,235,240));ell(d,X-2,6*TS-6,9,9,RGB(255,215,0));
  for(int i=0;i<36;i+=3){int w=(int)(sinf(tick*.15f+i*.2f)*3);rect(d,X+5+i,6*TS+4+w+i/6,3,22-i/3,RGB(230,50,70));}}
 for(int i=0;i<ne;i++)if(en[i].alive){E*e=&en[i];int X=(int)LP(e->ox,e->x)-ox,Y=(int)LP(e->oy,e->y);if(X<-60||X>VW+60)continue;
  if(e->type==1){int fl=((e->t/5)%2)*5;ell(d,X-9,Y-4+fl,14,9,RGB(235,240,255));ell(d,X+23,Y-4+fl,14,9,RGB(235,240,255));}
  spr(d,e->peace?&rblob[(e->t/6)%12][e->vx>0][(tick/10)%2]:&blob[e->vx>0][(tick/10)%2],X,Y);
  if(e->type==2&&!e->peace)for(int k=0;k<3;k++)poly3(d,X+2+k*9,Y+1,X+7+k*9,Y-9,X+12+k*9,Y+1,RGB(225,228,240));}
 if(bs.alive){int bx_=(int)LP(bs.ox,bs.x)-ox,by_=(int)LP(bs.oy,bs.y);
  if(!(bs.inv&&(bs.inv/4)%2))drawBossL(d,cur%10,bx_,by_,bs.vx>0?1:-1,bs.t);
  if(bs.awake){int Y=by_-14;for(int i=0;i<bs.mhp;i++)rect(d,bx_+i*(48/bs.mhp),Y,48/bs.mhp-1,5,i<bs.hp?RGB(80,220,80):RGB(70,40,40));}}
 for(int q=0;q<24;q++)if(pj[q].life>0){int X=(int)LP(pj[q].ox,pj[q].x)-ox,Y=(int)LP(pj[q].oy,pj[q].y);ell(d,X-7,Y-7,14,14,RGB(255,110,40));ell(d,X-3,Y-4,6,6,RGB(255,230,120));}
 for(int q=0;q<96;q++)if(fg[q].t>0)spr(d,&gem,(int)LP(fg[q].ox,fg[q].x)-12-ox,(int)LP(fg[q].oy,fg[q].y)-12);
 if(!dead&&!(pinv&&(pinv/4)%2)){int fr=!onground?2:(vx!=0?(tick/6)%2:0);int hx=(int)ipx-ox,hy=(int)ipy;drawHero(d,hx,hy,face<0,fr);
  if(nick[0]){SetTextAlign(d,TA_CENTER);{int l=lang;lang=0;txt(d,fX,hx+12,hy-20,nick,RGB(255,255,255));lang=l;}SetTextAlign(d,TA_LEFT);}}
 drawfxworld(d,ox);
 for(int k=0;k<200;k++)if(pt[k].life>0){int sz=pt[k].life>10?4:2;rect(d,(int)pt[k].x-ox,(int)pt[k].y,sz,sz,pt[k].c);}
 amb(d,cur);
 SetViewportOrgEx(d,0,0,NULL);
 if(d!=scr_){int vw=VW,vh=VH;VW=sw;VH=sh;StretchBlt(scr_,0,0,sw,sh,d,0,0,vw,vh,SRCCOPY);d=scr_;SetBkMode(d,TRANSPARENT);}
 oy=hy_;
 wchar_t b[96];
 rect(d,VW/2-80,4,160,5,RGB(30,30,60));rect(d,VW/2-80,4,(int)(160*px/(LW*TS)),5,RGB(120,230,140));
 spr(d,&gem,10,6);wsprintfW(b,L"%d",score);txt(d,fM,40,6,b,RGB(255,255,255));
 for(int i=0;i<1+up[0];i++)heart(d,10+i*24,38,18,i<php?RGB(230,60,80):RGB(70,40,55));
 wsprintfW(b,tr(L"Жизни: %d"),lives);txt(d,fS,10,62,b,RGB(255,255,255));
 if(hcharge>0)txt(d,fS,10,82,L"Каска",RGB(170,210,140));
 if(devOn)txt(d,fS,10,102,L"DEV",RGB(255,120,120));
 wsprintfW(b,tr(L"Уровень %d · Esc — меню"),cur+1);SetTextAlign(d,TA_RIGHT);txt(d,fS,VW-10,10,b,RGB(255,255,255));SetTextAlign(d,TA_CENTER);
 if(cpT>0)txt(d,fM,VW/2,110+oy,L"Контрольная точка!",RGB(120,255,140));
 if(banner>0){wchar_t q[64];lvname(cur,q,1);wsprintfW(b,tr(L"Босс: %s"),q);txt(d,fM,VW/2,80+oy,b,RGB(255,235,90));}
 if(won){txt(d,fB,VW/2,140+oy,L"Уровень пройден!",RGB(255,235,90));wsprintfW(b,tr(L"+%d монет"),gain);txt(d,fM,VW/2,205+oy,b,RGB(255,215,0));txt(d,fM,VW/2,238+oy,cur==9?L"Ты прошёл все уровни!":L"Enter — в меню",RGB(255,255,255));}
 if(dead)txt(d,fM,VW/2,200+oy,lives>1?L"Упс! Возвращаемся…":L"Жизни кончились! Уровень заново…",RGB(255,255,255));
 SetTextAlign(d,TA_LEFT);}
/* ---------- menu drawing ---------- */
static void drawbg(HDC d){HDC t=CreateCompatibleDC(d);SelectObject(t,menubm);BitBlt(d,0,0,VW,VH,t,0,0,SRCCOPY);DeleteDC(t);SetBkMode(d,TRANSPARENT);}
static void drawtitle(HDC d){drawbg(d);int top=MOY,cx=VW/2;
 ttxt(d,fT,cx,top+4,L"PIXEL",RGB(255,215,0),RGB(70,45,10),3);ttxt(d,fT,cx,top+70,L"HOPPER",RGB(255,215,0),RGB(70,45,10),3);
 int pw=7,x0=cx-pw*TS/2,y0=top+262;for(int i=0;i<pw;i++){til(d,&tGrass,x0+i*TS,y0);til(d,&tDirt,x0+i*TS,y0+TS);}
 float ph=(tick%180)/36.f;int yo=(ph<1)?-(int)(sinf(ph*3.14159f)*46):0;
 drawHeroBig(d,cx,y0+yo,3);
 static const wchar_t*lb[3]={L"Играть",L"Сохраниться",L"Выйти из игры"};
 for(int i=0;i<7;i++){int x,y,w,h;trect(i,&x,&y,&w,&h);int sl=(i==tfocus);
  if(i<3)btn(d,x,y,w,h,lb[i],sl,i==0);
  else if(i==3)btn(d,x,y,w,h,L"Магазин",sl,1);
  else if(i==6){btn(d,x,y,w,h,L"",sl,1);y+=pressDy;ctext(d,fS,x+w/2,y+2,L"Настройка игры",RGB(255,255,255));ctext(d,fS,x+w/2,y+19,L"в ТГ канале",RGB(255,255,255));}
  else{btn(d,x,y,w,h,L"",sl,1);y+=pressDy;if(i==4)clefIcon(d,x+13,y+4,RGB(255,255,255));else gearIcon(d,x+w/2,y+h/2,17,RGB(255,255,255),sl?RGB(70,100,175):RGB(46,60,96));}}
 drawcoins(d);
 ctext(d,fX,VW/2,top+460,L"Стрелки — выбор · Enter — подтвердить · мышь",RGB(170,180,215));}
static void drawmenu(HDC d){drawbg(d);wchar_t b[128];
 ctext(d,fB,VW/2,MOY+12,L"Выбор уровня",RGB(255,215,0));
 btn(d,14,14,120,38,L"Назад",0,0);btn(d,144,14,130,38,L"Магазин",0,1);drawcoins(d);
 for(int i=0;i<10;i++){int X=CX(i),Y=CY(i);Th ht=thfor(i);const Th*h=&ht;int lock=i>=unl;
  rect(d,X-3,Y-3,110,102,i==sel?RGB(255,215,0):RGB(60,60,90));
  rect(d,X,Y,104,48,h->s0);rect(d,X,Y+48,104,48,h->s1);rect(d,X,Y+72,104,6,h->g1);rect(d,X,Y+78,104,18,h->dr);
  ell(d,X+60,Y+16,30,16,h->h2);
  drawBossL(d,i,X+28,Y+28,1,tick);
  if(lock){for(int yy=0;yy<96;yy+=4)rect(d,X,Y+yy,104,3,RGB(30,30,45));
   ell(d,X+42,Y+26,20,26,RGB(170,170,185));ell(d,X+47,Y+32,10,16,RGB(30,30,45));rect(d,X+38,Y+42,28,22,RGB(210,170,60));rect(d,X+49,Y+49,6,8,RGB(60,45,20));}
  wsprintfW(b,L"%d",i+1);txt(d,fM,X+6,Y+2,b,RGB(255,255,255));
  if(best[i]>0){star(d,X+86,Y+14,11,RGB(255,215,0));spr(d,&gem,X+3,Y+70);wsprintfW(b,L"%d",best[i]-1);txt(d,fS,X+30,Y+73,b,RGB(255,255,255));}}
 if(sel<unl){wchar_t q[64];lvname(sel,q,0);wsprintfW(b,tr(L"Уровень %d — %s"),sel+1,q);ctext(d,fM,VW/2,MOY+312,b,RGB(255,255,255));lvname(sel,q,1);wsprintfW(b,tr(L"Босс: %s"),q);ctext(d,fS,VW/2,MOY+344,b,RGB(255,220,120));}
 else{ctext(d,fM,VW/2,MOY+312,L"Закрыто",RGB(200,200,215));ctext(d,fS,VW/2,MOY+344,L"Пройди предыдущий уровень, чтобы открыть",RGB(255,220,120));}
 {static const wchar_t*dn[3]={L"Мирная",L"Средняя",L"Хард"};for(int i=0;i<3;i++)btn(d,VW/2-235+i*160,MOY+376,150,36,dn[i],i==diff,1);}
 ctext(d,fS,VW/2,MOY+440,L"Стрелки / мышь — выбор · Enter — играть · Esc — назад",RGB(190,200,230));}
static void drawshop(HDC d){drawbg(d);wchar_t b[96];
 ctext(d,fM,VW/2,MOY+10,L"Магазин",RGB(255,215,0));drawcoins(d);
 static const wchar_t*tn[3]={L"Улучшения",L"Способности",L"Скины"};
 for(int i=0;i<3;i++)btn(d,MOX+28+i*196,MOY+52,190,30,tn[i],i==tab,1);
 int n=shopn();
 for(int i=0;i<n;i++){int Y=RY(i),X=MOX+28,sl=(i==shsel);
  rect(d,X,Y-2,584,44,sl?RGB(255,215,0):RGB(60,60,95));rect(d,X+2,Y,580,40,RGB(35,38,80));
  int bx=X+584-116;
  if(tab<2){int it=tab==0?i:7+i,mxl=up[it]>=IT[it].mx,p=price(it),can=!mxl&&coins>=p;
   icon(d,it,X+10,Y+4);txt(d,fM,X+54,Y-1,IT[it].n,RGB(255,255,255));txt(d,fX,X+54,Y+24,IT[it].d,RGB(190,200,230));
   wsprintfW(b,L"%d/%d",up[it],IT[it].mx);ctext(d,fS,X+440,Y+10,b,RGB(255,220,120));
   rect(d,bx,Y+5,108,30,mxl?RGB(60,60,80):can?RGB(255,215,0):RGB(130,60,60));rect(d,bx+2,Y+7,104,26,mxl?RGB(45,45,60):can?RGB(50,150,70):RGB(86,38,44));
   if(mxl)wsprintfW(b,tr(L"Макс"));else wsprintfW(b,tr(L"Купить %d"),p);ctext(d,fS,bx+54,Y+11,b,RGB(255,255,255));}
  else{int own=(i==0)||(skinown&(1<<i)),cur_=(skinsel==i);rect(d,X+10,Y+4,32,32,RGB(20,22,55));Spr*sp=heroSpr(i,0,0);spr(d,sp,X+10+(i?0:4),Y+6);
   txt(d,fM,X+54,Y-1,SKN[i],RGB(255,255,255));txt(d,fX,X+54,Y+24,L"Меняет только внешний вид персонажа",RGB(190,200,230));
   int can=own||coins>=75;
   rect(d,bx,Y+5,108,30,cur_?RGB(60,60,80):can?RGB(255,215,0):RGB(130,60,60));rect(d,bx+2,Y+7,104,26,cur_?RGB(45,45,60):own?RGB(50,100,190):can?RGB(50,150,70):RGB(86,38,44));
   if(cur_)wsprintfW(b,tr(L"Выбрано"));else if(own)wsprintfW(b,tr(L"Выбрать"));else wsprintfW(b,tr(L"Купить 75"));ctext(d,fS,bx+54,Y+11,b,RGB(255,255,255));}}
 btn(d,VW/2-90,MOY+426,180,38,L"Назад",0,0);
 ctext(d,fX,VW/2,MOY+466,L"←→ вкладки · ↑↓ выбор · Enter — купить/выбрать · Esc — назад",RGB(170,180,215));}
static void drawset(HDC d){drawbg(d);wchar_t b[64];
 ctext(d,fB,VW/2,MOY+4,L"Настройки",RGB(255,215,0));btn(d,VW-144,10,130,36,L"",setfocus==-1,1);ctext(d,fS,VW-79,18+pressDy,lang?L"Мова: UA":L"Язык: RU",RGB(255,255,255));txt(d,fX,10,10,L"версия 11.6",RGB(255,255,255));
 static const wchar_t*lab[5]={L"Экран",L"Частота",L"Громкость музыки",L"Никнейм",L"Приближение"};static const int ly[5]={82,142,202,254,306};
 for(int i=0;i<5;i++){if(setfocus==i)txt(d,fM,MOX+8,MOY+ly[i]-8,L"›",RGB(255,215,0));txt(d,fS,MOX+30,MOY+ly[i],lab[i],RGB(255,255,255));}
 for(int i=0;i<nm;i++){wchar_t tmp[32];if(modes[i]==0)wsprintfW(tmp,tr(L"Весь экран"));else if(modes[i]==1920)wsprintfW(tmp,L"1920×1080");else wsprintfW(tmp,L"%d×%d",BW*modes[i]/100,BH*modes[i]/100);btn(d,sbx(i),MOY+74,bw(i),34,tmp,i==scr,1);}
 for(int i=0;i<6;i++){wsprintfW(b,tr(L"%d Гц"),HZ[i]);btn(d,MOX+170+i*70,MOY+134,64,34,b,i==hzi,1);}
 rect(d,MOX+190,MOY+206,240,14,RGB(50,50,85));rect(d,MOX+190,MOY+206,vol*24,14,RGB(255,200,60));rect(d,MOX+190+vol*24-4,MOY+200,8,26,RGB(255,255,255));
 wsprintfW(b,L"%d",vol);txt(d,fM,MOX+446,MOY+198,b,RGB(255,255,255));
 rect(d,MOX+190,MOY+246,260,36,editNick?RGB(255,215,0):RGB(95,110,150));rect(d,MOX+192,MOY+248,256,32,RGB(24,28,64));
 if(nick[0]||editNick){wchar_t tb[24];wcscpy(tb,nick);if(editNick&&(tick/30)%2)wcscat(tb,L"|");{int l=lang;lang=0;txt(d,fS,MOX+200,MOY+255,tb,RGB(255,255,255));lang=l;}}else txt(d,fS,MOX+200,MOY+255,L"(без ника)",RGB(120,130,170));
 for(int i=0;i<6;i++){wsprintfW(b,L"%d%%",ZM[i]);btn(d,MOX+170+i*70,MOY+298,64,34,b,i==zi,1);}
 {int rc=(setfocus==5);btn(d,RSTX,MOY+352,220,38,L"Сбросить прогресс",rc,0);}
 if(SF_BACK==7)btn(d,MOX+310,MOY+352,220,38,L"Кнопки",setfocus==6,1);
 btn(d,VW/2-90,MOY+412,180,40,L"Назад",setfocus==SF_BACK,1);
 ctext(d,fX,VW/2,MOY+462,L"Ник: до 16 символов, кириллица и латиница · ↑↓ строки · ←→ значение",RGB(170,180,215));}
static void drawmus(HDC d){drawbg(d);wchar_t b_[96];static const wchar_t*nm_[4]={L"pixelhopper",L"Oy u luzi chervona kalyna pochylylasya",L"8 Bit Tribute to Melanie Martinez",L"Егор Летов, «Моя оборона»"};
 ctext(d,fB,VW/2,MOY+8,L"Музыка меню",RGB(255,215,0));
 for(int i=0;i<4;i++){int X=VW/2-250,Y=MOY+92+i*66,sl=(i==musSel),pl=(i==mtrack);
  rect(d,X,Y,500,58,sl?RGB(255,215,0):RGB(70,78,125));rect(d,X+2,Y+2,496,54,pl?RGB(40,70,150):RGB(32,38,84));
  ell(d,X+16,Y+30,16,12,pl?RGB(255,215,0):RGB(150,160,200));rect(d,X+29,Y+12,3,26,pl?RGB(255,215,0):RGB(150,160,200));rect(d,X+29,Y+12,12,4,pl?RGB(255,215,0):RGB(150,160,200));
  wsprintfW(b_,L"%d. %s",i+1,nm_[i]);txt(d,fS,X+56,Y+17,b_,RGB(255,255,255));
  if(pl)txt(d,fX,X+56,Y+38,L"Играет по кругу",RGB(255,220,120));}
 btn(d,VW/2-90,MOY+416,180,40,L"Назад",0,1);
 ctext(d,fX,VW/2,MOY+462,L"↑↓ выбор · Enter / клик — включить · Esc — назад",RGB(170,180,215));}
static void drawmodal(HDC d){BLENDFUNCTION bf;bf.BlendOp=AC_SRC_OVER;bf.BlendFlags=0;bf.SourceConstantAlpha=160;bf.AlphaFormat=0;AlphaBlend(d,0,0,VW,VH,bdc,0,0,1,1,bf);
 int pw=420,ph=170,x0=VW/2-pw/2,y0=VH/2-85;rect(d,x0-3,y0-3,pw+6,ph+6,RGB(255,215,0));rect(d,x0,y0,pw,ph,RGB(30,36,80));
 SetBkMode(d,TRANSPARENT);
 ctext(d,fM,VW/2,y0+22,modal==1?L"Точно хотите покинуть игру?":L"Сбросить весь прогресс?",RGB(255,255,255));
 if(modal==2)ctext(d,fX,VW/2,y0+62,L"Уровни, монеты, покупки и скины будут удалены",RGB(190,200,230));
 btn(d,VW/2-150,VH/2+16,130,40,L"Да",modalSel==0,1);btn(d,VW/2+20,VH/2+16,130,40,L"Нет",modalSel==1,1);}
static void drawtoast(HDC d){SetBkMode(d,TRANSPARENT);SelectObject(d,fM);SIZE z;const wchar_t*tt=tr(toastT);GetTextExtentPoint32W(d,tt,(int)wcslen(tt),&z);int w=z.cx+40,x=VW/2-w/2,y=VH-70;
 rect(d,x-2,y-2,w+4,40,RGB(255,215,0));rect(d,x,y,w,36,RGB(30,36,80));ctext(d,fM,VW/2,y+3,toastT,RGB(255,255,255));}
/* ---------- window + main loop ---------- */
static void mpos(LPARAM l){int x=(short)LOWORD(l),y=(short)HIWORD(l);mx=dw>0?(int)((x-dx)*(float)VW/dw):x;my=dh>0?(int)((y-dy)*(float)VH/dh):y;}
static LRESULT CALLBACK WP(HWND h,UINT m,WPARAM w,LPARAM l){
 switch(m){case WM_DESTROY:PostQuitMessage(0);return 0;case WM_ERASEBKGND:return 1;
 case WM_CLOSE:modal=1;modalSel=1;return 0;
 case WM_CHAR:if(chn<16)chq[chn++]=(wchar_t)w;return 0;
 case WM_PAINT:{PAINTSTRUCT ps;HDC hd=BeginPaint(h,&ps);RECT c;GetClientRect(h,&c);PatBlt(hd,0,0,c.right,c.bottom,BLACKNESS);EndPaint(h,&ps);return 0;}
 case WM_LBUTTONDOWN:mpos(l);pressT=8;mdown=1;mclick=1;return 0;
 case WM_LBUTTONUP:mdown=0;msave=1;return 0;
 case WM_MOUSEMOVE:mpos(l);mmove=1;return 0;}
 return DefWindowProcW(h,m,w,l);}
static void logicStep(void){
 tick++;if(pressT>0)pressT--;if(volT>0)volT--;if(toast>0)toast--;
 for(int k=0;k<200;k++)if(pt[k].life>0){pt[k].x+=pt[k].vx;pt[k].y+=pt[k].vy;pt[k].vy+=.25f;pt[k].life--;}
 fxupdate();keys();
 if(!editNick){int all=kd['1']&&kd['3']&&kd['5']&&kd['6'];if(all&&!devprev)toggleDev();devprev=all;}
 if(modal){updmodal();return;}
 if(!editNick){
  if(pr['M']){mute^=1;if(wm){if(mute)waveOutPause(wm);else waveOutRestart(wm);}}
  if(pr[VK_F11]){if(modes[scr]==0)setscr(lastw);else setscr(nm-1);}
  if(pr[VK_OEM_PLUS]||pr[VK_ADD])volchg(1);if(pr[VK_OEM_MINUS]||pr[VK_SUBTRACT])volchg(-1);}
 switch(state){case ST_PLAY:snapshot();updplay();break;case ST_TITLE:updtitle();break;case ST_MENU:updmenu();break;case ST_SHOP:updshop();break;case ST_SET:updset();break;default:updmus();break;}
 if(state!=ST_SET)chn=0;}
static void renderFrame(void){HDC d=mdc;
 switch(state){case ST_PLAY:drawplay(d);break;case ST_TITLE:drawtitle(d);break;case ST_MENU:drawmenu(d);break;case ST_SHOP:drawshop(d);break;case ST_SET:drawset(d);break;default:drawmus(d);}
 if(volT>0&&state!=ST_PLAY){wchar_t b[40];wsprintfW(b,tr(L"Громкость: %d / 10"),vol);ctext(d,fS,VW/2,VH-30,b,RGB(255,255,255));}
 if(toast>0&&state!=ST_PLAY)drawtoast(d);else if(toast>0)drawtoast(d);
 if(modal)drawmodal(d);
 StretchBlt(gdc,0,0,dw,dh,mdc,0,0,VW,VH,SRCCOPY);}
int WINAPI WinMain(HINSTANCE hi,HINSTANCE pi,LPSTR cl_,int sh0){
 SetProcessDPIAware();loadsave();webLang(lang);
 {int sw=GetSystemMetrics(SM_CXSCREEN),sh=GetSystemMetrics(SM_CYSCREEN);static const int sc[3]={100,150,200};nm=0;
  for(int i=0;i<3;i++)if(i==0||(BW*sc[i]/100+20<=sw&&BH*sc[i]/100+70<=sh))modes[nm++]=sc[i];if(sw>=1920&&sh>=1080)modes[nm++]=1920;modes[nm++]=0;}
 scr=0;for(int i=0;i<nm;i++)if(modes[i]==savedmode)scr=i;
 lastw=modes[scr]?scr:(nm>=2?nm-2:0);
 WNDCLASSW wc={0};wc.lpfnWndProc=WP;wc.hInstance=hi;wc.lpszClassName=L"PH";wc.hCursor=LoadCursor(NULL,IDC_ARROW);RegisterClassW(&wc);
 hwg=CreateWindowW(L"PH",L"Pixel Hopper",WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX,CW_USEDEFAULT,CW_USEDEFAULT,BW+16,BH+39,0,0,hi,0);
 gdc=GetDC(hwg);SetStretchBltMode(gdc,COLORONCOLOR);mdc=CreateCompatibleDC(gdc);sdc=CreateCompatibleDC(gdc);hdef=CreateBitmap(1,1,1,1,NULL);
 rebuf();
 fB=CreateFontW(48,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,0,0,ANTIALIASED_QUALITY,0,L"Segoe UI");
 fM=CreateFontW(24,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,0,0,ANTIALIASED_QUALITY,0,L"Segoe UI");
 fS=CreateFontW(16,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,0,0,ANTIALIASED_QUALITY,0,L"Segoe UI");
 fX=CreateFontW(14,0,0,0,FW_SEMIBOLD,0,0,0,DEFAULT_CHARSET,0,0,ANTIALIASED_QUALITY,0,L"Segoe UI");
 fT=CreateFontW(76,0,0,0,FW_HEAVY,0,0,0,DEFAULT_CHARSET,0,0,ANTIALIASED_QUALITY,0,L"Segoe UI");
 fP=CreateFontW(22,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,0,0,NONANTIALIASED_QUALITY,0,L"Segoe UI");
 fxinit();mkonce();mkskins();startaudio();cur=0;theme(0);reset();sel=unl-1;if(sel>9)sel=9;state=ST_TITLE;if(migrated)save();applysize();
 timeBeginPeriod(1);
 LARGE_INTEGER qf,q0;QueryPerformanceFrequency(&qf);QueryPerformanceCounter(&q0);
 double prev=0,acc=0,lastR=-1;const double STEP=1.0/60;
 MSG ms;
 for(;;){while(PeekMessage(&ms,0,0,0,PM_REMOVE)){if(ms.message==WM_QUIT){timeEndPeriod(1);return 0;}TranslateMessage(&ms);DispatchMessage(&ms);}
  LARGE_INTEGER q;QueryPerformanceCounter(&q);double now=(double)(q.QuadPart-q0.QuadPart)/(double)qf.QuadPart;
  double dtm=now-prev;prev=now;if(dtm>0.1)dtm=0.1;acc+=dtm;
  int steps=0;while(acc>=STEP&&steps<5){logicStep();acc-=STEP;steps++;}if(steps==5)acc=0;
  int hzv=HZ[hzi];double frame=1.0/hzv;
  if(now-lastR>=frame-0.0006){A=(hzv==60)?1.f:(float)(acc/STEP);if(A>1.f)A=1.f;renderFrame();lastR=now;}
  else if(frame-(now-lastR)>0.002)Sleep(1);}}
