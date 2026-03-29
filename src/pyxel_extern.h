// pyxel_extern.h — C header for pyxel-extern
// These match the extern "C" functions in pyxel-extern/src/lib.rs

#pragma once

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// System
void pyxel_init(uint32_t width, uint32_t height, const char* title,
                uint32_t fps, uint32_t quit_key,
                uint32_t display_scale, uint32_t capture_scale,
                uint32_t capture_sec);
void pyxel_show(void);
void pyxel_flip(void);
void pyxel_run(void (*update_fn)(void), void (*draw_fn)(void));
void pyxel_quit(void);
void pyxel_reset(void);
void pyxel_title(const char* title);
void pyxel_fullscreen(bool enabled);
void pyxel_perf_monitor(bool enabled);
void pyxel_integer_scale(bool enabled);
void pyxel_screen_mode(uint32_t mode);
void pyxel_reset_screencast(void);

// Variables
uint32_t pyxel_width(void);
uint32_t pyxel_height(void);
uint32_t pyxel_frame_count(void);
int32_t pyxel_mouse_x(void);
int32_t pyxel_mouse_y(void);

// Graphics — Drawing State
void pyxel_clip(float x, float y, float w, float h);
void pyxel_clip_reset(void);
void pyxel_camera(float x, float y);
void pyxel_camera_reset(void);
void pyxel_pal(uint8_t col1, uint8_t col2);
void pyxel_pal_reset(void);
void pyxel_dither(float alpha);

// Graphics — Primitives
void pyxel_cls(uint8_t col);
uint8_t pyxel_pget(float x, float y);
void pyxel_pset(float x, float y, uint8_t col);
void pyxel_line(float x1, float y1, float x2, float y2, uint8_t col);
void pyxel_rect(float x, float y, float w, float h, uint8_t col);
void pyxel_rectb(float x, float y, float w, float h, uint8_t col);
void pyxel_circ(float x, float y, float r, uint8_t col);
void pyxel_circb(float x, float y, float r, uint8_t col);
void pyxel_elli(float x, float y, float w, float h, uint8_t col);
void pyxel_ellib(float x, float y, float w, float h, uint8_t col);
void pyxel_tri(float x1, float y1, float x2, float y2, float x3, float y3, uint8_t col);
void pyxel_trib(float x1, float y1, float x2, float y2, float x3, float y3, uint8_t col);
void pyxel_fill(float x, float y, uint8_t col);

// Graphics — Blit
void pyxel_blt(float x, float y, uint32_t img,
               float u, float v, float w, float h,
               int16_t colkey, float rotate, float scale);
void pyxel_bltm(float x, float y, uint32_t tm,
                float u, float v, float w, float h,
                int16_t colkey, float rotate, float scale);

// Graphics — Text
void pyxel_text(float x, float y, const char* s, uint8_t col);

// Input
bool pyxel_btn(uint32_t key);
bool pyxel_btnp(uint32_t key, uint32_t hold, uint32_t repeat);
bool pyxel_btnr(uint32_t key);
int32_t pyxel_btnv(uint32_t key);
void pyxel_mouse(bool visible);
void pyxel_warp_mouse(float x, float y);

// Audio
void pyxel_play(uint32_t ch, uint32_t snd, bool loop_);
void pyxel_playm(uint32_t msc, bool loop_);
void pyxel_stop(uint32_t ch);

// Math
int32_t pyxel_ceil(float x);
int32_t pyxel_floor(float x);
float pyxel_sqrt(float x);
float pyxel_sin(float deg);
float pyxel_cos(float deg);
float pyxel_atan2(float y, float x);
void pyxel_rseed(uint32_t seed);
int32_t pyxel_rndi(int32_t a, int32_t b);
float pyxel_rndf(float a, float b);
void pyxel_nseed(uint32_t seed);
float pyxel_noise(float x, float y, float z);

// Run — Python callable bridge
void pyxel_set_callback_names(const char* update_name, const char* draw_name);
const char* pyxel_get_update_name(void);
const char* pyxel_get_draw_name(void);

// Constants iteration
typedef void (*pyxel_int_constant_cb)(const char* name, uint32_t value);
typedef void (*pyxel_str_constant_cb)(const char* name, const char* value);
void pyxel_foreach_int_constant(pyxel_int_constant_cb cb);
void pyxel_foreach_str_constant(pyxel_str_constant_cb cb);

// Image methods
void pyxel_image_load(uint32_t idx, int32_t x, int32_t y, const char* filename, bool incl_colors);
void pyxel_image_set(uint32_t idx, int32_t x, int32_t y, const char** data, uint32_t data_len);
uint32_t pyxel_image_width(uint32_t idx);
uint32_t pyxel_image_height(uint32_t idx);
void pyxel_image_cls(uint32_t idx, uint8_t col);
uint8_t pyxel_image_pget(uint32_t idx, float x, float y);
void pyxel_image_pset(uint32_t idx, float x, float y, uint8_t col);

// Sound methods
void pyxel_sound_set_notes(uint32_t idx, const char* s);
void pyxel_sound_set_tones(uint32_t idx, const char* s);
void pyxel_sound_set_volumes(uint32_t idx, const char* s);
void pyxel_sound_set_effects(uint32_t idx, const char* s);
uint32_t pyxel_sound_speed(uint32_t idx);
void pyxel_sound_set_speed(uint32_t idx, uint32_t speed);
void pyxel_sound_mml(uint32_t idx, const char* code);

// Tilemap methods
void pyxel_tilemap_set(uint32_t idx, int32_t x, int32_t y, const char** data, uint32_t data_len);
void pyxel_tilemap_set_imgsrc(uint32_t idx, uint32_t img_idx);
uint32_t pyxel_tilemap_width(uint32_t idx);
uint32_t pyxel_tilemap_height(uint32_t idx);
uint32_t pyxel_tilemap_imgsrc(uint32_t idx);

// Channel methods
float pyxel_channel_gain(uint32_t idx);
void pyxel_channel_set_gain(uint32_t idx, float gain);
float pyxel_channel_detune(uint32_t idx);
void pyxel_channel_set_detune(uint32_t idx, float detune);

// Resource
void pyxel_load(const char* filename,
                bool excl_images, bool excl_tilemaps,
                bool excl_sounds, bool excl_musics);

#ifdef __cplusplus
}
#endif
