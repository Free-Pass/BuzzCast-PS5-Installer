#pragma once
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#ifdef __APPLE__
#include <CommonCrypto/CommonDigest.h>
#else
#include <mbedtls/sha256.h>
#endif
#ifndef HOMEBASE
#define HOMEBASE "/data/homebrew/"
#define ASSETS "/app0/assets/"
#define SAVE "/data/buzzcast-installer"
#endif
#define TITLE HOMEBASE "PPSA99303/"
#define ROOT TITLE "rpcs3/"
#define EXE TITLE "eboot.bin"
namespace bc {
enum Build { Unknown, Official, Legacy, Current, Missing, Blocked };
constexpr const char* sha[]={"","1c310ad2b8d2696afad317117565ab5a2f773a6fc19080674cd873cd7485b55f","31617154621ee77a75ad6e6503a28f7260b76948536598d10f76c5989ea89848","77c6059806026ac7a1bc37afea37e70ec3c86a005ac74125e57d7f80c8d7777a"};
static unsigned char buf[262144];
inline Build identify(const char* path){
 int f=open(path,O_RDONLY|O_NOFOLLOW);
 if(f<0)return errno==ENOENT?Missing:Blocked;
 unsigned char digest[32];
#ifdef __APPLE__
 CC_SHA256_CTX c; CC_SHA256_Init(&c);
#else
 mbedtls_sha256_context c; mbedtls_sha256_init(&c); mbedtls_sha256_starts(&c,0);
#endif
 long n;
 while((n=read(f,buf,sizeof buf))>0){
#ifdef __APPLE__
 CC_SHA256_Update(&c,buf,n);
#else
 if(mbedtls_sha256_update(&c,buf,n)){n=-1;break;}
#endif
 }
 close(f);
#ifdef __APPLE__
 CC_SHA256_Final(digest,&c);
#else
 if(mbedtls_sha256_finish(&c,digest))n=-1;
 mbedtls_sha256_free(&c);
#endif
 if(n<0)return Blocked;
 char hex[65];
 for(int i=0;i<32;i++)snprintf(hex+i*2,3,"%02x",(unsigned)digest[i]);
 for(int i=1;i<=3;i++)if(!strcmp(hex,sha[i]))return Build(i);
 return Unknown;
}
inline int exists(const char* path){
 int fd=open(path,O_RDONLY|O_NOFOLLOW);
 if(fd<0)return errno==ENOENT?0:-1;
 close(fd);return 1;
}
inline int load(const char* path){
 int fd=open(path,O_RDONLY|O_NOFOLLOW);
 buf[0]=0;
 if(fd<0)return errno==ENOENT?0:-1;
 size_t pos=0;long n=0;
 while(pos<sizeof buf-1&&(n=read(fd,buf+pos,sizeof buf-1-pos))>0)pos+=n;
 close(fd);buf[pos]=0;
 return n<0||pos==sizeof buf-1||memchr(buf,0,pos)?-1:1;
}
inline const char* scan(Build &b){
 if(exists(HOMEBASE)!=1){b=Blocked;return "blocked";}
 b=identify(EXE);
 switch(b){
 case Official:return "official";
 case Legacy:return "legacy";
 case Missing:return "missing";
 case Blocked:return "blocked";
 case Unknown:return "unknown";
 default:break;
 }
 if(exists(ROOT)!=1||exists(TITLE "rpcs3-root.txt")!=0||
 load(TITLE "rpcs3-location.txt")<0||
 (buf[0]&&strncmp((char*)buf,"where=console",13)))return "config";
 if(load(ROOT "config/launcher.txt")<0)return "config";
 bool off=false;int players=0;
 char *save=nullptr;
 for(char *line=strtok_r((char*)buf,"\r\n",&save);line;line=strtok_r(nullptr,"\r\n",&save)){
 char key[64],val[64];
 if(sscanf(line," setting %63s %63s",key,val)!=2)continue;
 if(!strcmp(key,"buzzcast_mode"))off=!strcmp(val,"off");
 if(!strcmp(key,"buzzcast_players"))players=!strcmp(val,"4")?4:8;
 }
 if(off)return "off";
 if(!players){
 const char* flags[]={ROOT "buzzcast",ROOT "buzzcast.txt",ROOT "flags/buzzcast",ROOT "flags/buzzcast.txt",ROOT "buzzcast8",ROOT "buzzcast8.txt",ROOT "flags/buzzcast8",ROOT "flags/buzzcast8.txt"};
 int mask=0;
 for(int i=0;i<8;i++){int v=exists(flags[i]);if(v<0)return "config";mask|=v<<(i/4);}
 players=mask==1?4:8;
 }
 return players==4?"ready4":"ready8";
}
inline bool copyVerified(const char* src,const char* dst,Build expected){
 int in=open(src,O_RDONLY|O_NOFOLLOW);
 if(in<0)return false;
 int out=open(dst,O_WRONLY|O_CREAT|O_EXCL|O_NOFOLLOW,0755);
 if(out<0){close(in);return false;}
 long n;bool ok=true;
 while(ok&&(n=read(in,buf,sizeof buf))>0){
 for(long i=0;i<n;){long w=write(out,buf+i,n-i);if(w<=0){ok=false;break;}i+=w;}
 }
 ok=ok&&n==0&&fsync(out)==0;
 if(close(out))ok=false;
 close(in);
 if(ok&&identify(dst)==expected)return true;
 unlink(dst);return false;
}
inline bool change(Build from){
 if(from!=Current&&from!=Legacy&&from!=Official)return false;
 Build to=from==Current?Official:Current;
 const char* src=to==Official?ASSETS "official.dat":ASSETS "v2.dat";
 if(identify(EXE)!=from||identify(src)!=to)return false;
 if(mkdir(SAVE,0755)&&errno!=EEXIST)return false;
 const char* bak=from==Official?SAVE "/official.bak":from==Legacy?SAVE "/v1.bak":SAVE "/v2.bak";
 if(identify(bak)==Missing&&!copyVerified(EXE,bak,from))return false;
 if(identify(bak)!=from)return false;
 const char* tmp=TITLE "eboot.buzzcast.tmp";
 if(!copyVerified(src,tmp,to))return false;
 if(identify(EXE)!=from||rename(tmp,EXE)){unlink(tmp);return false;}
 return identify(EXE)==to;
}
}
