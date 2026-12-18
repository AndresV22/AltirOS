"""Test the real manager on temporary files without using the watch."""
import platform
import re
import subprocess
import tempfile
from pathlib import Path

root = Path(__file__).resolve().parents[1]
src = root / 'AltirOS/src'
with tempfile.TemporaryDirectory() as tmp:
    for name in ['Storage09.cpp', 'Index94.h', 'Recovery95.h']:
        code = (src / name).read_text()
        code = re.sub(r'^#include <(?:esp_.*|Preferences.h|psa/crypto.h|miniz.h)>$', '', code, flags=re.M)
        code = code.replace('"/altir/', '"').replace('opendir("/altir")', 'opendir(".")')
        (Path(tmp) / name).write_text(code)
    libs = [] if platform.system() == 'Darwin' else ['-lcrypto']
    subprocess.run(['c++', '-std=c++17', '-I.', '-I', src, root/'tests/storage95.cpp',
                    '-lz', *libs, '-o', 'storage95'], cwd=tmp, check=True)
    subprocess.run(['./storage95', root/'tests/fixtures/Contador.altiro', root/'tests/fixtures/Horizonte.altiro', root/'tests/fixtures/Duo.altiro', root/'tests/fixtures/Estado.altiro',root/'tests/fixtures/Vasos-alpha1.altiro',root/'SDK/vasos.altiro'], cwd=tmp, check=True)
