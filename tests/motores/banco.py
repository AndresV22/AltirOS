from perfil import prepare,here
import sys,subprocess,shutil
from pathlib import Path
base=Path(sys.argv[1]).resolve()
dest=base/'Seguridad'
dest.mkdir(exist_ok=True)
with __import__('tempfile').TemporaryDirectory() as tmp:
 d=prepare(base/'berry',tmp)
 for h in (Path(tmp)/'generate').glob('*.h'):shutil.move(h,d/h.name)
 for h in d.glob('*.[ch]'):h.write_text(h.read_text().replace('../generate/',''))
 shutil.copy(here/'casos.c',d)
 subprocess.run(['cc','-O2','-I',d,*d.glob('*.c'),'-lm','-o',base/'local96'],check=True)
 subprocess.run([base/'local96'],check=True,timeout=5)
 shutil.copytree(d,dest/'src',dirs_exist_ok=True)
 shutil.copy(here/'Seguridad.ino',dest)
