"""Codifica cada carta con referencias de 12 bits y bloques literales."""
import re
from pathlib import Path
def pack(b):
 out=bytearray()
 i=0
 while i<len(b):
  mask=len(out);out.append(0)
  for k in range(8):
   if i==len(b):break
   for n in range(min(18,len(b)-i),2,-1):
    j=b.rfind(b[i:i+n],0,i)
    if j<0:continue
    out[mask]|=1<<k
    out.extend(((n-3)*4096+i-j).to_bytes(2,'little'))
    i+=n
    break
   else:out.append(b[i]);i+=1
 return out
s=Path(__file__).with_name('Arcana.h').read_text()
data=bytearray()
pos=[]
for row in s.split('artArc')[1].splitlines()[1:23]:
 b=bytes(map(int,re.findall(r'\d+',row)))
 assert len(b)==2888
 pos.append(len(data))
 data.extend(pack(b))
Path(__file__).with_name('packed.h').write_text(s.split('static const uint8_t artArc')[0]+'const unsigned short offsets[]={'+','.join(map(str,pos))+'};\nconst uint8_t art[]={'+','.join(map(str,data))+'};\n')
