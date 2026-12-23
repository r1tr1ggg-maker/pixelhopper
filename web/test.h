static int frames,shot;
void test_present(const uint32_t*p,int w,int h){frames++;
 if(frames==30||frames==90||frames==400){char n[32];snprintf(n,32,"build/shot%d.ppm",++shot);FILE*f=(fopen)(n,"wb");fprintf(f,"P6 %d %d 255\n",w,h);for(int i=0;i<w*h;i++){fputc(p[i]>>16&255,f);fputc(p[i]>>8&255,f);fputc(p[i]&255,f);}(fclose)(f);printf("кадр %d: %dx%d state=%d dev=%d\n",frames,w,h,state,devOn);}
 if(frames==40){startlevel(0);} if(frames==100)ph_key(VK_RIGHT,1); if(frames==200)ph_key(VK_SPACE,1); if(frames==215)ph_key(VK_SPACE,0);
 if(frames==300){ph_key(VK_RIGHT,0);ph_key('1',1);ph_key('3',1);ph_key('5',1);ph_key('6',1);}
 if(frames==330){state=ST_SET;ph_nick();ph_post(WM_CHAR,0x41f,0,0);ph_post(WM_CHAR,'x',0,0);}
 if(frames==360){save();nick[0]=0;loadsave();printf("ник после сохранения: %d симв, U+%04X\n",(int)ph_len(nick),nick[0]);}
 if(frames==420){printf("OK\n");exit(0);}}
int main(void){return WinMain(0,0,0,0);}
