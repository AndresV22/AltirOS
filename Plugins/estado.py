"""Genera la esfera de prueba de la API Berry para la primera alfa."""
from pathlib import Path
from struct import pack
from zlib import crc32

def build():
    header = pack('<4s12B16s', b'ALTR', 1, 1, 15, 15, 0, 9, 8,
                  1, 0, 0, 3, 0, b'estado')
    rows = bytes([3,15,10,40,6,0,0,0, 17,15,12,111,2,0,0,0,
                  2,15,12,12,2,6,0,0])
    data = header + rows + b'ESTADO'
    return data + pack('<I', crc32(data))

if __name__ == '__main__':
    Path(__file__).with_name('Estado.altiro').write_bytes(build())
