import os,re,subprocess,sys
os.chdir(os.path.dirname(os.path.abspath(__file__)))
os.makedirs('build',exist_ok=True); os.makedirs('site',exist_ok=True)
src=open('game.c',encoding='utf-8').read()
# в копии убираем только Windows-способ вшивания музыки
src,a=re.subn(r'(?m)^__asm__\(.*\n','',src); src,b=re.subn(r'(?m)^extern const unsigned char trk1_s.*\n','',src)
assert a==1 and b==1,'не найдены строки с музыкой в game.c'
open('build/game_web.c','w',encoding='utf-8').write(src)
h=''
for i,n in enumerate(['2_kalyna','3_melanie_tribute','4_moya_oborona'],1):
    d=open(f'music/{n}.ogg','rb').read()
    h+=f'static const unsigned char trk{i}_s[{len(d)}]={{{",".join(map(str,d))}}};\n#define trk{i}_e (trk{i}_s+{len(d)})\n'
open('build/tracks.h','w').write(h)
if '--prepare' in sys.argv: sys.exit()
subprocess.run(['emcc','web/main.c','web/platform.c','-Iweb','-Ibuild','-I.','-O2','-w','-fshort-wchar',
 '-sASYNCIFY','-sASYNCIFY_STACK_SIZE=131072','-sSINGLE_FILE','-sALLOW_MEMORY_GROWTH','-sSTACK_SIZE=1048576','-sFORCE_FILESYSTEM',
 '-sCLOSURE_IF_NEEDED=0',
 '-sEXPORTED_FUNCTIONS=_main,_ph_key,_ph_post,_ph_get,_ph_nick,_ph_resize',
 '-sEXPORTED_RUNTIME_METHODS=FS,HEAPU8,HEAP16,HEAPU32,UTF8ToString','--shell-file','web/shell.html','-o','site/index.html'],check=True)
