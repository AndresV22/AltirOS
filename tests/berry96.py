"""Build the bundled engine and compare every minute against the reference."""
import subprocess as sp
from pathlib import Path
from tempfile import TemporaryDirectory
root=Path(__file__).resolve().parents[1]
src=root/'AltirOS/src'
berry=src/'berry'
with TemporaryDirectory() as tmp:
    test=Path(tmp)/'test.cpp'
    test.write_text(r'''
#include "Plugin091.h"
#include "Berry98.h"
#include <cassert>
#include <fstream>
#include <vector>
#include "app10.h"
int main(int argc,char **argv){
 check10(argv[4]);
 std::ifstream f(argv[1],std::ios::binary);
 std::vector<unsigned char> b((std::istreambuf_iterator<char>(f)),{});
 auto valid=[&](){return plugin091::valid(b.data(),b.size());};
 auto sign=[&](){auto sum=plugin091::crc(b.data(),b.size()-4);memcpy(&b[b.size()-4],&sum,4);};
 assert(valid());
 auto original=b;
 b[6]&=~1;sign();assert(!valid());b=original;
 b[10]=5;sign();assert(!valid());b=original;
 size_t j=32;
 while(j<32+8*b[14]&&b[j]!=13)j+=8;
 assert(j<32+8*b[14]);
 b[32+8*b[14]+plugin091::offset(&b[j])]^=1;sign();assert(!valid());
 b=original;b[j+6]=255;b[j+7]=255;sign();assert(!valid());
 for(int i=0;i<1440;i++){assert(minutes96(i)==1440-i);assert(dayPercent97(i)==i*100/1440);}
 for(int i=0;i<16;i++){
  BerrySnapshot98 state{};
  state.alarm=i&1;state.chrono=!!(i&2);state.timer=!!(i&4);state.chime=!!(i&8);
  state.weather=i&1;state.temperature=-5;state.moon=42;
  BerryFrame98 frame{};
  assert(berryFrame98(&state,&frame)&&frame.mask==3&&frame.count==0);
  for(int j=0;j<4;j++)assert(frame.rows[0][2*j]==((i&(1<<j))?"ACTS"[j]:'-'));
  assert(!strcmp(frame.rows[1],state.weather?"-5 C":"Luna 42%"));
 }
 std::ifstream sample(argv[2],std::ios::binary);
 b.assign(std::istreambuf_iterator<char>(sample),{});
 assert(valid());
 b[6]&=~8;sign();assert(!valid());
 std::ifstream app(argv[3],std::ios::binary);
 b.assign(std::istreambuf_iterator<char>(app),{});
 assert(valid());
 b[15]=1;sign();assert(!valid());
 for(int page=0;page<2;page++)for(int key=0;key<=3;key++){
  BerrySnapshot98 state{};state.app=1;state.page=page;state.key=key;
  state.battery=100;state.moon=40;
  BerryFrame98 frame{};
  assert(berryFrame98(&state,&frame));
  assert(frame.pulse==(key==3?60:0));
  assert(frame.count==8&&!strcmp(frame.draw[4].text,page?"40%":"100%"));
 }
 assert(minutes96(-1)==-1&&minutes96(1440)==-1);
}
''')
    sp.run(['cc','-O2','-I',berry,'-c',*berry.glob('*.c')],cwd=tmp,check=True)
    sp.run(['c++','-std=c++17','-I',src,'-I',root/'tests',test,*Path(tmp).glob('*.o'),'-o','test'],cwd=tmp,check=True)
    sp.run(['./test',root/'tests/fixtures/Medianoche.altiro',root/'tests/fixtures/Estado.altiro',root/'tests/fixtures/Pulso.altiro',root/'SDK/vasos.altiro'],cwd=tmp,timeout=10,check=True)
    # Force a failure after staging a frame and check the next VM.
    runtime=(berry/'runtime96.c').read_text().replace(
        'snapshot->app?appSource98:source',
        'snapshot->app?"display_pixel(1,1) display_circle(0,0,90)":source')
    Path(tmp,'fault.c').write_text(runtime)
    Path(tmp,'fault_test.c').write_text("""
#include "Berry98.h"
#include <assert.h>
int main(void){
 BerrySnapshot98 s={0};BerryFrame98 f={0};
 s.app=1;f.count=7;
 assert(!berryFrame98(&s,&f)&&f.count==7);
 s.app=0;
 assert(berryFrame98(&s,&f)&&f.mask==3);
}
""")
    objects=[f for f in Path(tmp).glob('*.o') if f.name!='runtime96.o']
    sp.run(['cc','-I',src,'-I',berry,'fault.c','fault_test.c',*objects,'-lm','-o','fault'],cwd=tmp,check=True)
    sp.run(['./fault'],cwd=tmp,timeout=5,check=True)
    print('OK Berry · 1440 minutos y validación del paquete')
