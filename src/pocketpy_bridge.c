// pocketpy_bridge.c — Registers pyxel-extern as a PocketPy "pyxel" module.
// Table-driven: each Pyxel function is one row in a table.

#include "pocketpy/pocketpy.h"
#include "pyxel_extern.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

// ===========================================================================
// Arg helpers
// ===========================================================================

static float F(py_StackRef a, int i) { py_Ref v=&a[i]; return py_istype(v,tp_float)?(float)py_tofloat(v):(float)py_toint(v); }
static int32_t I(py_StackRef a, int i) { return (int32_t)py_toint(&a[i]); }
static uint32_t U(py_StackRef a, int i) { return (uint32_t)py_toint(&a[i]); }
static uint8_t B(py_StackRef a, int i) { return (uint8_t)py_toint(&a[i]); }

// ===========================================================================
// Simple wrappers (one macro per signature shape)
// ===========================================================================

#define W_V0(n,f)          static bool n(int c,py_StackRef a){f();py_newnone(py_retval());return 1;}
#define W_V1U(n,f)         static bool n(int c,py_StackRef a){f(U(a,0));py_newnone(py_retval());return 1;}
#define W_V1F(n,f)         static bool n(int c,py_StackRef a){f(F(a,0));py_newnone(py_retval());return 1;}
#define W_V1B(n,f)         static bool n(int c,py_StackRef a){f(py_tobool(&a[0]));py_newnone(py_retval());return 1;}
#define W_V1S(n,f)         static bool n(int c,py_StackRef a){f(py_tostr(&a[0]));py_newnone(py_retval());return 1;}
#define W_V2F(n,f)         static bool n(int c,py_StackRef a){f(F(a,0),F(a,1));py_newnone(py_retval());return 1;}
#define W_V3(n,f)          static bool n(int c,py_StackRef a){f(F(a,0),F(a,1),B(a,2));py_newnone(py_retval());return 1;}
#define W_V5(n,f)          static bool n(int c,py_StackRef a){f(F(a,0),F(a,1),F(a,2),F(a,3),B(a,4));py_newnone(py_retval());return 1;}
#define W_V4(n,f)          static bool n(int c,py_StackRef a){f(F(a,0),F(a,1),F(a,2),B(a,3));py_newnone(py_retval());return 1;}
#define W_V7(n,f)          static bool n(int c,py_StackRef a){f(F(a,0),F(a,1),F(a,2),F(a,3),F(a,4),F(a,5),B(a,6));py_newnone(py_retval());return 1;}
#define W_RU2F(n,f)        static bool n(int c,py_StackRef a){py_newint(py_retval(),f(F(a,0),F(a,1)));return 1;}
#define W_B1U(n,f)         static bool n(int c,py_StackRef a){py_newbool(py_retval(),f(U(a,0)));return 1;}
#define W_I1U(n,f)         static bool n(int c,py_StackRef a){py_newint(py_retval(),f(U(a,0)));return 1;}
#define W_I1F(n,f)         static bool n(int c,py_StackRef a){py_newint(py_retval(),f(F(a,0)));return 1;}
#define W_F1F(n,f)         static bool n(int c,py_StackRef a){py_newfloat(py_retval(),f(F(a,0)));return 1;}
#define W_F2F(n,f)         static bool n(int c,py_StackRef a){py_newfloat(py_retval(),f(F(a,0),F(a,1)));return 1;}
#define W_I2I(n,f)         static bool n(int c,py_StackRef a){py_newint(py_retval(),f(I(a,0),I(a,1)));return 1;}
// Class: idx is a[0]
#define W_CU(n,f)          static bool n(int c,py_StackRef a){py_newint(py_retval(),f(U(a,0)));return 1;}
#define W_CF(n,f)          static bool n(int c,py_StackRef a){py_newfloat(py_retval(),f(U(a,0)));return 1;}
#define W_CVV(n,f)         static bool n(int c,py_StackRef a){f(U(a,0),U(a,1));py_newnone(py_retval());return 1;}
#define W_CVS(n,f)         static bool n(int c,py_StackRef a){f(U(a,0),py_tostr(&a[1]));py_newnone(py_retval());return 1;}
#define W_CVF(n,f)         static bool n(int c,py_StackRef a){f(U(a,0),F(a,1));py_newnone(py_retval());return 1;}
#define W_CU2F(n,f)        static bool n(int c,py_StackRef a){py_newint(py_retval(),f(U(a,0),F(a,1),F(a,2)));return 1;}
#define W_CV3(n,f)         static bool n(int c,py_StackRef a){f(U(a,0),F(a,1),F(a,2),B(a,3));py_newnone(py_retval());return 1;}

// ===========================================================================
// All simple functions
// ===========================================================================

// System
W_V0(pk_show, pyxel_show)
W_V0(pk_flip, pyxel_flip)
W_V0(pk_quit, pyxel_quit)
W_V0(pk_reset, pyxel_reset)
W_V1S(pk_title, pyxel_title)
W_V1B(pk_fullscreen, pyxel_fullscreen)
W_V1B(pk_perf_monitor, pyxel_perf_monitor)
W_V1B(pk_integer_scale, pyxel_integer_scale)
W_V1U(pk_screen_mode, pyxel_screen_mode)
W_V0(pk_reset_screencast, pyxel_reset_screencast)

// Variables — defined below as pk_w, pk_h, pk_fc, pk_mx, pk_my (0-arg)

// Graphics
W_V1F(pk_dither, pyxel_dither)
W_V1U(pk_cls, pyxel_cls)
W_RU2F(pk_pget, pyxel_pget)
W_V3(pk_pset, pyxel_pset)
W_V5(pk_line, pyxel_line)
W_V5(pk_rect, pyxel_rect)
W_V5(pk_rectb, pyxel_rectb)
W_V4(pk_circ, pyxel_circ)
W_V4(pk_circb, pyxel_circb)
W_V5(pk_elli, pyxel_elli)
W_V5(pk_ellib, pyxel_ellib)
W_V7(pk_tri, pyxel_tri)
W_V7(pk_trib, pyxel_trib)
W_V3(pk_fill, pyxel_fill)

// Input
W_B1U(pk_btn, pyxel_btn)
W_B1U(pk_btnr, pyxel_btnr)
W_I1U(pk_btnv, pyxel_btnv)
W_V1B(pk_mouse, pyxel_mouse)
W_V2F(pk_warp_mouse, pyxel_warp_mouse)

// Math
W_I1F(pk_ceil, pyxel_ceil)
W_I1F(pk_floor, pyxel_floor)
W_F1F(pk_sqrt, pyxel_sqrt)
W_F1F(pk_sin, pyxel_sin)
W_F1F(pk_cos, pyxel_cos)
W_F2F(pk_atan2, pyxel_atan2)
W_V1U(pk_rseed, pyxel_rseed)
W_I2I(pk_rndi, pyxel_rndi)
W_F2F(pk_rndf, pyxel_rndf)
W_V1U(pk_nseed, pyxel_nseed)

// Image class
W_CU(pk_image_width, pyxel_image_width)
W_CU(pk_image_height, pyxel_image_height)
W_CVV(pk_image_cls, pyxel_image_cls)
W_CU2F(pk_image_pget, pyxel_image_pget)
W_CV3(pk_image_pset, pyxel_image_pset)

// Sound class
W_CU(pk_sound_speed, pyxel_sound_speed)
W_CVV(pk_sound_set_speed, pyxel_sound_set_speed)
W_CVS(pk_sound_set_notes, pyxel_sound_set_notes)
W_CVS(pk_sound_set_tones, pyxel_sound_set_tones)
W_CVS(pk_sound_set_volumes, pyxel_sound_set_volumes)
W_CVS(pk_sound_set_effects, pyxel_sound_set_effects)
W_CVS(pk_sound_mml, pyxel_sound_mml)

// Tilemap class
W_CU(pk_tilemap_width, pyxel_tilemap_width)
W_CU(pk_tilemap_height, pyxel_tilemap_height)
W_CU(pk_tilemap_imgsrc, pyxel_tilemap_imgsrc)
W_CVV(pk_tilemap_set_imgsrc, pyxel_tilemap_set_imgsrc)

// Channel class
W_CF(pk_channel_gain, pyxel_channel_gain)
W_CVF(pk_channel_set_gain, pyxel_channel_set_gain)
W_CF(pk_channel_detune, pyxel_channel_detune)
W_CVF(pk_channel_set_detune, pyxel_channel_set_detune)

// ===========================================================================
// Complex wrappers (variable args, optional params, Vec<String>)
// ===========================================================================

static bool pk_init(int c, py_StackRef a) {
    if (c<2) return py_exception(tp_TypeError,"init() needs 2+ args");
    const char* t=(c>2&&!py_istype(&a[2],tp_NoneType))?py_tostr(&a[2]):NULL;
    pyxel_init(U(a,0),U(a,1),t,c>3?U(a,3):0,c>4?U(a,4):0xFFFFFFFF,c>5?U(a,5):0,c>6?U(a,6):0,c>7?U(a,7):0);
    py_newnone(py_retval()); return 1;
}
static bool pk_clip(int c, py_StackRef a) {
    if(c==0)pyxel_clip_reset();else if(c==4)pyxel_clip(F(a,0),F(a,1),F(a,2),F(a,3));
    else return py_exception(tp_TypeError,"clip() takes 0 or 4 args");
    py_newnone(py_retval()); return 1;
}
static bool pk_camera(int c, py_StackRef a) {
    if(c==0)pyxel_camera_reset();else if(c==2)pyxel_camera(F(a,0),F(a,1));
    else return py_exception(tp_TypeError,"camera() takes 0 or 2 args");
    py_newnone(py_retval()); return 1;
}
static bool pk_pal(int c, py_StackRef a) {
    if(c==0)pyxel_pal_reset();else if(c==2)pyxel_pal(B(a,0),B(a,1));
    else return py_exception(tp_TypeError,"pal() takes 0 or 2 args");
    py_newnone(py_retval()); return 1;
}
static bool pk_text(int c, py_StackRef a) {
    if(c<4) return py_exception(tp_TypeError,"text() needs 4+ args");
    pyxel_text(F(a,0),F(a,1),py_tostr(&a[2]),B(a,3));
    py_newnone(py_retval()); return 1;
}
static bool pk_blt(int c, py_StackRef a) {
    if(c<7) return py_exception(tp_TypeError,"blt() needs 7+ args");
    int16_t ck=(c>7&&!py_istype(&a[7],tp_NoneType))?(int16_t)I(a,7):-1;
    float r=(c>8&&!py_istype(&a[8],tp_NoneType))?F(a,8):0;
    float s=(c>9&&!py_istype(&a[9],tp_NoneType))?F(a,9):0;
    pyxel_blt(F(a,0),F(a,1),U(a,2),F(a,3),F(a,4),F(a,5),F(a,6),ck,r,s);
    py_newnone(py_retval()); return 1;
}
static bool pk_bltm(int c, py_StackRef a) {
    if(c<7) return py_exception(tp_TypeError,"bltm() needs 7+ args");
    int16_t ck=(c>7&&!py_istype(&a[7],tp_NoneType))?(int16_t)I(a,7):-1;
    float r=(c>8&&!py_istype(&a[8],tp_NoneType))?F(a,8):0;
    float s=(c>9&&!py_istype(&a[9],tp_NoneType))?F(a,9):0;
    pyxel_bltm(F(a,0),F(a,1),U(a,2),F(a,3),F(a,4),F(a,5),F(a,6),ck,r,s);
    py_newnone(py_retval()); return 1;
}
static bool pk_btnp(int c, py_StackRef a) {
    if(c<1) return py_exception(tp_TypeError,"btnp() needs 1+ args");
    py_newbool(py_retval(),pyxel_btnp(U(a,0),c>1?U(a,1):0,c>2?U(a,2):0));
    return 1;
}
static bool pk_play(int c, py_StackRef a) {
    if(c<2) return py_exception(tp_TypeError,"play() needs 2+ args");
    pyxel_play(U(a,0),U(a,1),c>2?py_tobool(&a[2]):0);
    py_newnone(py_retval()); return 1;
}
static bool pk_playm(int c, py_StackRef a) {
    if(c<1) return py_exception(tp_TypeError,"playm() needs 1+ args");
    pyxel_playm(U(a,0),c>1?py_tobool(&a[1]):0);
    py_newnone(py_retval()); return 1;
}
static bool pk_stop(int c, py_StackRef a) {
    pyxel_stop(c>0?U(a,0):0xFFFFFFFF);
    py_newnone(py_retval()); return 1;
}
static bool pk_load(int c, py_StackRef a) {
    if(c<1) return py_exception(tp_TypeError,"load() needs 1+ args");
    pyxel_load(py_tostr(&a[0]),c>1?py_tobool(&a[1]):0,c>2?py_tobool(&a[2]):0,c>3?py_tobool(&a[3]):0,c>4?py_tobool(&a[4]):0);
    py_newnone(py_retval()); return 1;
}
static bool pk_image_load(int c, py_StackRef a) {
    pyxel_image_load(U(a,0),I(a,1),I(a,2),py_tostr(&a[3]),c>4?py_tobool(&a[4]):0);
    py_newnone(py_retval()); return 1;
}

// Vec<String> marshalling
static void _set_str_array(void(*fn)(uint32_t,int32_t,int32_t,const char**,uint32_t), py_StackRef a) {
    uint32_t idx=U(a,0); int32_t x=I(a,1),y=I(a,2);
    py_Ref lst=&a[3]; int n=py_list_len(lst);
    if(n<=0) return;
    const char** s=(const char**)malloc(sizeof(const char*)*n);
    for(int i=0;i<n;i++) s[i]=py_tostr(py_list_getitem(lst,i));
    fn(idx,x,y,s,(uint32_t)n); free(s);
}
static bool pk_image_set(int c, py_StackRef a) { _set_str_array(pyxel_image_set,a); py_newnone(py_retval()); return 1; }
static bool pk_tilemap_set(int c, py_StackRef a) { _set_str_array(pyxel_tilemap_set,a); py_newnone(py_retval()); return 1; }

// ===========================================================================
// Variable getters (0 args, safe before init)
// ===========================================================================

static bool pk_w(int c,py_StackRef a){py_newint(py_retval(),pyxel_width());return 1;}
static bool pk_h(int c,py_StackRef a){py_newint(py_retval(),pyxel_height());return 1;}
static bool pk_fc(int c,py_StackRef a){py_newint(py_retval(),pyxel_frame_count());return 1;}
static bool pk_mx(int c,py_StackRef a){py_newint(py_retval(),pyxel_mouse_x());return 1;}
static bool pk_my(int c,py_StackRef a){py_newint(py_retval(),pyxel_mouse_y());return 1;}

// ===========================================================================
// Constants
// ===========================================================================

static py_GlobalRef _cm=NULL;
static void _ai(const char*n,uint32_t v){py_TValue t;py_newint(&t,(int64_t)v);py_setattr(_cm,py_name(n),&t);}
static void _as(const char*n,const char*v){py_TValue t;py_newstr(&t,v);py_setattr(_cm,py_name(n),&t);}

// ===========================================================================
// Registration — one table
// ===========================================================================

void register_pyxel_module(void) {
    py_GlobalRef m = py_newmodule("pyxel");

    // System
    py_bindfunc(m,"init",pk_init); py_bindfunc(m,"show",pk_show); py_bindfunc(m,"flip",pk_flip);
    py_bindfunc(m,"quit",pk_quit); py_bindfunc(m,"reset",pk_reset); py_bindfunc(m,"title",pk_title);
    py_bindfunc(m,"fullscreen",pk_fullscreen); py_bindfunc(m,"perf_monitor",pk_perf_monitor);
    py_bindfunc(m,"integer_scale",pk_integer_scale); py_bindfunc(m,"screen_mode",pk_screen_mode);
    py_bindfunc(m,"reset_screencast",pk_reset_screencast);

    // Variables
    py_bindfunc(m,"width",pk_w); py_bindfunc(m,"height",pk_h);
    py_bindfunc(m,"frame_count",pk_fc); py_bindfunc(m,"mouse_x",pk_mx); py_bindfunc(m,"mouse_y",pk_my);

    // Graphics
    py_bindfunc(m,"clip",pk_clip); py_bindfunc(m,"camera",pk_camera);
    py_bindfunc(m,"pal",pk_pal); py_bindfunc(m,"dither",pk_dither);
    py_bindfunc(m,"cls",pk_cls); py_bindfunc(m,"pget",pk_pget); py_bindfunc(m,"pset",pk_pset);
    py_bindfunc(m,"line",pk_line); py_bindfunc(m,"rect",pk_rect); py_bindfunc(m,"rectb",pk_rectb);
    py_bindfunc(m,"circ",pk_circ); py_bindfunc(m,"circb",pk_circb);
    py_bindfunc(m,"elli",pk_elli); py_bindfunc(m,"ellib",pk_ellib);
    py_bindfunc(m,"tri",pk_tri); py_bindfunc(m,"trib",pk_trib); py_bindfunc(m,"fill",pk_fill);
    py_bindfunc(m,"blt",pk_blt); py_bindfunc(m,"bltm",pk_bltm); py_bindfunc(m,"text",pk_text);

    // Input
    py_bindfunc(m,"btn",pk_btn); py_bindfunc(m,"btnp",pk_btnp);
    py_bindfunc(m,"btnr",pk_btnr); py_bindfunc(m,"btnv",pk_btnv);
    py_bindfunc(m,"mouse",pk_mouse); py_bindfunc(m,"warp_mouse",pk_warp_mouse);

    // Audio
    py_bindfunc(m,"play",pk_play); py_bindfunc(m,"playm",pk_playm); py_bindfunc(m,"stop",pk_stop);

    // Math
    py_bindfunc(m,"ceil",pk_ceil); py_bindfunc(m,"floor",pk_floor); py_bindfunc(m,"sqrt",pk_sqrt);
    py_bindfunc(m,"sin",pk_sin); py_bindfunc(m,"cos",pk_cos); py_bindfunc(m,"atan2",pk_atan2);
    py_bindfunc(m,"rseed",pk_rseed); py_bindfunc(m,"rndi",pk_rndi);
    py_bindfunc(m,"rndf",pk_rndf); py_bindfunc(m,"nseed",pk_nseed);

    // Resource
    py_bindfunc(m,"load",pk_load);

    // Image
    py_bindfunc(m,"image_width",pk_image_width); py_bindfunc(m,"image_height",pk_image_height);
    py_bindfunc(m,"image_cls",pk_image_cls); py_bindfunc(m,"image_pget",pk_image_pget);
    py_bindfunc(m,"image_pset",pk_image_pset); py_bindfunc(m,"image_load",pk_image_load);
    py_bindfunc(m,"image_set",pk_image_set);

    // Sound
    py_bindfunc(m,"sound_speed",pk_sound_speed); py_bindfunc(m,"sound_set_speed",pk_sound_set_speed);
    py_bindfunc(m,"sound_set_notes",pk_sound_set_notes); py_bindfunc(m,"sound_set_tones",pk_sound_set_tones);
    py_bindfunc(m,"sound_set_volumes",pk_sound_set_volumes); py_bindfunc(m,"sound_set_effects",pk_sound_set_effects);
    py_bindfunc(m,"sound_mml",pk_sound_mml);

    // Tilemap
    py_bindfunc(m,"tilemap_width",pk_tilemap_width); py_bindfunc(m,"tilemap_height",pk_tilemap_height);
    py_bindfunc(m,"tilemap_imgsrc",pk_tilemap_imgsrc); py_bindfunc(m,"tilemap_set_imgsrc",pk_tilemap_set_imgsrc);
    py_bindfunc(m,"tilemap_set",pk_tilemap_set);

    // Channel
    py_bindfunc(m,"channel_gain",pk_channel_gain); py_bindfunc(m,"channel_set_gain",pk_channel_set_gain);
    py_bindfunc(m,"channel_detune",pk_channel_detune); py_bindfunc(m,"channel_set_detune",pk_channel_set_detune);

    // Constants
    _cm=m; pyxel_foreach_int_constant(_ai); pyxel_foreach_str_constant(_as); _cm=NULL;

    printf("[pyxel-pocketpy] Module registered\n");
}
