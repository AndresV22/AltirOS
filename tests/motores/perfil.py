"""Configure the same Berry test build on macOS and ESP32."""
from pathlib import Path
import re,shutil,subprocess,sys
here=Path(__file__).resolve().parent
def prepare(base,tmp):
 d=Path(tmp)/'src'
 shutil.copytree(base/'src',d)
 for name in ['berry_conf.h','be_port.c','be_modtab.c']:
  shutil.copy(base/'default'/name,d)
 p=d/'berry_conf.h'
 s=p.read_text()
 for k,v in {'INTGER_TYPE':0,'USE_SINGLE_FLOAT':1,'USE_PERF_COUNTERS':1,'VM_OBSERVABILITY_SAMPLING':11,'STACK_TOTAL_MAX':128,'BYTES_MAX_SIZE':4096,'USE_FILE_SYSTEM':0,'USE_SHARED_LIB':0,'USE_BYTECODE_LOADER':0,'USE_BYTECODE_SAVER':0}.items():
  s,n=re.subn(r'^#define BE_'+k+r'\s+.*$',f'#define BE_{k} {v}',s,flags=re.M)
  assert n==1,k
 s=re.sub(r'(#define BE_USE_(?!STRING)\w+_MODULE\s+)1',r'\g<1>0',s)
 for key,func in [('MALLOC','quota_alloc'),('FREE','quota_free'),('REALLOC','quota_realloc')]:
  s,n=re.subn(r'^#define BE_EXPLICIT_'+key+r'\s+.*$',f'#define BE_EXPLICIT_{key} {func}',s,flags=re.M)
  assert n==1
 p.write_text(s)
 p=d/'be_mem.c'
 p.write_text('#include "quota.h"\n'+p.read_text())
 for file in ['quota.h','quota.c']:shutil.copy(here/file,d)
 p=d/'be_baselib.c'
 s,n=re.subn(r'^    (open|compile|input|print), func\(.*$','',p.read_text(),flags=re.M)
 assert n==4
 p.write_text(s)
 (Path(tmp)/'generate').mkdir()
 subprocess.run([sys.executable,base/'tools/coc/coc','-o','generate','src','-c','src/berry_conf.h'],cwd=tmp,check=True)
 return d
