#define HOMEBASE "hb/"
#define SAVE "backup"
#define ASSETS "assets/"
#include "../src/core.hpp"
#include <cassert>
using namespace bc;
void put(const char* path,const char* s=""){FILE *f=fopen(path,"w");assert(f);fputs(s,f);fclose(f);}
int main(){
 Build b;
 auto check=[&](const char*s){auto got=scan(b);printf("%s\n",got);assert(!strcmp(got,s));};
 check("blocked");mkdir("hb",0755);mkdir(TITLE,0755);check("missing");
 put(EXE,"unrecognized");check("unknown");assert(!change(b));unlink(EXE);
 assert(copyVerified(ASSETS "v2.dat",EXE,Current));check("config");
 mkdir(ROOT,0755);mkdir(ROOT "config",0755);check("ready8");
 put(ROOT "buzzcast.txt");check("ready4");put(ROOT "buzzcast8.txt");check("ready8");
 put(ROOT "config/launcher.txt","setting buzzcast_mode off\n");check("off");
 put(ROOT "config/launcher.txt","setting buzzcast_mode auto\nsetting buzzcast_players 4\n");check("ready4");
 assert(exists(SAVE)==0);assert(change(b));check("official");
 assert(identify(SAVE "/v2.bak")==Current);
 put(TITLE "eboot.buzzcast.tmp","busy");assert(!change(b));check("official");unlink(TITLE "eboot.buzzcast.tmp");
 assert(change(b));check("ready4");assert(identify(SAVE "/official.bak")==Official);
 unlink(EXE);assert(copyVerified("legacy",EXE,Legacy));check("legacy");assert(change(b));check("ready4");
 assert(identify(SAVE "/v1.bak")==Legacy);
 put(TITLE "rpcs3-location.txt","where=/mnt/usb0/PS5SX3/rpcs3");check("config");puts("OK");
}
