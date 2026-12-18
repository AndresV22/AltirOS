#pragma once
#include <stdint.h>
#include <string.h>

// Parse a bounded Berry subset before passing any source to the VM.
namespace script10 {
struct Parser {
 const char *p;
 unsigned permissions, vars=0, depth=0, draws=0;
 bool space(){while(*p==' ')++p;return true;}
 bool take(const char *s){
  space();size_t n=strlen(s);
  if(strncmp(p,s,n))return false;
  p+=n;return true;
 }
 bool number(){
  space();const char *start=p;
  while(*p>='0'&&*p<='9')++p;
  return p>start&&p-start<=4&&(p-start==1||*start!='0');
 }
 bool variable(bool declare=false){
  space();if(*p<'a'||*p>'h')return false;
  unsigned bit=1u<<(*p++-'a');
  if(!declare)return vars&bit;
  if(vars&bit)return false;
  vars|=bit;return true;
 }
 bool atom(){
  static const struct {const char *name;unsigned perm;} reads[]={
   {"event_key()",0},{"event_kind()",0},{"state_get()",0},{"state_goal()",0},{"state_progress()",0},{"state_daily()",0},
   {"clock_hour()",1},{"clock_minute()",1},{"clock_day()",1},{"clock_month()",1},
   {"battery_percent()",2},{"activity_steps()",4},{"activity_goal()",4},
   {"weather_temperature()",8},{"astro_moon()",1}
  };
  for(auto &r:reads)if(take(r.name))return !(r.perm&~permissions);
  return number()||variable();
 }
 bool literal(){
  if(!take("'"))return false;
  const char *start=p;
  while(*p&&*p!='\''&&*p!='\\'&&*p!='\n')++p;
  if(*p!='\''||p-start>33)return false;
  ++p;return true;
 }
 bool condition(){
  if(take("system_language()"))return take("==")&&(take("'es'")||take("'en'"));
  if(!atom())return false;
  if(!(take("==")||take("!=")||take("<=")||take(">=")||take("<")||take(">")))return false;
  return take("nil")||atom();
 }
 bool statement(){
  if(take("if "))return !depth++&&condition();
  if(take("end"))return depth--==1;
  if(take("state_set("))return atom()&&take(")");
  if(take("display_text(")){
   if(++draws>8)return false;
   for(int i=0;i<3;i++)if(!number()||!take(","))return false;
   return (literal()||(take("str(")&&atom()&&take(")")))&&take(")");
  }
  static const struct {const char *name;int args;} shapes[]={
   {"display_line(",4},{"display_rect(",4},{"display_fill_rect(",4},
   {"display_circle(",3},{"display_disc(",3},{"display_pixel(",2},
   {"display_progress(",5},{"display_icon(",2},{"display_font(",1}
  };
  for(auto &s:shapes)if(take(s.name)){
   if(s.args>1&&++draws>8)return false;
   for(int i=0;i<s.args;i++)if((i&&!take(","))||!atom())return false;
   return take(")");
  }
  bool decl=take("var ");
  if((decl&&depth)||!variable(decl)||!take("=")||!atom())return false;
  return !(take("+")||take("-"))||number();
 }
 bool valid(){
  unsigned lines=0;
  while(*p){
   space();if(!*p)break;
   if(*p!='\n'&&(++lines>32||!statement()))return false;
   space();if(*p&&*p++!='\n')return false;
  }
  return draws&&!depth;
 }
};
inline bool valid(const uint8_t *src,size_t n,unsigned permissions){
 if(n<2||n>769||src[n-1])return false;
 for(size_t i=0;i<n-1;i++)if(src[i]!=10&&(src[i]<32||src[i]>126))return false;
 Parser parser{reinterpret_cast<const char*>(src),permissions};
 return parser.valid();
}
}
