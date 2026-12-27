#include "syn.hpp"
int main(){for(int m:{28,31,33,45,57,69,76,88}){for(int k=0;k<2;k++){Str o;if(k){o.T60=.42;o.damp=.62;}o.bright=.9;Buf b=pluck(mtof(m),k?.4f:1.5f,o);char f[40];sprintf(f,"wav/_p%d_%d.wav",m,k);wav(f,b,0);}}
 {Buf b=choir(mtof(57),2);norm1(b);wav("wav/_ch.wav",b,0);}}
