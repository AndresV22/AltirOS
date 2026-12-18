#pragma once
String duration04(uint32_t n){
 return two(n/3600)+":"+two(n/60%60)+":"+two(n%60);
}
void timerView04(){
 auto &t=tools04;
 title("Temporizador");
 int n=t.left(now04,schedule04.duration);
 bool run=t.timer.running;
 const char* fields04[]={"Horas","Minutos","Segundos"};
 mid(t.editing?fields04[ui.field]:t.done?"Finalizado":run?"En marcha":t.timer.total?"En pausa":"Duración",40);
 int vals[]={n/3600,n/60%60,n%60};
 for(int i=0;i<3;i++){
  int x=38+i*62;bool sel=t.editing&&ui.field==i;
  if(sel)surface().fillRect(x-26,65,52,40,fg);
  label(two(t.editing?ui.values[i]:vals[i]),x-23,71,4,sel);
  if(i<2)label(":",x+22,73,3);
  label(fields04[i],x-3*glyphCount(tr99(fields04[i])),112,1);
 }
 surface().drawFastHLine(8,131,184,fg);
 if(t.editing){
  mid(ui.field==2&&!ui.values[0]&&!ui.values[1]&&!ui.values[2]?"Mínimo 1 s":ui.field==2?"OK guardar":"OK siguiente",144);
  mid("Arriba +    Abajo -    Atrás <",181,1);
 }else{
  mid(t.done?"OK repetir":run?"OK pausar":t.timer.total?"OK reanudar":"OK iniciar",144);
  mid(run?"Arriba consultar":"Arriba reiniciar   Abajo editar",181,1);
 }
}
void chronoView04(){
 auto &t=tools04;bool run=t.chrono.running;
 title("Cronómetro");
 mid(run?"En marcha":t.chrono.total?"En pausa":"Listo",38,1);
 auto s=t.chrono.elapsed(now04)/10;
 mid(duration04(s/100)+":"+two(s%100),62,s<36000000?3:2);
 surface().drawFastHLine(9,106,182,fg);
 if(t.count){
  mid(String("Marca ")+String(int(t.lapIndex+1))+"/"+String(int(t.count))+"   1 = reciente",116,1);
  auto lap=t.laps[t.lapIndex];mid(duration04(lap/100)+":"+two(lap%100),131);
 }else mid("Sin marcas",124);
 mid(run?"OK pausar":t.chrono.total?"OK reanudar":"OK iniciar",156);
 mid(run?"Arriba consultar   Abajo marcar":"Arriba marcas   Abajo reiniciar",184,1);
}
void alarmView04(){
 auto &t=tools04;
 title(String("Alarma ")+String(ui.pos+1)+" / 8");
 auto &a=t.editing?t.draft:schedule04.alarms[ui.pos];
 const char* names[]={"Hora","Minutos","Repetir","Estado"};
 mid(t.editing?names[ui.field]:"Horario de 24 h",37,1);
 for(int i=0;i<2;i++){
  int x=24+i*93;bool sel=t.editing&&ui.field==i;
  if(sel)surface().fillRect(x-5,51,65,45,fg);
  label(two(i?a.minute:a.hour),x,56,5,sel);
 }
 label(":",88,58,4);
 for(int i=2;i<4;i++){
  bool sel=t.editing&&ui.field==i;int y=104+28*(i-2);
  if(sel)surface().fillRect(10,y,180,24,fg);
  mid(i==2?repeat04[a.repeat]:a.enabled?"Activada":"Apagada",y+5,2,sel);
 }
 mid(t.editing?(ui.field==3?"OK guardar":"OK siguiente"):"OK editar",162);
 mid(t.editing?"Flechas cambiar    Atrás volver":"Flechas elegir alarma",187,1);
}
void notice04(){
 title("Alarma");String ids;
 for(int i=0;i<8;i++)if(tools04.ring&(1<<i))ids+=String(i+1)+" ";
 mid(ids,44,ids.length()>12?1:2);mid(two(stamp.Hour)+":"+two(stamp.Minute),76,5);
 mid("OK +5 min",143);mid("Atrás descartar",174);
}
