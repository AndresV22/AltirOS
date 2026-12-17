#pragma once
// Fixed QR v3-M for the 12-character AltirOS session key.
// One block, 44 data bytes and 26 Reed-Solomon check bytes, mask 0.
namespace portal072 {
int product(int a,int b){
 int r=0;
 while(b){
  if(b&1)r^=a;
  b>>=1;a<<=1;if(a&256)a^=285;
 }
 return r;
}
void encode(const char *payload,int len,uint8_t *grid){
 uint8_t msg[70]={},gen[27]={};
 msg[0]=64|(len>>4);msg[1]=(len&15)<<4;
 for(int i=0;i<len;i++){
  int v=payload[i];
  msg[i+1]|=v>>4;msg[i+2]=(v&15)<<4;
 }
 for(int i=len+2;i<44;i++)msg[i]=((i-len)&1)?17:236;
 gen[0]=1;
 int alpha=1;
 for(int i=1;i<=26;i++){
  for(int j=i;j>0;j--)gen[j]^=product(gen[j-1],alpha);
  alpha=product(alpha,2);
 }
 for(int i=0;i<44;i++){
  int lead=msg[i]^msg[44];
  for(int j=0;j<26;j++)msg[44+j]=(j==25?0:msg[45+j])^product(lead,gen[j+1]);
 }
 // 0 is free. Reserved modules use 2 for white and 3 for black.
 for(int i=0;i<29;i++)grid[6*29+i]=grid[i*29+6]=3-(i&1);
 for(int k=0;k<4;k++){
  int cx=k==3?22:k==1?25:3,cy=k==3?22:k==2?25:3;
  int radius=k==3?2:4;
  for(int y=-radius;y<=radius;y++)for(int x=-radius;x<=radius;x++){
   if(cx+x<0||cx+x>=29||cy+y<0||cy+y>=29)continue;
   int dist=abs(x)>abs(y)?abs(x):abs(y);
   grid[(cy+y)*29+cx+x]=(k==3?dist==1:dist==2||dist==4)?2:3;
  }
 }
 for(int i=0;i<15;i++){
  int value=2+((0x5412>>i)&1);
  int a=i<6?i:i<8?i+1:8,b=i<8?8:i==8?7:14-i;
  grid[a*29+b]=value;
  grid[i<8?8*29+28-i:(14+i)*29+8]=value;
 }
 grid[21*29+8]=3;
 int bit=0,up=1;
 for(int right=28;right>0;right-=2){
  if(right==6)right--;
  for(int row=0;row<29;row++)for(int j=0;j<2;j++){
   int x=right-j,y=up?28-row:row;
   if(grid[y*29+x])continue;
   int v=bit<560?(msg[bit>>3]>>(7-(bit&7)))&1:0;
   grid[y*29+x]=v^(1-((x+y)&1));bit++;
  }
  up=1-up;
 }
}
void draw(){
 char payload[48];
 int len=snprintf(payload,sizeof(payload),"WIFI:T:WPA;S:AltirOS;P:%s;;",pass06);
 uint8_t grid[841]={};
 encode(payload,len,grid);
 for(int y=0;y<29;y++)for(int x=0;x<29;x++)
  if(grid[y*29+x]&1)surface().fillRect(27+5*x,20+5*y,5,5,fg);
 mid("AltirOS   Atrás: volver",187,1);
}
}
