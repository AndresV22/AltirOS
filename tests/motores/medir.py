"""Prueba temporal exclusiva para el Watchy de Andrés y particiones Huge APP."""
import os,sys,time,statistics,subprocess
from pathlib import Path
import serial
os.umask(0o077)
port='/dev/cu.usbserial-5B0B0429571'
tool=Path.home()/'Library/Arduino15/packages/esp32/tools/esptool_py/5.3.1/esptool'
def esp(*args):
 subprocess.run([tool,'--chip','esp32','--port',port,'--baud','115200',*args],check=True)
def read_block(root,address,size):
 path=root/f'{address:06x}.part'
 for attempt in range(3):
  try:
   path.unlink(missing_ok=True)
   esp('read-flash',hex(address),hex(size),path)
   data=path.read_bytes()
   if len(data)!=size:raise ValueError('Lectura incompleta')
   path.unlink()
   return data
  except (subprocess.CalledProcessError,ValueError):
   if attempt==2:raise
   print(f'Reintentando bloque {address:#x} en 3 segundos…',flush=True)
   time.sleep(3)

def summary(lines):
 for name in ['Lua','Berry']:
  data={}
  for line in lines:
   if not line.startswith('VM96,'):continue
   _,r,m,t,p,d,ok=line.strip().split(',')
   if m!=name or int(r)<2:continue
   if ok!='1' or int(p)<=0 or int(t)<=0:raise ValueError(line)
   data[int(r)]=int(t),int(p),int(d)
  if set(data)!=set(range(2,42)):raise ValueError('Serie incompleta')
  t,p,d=zip(*data.values())
  print(name,'mediana µs',statistics.median(t),'p95 µs',sorted(t)[37],'pico heap B',max(p),'saldo B',sum(d))
def security_summary(lines):
 expected="normal bucle captura recursion os sys sintaxis open compile input print memoria recuperacion".split()
 if lines.count('SECSTART96')!=1 or not lines or lines[-1]!='END96':
  raise ValueError('Prueba incompleta o reloj reiniciado.')
 rows=lines[lines.index('SECSTART96')+1:-1]
 if len(rows)!=len(expected):raise ValueError('Faltan resultados.')
 failures=[]
 for name,row in zip(expected,rows):
  fields=row.split(',')
  if len(fields)!=8 or fields[:2]!=['SEC96',name]:raise ValueError('Resultado inesperado '+row)
  ok,rc,ticks,peak,left,denied=map(int,fields[2:])
  good=ok==1 and 0<peak<=32768 and left==0
  print(name,'OK' if good else 'FALLO', 'pico',peak,'B', 'código',rc)
  if not good:failures.append(name)
 if failures:raise ValueError('Revisar '+', '.join(failures))
 print('Berry 13/13. Registro de seguridad validado.')

def main():
 security='--seguridad' in sys.argv
 report=security_summary if security else summary
 if '--resumen' in sys.argv:
  return report(Path(sys.argv[-1]).read_text().splitlines())
 prefix='secbin/Seguridad.ino' if security else 'finalbin/Motores.ino'
 image=Path(prefix+'.bin')
 length=(image.stat().st_size+4095)//4096*4096
 if not 0<length<=0x300000:raise ValueError('Tamaño inesperado')
 pending=Path('restaurar.txt')
 def restore():
  original=Path(pending.read_text())
  esp('write-flash','0x10000',original)
  esp('verify-flash','0x10000',original)
  pending.unlink()
  print('Aplicación original verificada.')
 if pending.exists():
  print('Restauración pendiente. Verifica que siga conectado el mismo reloj.')
  if input('Escribe RESTAURAR para continuar > ')=='RESTAURAR':restore()
  return
 root=Path(time.strftime('prueba-%Y%m%d-%H%M%S'))
 root.mkdir(mode=0o700)
 print('Respaldo de los sectores que ocupará la prueba a 115200 baudios.',flush=True)
 table=read_block(root,0x8000,4096)
 if table[:3072]!=Path(prefix+'.partitions.bin').read_bytes()[:3072]:
  raise ValueError('Particiones distintas. Prueba cancelada.')
 original=root/'original.bin'
 with original.open('xb') as out:
  for offset in range(0,length,65536):
   data=read_block(root,65536+offset,min(65536,length-offset))
   if not offset and data[0]!=233:raise ValueError('Aplicación desconocida.')
   out.write(data)
   print(f'Respaldo {out.tell()//1024} / {length//1024} KiB',flush=True)
  out.flush()
  os.fsync(out.fileno())
 if original.stat().st_size!=length:raise ValueError('Respaldo incompleto.')
 esp('verify-flash','0x10000',original)
 pending.write_text(str(original))
 lines=[]
 try:
  esp('write-flash','0x10000',image)
  with serial.Serial(port,115200,timeout=.5) as s:
   time.sleep(3)
   s.reset_input_buffer()
   s.write(b'T')
   end=time.monotonic()+25
   while time.monotonic()<end:
    line=s.readline().decode(errors='replace').strip()
    if line:lines.append(line)
    if line=='END96':break
 finally:
  try:(root/'resultados.csv').write_text('\n'.join(lines)+'\n')
  finally:restore()
 print("Registro",root/"resultados.csv")
 report(lines)
if __name__=='__main__':
 try:main()
 except (OSError,ValueError,subprocess.CalledProcessError,KeyboardInterrupt) as e:
  print('Prueba interrumpida.',e)
  if Path('restaurar.txt').exists():
   print('Reabre el mismo lanzador con el mismo reloj y escribe RESTAURAR.')
  else:print('No hay restauración pendiente. Si falló la conexión, revisa el cable USB de datos.')
  sys.exit(1)
