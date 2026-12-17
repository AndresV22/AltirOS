"""Genera los cuatro paquetes cerrados y su lista de huellas para el firmware."""
import hashlib, os, subprocess, tempfile
from pathlib import Path
os.chdir(Path(__file__).resolve().parent)
default=Path.home()/'Library/Arduino15/packages/esp32/tools/esp-rv32'
tool=os.environ.get('RV_PREFIX') or str(sorted(default.glob('*/bin/riscv32-esp-elf-g++'))[-1])[:-3]
import cards
out=['#pragma once','static constexpr unsigned char hashes94[][32]={']
with tempfile.TemporaryDirectory() as tmp:
 for k,(name,id,perm) in enumerate([('Mascota','mascota',3),('Astro','astro',9),('18SEP','18-sep',1),('Tarot','tarot',1)],1):
  subprocess.run([tool+'g++','-march=rv32im','-mabi=ilp32','-Os','-ffreestanding','-fno-exceptions','-fno-rtti','-nostdlib','-fno-builtin','-fno-stack-protector','-ffunction-sections','-fdata-sections','-Wl,--gc-sections,--no-relax','-Tlink.ld',name+'.cpp','-o',tmp+'/mod'],check=True)
  subprocess.run([tool+'objcopy','-O','binary',tmp+'/mod',tmp+'/bin'],check=True)
  # Índice de exportaciones. ID de aplicación, esferas, preferencias y datos persistentes.
  exports=bytes([(1,4,5,16)[k-1],(2,1,1,1)[k-1],(3,10,4,12)[k-1],9 if k==1 else 0,k in (1,4),k==1,0,0])
  b=b'ALTR'+bytes([2,3,perm,15,0,9,4,1,0,0,k,0])+id.encode().ljust(16,b'\0')+exports+Path(tmp+'/bin').read_bytes()
  print(name,len(b))
  assert len(b)<=65535
  out.append('{'+','.join(map(str,hashlib.sha256(b).digest()))+'},')
  Path('../'+name+'.altiro').write_bytes(b)
Path('../../AltirOS/src/Hashes94.h').write_text('\n'.join(out+['};','']))
import factory
