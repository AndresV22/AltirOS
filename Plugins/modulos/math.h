// Las operaciones de coma flotante se delegan al anfitrión.
#define M(fn,id) asm(".text; .global " #fn "; " #fn ": li a7," #id "; ecall; ret")
M(__adddf3,14); M(__subdf3,2); M(__muldf3,3); M(__divdf3,4);
M(__floatsidf,5); M(__floatunsidf,6); M(__fixdfsi,7); M(__fixunsdfsi,8);
M(__ltdf2,9); M(__gtdf2,9); M(__gedf2,9); M(__ledf2,9); M(__eqdf2,9); M(__nedf2,9);
M(sin,10); M(floor,11); M(round,12); M(sqrt,13);
extern "C" double sin(double),floor(double),round(double),sqrt(double);
struct tmElements_t {int Day,Month,Hour,Minute;};
void breakTime(unsigned t,tmElements_t &p){call(6,t,0,0,0,0,(int)&p);}
String two(int n){return String(n<10?"0":"")+String(n);}
