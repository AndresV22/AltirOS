"""Aplicación de prueba para el programa Berry residente de la alpha.1."""
from pathlib import Path
from struct import pack
from zlib import crc32

def build():
    header = pack('<4s12B16s', b'ALTR', 1, 2, 15, 15, 0, 9, 8,
                  1, 0, 0, 1, 2, b'pulso')
    data = header + bytes([18, 3, 0, 0, 200, 200, 0, 0])
    return data + pack('<I', crc32(data))

if __name__ == '__main__':
    Path(__file__).with_name('Pulso.altiro').write_bytes(build())
