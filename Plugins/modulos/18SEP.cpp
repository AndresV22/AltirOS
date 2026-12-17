#include "api.h"
ENTRY{
 if(q.key){if(q.key==Accept||q.key==Back)q.view.go(Menu);return;}
 int n=q.remaining;
 mid(q.time,9,4);mid(q.date,51);
 for(int i=0;i<12;i++)for(int y=0;y<8;y++)call(2,4+16*i+y*6/7,71+y,13-2*(y*6/7),1);
 label(String(n),73-15*String(n).length(),86,5);
 surface().drawRect(137,87,45,30,fg);surface().fillRect(137,87,15,15,fg);
 for(int y=102;y<116;y+=2)surface().drawFastHLine(138,y,43,fg);
 const uint8_t star[]={8,8,28,127,62,28,54,34};
 surface().drawBitmap(140,90,star,8,8,bg);
 mid(!n?"Hoy es 18 SEP":n==1?"día para 18 SEP":"días para 18 SEP",144);
 surface().fillRect(0,169,200,31,fg);mid("Fiestas Patrias",177,2,true);
}
