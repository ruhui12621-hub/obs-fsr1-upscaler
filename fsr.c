// SPDX-License-Identifier: GPL-2.0-or-later
#include <obs-module.h>
#include <graphics/vec2.h>
OBS_DECLARE_MODULE()
static const char shader[] =
#include "shader.inc"
;
struct filter {
 obs_source_t *src;
 gs_effect_t *fx;
 gs_texrender_t *mid;
 uint32_t iw,ih,w,h,target;
 float amount;
};
static const char *name(void *p){return "FSR 1 超分辨率（EASU + RCAS）";}
static void defaults(obs_data_t *s){obs_data_set_default_int(s,"sharp",60);}
static obs_properties_t *props(void *p){
 obs_properties_t *v=obs_properties_create();
 obs_property_t *l=obs_properties_add_list(v,"height","目标高度（保持比例，仅放大）",OBS_COMBO_TYPE_LIST,OBS_COMBO_FORMAT_INT);
 obs_property_list_add_int(l,"跟随画布",0);
 obs_property_list_add_int(l,"1440p",1440);
 obs_property_list_add_int(l,"2160p（4K）",2160);
 obs_properties_add_int_slider(v,"sharp","RCAS 锐化（0 关闭）",0,100,1);
 return v;
}
static void update(void *p,obs_data_t *s){
 struct filter *a=p;
 int h=(int)obs_data_get_int(s,"height");
 a->target=h==1440||h==2160?h:0;
 a->amount=(float)obs_data_get_int(s,"sharp")/100.f;
}
static void tick(void *p,float dt){
 struct filter *a=p;
 obs_source_t *t=obs_filter_get_target(a->src);
 if(!t)return;
 a->w=a->iw=obs_source_get_base_width(t);
 a->h=a->ih=obs_source_get_base_height(t);
 struct obs_video_info vi;
 uint32_t h=a->target;
 if(!h && obs_get_video_info(&vi)) h=vi.base_height;
 if(a->ih && a->iw && h>a->ih){
 uint64_t w=((uint64_t)a->iw*h+a->ih/2)/a->ih;
 if(w && w<=8192 && h<=8192){a->w=(uint32_t)w;a->h=h;}
 }
}
static uint32_t width(void *p){return ((struct filter*)p)->w;}
static uint32_t height(void *p){return ((struct filter*)p)->h;}
static void destroy(void *p){
 struct filter *a=p;
 obs_enter_graphics();
 gs_texrender_destroy(a->mid);
 gs_effect_destroy(a->fx);
 obs_leave_graphics();
 bfree(a);
}
static void *create(obs_data_t *s,obs_source_t *src){
 struct filter *a=bzalloc(sizeof(*a)); a->src=src;
 obs_enter_graphics();
 a->fx=gs_effect_create(shader,"fsr1.effect",NULL);
 a->mid=gs_texrender_create(GS_RGBA,GS_ZS_NONE);
 obs_leave_graphics();
 if(!a->fx||!a->mid){destroy(a);return NULL;}
 update(a,s);return a;
}
static void render(void *p,gs_effect_t *unused){
 struct filter *a=p;
 if(!a->iw||!a->ih||a->h==a->ih){obs_source_skip_video_filter(a->src);return;}
 if(!obs_source_process_filter_begin(a->src,GS_RGBA,OBS_NO_DIRECT_RENDERING))return;
 gs_effect_t *fx=a->fx;
 struct vec2 in,out;
 vec2_set(&in,(float)a->iw,(float)a->ih);
 vec2_set(&out,1.f/a->w,1.f/a->h);
 gs_effect_set_vec2(gs_effect_get_param_by_name(fx,"sizeIn"),&in);
 gs_texrender_reset(a->mid);
 if(a->amount<=0||!gs_texrender_begin(a->mid,a->w,a->h)){
 obs_source_process_filter_end(a->src,fx,a->w,a->h);return;}
 gs_blend_state_push();
 gs_blend_function(GS_BLEND_ONE,GS_BLEND_ZERO);
 gs_ortho(0,(float)a->w,0,(float)a->h,-100,100);
 obs_source_process_filter_end(a->src,fx,a->w,a->h);
 gs_texrender_end(a->mid);
 gs_blend_state_pop();
 bool prev=gs_framebuffer_srgb_enabled();
 gs_enable_framebuffer_srgb(false);
 gs_effect_set_texture(gs_effect_get_param_by_name(fx,"image"),gs_texrender_get_texture(a->mid));
 gs_effect_set_vec2(gs_effect_get_param_by_name(fx,"stepOut"),&out);
 gs_effect_set_float(gs_effect_get_param_by_name(fx,"strength"),a->amount);
 while(gs_effect_loop(fx,"Sharp"))gs_draw_sprite(NULL,0,a->w,a->h);
 gs_enable_framebuffer_srgb(prev);
}
static struct obs_source_info info={
 .id="obs_fsr1_spatial",.type=OBS_SOURCE_TYPE_FILTER,.output_flags=OBS_SOURCE_VIDEO,
 .get_name=name,.create=create,.destroy=destroy,.get_width=width,.get_height=height,
 .get_defaults=defaults,.get_properties=props,.update=update,.video_tick=tick,.video_render=render
};
MODULE_EXPORT const char *obs_module_name(void){return "FSR 1 Spatial Upscaler";}
MODULE_EXPORT bool obs_module_load(void){obs_register_source(&info);return true;}
