#ifndef RA_UI_H
#define RA_UI_H
#include <stdint.h>
typedef struct {unsigned id,earned,hard,total;char name[90];} Game;
typedef struct {unsigned id,game,points,earned,hard;char name[75],desc[105];} Ach;
void ra_ui_render(void *framebuffer,int fb_width,int fb_height,int view,int show_all,int demo,
 const char *username,const char *source,const Game *games,unsigned ng,
 const Ach *ach,unsigned na,unsigned game_index,unsigned ach_index,
 unsigned game_scroll,unsigned ach_scroll);
#endif
