#include <obs-module.h>
#include <windows.h>
#include <stdio.h>
static uint32_t W=1920,H=1080;
static uint32_t width(void*p){return W;}
static uint32_t height(void*p){return H;}
static const char *name(void*p){return "test";}
static void *create(obs_data_t*s,obs_source_t*src){
 uint32_t *buf=bmalloc(W*H*4);
 for(int y=0;y<H;y++)for(int x=0;x<W;x++)
 buf[y*W+x]=0xff000000|(((x+y)/37%2?180:50)+x%13)*0x10101;
 obs_enter_graphics();
 gs_texture_t *t=gs_texture_create(W,H,GS_RGBA,1,(const uint8_t**)&buf,0);
 obs_leave_graphics();bfree(buf);return t;
}
static void destroy(void*p){obs_enter_graphics();gs_texture_destroy(p);obs_leave_graphics();}
static void draw(void*p,gs_effect_t*e){
 gs_effect_set_texture(gs_effect_get_param_by_name(e,"image"),p);
 gs_draw_sprite(p,0,W,H);
}
static struct obs_source_info pattern={.id="pattern",.type=OBS_SOURCE_TYPE_INPUT,.output_flags=OBS_SOURCE_VIDEO,.get_name=name,.create=create,.destroy=destroy,.get_width=width,.get_height=height,.video_render=draw};
int main(int argc,char**argv){
 char dll[MAX_PATH];GetFullPathNameA("./obs-fsr1.dll",MAX_PATH,dll,NULL);SetCurrentDirectoryA("C:/Program Files/obs-studio/bin/64bit");
 if(!obs_startup("en-US",NULL,NULL))return 1;
 struct obs_video_info vi={.graphics_module="C:/Program Files/obs-studio/bin/64bit/libobs-d3d11.dll",.fps_num=60,.fps_den=1,.base_width=2560,.base_height=1440,.output_width=2560,.output_height=1440,.output_format=VIDEO_FORMAT_RGBA};
 if(obs_reset_video(&vi))return 2;
 obs_module_t *m=NULL;
 if(obs_open_module(&m,argc>1?argv[1]:dll,".")!=MODULE_SUCCESS||!obs_init_module(m))return 3;
 obs_register_source(&pattern);
 int fail=0;unsigned last=0;
 for(int i=0;i<5;i++){
 if(i==3){W=2560;H=1440;}
 int h=i==0||i==4?1440:2160,w=h*16/9;
 obs_source_t *src=obs_source_create_private("pattern","sample",NULL);
 obs_data_t *s=obs_data_create();
 if(i>0&&i<4)obs_data_set_int(s,"height",2160);
 if(i==1)obs_data_set_int(s,"sharp",0);
 obs_source_t *f=obs_source_create_private("obs_fsr1_spatial","fsr",s);
 if(!f)return 4;
 obs_source_filter_add(src,f);
 obs_source_inc_showing(src);Sleep(150);
 printf("size %u x %u\n",obs_source_get_width(src),obs_source_get_height(src));
 if(obs_source_get_width(src)!=w||obs_source_get_height(src)!=h)fail=5;
 obs_enter_graphics();
 gs_texrender_t *rt=gs_texrender_create(GS_RGBA,GS_ZS_NONE);
 gs_stagesurf_t *stage=gs_stagesurface_create(w,h,GS_RGBA);
 if(!gs_texrender_begin(rt,w,h))return 6;
 gs_ortho(0,w,0,h,-100,100);
 obs_source_video_render(src);
 gs_texrender_end(rt);
 gs_stage_texture(stage,gs_texrender_get_texture(rt));
 uint8_t *bits;uint32_t pitch;
 if(!gs_stagesurface_map(stage,&bits,&pitch))return 7;
 unsigned hash=0,lo=255,hi=0,bad=0;
 for(int y=0;y<h;y+=5)for(int x=0;x<w;x+=3){
 unsigned v=bits[y*pitch+x*4];hash=hash*31+v;if(v<lo)lo=v;if(v>hi)hi=v;
 if(bits[y*pitch+x*4+3]!=255)bad++;
 }
 printf("TEST %d range %u-%u hash %x alpha errors %u\n",i,lo,hi,hash,bad);
 if(hi-lo<90||bad||(i==2&&hash==last))fail=8;
 last=hash;
 gs_stagesurface_unmap(stage);gs_stagesurface_destroy(stage);gs_texrender_destroy(rt);
 obs_leave_graphics();
 obs_source_dec_showing(src);obs_source_release(f);obs_source_release(src);obs_data_release(s);Sleep(80);
 }
 obs_shutdown();printf("RESULT %d\n",fail);return fail;
}



