#pragma once
// 174 × 49. Horizontal spans keep each segment solid with a one-pixel joint.
inline void lcd093(int x,int y,int hour,int minute,uint16_t color){
 static constexpr uint8_t mask[]={63,6,91,79,102,109,125,7,127,111};
 int digits[]={hour/10,hour%10,minute/10,minute%10};
 for(int i=0;i<4;i++){
  int m=mask[digits[i]],left=x+10+i*36+(i>=2?14:0);
  for(int r=0;r<49;r++){
   int u=left+(48-r)/10;
   for(int k=0;k<3;k++){
    int t=abs(r-2-22*k);
    if(t<=2&&(m&(k==0?1:k==1?64:8)))
     surface().drawFastHLine(u+4+t,y+r,20-2*t,color);
   }
   int v=r>24?r-22:r;
   if(v<3||v>23)continue;
   int cut=v<5?5-v:v>21?v-21:0;
   if(m&(r>24?16:32))surface().drawFastHLine(u+cut,y+r,5-2*cut,color);
   if(m&(r>24?4:2))surface().drawFastHLine(u+23+cut,y+r,5-2*cut,color);
  }
 }
 surface().fillCircle(x+88,y+15,3,color);
 surface().fillCircle(x+86,y+33,3,color);
}
