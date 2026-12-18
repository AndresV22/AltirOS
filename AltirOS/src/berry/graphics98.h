// Private bindings for the reviewed applications. No hardware is touched here.
enum {Pixel98=1, Fill98, Text98, Line98, Rect98, Circle98, Disc98, Bar98, Icon98};
static int font98;
static int invalid98(bvm *vm){
 be_raise(vm,"value_error","argumento de dibujo");
 return 0;
}
static int integers98(bvm *vm,int n){
 if(be_top(vm)!=n)return 0;
 for(int i=1;i<=n;i++)if(!be_isint(vm,i)||be_toint(vm,i)<0||be_toint(vm,i)>200)return 0;
 return 1;
}
static int graphic98(bvm *vm,int kind,int n){
 if(!integers98(vm,n)||pending98.count>=8)return invalid98(vm);
 int x=be_toint(vm,1),y=be_toint(vm,2);
 int a=n>2?be_toint(vm,3):1,b=n>3?be_toint(vm,4):1;
 if(x>=200||y>=200)return invalid98(vm);
 if(kind==Line98){
  if(a>=200||b>=200)return invalid98(vm);
 }else if(kind==Circle98||kind==Disc98){
  if(a>x||a>y||x+a>=200||y+a>=200)return invalid98(vm);
 }else{
  if(kind==Icon98)a=b=8;
  if(!a||!b||x+a>200||y+b>200)return invalid98(vm);
 }
 if(kind==Bar98&&be_toint(vm,5)>100)return invalid98(vm);
 BerryDraw98 *d=&pending98.draw[pending98.count++];
 d->kind=kind;d->x=x;d->y=y;d->a=a;d->b=b;
 if(kind==Bar98)d->value=be_toint(vm,5);
 be_return_nil(vm);
}
#define SHAPE98(name,kind,n) static int name(bvm *vm){return graphic98(vm,kind,n);}
SHAPE98(pixel98,Pixel98,2)
SHAPE98(fill98,Fill98,4)
SHAPE98(line98,Line98,4)
SHAPE98(rect98,Rect98,4)
SHAPE98(circle98,Circle98,3)
SHAPE98(disc98,Disc98,3)
SHAPE98(progress98,Bar98,5)
SHAPE98(icon98,Icon98,2)
static int selectFont98(bvm *vm){
 if(!integers98(vm,1)||be_toint(vm,1)>1)return invalid98(vm);
 font98=be_toint(vm,1);
 be_return_nil(vm);
}
static int text98(bvm *vm){
 if(be_top(vm)!=4||!be_isint(vm,1)||!be_isint(vm,2)||!be_isint(vm,3)||!be_isstring(vm,4))return invalid98(vm);
 int x=be_toint(vm,1),y=be_toint(vm,2),scale=be_toint(vm,3);
 const char *s=be_tostring(vm,4);
 size_t n=strlen(s);
 if(pending98.count>=8||x<0||x>=200||y<0||y>=200||scale<1||scale>6||
    n>33||n*6*scale+font98>(size_t)(200-x)||8*scale>200-y)return invalid98(vm);
 for(size_t i=0;i<n;i++)if((unsigned char)s[i]<32||(unsigned char)s[i]>126)return invalid98(vm);
 BerryDraw98 *d=&pending98.draw[pending98.count++];
 d->kind=Text98;d->x=x;d->y=y;d->a=scale;d->value=font98;
 memcpy(d->text,s,n+1);
 be_return_nil(vm);
}
static int width98(bvm *vm){
 if(be_top(vm)!=2||!be_isstring(vm,1)||!be_isint(vm,2)||be_toint(vm,2)<1||be_toint(vm,2)>6)return invalid98(vm);
 be_pushint(vm,strlen(be_tostring(vm,1))*6*be_toint(vm,2)+font98);
 be_return(vm);
}
static int pulse98(bvm *vm){
 if(!integers98(vm,1)||be_toint(vm,1)>100)return invalid98(vm);
 if(input98->app&&input98->key==3&&!pending98.pulse)pending98.pulse=be_toint(vm,1);
 be_return_nil(vm);
}
static int language98(bvm *vm){be_pushstring(vm,input98->language?"es":"en");be_return(vm);}
NUMBER98(key98,key)
NUMBER98(page98,page)
static const char appSource98[]=
 "display_font(1) display_icon(12,14) display_text(30,10,2,'PULSO') "
 "display_font(0) display_line(12,36,187,36) "
 "if event_page()==0 "
 " display_text(12,52,2,'BATERIA') display_text(12,80,4,str(battery_percent())+'%') "
 " display_rect(12,128,176,16) display_progress(15,131,170,10,battery_percent()) "
 "else "
 " display_text(12,52,2,'LUNA') display_text(12,80,4,str(astro_moon())+'%') "
 " display_circle(161,92,21) display_disc(161,92,10) "
 "end "
 "display_text(12,171,1,'ARRIBA / ABAJO     OK PULSO') "
 "if event_key()==3 vibration_pulse(60) end";
