"""Build the offline HTML from simulator sources and shared project assets."""
import argparse
import base64
import json
from pathlib import Path
import re

SOURCE = Path(__file__).resolve().parent
ROOT = SOURCE.parent
OUTPUT = ROOT / 'AltirOS.html'
INCLUDE = re.compile(r'\{\{([a-z0-9./-]+)\}\}')


def literal(value):
    return json.dumps(value, ensure_ascii=False, separators=(',', ':')).replace('</', r'<\/')


def render():
    labels = {}
    for name in ('watch', 'web'):
        labels.update(json.loads((ROOT / 'i18n' / f'{name}.en.json').read_text(encoding='utf8')))
    assets = {'catalog': literal(labels), 'sample': literal(base64.b64encode((ROOT / 'SDK/vasos.altiro').read_bytes()).decode())}

    def include(match):
        name = match[1]
        if name in assets:
            return assets[name]
        path = (SOURCE / name).resolve()
        path.relative_to(SOURCE)
        return INCLUDE.sub(include, path.read_text(encoding='utf8').rstrip())

    return INCLUDE.sub(include, (SOURCE / 'index.html').read_text(encoding='utf8'))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    page = render()
    if args.check:
        if not OUTPUT.exists() or OUTPUT.read_text(encoding='utf8') != page:
            raise SystemExit('Run python3 simulator/build.py to refresh AltirOS.html')
    else:
        OUTPUT.write_text(page, encoding='utf8')
