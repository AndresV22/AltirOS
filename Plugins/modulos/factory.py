"""Empaqueta copias de instalación y sincroniza la verificación del simulador."""
from pathlib import Path
import base64, json, re, zlib
root = Path(__file__).resolve().parents[2]
out = ['#pragma once','// Generado por Plugins/modulos/factory.py']
entries = []
for name in ['Mascota','Astro','18SEP','Tarot','Cumbre']:
    raw = (root / 'Plugins' / (name + '.altiro')).read_bytes()
    compressed = zlib.compress(raw, 9)
    var = 'asset' + name
    out.append('alignas(4) static const uint8_t ' + var + '[]={')
    for i in range(0,len(compressed),32):
        out.append(','.join(map(str,compressed[i:i+32])) + ',')
    out.append('};')
    entries.append('{%s,sizeof(%s),%d},' % (var,var,len(raw)))
out += ['static const Seed94 seeds94[]={'] + entries + ['};','']
(root/'AltirOS/src/FactoryData94.h').write_text('\n'.join(out))
# La huella V2 permanece válida para instalaciones anteriores.
hashes = [bytes(map(int,row.split(','))).hex() for row in re.findall(r'[{]([0-9, ]+)[}]',(root/'AltirOS/src/Hashes94.h').read_text())]
html = root/'AltirOS.html'
text = re.sub(r'const hashes94=\[.*?\];','const hashes94='+json.dumps(hashes)+';',html.read_text())
cumbre = (root/'Plugins/Cumbre.altiro').read_bytes()
# El simulador mantiene el componente editable y contabiliza el contenedor.
if cumbre[4:6] == bytes((3,4)):
    face = cumbre[39:-4]
    data = base64.b64encode(face).decode()
    text = re.sub(r"const built091=Uint8Array.from\(atob\('[^']+'\),c=>c.charCodeAt\(0\)\);",
                  lambda _: f"const built091=Uint8Array.from(atob('{data}'),c=>c.charCodeAt(0));",text)
html.write_text(text)
