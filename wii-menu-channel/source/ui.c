#include "ui.h"
#include "render_assets.h"
#include <gccore.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#define W 640
#define H 480
#define RGB(r,g,b) (((unsigned)(r)<<16)|((unsigned)(g)<<8)|(unsigned)(b))
#define BG RGB(22,22,22)
#define SUR RGB(33,33,33)
#define ALT RGB(40,40,40)
#define EDGE RGB(65,65,65)
#define WHITE RGB(222,222,222)
#define MUTED RGB(185,185,185)
#define BLUE RGB(44,151,250)
#define GOLD RGB(225,173,24)
#define GREEN RGB(112,186,114)
static uint32_t pix[W*H] __attribute__((aligned(32)));
static void plot(int x,int y,unsigned c){if((unsigned)x<W&&(unsigned)y<H)pix[y*W+x]=c;}
static void blend(int x,int y,unsigned c,unsigned a){
 if(!a||(unsigned)x>=W||(unsigned)y>=H)return;
 if(a==255){plot(x,y,c);return;}
 unsigned v=pix[y*W+x],b=255-a;
 unsigned r=((((v>>16)&255)*b+((c>>16)&255)*a)/255);
 unsigned g=((((v>>8)&255)*b+((c>>8)&255)*a)/255);
 unsigned bl=(((v&255)*b+(c&255)*a)/255);
 plot(x,y,RGB(r,g,bl));
}
static void rect(int x,int y,int w,int h,unsigned c){
 for(int yy=y;yy<y+h;yy++)for(int xx=x;xx<x+w;xx++)plot(xx,yy,c);
}
static void rounded(int x,int y,int w,int h,int radius,unsigned c){
 for(int yy=y;yy<y+h;yy++)for(int xx=x;xx<x+w;xx++){
  int dx=0,dy=0;
  if(xx<x+radius)dx=x+radius-xx;
  if(xx>=x+w-radius)dx=xx-(x+w-radius-1);
  if(yy<y+radius)dy=y+radius-yy;
  if(yy>=y+h-radius)dy=yy-(y+h-radius-1);
  if(dx*dx+dy*dy<=radius*radius)plot(xx,yy,c);
 }
}
static void panel(int x,int y,int w,int h,int r,unsigned c,unsigned border){
 rounded(x,y,w,h,r,border);
 rounded(x+2,y+2,w-4,h-4,r>2?r-2:0,c);
}
static int adv(char ch,int bold){
 unsigned k=(unsigned char)ch;if(k<32||k>126)k='?';
 return ra_glyph_adv[bold*95+k-32];
}
static int strwidth(const char*s,int bold){
 int n=0;for(int i=0;s&&s[i]&&i<120;i++)n+=adv(s[i],bold);return n;
}
static void text(int x,int y,const char*s,int bold,unsigned col,int max){
 if(!s)return;
 int base=x;
 for(int i=0;s[i]&&i<120;i++){
  unsigned k=(unsigned char)s[i];if(k<32||k>126)k='?';
  int step=adv((char)k,bold);if(x+step>base+max)break;
  const unsigned char *glyph=ra_font_bytes+(bold*95+k-32)*RA_GLYPH_W*RA_GLYPH_H;
  for(int yy=0;yy<RA_GLYPH_H;yy++)for(int xx=0;xx<RA_GLYPH_W;xx++){
   unsigned a=glyph[yy*RA_GLYPH_W+xx];if(a)blend(x+xx,y+yy,col,a);
  }
  x+=step;
 }
}
static void center(int x,int y,int w,const char*s,int bold,unsigned col){
 text(x+(w-strwidth(s,bold))/2,y,s,bold,col,w);
}
static void logo(int x,int y){
 for(int yy=0;yy<RA_LOGO_H;yy++)for(int xx=0;xx<RA_LOGO_W;xx++){
  const unsigned char*p=ra_logo_bytes+(yy*RA_LOGO_W+xx)*4;
  if(p[3])blend(x+xx,y+yy,RGB(p[0],p[1],p[2]),p[3]);
 }
}
/* Optional on-disk cover/badge thumbnails. RGB565 big-endian, generated
 * offline by export_ra_library.py. Assets never contain API credentials.
 * Only numeric IDs and trusted, built-in SD/USB directories are used. */
static unsigned char asset_bytes[64*64*2];
static int art(int x,int y,int w,int h,const char*location,
               const char*kind,unsigned id,int source_size){
 if(!location || !kind ||
    (strncmp(location,"sd:/",4)!=0 && strncmp(location,"usb:/",5)!=0))
  return 0;
 if((source_size!=40 && source_size!=64) || w<=0 || h<=0)return 0;
 char path[160];
 int n=snprintf(path,sizeof path,"%sassets/%s_%u.rgb565",location,kind,id);
 if(n<=0 || n>=(int)sizeof path)return 0;
 FILE*f=fopen(path,"rb");if(!f)return 0;
 const size_t expected=(size_t)source_size*source_size*2;
 const size_t received=fread(asset_bytes,1,expected,f);
 int extra=fgetc(f);
 fclose(f);
 if(received!=expected || extra!=EOF)return 0;
 for(int py=0;py<h;py++){
  int sy=py*source_size/h;
  for(int px0=0;px0<w;px0++){
   int sx=px0*source_size/w;
   size_t pos=((size_t)sy*source_size+sx)*2;
   unsigned color=((unsigned)asset_bytes[pos]<<8)|asset_bytes[pos+1];
   unsigned r=((color>>11)&31)*255/31;
   unsigned g=((color>>5)&63)*255/63;
   unsigned b=(color&31)*255/31;
   plot(x+px0,y+py,RGB(r,g,b));
  }
 }
 return 1;
}
static void pill(int x,int y,int w,const char*s,int sel,unsigned color){
 panel(x,y,w,27,11,sel?RGB(35,55,68):SUR,sel?BLUE:EDGE);
 center(x,y+6,w,s,0,color);
}

static void chrome(const char*username,int demo){
 rect(0,0,W,97,BG);rect(0,95,W,2,BLUE);
 logo(20,4);text(195,18,"RetroAchievements",1,WHITE,360);
 text(195,51,"Wii Library",0,MUTED,250);
 text(480,21,username,0,MUTED,145);
 if(demo)pill(508,58,112,"DEMO",1,GOLD);
}
static void footer(int view){
 rect(0,443,W,37,BG);rect(0,442,W,1,EDGE);
 pill(18,449,40,"A",1,WHITE);text(65,455,view==0?"Open":"Select",0,WHITE,118);
 pill(188,449,40,"B",0,WHITE);text(235,455,"Back",0,WHITE,84);
 pill(336,449,40,"1",0,WHITE);text(383,455,"Filter",0,WHITE,95);
 pill(497,449,63,"HOME",0,WHITE);text(567,455,"Exit",0,WHITE,57);
}
static void progress(int x,int y,int w,int h,unsigned earned,unsigned total){
 rounded(x,y,w,h,h/2,ALT);
 if(total&&earned){
  unsigned n=(unsigned)((uint64_t)w*earned/total);
  if(n> (unsigned)w)n=(unsigned)w;
  if(n<6)n=6;
  rounded(x,y,(int)n,h,h/2,BLUE);
 }
}
static void library(const Game*g,unsigned count,unsigned selected,unsigned scroll,const char*location){
 panel(20,110,600,326,13,SUR,EDGE);
 text(38,123,"My Wii Games",1,WHITE,365);
 char s[52];snprintf(s,sizeof s,"%u games",count);
 text(510,131,s,0,MUTED,100);rect(38,157,562,1,EDGE);
 if(!count){text(45,211,"No Wii games in account cache.",1,MUTED,500);return;}
 if(selected<scroll)scroll=selected;
 if(selected>=scroll+6)scroll=selected-5;
 for(int row=0;row<6;row++){
  unsigned i=scroll+(unsigned)row;if(i>=count)break;
  int y=164+row*44;
  panel(39,y,560,41,9,i==selected?RGB(33,54,71):ALT,i==selected?BLUE:ALT);
  rounded(46,y+5,34,31,5,BG); if(!art(48,y+6,31,29,location,"cover",g[i].id,64)) text(48,y+11,"Wii",0,BLUE,32);
  text(90,y+6,g[i].name,0,i==selected?WHITE:MUTED,340);
  snprintf(s,sizeof s,"%u/%u HC:%u",g[i].earned,g[i].total,g[i].hard);
  text(445,y+9,s,0,i==selected?GOLD:MUTED,150);
 }
}
static unsigned ach_count(const Ach*a,unsigned len,unsigned game,int all){
 unsigned n=0;for(unsigned i=0;i<len;i++)if(a[i].game==game&&(all||a[i].earned))n++;return n;
}
static unsigned ach_at(const Ach*a,unsigned len,unsigned game,int all,unsigned rank){
 unsigned n=0;
 for(unsigned i=0;i<len;i++)if(a[i].game==game&&(all||a[i].earned)){
  if(n++==rank)return i;
 }return len;
}
static void details(const Game*g,const Ach*a,unsigned len,unsigned current,unsigned scroll,int all,const char*location){
 /* RA game page: separate spacious game summary from achievement cards. */
 panel(20,104,600,132,12,SUR,EDGE);
 rounded(33,117,78,82,10,ALT);
 if(!art(37,121,71,74,location,"cover",g->id,64)) center(33,140,78,"Wii",1,BLUE);
 text(122,116,g->name,1,WHITE,476);
 text(122,147,"Base Set",0,GOLD,100);
 char s[104];
 snprintf(s,sizeof s,"%u / %u achievements  |  %u hardcore",g->earned,g->total,g->hard);
 text(219,148,s,0,MUTED,378);
 progress(122,182,382,15,g->earned,g->total);
 snprintf(s,sizeof s,"%u%%",g->total?100*g->earned/g->total:0);
 text(514,178,s,1,BLUE,82);
 text(122,205,"Your achievement progress",0,MUTED,440);

 pill(21,240,134,"Achievements",1,WHITE);
 pill(163,240,104,all?"All":"Unlocked",0,GOLD);
 pill(481,240,137,"B: Games",0,WHITE);

 unsigned count=ach_count(a,len,g->id,all);
 if(!count){
  panel(21,275,598,165,11,ALT,EDGE);
  text(43,303,"No achievement details in the account cache.",1,MUTED,550);
  text(43,339,"Export achievements on your PC to display them.",0,MUTED,550);
  return;
 }
 if(current<scroll)scroll=current;
 if(current>=scroll+3)scroll=current-2;
 for(int row=0;row<3;row++){
  unsigned rank=scroll+(unsigned)row,idx=ach_at(a,len,g->id,all,rank);
  if(idx==len)break;
  const Ach*it=&a[idx];int y=274+row*56;
  panel(21,y,598,54,10,rank==current?RGB(42,60,74):(row%2?SUR:ALT),rank==current?BLUE:EDGE);
  panel(31,y+6,43,42,7,RGB(34,34,34),it->hard?GOLD:EDGE);
  if(!art(32,y+7,40,40,location,"badge",it->id,40)) center(31,y+15,43,it->hard?"HC":"RA",1,it->hard?GOLD:MUTED);
  text(84,y+6,it->name,1,it->earned?WHITE:MUTED,340);
  text(85,y+28,it->desc,0,it->earned?BLUE:MUTED,344);
  snprintf(s,sizeof s,"%u pts",it->points);
  text(497,y+6,s,1,GOLD,106);
  text(496,y+28,it->hard?"Hardcore":it->earned?"Unlocked":"Locked",0,it->earned?GOLD:MUTED,115);
 }
}
static void help(void){
 panel(21,110,599,324,12,SUR,EDGE);
 text(41,126,"Wii Library Help",1,WHITE,505);
 const char*lines[]={
  "Your RetroAchievements Wii library",
  "A: open a game and its achievement set",
  "D-pad: browse games or achievements",
  "Gold: achievement points / hardcore",
  "1: all achievements or unlocked only",
  "B: return to the Wii game list",
  "HOME: exit to Wii Menu",
  "Account data: cached on SD or USB",
  "Your Wii theme and IOS remain unchanged"
 };
 for(int i=0;i<9;i++)text(45,170+i*28,lines[i],0,i>=7?GOLD:MUTED,536);
}
static unsigned luma(unsigned c){
 int r=(int)(c>>16&255),g=(int)(c>>8&255),b=(int)(c&255);
 return (unsigned)((77*r+150*g+29*b)>>8);
}
static unsigned cb(unsigned c){
 int r=(int)(c>>16&255),g=(int)(c>>8&255),b=(int)(c&255);
 int v=128+((-43*r-85*g+128*b)>>8);
 return v<0?0:v>255?255:(unsigned)v;
}
static unsigned cr(unsigned c){
 int r=(int)(c>>16&255),g=(int)(c>>8&255),b=(int)(c&255);
 int v=128+((128*r-107*g-21*b)>>8);
 return v<0?0:v>255?255:(unsigned)v;
}
static void present(void*fb,int fbw,int fbh){
 if(!fb||fbw<2||fbh<2)return;
 uint32_t*out=(uint32_t*)fb;
 for(int y=0;y<fbh;y++){
  int sy=y*H/fbh;
  for(int x=0;x<fbw/2;x++){
   int sx=2*x*W/fbw;
   unsigned a=pix[sy*W+sx],b=pix[sy*W+((sx+1<W)?sx+1:W-1)];
   out[y*(fbw/2)+x]=(luma(a)<<24)|(((cb(a)+cb(b))/2)<<16)
                        |(luma(b)<<8)|((cr(a)+cr(b))/2);
  }
 }
 DCFlushRange(fb,(unsigned)fbw*fbh*2u);
}
void ra_ui_render(void*fb,int width,int height,int view,int all,int demo,
 const char*username,const char*source,const Game*games,unsigned ng,
 const Ach*ach,unsigned na,unsigned game_index,unsigned ach_index,
 unsigned game_scroll,unsigned ach_scroll){
for(unsigned i=0;i<W*H;i++)pix[i]=BG;
 chrome(username,demo);
 if(view==0)library(games,ng,game_index,game_scroll,source);
 else if(view==1&&ng&&game_index<ng)
  details(&games[game_index],ach,na,ach_index,ach_scroll,all,source);
 else help();
 footer(view);
 present(fb,width,height);
}
