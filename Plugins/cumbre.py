"""Build Cumbre.altiro and the compressed installer copy using standard Python 3."""
from pathlib import Path
from struct import pack
from zlib import crc32
from random import Random
root = Path(__file__).resolve().parent
assets = bytearray()
ops = []
def draw(op,x,y,a,b=0,data=b'',events=15,inverse=False):
    ops.append(pack('<6BH',op,events+128*inverse,x,y,a,b,len(assets) if data else 0))
    assets.extend(data)
def landscape():
    # Volcano, snowfields, forest, and lake reflection. MSB first.
    rng = Random(91)
    pixels = bytearray(25*72)
    def dot(x,y):
        if 0<=x<200 and 0<=y<72:pixels[y*25+x//8]|=128>>(x%8)
    for x in range(200):
        for y in range(40):
            if (x-146)**2+(y-19)**2<=13**2 and (y<21 or y%3):dot(x,y)
        dx=x-92
        h=int(5+max(0,abs(dx)-6)*0.62+rng.uniform(-1,1))
        for y in range(h,53):
            ridge=abs(dx+(y-5)*0.54)
            snow=y<19+5*((x*7)%19)/19 or ridge<4 or abs(dx+(y-5)*1.1)<2
            if y==h or not snow or (dx>3 and y>9 and dx%6<3):dot(x,y)
        edge=int(46-min(abs(x-65),abs(x-139))*0.29+rng.uniform(-1,1))
        for y in range(edge,53):
            if y>edge+4 or (x+y)%2:dot(x,y)
        for y in range(54,72):
            if abs(x-100)>66+(y-54)*2 or (abs(x-91)<44-(y-54)*2 and rng.random()<0.25):dot(x,y)
    for x in list(range(1,53,4))+list(range(152,200,4)):
        h=rng.randint(7,14)+abs(x-100)//8
        for j in range(h):
            w=int(j*0.19)
            for i in range(-w,w+1):dot(x+i,55-h+j)
    for _ in range(29):
        x=rng.randrange(200);y=rng.randrange(54,72)
        for i in range(rng.randrange(3,13)):dot(x+i,y)
    return pixels
draw(4,9,8,2)
draw(5,145,8,2)
draw(1,9,28,182,1)
draw(3,13,37,6)
draw(8,171,83,1)
draw(7,0,81,200,72,landscape())
draw(1,0,153,200,47)
draw(2,10,162,1,5,b'PASOS',inverse=True)
draw(6,10,178,2,inverse=True)
draw(2,117,162,1,4,b'META',inverse=True)
draw(9,117,178,2,inverse=True)
# Place the bar below the labels to avoid overlapping text.
draw(10,10,172,180,3,inverse=True)
header=pack('<4s12B16s',b'ALTR',1,1,7,15,0,9,1,1,0,0,len(ops),0,b'cumbre')
body=header+b''.join(ops)+assets
package=body+pack('<I',crc32(body))
# Declarative V3 with one editable V1 component and its CRC.
outer=pack('<4s12B16s',b'ALTR',3,4,7,15,0,9,8,2,0,0,0,1,b'cumbre')
body=outer+bytes(1)+pack('<HHH',39,len(package),0)+package
package=body+pack('<I',crc32(body))
(root/'Cumbre.altiro').write_bytes(package)
import runpy
runpy.run_path(str(root/'modulos/factory.py'))
print(len(package),'bytes')
