// Check component reads and portal rules for compatibility.
#include "Package98.h"
#include "PortalPolicy98.h"
#include <cassert>
#include <fstream>
#include <vector>
int main(int argc,char **argv){
 assert(plugin091::crc((const uint8_t*)"123456789",9)==0xcbf43926u);
 for(auto op:{plugin091::Battery,plugin091::Steps,plugin091::Goal,plugin091::DayPercent,plugin091::Temperature,plugin091::MoonLight}){
  const int cells=plugin091::variableCells99(op);
  assert(cells>=4);
  if(op==plugin091::Steps)assert(cells==5);
  for(int scale=1;scale<=4;scale++)for(int length=1;length<=cells;length++){
   int x=200-cells*6*scale;
   assert(plugin091::alignedX99(x,scale,cells,length)+length*scale*6==200);
  }
 }
 assert(plugin091::alignedX99(14,2,5,3)==38);
 assert(plugin091::alignedX99(14,2,3,5)==14);
 const char *host="192.168.4.1",*origin="http://192.168.4.1";
 assert(portal98::writable(host,origin)&&portal98::writable("192.168.4.1:80",origin));
 assert(!portal98::writable(host,nullptr)&&!portal98::writable(host,"null"));
 assert(!portal98::writable("otro",origin)&&!portal98::writable(host,"http://otro"));
 for(int i=1;i<argc;i++){
  std::ifstream f(argv[i],std::ios::binary);
  std::vector<uint8_t> b((std::istreambuf_iterator<char>(f)),{});
  auto p=b.data();auto n=b.size();
  assert(n>=44&&!package98::part(p,n,false,-1).data);
  if(p[5]==3){
   assert(!package98::part(p,n,true,0).data);
   continue;
  }
  if(p[4]==1){assert(plugin091::valid(p,n));continue;}
  assert(package98::valid(p,n));
  for(int a=0;a<2;a++){
   int count=p[a?14:15];
   for(int k=0;k<count;k++){
    auto part=package98::part(p,n,a,k);
    assert(plugin091::valid(part.data,part.size,a&&count==1));
   }
   assert(!package98::part(p,n,a,count).data);
  }
  b[33]=b[34]=255;
  assert(!package98::part(p,n,b[14]!=0,0).data);
 }
}
