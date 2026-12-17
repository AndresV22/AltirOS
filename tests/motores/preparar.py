"""Prepara un sketch temporal con fuentes locales de Lua y Berry."""
from pathlib import Path
import re,shutil,subprocess,sys
base=Path(sys.argv[1]).resolve()
dest=base/'Motores'
dest.mkdir(exist_ok=True)
shutil.copy(Path(__file__).with_name('Motores.ino'),dest)
for name in ('lua','berry'):
 d=dest/'src'/name
 if d.exists():shutil.rmtree(d)
 d.mkdir(parents=True)
 if name=='lua':
  for f in (base/'lua-5.4.8/src').glob('*.[ch]'):
   if f.name not in ('lua.c','luac.c','onelua.c'):shutil.copy(f,d)
  p=d/'luaconf.h'
  p.write_text(re.sub(r'(#define LUA_32BITS\s+)0',r'\g<1>1',p.read_text()))
 else:
  (d.parent/'generate').mkdir(exist_ok=True)
  for folder in ('src','default'):
   for f in (base/'berry'/folder).glob('*.[ch]'):
    if f.name!='berry.c':shutil.copy(f,d)
  p=d/'berry_conf.h'
  p.write_text(re.sub(r'(#define BE_(?:USE_(?:(?!STRING)\w+_MODULE|FILE_SYSTEM|SHARED_LIB|BYTECODE_SAVER|BYTECODE_LOADER|PERF_COUNTERS)|DEBUG_\w+)\s+)1\b',r'\g<1>0',p.read_text()))
  p.write_text(re.sub(r'(#define BE_INTGER_TYPE\s+)2',r'\g<1>0',re.sub(r'(#define BE_USE_SINGLE_FLOAT\s+)0',r'\g<1>1',p.read_text())))
  subprocess.run([sys.executable,base/'berry/tools/coc/coc','-o','../generate','.', '-c','berry_conf.h'],cwd=d,check=True)
  for h in (d.parent/'generate').glob('*.h'):
   shutil.move(h,d/h.name)
  for h in d.glob('*.[ch]'):
   h.write_text(h.read_text().replace('../generate/',''))
