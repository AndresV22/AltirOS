"""Generate two external variants for AltirOS 0.9.9 without dependencies."""
from pathlib import Path
from struct import pack
from zlib import crc32

def export(name, rows):
    code = bytearray()
    assets = bytearray()
    for op, x, y, a, b, inverse in rows:
        offset = 0
        if op == 2:
            if b==b'BATERIA':
                op,b=36,b'BATTERY\0BATERIA'
            offset = len(assets)
            assets.extend(b)
            b = len(b)
        code.extend(pack('<6BH', op, 143 if inverse else 15, x, y, a, b, offset))
    minimum,minor=(9,1) if name=='Principal' else (3,0)
    body = pack('<4s12B16s', b'ALTR', 1, 1, 3, 15, 0, 9, minimum, 1, minor, 0,
                len(rows), 0, name.lower().encode()) + code + assets
    Path(__file__).with_name(name+'.altiro').write_bytes(body + pack('<I', crc32(body)))

if __name__ == '__main__':
    export('Principal', [
        (1,6,6,188,32,0), (4,46,14,2,0,1), (11,13,56,174,49,0),
        (8,175,43,1,0,0), (1,10,124,180,2,0), (2,10,141,2,b'BATERIA',0),
        (5,142,141,2,0,0), (1,10,173,180,2,0),
        *[(1,17+9*i,173,2,2,1) for i in range(19)]])
    export('Clasica', [
        (1,4,4,192,192,0), (1,7,7,186,186,1), (1,10,10,180,2,0), (1,10,188,180,2,0),
        (1,10,10,2,180,0), (1,188,10,2,180,0), (1,16,17,168,31,0), (4,46,25,2,0,1),
        (11,13,71,174,49,0), (8,163,55,1,0,0), (1,22,139,156,1,0),
        (2,32,157,2,b'BAT',0), (5,121,157,2,0,0)])
