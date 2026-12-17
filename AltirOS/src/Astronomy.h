#pragma once
#include <math.h>
// Days from J2000, east positive. Truncated periodic terms, geometric horizon.
namespace sky07 {
const double rad07=0.017453292519943295;
double norm07(double x){return x-360*floor(x/360);}
double sn07(double x){return sin(norm07(x)*rad07);}
double cs07(double x){return sn07(90+x);}
double elong07(double t){
 const double D=297.8501921+12.19074912*t,M=357.5291092+.98560028*t,L=134.9633964+13.06499295*t,F=93.272095+13.22935024*t;
 return norm07(D+6.289*sn07(L)+1.274*sn07(2*D-L)+.658*sn07(2*D)+.214*sn07(2*L)-2.1*sn07(M)-.114*sn07(2*F)+.059*sn07(2*D-2*L)+.057*sn07(2*D-M-L)+.053*sn07(2*D+L)+.046*sn07(2*D-M)-.035*sn07(D)-.031*sn07(M+L)+.011*sn07(M-L)-.02*sn07(2*M));
}
}
