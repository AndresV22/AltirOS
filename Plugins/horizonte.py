"""Empaqueta una esfera y una app con páginas de actividad y cielo."""
from pathlib import Path
from struct import pack
from zlib import crc32

def build():
    rows,assets,offsets=[],bytearray(),{}
    widgets=0
    def draw(target,op,x,y,a,b=0,inv=False):
        nonlocal widgets
        if op not in (1,2,7):widgets |= 1<<(op-1)
        off=0
        if isinstance(b,bytes):
            if b not in offsets:
                offsets[b]=len(assets)
                assets.extend(b)
            off=offsets[b]
            b=len(b)
        rows.append(pack('<6BH',op,target|(128 if inv else 0),x,y,a,b,off))

    face,walk,sky,all_views=31,1,2,35
    draw(all_views,1,0,0,200,32)
    draw(all_views,7,7,8,16,bytes.fromhex('0180018020041008000007e00ff01ff83ffc3ffcfffe00003ffc00000ff00000'),True)
    draw(all_views,2,29,9,2,b'HORIZONTE',True)
    draw(all_views,5,148,9,2,0,True)
    draw(all_views,1,8,164,184,2)
    draw(all_views,4,8,177,2)
    draw(all_views,15,121,177,2)
    draw(face,3,10,49,6)
    draw(face,1,8,110,184,2)
    draw(face,2,10,123,1,b'DIA TRANSCURRIDO')
    draw(face,14,120,120,3,b'return minute*100/1440')
    draw(face,2,10,143,1,b'LUNA')
    draw(face,16,54,143,1)
    draw(walk,2,9,46,2,b'PASOS    1/2')
    draw(walk,6,9,75,4)
    draw(walk,2,9,120,2,b'META')
    draw(walk,9,73,120,2)
    draw(walk,10,9,146,182,7)
    draw(sky,2,9,46,2,b'LUNA')
    draw(sky,2,109,46,2,b'2/2')
    draw(sky,16,9,74,5)
    draw(sky,2,9,127,2,b'ILUMINADA')
    manifest=pack('<4sBBH',b'CMP1',2,15,widgets)
    header=pack('<4s12B16s',b'ALTR',1,4,15,15,0,9,7,1,0,0,len(rows),2,b'horizonte')
    data=header+b''.join(rows)+manifest+assets
    return data+pack('<I',crc32(data))

if __name__=='__main__':
    Path(__file__).with_name('Horizonte.altiro').write_bytes(build())
