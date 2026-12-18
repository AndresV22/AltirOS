"""Local regression tests for packages, the portal, and schedules. No watch required."""
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess
import sys

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root/'SDK'))
import altiro

def run(*args):
    subprocess.run(args, cwd=root, check=True)

with TemporaryDirectory() as tmp:
    dest = Path(tmp)
    files = sorted((root/'Plugins').glob('*.altiro')) + sorted((root/'tests/fixtures').glob('*.altiro')) + [root/'SDK/brisa.altiro',root/'SDK/vasos.altiro']
    for file in files:
        raw = file.read_bytes()
        altiro.validate(raw, dest)
        try:
            altiro.validate(raw[:-1]+bytes([raw[-1]^1]), dest)
        except ValueError:
            continue
        raise AssertionError(file.name)
    print(len(files), 'paquetes válidos y sus copias alteradas rechazadas', flush=True)
    for test in ['chime98', 'formats98']:
        run('c++','-std=c++17','-IAltirOS/src','tests/'+test+'.cpp','-o',dest/test)
        run(dest/test, *files)
    run('node','tests/portal98.cjs', *files)
    for test in ['storage95','berry96']:
        run(sys.executable, 'tests/'+test+'.py')
