"""Check the structure and linked resources of bilingual documentation."""
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
GUIDES = ('SDK/API10', 'README', 'Manual', 'CHANGELOG', 'Documentacion-tecnica',
          'AltirOS-Hoja-de-ruta-y-plugins', 'AltirOS/LEEME', 'INFORME-REVISION-0.9.9')
errors = []


def signature(path, other):
    lines = path.read_text(encoding='utf-8').splitlines()
    if f']({other.name})' not in '\n'.join(lines[:5]):
        errors.append(f'{path.name}: missing language switch')
    fenced = False
    for number, line in enumerate(lines, 1):
        if not line.strip():
            continue
        if line.startswith('```'):
            fenced = not fenced
            yield (line,)
            continue
        if fenced:
            yield ('code', line)
            continue
        links = []
        for kind, url in re.findall(r'(!?)\[[^\]]*\]\(([^)]+)\)', line):
            name, _, anchor = url.partition('#')
            target = path.parent / name if name else path
            if not url.startswith(('http:', 'https:', 'mailto:')):
                if not target.exists():
                    errors.append(f'{path.name}:{number}: missing {name}')
                elif anchor:
                    headings = re.findall(r'^#+ (.+)', target.read_text(), re.M)
                    if anchor not in [re.sub(r'[^\w -]', '', h.lower()).replace(' ', '-') for h in headings]:
                        errors.append(f'{path.name}:{number}: missing #{anchor}')
            links.append((kind, name.replace('.es.md', '.md'), bool(anchor)))
        marker = re.match(r'^(#+|[-*] (?:\[[ x]\] )?|\d+\. |\||>)', line.lstrip())
        version = re.match(r'^## (\d+\.\S+)', line)
        yield (marker[0] if marker else '', line.count('|'), links,
               sorted(re.findall(r'\d+', line)),
               re.findall(r'`([^`]+)`', line), version[1] if version else '')
    if fenced:
        errors.append(f'{path.name}: unclosed code block')


for guide in GUIDES:
    en, es = (ROOT / (guide + suffix) for suffix in ('.md', '.es.md'))
    a, b = list(signature(en, es)), list(signature(es, en))
    if a != b:
        index = next((i for i, pair in enumerate(zip(a, b)) if pair[0] != pair[1]), min(len(a), len(b)))
        errors.append(f'{guide}: mismatch at block {index+1}: {a[index:index+1]} vs {b[index:index+1]}')
if errors:
    sys.exit('\n'.join(errors))
print('All bilingual documents passed structural checks.')
