"""Run an isolated macOS test using the supplied Berry source directory."""
from pathlib import Path
import re,shutil,subprocess,sys,tempfile
base=Path(sys.argv[1]).resolve()
here=Path(__file__).resolve().parent
with tempfile.TemporaryDirectory() as tmp:
 from perfil import prepare
 d=prepare(base,tmp)
 subprocess.run(['cc','-O2','-Isrc',here/'seguridad.c',*d.glob('*.c'),'-lm','-o','test'],cwd=tmp,check=True)
 cases={'normal':('var v=0 var i=0 while i<144 v=(v*17+i*37+4200)%10007 i=i+1 end return v','ok'),
 'bucle':('while true end','limit'),'captura':('try while true end except .. return 0 end','limit'),
 'recursión':('def f() return 1+f() end return f()','deny'),
 'os':('import os','deny'),'sys':('import sys','deny'),'sintaxis':('var =','deny')}
 for name in ('open','compile','input','print'):
  cases[name]=('return '+name,'deny')
 failed=[]
 for name,args in cases.items():
  r=subprocess.run(['./test',*args],cwd=tmp,timeout=3,capture_output=True,text=True)
  print(name,r.returncode,r.stdout.strip())
  if r.returncode:failed.append(name)
 if failed:sys.exit(str(failed))
