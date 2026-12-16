/* RetroAchievements Wii Library. Standard IOS homebrew; no System Menu patch. */
#include <gccore.h>
#include <wiiuse/wpad.h>
#include <ogc/console.h>
#include <ogc/ios.h>
#include <ogc/system.h>
#include <fat.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ui.h"
#define MAX_GAMES 700
#define MAX_ACH 15000
static Game games[MAX_GAMES];static Ach ach[MAX_ACH];
static unsigned ng,na,gi,ai,gs,as;
static int view,all=1,demo,dirty=1;
static char username[60]="Offline",location[70]="Demo";
static void copy(char*d,size_t n,const char*s){size_t i=0;if(!n)return;while(s&&*s&&i+1<n){unsigned char c=*s++;d[i++]=(c>=32&&c<127)?c:' ';}d[i]=0;}
static unsigned cols(char*s,char**c,unsigned max){unsigned n=1;c[0]=s;for(char*p=s;*p;p++){if(*p=='\r'||*p=='\n'){*p=0;break;}if(*p=='\t'&&n<max){*p=0;c[n++]=p+1;}}return n;}
static unsigned number(const char*s){return (unsigned)strtoul(s,NULL,10);}
static int games_load(const char*path){
 FILE*f=fopen(path,"r");if(!f)return 0;char line[512],*c[7];
 while(fgets(line,sizeof line,f)){
  if(*line=='#'||*line=='\n')continue;
  unsigned n=cols(line,c,7);
  if(!strcmp(c[0],"ACCOUNT")){if(n>1)copy(username,sizeof username,c[1]);continue;}
  if(n<5||ng>=MAX_GAMES)continue;
  Game*g=&games[ng];g->id=number(c[0]);if(!g->id)continue;
  copy(g->name,sizeof g->name,c[1]);g->earned=number(c[2]);g->hard=number(c[3]);g->total=number(c[4]);ng++;
 }
 fclose(f);return ng>0;
}
static void ach_load(const char*path){
 FILE*f=fopen(path,"r");if(!f)return;char line[512],*c[8];
 while(fgets(line,sizeof line,f)){
  if(*line=='#'||*line=='\n')continue;
  if(cols(line,c,8)<7||na>=MAX_ACH)continue;
  Ach*a=&ach[na];a->id=number(c[0]);a->game=number(c[1]);if(!a->id||!a->game)continue;
  copy(a->name,sizeof a->name,c[2]);copy(a->desc,sizeof a->desc,c[3]);a->points=number(c[4]);a->earned=number(c[5]);a->hard=number(c[6]);na++;
 }
 fclose(f);
}
static void sample(void){
 const char*names[]={"Mario Kart Wii [DEMO]","Super Mario Galaxy [DEMO]","Twilight Princess [DEMO]","Wii Sports Resort [DEMO]"};
 const unsigned totals[]={30,75,60,45},earned[]={8,22,5,12},hard[]={3,10,1,7};
 const char*titles[]={"First Finish","Fast Lane","Time Trial Hero","Star Collector","Galactic Explorer","Into Hyrule","Island Explorer"};
 const char*desc[]={"Finish your first race.","Win on 150cc.","Beat an expert staff ghost.","Get your first star.","Find a hidden galaxy.","Begin an adventure.","Try five island activities."};
 const unsigned gids[]={1,1,1,2,2,3,4};ng=4;na=7;demo=1;
 copy(username,sizeof username,"SAMPLE DATA ONLY");
 for(unsigned i=0;i<ng;i++){games[i].id=i+1;copy(games[i].name,sizeof games[i].name,names[i]);games[i].earned=earned[i];games[i].hard=hard[i];games[i].total=totals[i];}
 for(unsigned i=0;i<na;i++){ach[i].id=1000+i;ach[i].game=gids[i];copy(ach[i].name,sizeof ach[i].name,titles[i]);copy(ach[i].desc,sizeof ach[i].desc,desc[i]);ach[i].points=5+i*5;ach[i].earned=(i==0||i==1||i==3||i==5||i==6);ach[i].hard=(i==0||i==3||i==6);}
}
static void init_data(void){
 int found=0;
 if(fatInitDefault()){
  const char*prefix[]={"sd:/apps/ra-home/","usb:/apps/ra-home/","sd:/ra-home/","usb:/ra-home/"};
  for(unsigned i=0;i<4&&!found;i++){
   char path[140];snprintf(path,sizeof path,"%sgames.tsv",prefix[i]);
   if(games_load(path)){snprintf(path,sizeof path,"%sachievements.tsv",prefix[i]);ach_load(path);copy(location,sizeof location,prefix[i]);found=1;}
  }
 }
 if(!found)sample();
}
static unsigned ach_count(void){unsigned n=0;for(unsigned i=0;i<na;i++)if(ach[i].game==games[gi].id&&(all||ach[i].earned))n++;return n;}
static void *s_fb;
static GXRModeObj *s_mode;
static void paint(void){
 ra_ui_render(s_fb,s_mode->fbWidth,s_mode->xfbHeight,view,all,demo,username,location,games,ng,ach,na,gi,ai,gs,as);
}
int main(int argc,char**argv){
 (void)argc;(void)argv;
 VIDEO_Init();WPAD_Init();PAD_Init();
 GXRModeObj*mode=VIDEO_GetPreferredMode(NULL);
 void*fb=MEM_K0_TO_K1(SYS_AllocateFramebuffer(mode));
 s_fb=fb;s_mode=mode;
 VIDEO_Configure(mode);VIDEO_SetNextFramebuffer(fb);VIDEO_SetBlack(FALSE);VIDEO_Flush();VIDEO_WaitVSync();
 init_data();
 for(;;){
  WPAD_ScanPads();PAD_ScanPads();
  u32 w=WPAD_ButtonsDown(0),g=PAD_ButtonsDown(0);
  int up=(w&WPAD_BUTTON_UP)||(g&PAD_BUTTON_UP);
  int down=(w&WPAD_BUTTON_DOWN)||(g&PAD_BUTTON_DOWN);
  int left=(w&WPAD_BUTTON_LEFT)||(g&PAD_BUTTON_LEFT)||(w&WPAD_BUTTON_MINUS);
  int right=(w&WPAD_BUTTON_RIGHT)||(g&PAD_BUTTON_RIGHT)||(w&WPAD_BUTTON_PLUS);
  int yes=(w&WPAD_BUTTON_A)||(g&PAD_BUTTON_A);
  int back=(w&WPAD_BUTTON_B)||(g&PAD_BUTTON_B);
  if((w&WPAD_BUTTON_HOME)||(g&PAD_BUTTON_START))break;
  if((w&WPAD_BUTTON_2)||(g&PAD_BUTTON_Y)){view=2;dirty=1;}
  if((w&WPAD_BUTTON_1)||(g&PAD_BUTTON_X)){all=!all;ai=as=0;dirty=1;}
  if(view==2){if(yes||back){view=0;dirty=1;}}
  else if(view==0){
   if((up||left)&&gi>0){gi--;dirty=1;}
   if((down||right)&&gi+1<ng){gi++;dirty=1;}
   if(yes&&ng){view=1;ai=as=0;dirty=1;}
  }else{
   unsigned count=ach_count();
   if((up||left)&&ai>0){ai--;dirty=1;}
   if((down||right)&&ai+1<count){ai++;dirty=1;}
   if(back){view=0;dirty=1;}
  }
  if(dirty){paint();dirty=0;}
  VIDEO_WaitVSync();
 }
 WPAD_Shutdown();SYS_ResetSystem(SYS_RETURNTOMENU,0,0);return 0;
}
