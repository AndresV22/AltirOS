function check091(p,singleApp=false){
 const n=p.length;
 if(n<44||n>8192||p.slice(0,5).join()!=='65,76,84,82,1'||![1,2,4].includes(p[5])||p[6]>15||p[7]!==15||p[8]||p[9]>9||(p[9]===9&&p[10]>10)||!(p[11]|p[12]|p[13])||!p[14]||p[14]>96||p[31])return false;
 const mix=p[5]===4,modern=p[9]===9&&p[10]>=7,app=mix||p[5]===2,counter=p[15]===129;
 if((mix||p[6]>7)&&!modern||mix&&counter)return false;
 if(app?(!counter&&(p[15]<1||p[15]>4)):p[15]!==0)return false;
 let seen=0,hasCounter=false;
 if(!/^[a-z][a-z0-9-]*\x00+$/.test(String.fromCharCode(...p.slice(16,32))))return false;
 let crc=-1,base=32+8*p[14],work=0,events=0;
 if(base>n-4)return false;
 for(let i=0;i<n-4;i++){crc^=p[i];for(let j=0;j<8;j++)crc=(crc>>>1)^((crc&1)?0xedb88320:0)}
 for(let i=0;i<4;i++)if(((~crc>>>(8*i))&255)!==p[n-4+i])return false;
 if(p[9]===9&&p[10]===10&&app){
  if(!singleApp||p[5]!==2||p[14]!==1||p[15]!==1||p[32]!==37||p[33]!==1||p[34]>63||p[35]>1||(!p[34]&&p[35])||p.slice(36,40).join()!=='1,0,0,0'||p[n-5])return false;
  try{program10(appSource10(p),0,0,new Date(now),p[6],{goal:p[34],daily:p[35]});return true}catch{return false}
 }
 const end=base;let widgets=0;
 if(mix){
  if(base+8>n-4||String.fromCharCode(...p.slice(base,base+4))!=='CMP1'||p[base+4]!==p[15]||p[base+5]!==p[6])return false;
  base+=8
 }
 for(let j=32;j<end;j+=8){
  const [op,e,x,y,a,b,l,h]=p.slice(j,j+8),off=l+256*h;
  const target=e&112;
  if(target&&(!mix||![16,32].includes(target)))return false;
  if(target!==16)seen|=e&15;
  if(op>2&&op!==7)widgets|=1<<(op-1);
  if(op>=14&&!modern)return false;
  if(op===12){if(!counter)return false;hasCounter=true}
  if(op===13||op===14){
   if(p[9]!==9||p[10]<6||String.fromCharCode(...p.slice(base+off,base+off+b))!==(op===13?'return 1440-minute':'return minute*100/1440'))return false;
  }
  if(op===18){
   if(p[5]!==2||p[15]!==2||p[14]!==1||p[9]!==9||p[10]<8||p[6]!==15||
      e!==3||x||y||a!==200||b!==200||off)return false;
   continue
  }
  if(op===43){
   const text=String.fromCharCode(...p.slice(base+off,base+off+b)),cells=templateCells103(text);
   if(app||p[9]!==9||p[10]!==10||!(e&15)||!a||a>12||!b||text.length!==b||
      cells>33||/[^\x01\x02 -~]/.test(text)||x+cells*6*a>200||y+8*a>200)return false;
   work+=cells*48*a*a;continue
  }
  if(op>=38&&op<=42){
   const [width,height]=sharedSize103(op,a,b);
   const length=op===42?Math.ceil(a/8)*b:0;
   if(app||p[9]!==9||p[10]!==10||!(e&15)||!a||!height||x+width>200||y+height>200||
      (op<=40&&(a>12||b))||(!length&&off)||base+off+length>n-4)return false;
   work+=width*height;continue
  }
  if(op===36){
   const bytes=p.slice(base+off,base+off+b),cut=bytes.indexOf(0);
   if(mix||p[9]!==9||p[10]<9||!(e&15)||!a||a>12||base+off+b>n-4||cut<1||cut>33||b-cut<2||b-cut>34||bytes.some((c,k)=>k!==cut&&(c<32||c>126)))return false;
   const width=6*a*Math.max(cut,b-cut-1);
   if(x+width>200||y+8*a>200)return false;
   work+=width*8*a;continue
  }
  if(op>=23&&op<=35){
   const [w,hgt]=widgetSize(op,a,b);
   if(app||!modern||p[10]<8||off||!(e&15)||!a||!w||!hgt||x+w>200||y+hgt>200||
      (widgetPermission(op,b)&~p[6]))return false;
   if((op===23||op===24)&&b>1||op===25&&b>=symbolNames.length||op===27&&b>5)return false;
   if(op>=24&&op<=27&&(op===27&&(b===3||b===4)?a!==174:a>12))return false;
   if(op===35&&(a<32||b>31||(b&12)===12))return false;
   if(op===35||op===27&&b!==5)events|=e&15;
   work+=w*hgt;continue
  }
  if(op>=19&&op<=22){
   if(app||p[9]!==9||p[10]<8||!(p[6]&1)||!(e&15)||!a||a>12||b||off||x+8*a>200||y+8*a>200)return false;
   work+=64*a*a;continue
  }
  if(!op||op>17||(op===11&&(a!==174||b!==49))||!(e&15)||!a||(op===2&&(!b||b>33)))return false;
  if(op===17){
   if(mix||app||p[9]!==9||p[10]<8||p[6]!==15||a!==2||b||off||x+144>200||y+38>200)return false;
   work+=144*38;continue
  }
  let chars=[0,0,b,5,9,4,5,0,2,5,0,0,4,4,4,6,4][op],size=op===7?Math.ceil(a/8)*b:(op===2||op===13||op===14)?b:0;
  let w=chars?6*chars*a:a,height=chars?8*a:b;
  if((chars&&(a>12||(op!==2&&op!==13&&op!==14&&b)))||([0,0,0,1,1,2,4,0,1,4,4,1,0,1,1,8,1][op]&~p[6])||!height||x+w>200||y+height>200||(!size&&off)||base+off+size>n-4)return false;
  if(op===2&&p.slice(base+off,base+off+b).some(v=>v<32||v>126))return false;
  if((op===3||op===11)&&(!mix||target))events|=target===32?15:e&15;
  work+=w*height;
 }
 if(mix&&(events!==15||widgets!==p[end+6]+256*p[end+7]))return false;
 return work<=240000&&(app?seen===(1<<(p[15]&7))-1&&counter===hasCounter:events===15)
}
let event091=1;
built091.packageVersion="2.0.0";built091.packageBytes=built091.length+43;
const external093=[built091];
faces.push('cumbre');pref.face=14;
