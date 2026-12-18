"""Generate two declarative apps for AltirOS 0.9.9 with Python 3."""
from pathlib import Path
from struct import pack
from zlib import crc32

import json
labels=json.loads((Path(__file__).resolve().parents[1]/'i18n/watch.en.json').read_text())

def build(name, permissions, mode, rows):
    instructions, assets = bytearray(), bytearray()
    for page, op, x, y, a, b, inverse in rows:
        offset = 0
        if op == 36:
            offset = len(assets)
            assets.extend(b)
            b = len(b)
        instructions.extend(pack('<6BH', op, page | (128 if inverse else 0), x, y, a, b, offset))
    header = pack('<4s12B16s', b'ALTR', 1, 2, permissions, 15, 0, 9, 9,
                  1, 1, 0, len(rows), mode, name.lower().encode())
    data = header + instructions + assets
    Path(__file__).with_name(name + '.altiro').write_bytes(data + pack('<I', crc32(data)))

def text(page, y, label, scale=1, inverse=False):
    english=labels[label]
    width=max(len(label),len(english))
    payload=(english.center(width)+'\0'+label.center(width)).encode('ascii')
    return (page, 36, 100-width*3*scale, y, scale, payload, inverse)

def rect(page, x, y, w, h):
    return (page, 1, x, y, w, h, False)

if __name__ == '__main__':
    build('Contador', 0, 129, [
        rect(1,0,0,200,32), text(1,9,'CONTADOR',2,True),
        text(1,51,'REGISTRO MANUAL'), (1,12,30,74,6,0,False),
        rect(1,12,135,176,2), text(1,151,'+ Subir   - Bajar'),
        text(1,178,'OK ajustes     Atras salir')])
    build('Panel', 7, 3, [
        rect(7,0,0,200,30), text(1,8,'RELOJ',2,True), text(2,8,'MOVIMIENTO',2,True),
        text(4,8,'ENERGIA',2,True),
        (1,11,13,55,174,49,False),(1,8,164,37,1,0,False),(1,4,46,127,2,0,False),
        text(2,46,'PASOS DE HOY'), (2,6,14,68,4,0,False),rect(2,14,109,172,1),
        (2,10,14,113,172,6,False),text(2,130,'META'),(2,9,70,142,2,0,False),
        text(4,52,'BATERIA DEL RELOJ'),(4,5,40,79,6,0,False),text(4,138,'NIVEL ESTIMADO'),
        rect(7,8,165,184,1), text(7,183,'Mantener OK para ajustes'),
        *[rect(1<<i,80+15*i,171,10,4) for i in range(3)]])
