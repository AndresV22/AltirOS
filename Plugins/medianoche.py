"""Genera una esfera v1 con una expresión Berry aprobada por AltirOS 0.9.6."""
from pathlib import Path
from struct import pack
from zlib import crc32

def build():
    rows,assets=[],bytearray()
    def draw(op,x,y,a,b=0,invert=False):
        off=0
        if isinstance(b,bytes):
            off=len(assets)
            assets.extend(b)
            b=len(b)
        rows.append(pack('<6BH',op,143 if invert else 15,x,y,a,b,off))
    draw(1,0,0,200,32)
    draw(2,40,9,2,b'MEDIANOCHE',True)
    draw(3,10,44,6)
    draw(1,10,101,180,2)
    draw(4,10,113,2)
    draw(5,142,113,2)
    draw(1,0,142,200,58)
    draw(13,10,155,4,b'return 1440-minute',True)
    draw(2,116,155,2,b'MIN',True)
    draw(2,116,179,1,b'PARA LAS 00',True)
    data=pack('<4s12B16s',b'ALTR',1,1,3,15,0,9,6,1,0,0,len(rows),0,b'medianoche')+b''.join(rows)+assets
    return data+pack('<I',crc32(data))

if __name__=='__main__':
    Path(__file__).with_name('Medianoche.altiro').write_bytes(build())
