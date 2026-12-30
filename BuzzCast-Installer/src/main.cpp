#include "demo_renderer.hpp"
#include "core.hpp"
extern "C" {
int sceUserServiceInitialize(const void*);
int sceUserServiceGetInitialUser(int*);
int scePadInit();
int scePadOpen(int,int,int,const void*);
int scePadReadState(int,void*);
int scePadClose(int);
}
namespace ps5::demo {
using namespace bc;
const char *page="checking";
static bool valid=false;
void draw(Canvas& c) noexcept{
 static uint32_t data[524288];
 char path[128];snprintf(path,sizeof path,ASSETS "%s.ui",page);
 int f=open(path,O_RDONLY);size_t pos=0;
 if(f>=0){
 while(pos<sizeof data){long n=read(f,(char*)data+pos,sizeof data-pos);if(n<=0)break;pos+=n;}
 close(f);}
 unsigned total=0;
 for(unsigned i=0;i+1<pos/4;i+=2){if(data[i]>2073600-total){total=0;break;}total+=data[i];}
 valid=total==2073600;
 c.render(data,pos/4);
}
bool pollUI() noexcept{
 static Build b=Unknown;
 static int delay=0,handle=-1;
 static bool armed=false,confirm=false,init=false;

 if(!strcmp(page,"checking")){
 if(delay++<300&&exists(HOMEBASE)!=1)return false;
 page=scan(b);armed=false;return true;}
 if(!strcmp(page,"busy")){
 page=valid&&change(b)?scan(b):"error";armed=false;return true;}
 if(!init){sceUserServiceInitialize(nullptr);scePadInit();init=true;}
 if(handle<0){int user;if(sceUserServiceGetInitialUser(&user)<0)return false;
 handle=scePadOpen(user,0,0,nullptr);if(handle<0)return false;}
 alignas(16) unsigned d[128]={};
 if(scePadReadState(handle,d)<0){scePadClose(handle);handle=-1;armed=false;return false;}
 if(!valid||!((unsigned char*)d)[0x4c]||(d[0]&0x80000000)){armed=false;return false;}
 unsigned key=d[0]&0xf000;
 if(!key){armed=true;return false;}
 if(!armed)return false;
 armed=false;
 if(confirm){
 if(key!=0x2000&&key!=0x4000)return false;
 confirm=false;page=key==0x4000?"busy":"checking";return true;}
 if(key==0x8000){page="checking";delay=0;return true;}
 if(!strcmp(page,"error"))return false;
 if(key==0x4000&&(b==Official||b==Legacy)){page="install";confirm=true;return true;}
 if(key==0x1000&&b==Current){page="restore";confirm=true;return true;}
 return false;
}
}
int main(){ps5::demo::run(ps5::demo::draw,{});}
