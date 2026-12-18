"""Genera V3 oficial desde una copia V2 verificable y envuelve Cumbre sin alterar sus instrucciones."""
from pathlib import Path
import hashlib
import struct
import zlib
import re
root = Path(__file__).resolve().parents[2]
plugins = root / 'Plugins'
names = ('Mascota', 'Astro', '18SEP', 'Tarot')
# La migración nunca incorpora huellas nuevas desde archivos de entrada.
source = (root/'AltirOS/src/Hashes94.h').read_text()
trusted = [bytes(map(int, row.split(','))) for row in re.findall(r'[{]([0-9, ]+)[}]', source)]
if len(trusted) != 8:
    raise ValueError('Se esperan cuatro huellas V2 y cuatro V3')

def migrate(compiled=None):
    pending = {}
    for i, name in enumerate(names):
        path = plugins / (name + '.altiro')
        raw = bytearray(compiled[name] if compiled is not None else path.read_bytes())
        if raw[4:6] == bytes((2, 3)):
            if hashlib.sha256(raw).digest() != trusted[i]:
                raise ValueError(f'{name} V2 no coincide con la versión aprobada')
            raw[4], raw[10], raw[11] = 3, 8, 2
        if hashlib.sha256(raw).digest() != trusted[i+4]:
            raise ValueError(f'{name} V3 no coincide con la versión aprobada')
        pending[path] = raw
    path = plugins/'Cumbre.altiro'
    raw = path.read_bytes()
    if raw[4:6] == bytes((1, 1)):
        head = bytearray(raw[:32])
        head[4:6] = bytes((3,4))
        head[8:16] = bytes((0,9,8,2,0,0,0,1))
        payload = head+bytes(1)+struct.pack('<HHH',39,len(raw),0)+raw
        raw = payload+struct.pack('<I',zlib.crc32(payload))
    if (raw[:6] != b'ALTR\x03\x04' or raw[14:16] != bytes((0,1))
            or raw[33:39] != struct.pack('<HHH',39,len(raw)-43,0)
            or raw[-4:] != struct.pack('<I',zlib.crc32(raw[:-4]))
            or raw[-8:-4] != struct.pack('<I',zlib.crc32(raw[39:-8]))):
        raise ValueError('Cumbre no contiene una esfera válida')
    pending[path] = raw
    for path, data in pending.items():
        path.write_bytes(data)
    import runpy
    runpy.run_path(str(plugins/'modulos/factory.py'))

if __name__ == '__main__':
    migrate()
