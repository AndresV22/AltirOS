"""Compila el motor incluido y compara todos los minutos del día con la referencia."""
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
#include <cassert>
#include <fstream>
#include <vector>
int main(int argc,char **argv){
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
 for(int i=0;i<1440;i++)assert(minutes96(i)==1440-i);
 assert(minutes96(-1)==-1&&minutes96(1440)==-1);
}
''')
    sp.run(['cc','-O2','-I',berry,'-c',*berry.glob('*.c')],cwd=tmp,check=True)
    sp.run(['c++','-std=c++17','-I',src,test,*Path(tmp).glob('*.o'),'-o','test'],cwd=tmp,check=True)
    sp.run(['./test',root/'Plugins/Medianoche.altiro'],cwd=tmp,timeout=10,check=True)
    print('OK Berry · 1440 minutos y validación del paquete')
