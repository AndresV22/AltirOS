"""Construye Duo V3 con dos aplicaciones y dos esferas. Python 3, sin dependencias."""
from pathlib import Path
from struct import pack
from zlib import crc32

root = Path(__file__).parent

def icon(pulse):
    rows = []
    for y in range(32):
        row = 0
        for x in range(32):
            if pulse:
                h = (16,16,16,12,8,14,20,24,18,13,16,16,16,16,16,16)[x//2]
                on = 2 <= x <= 29 and min(h,16 if x<6 else prev)-1 <= y <= max(h,16 if x<6 else prev)+1
                prev = h
            else:
                on = 4 <= x <= 27 and 5 <= y <= 26 and (x in (4,5,26,27) or y in (5,6,25,26)
                    or (9 <= x <= 22 and 11 <= y <= 13) or (10 <= x <= 12 and 9 <= y <= 15)
                    or (9 <= x <= 22 and 19 <= y <= 21))
            row = row*2 + on
        rows.append(pack('>I', row))
    return b''.join(rows)

def build():
    table, data = bytearray(), bytearray()
    permissions = 0
    for i, name in enumerate(('Pulso','Contador','Estado','Medianoche')):
        part = bytearray((root/(name+'.altiro')).read_bytes())
        if i == 1:
            part = part[:-4].replace(b'OK ajustes', b'OK guardar')
        else:
            part = part[:-4]
        part[16:32] = ('duo-'+name.lower()).encode().ljust(16,b'\0')
        part.extend(pack('<I',crc32(part)))
        permissions |= part[6]
        pos = 33+4*6+len(data)
        data.extend(part)
        table.extend(pack('<HHH',pos,len(part),pos+len(part) if i<2 else 0))
        if i<2:
            data.extend(icon(i==0))
    header = pack('<4s12B16sB',b'ALTR',3,4,permissions,15,0,9,8,1,0,0,2,2,b'duo',0)
    payload = header+table+data
    return payload+pack('<I',crc32(payload))

if __name__ == '__main__':
    (root/'Duo.altiro').write_bytes(build())
