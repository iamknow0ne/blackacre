#include <cstdio>
#include <cstdint>
#include <vector>
#include <cstring>
#include <zlib.h>
static void ch(FILE*f,const char*t,const std::vector<uint8_t>&d){uint8_t b[4]={uint8_t(d.size()>>24),uint8_t(d.size()>>16),uint8_t(d.size()>>8),uint8_t(d.size())};fwrite(b,1,4,f);std::vector<uint8_t> x(t,t+4);x.insert(x.end(),d.begin(),d.end());fwrite(x.data(),1,x.size(),f);uint32_t c=crc32(0,x.data(),x.size());uint8_t e[4]={uint8_t(c>>24),uint8_t(c>>16),uint8_t(c>>8),uint8_t(c)};fwrite(e,1,4,f);}
void savePNG(const char*fn,int w,int h,const uint8_t*d){FILE*f=fopen(fn,"wb");fwrite("\x89PNG\r\n\x1a\n",1,8,f);std::vector<uint8_t> i={uint8_t(w>>24),uint8_t(w>>16),uint8_t(w>>8),uint8_t(w),uint8_t(h>>24),uint8_t(h>>16),uint8_t(h>>8),uint8_t(h),8,6,0,0,0};ch(f,"IHDR",i);std::vector<uint8_t> r;for(int y=0;y<h;y++){r.push_back(0);r.insert(r.end(),d+y*w*4,d+(y+1)*w*4);}uLongf n=compressBound(r.size());std::vector<uint8_t> z(n);compress2(z.data(),&n,r.data(),r.size(),9);z.resize(n);ch(f,"IDAT",z);ch(f,"IEND",{});fclose(f);}
