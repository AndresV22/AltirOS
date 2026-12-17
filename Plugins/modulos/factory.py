"""Empaqueta copias de instalación y sincroniza la verificación del simulador."""
from pathlib import Path
import hashlib, json, re, zlib
root = Path(__file__).resolve().parents[2]
out = ['#pragma once','// Generado por Plugins/modulos/factory.py']
entries, hashes = [], []
for name in ['Mascota','Astro','18SEP','Tarot','Cumbre']:
    raw = (root / 'Plugins' / (name + '.altiro')).read_bytes()
    compressed = zlib.compress(raw, 9)
    if name!='Cumbre': hashes.append(hashlib.sha256(raw).hexdigest())
    var = 'asset' + name
    out.append('alignas(4) static const uint8_t ' + var + '[]={')
    for i in range(0,len(compressed),32):
        out.append(','.join(map(str,compressed[i:i+32])) + ',')
    out.append('};')
    entries.append('{%s,sizeof(%s),%d},' % (var,var,len(raw)))
out += ['static const Seed94 seeds94[]={'] + entries + ['};','']
(root/'AltirOS/src/FactoryData94.h').write_text('\n'.join(out))
html = root/'AltirOS.html'
html.write_text(re.sub(r'const hashes94=\[.*?\];','const hashes94='+json.dumps(hashes)+';',html.read_text()))
