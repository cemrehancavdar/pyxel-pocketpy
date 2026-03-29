//! pyxel-extern — Thin extern "C" wrappers over pyxel-core.
//! Each function is a direct call to pyxel-core's public API.
//! No codegen, no macros, no indirection.

#![allow(clippy::missing_safety_doc)]
#![allow(unused_unsafe)]

use std::ffi::CStr;
use std::os::raw::c_char;

static mut INIT: bool = false;
fn pyxel() -> &'static mut pyxel::Pyxel { pyxel::pyxel() }
unsafe fn c_str(p: *const c_char) -> &'static str { CStr::from_ptr(p).to_str().unwrap_or("") }
fn img(i: u32) -> &'static mut pyxel::Image { unsafe { &mut *pyxel::images()[i as usize] } }
fn snd(i: u32) -> &'static mut pyxel::Sound { unsafe { &mut *pyxel::sounds()[i as usize] } }
fn tm(i: u32) -> &'static mut pyxel::Tilemap { unsafe { &mut *pyxel::tilemaps()[i as usize] } }
fn ch(i: u32) -> &'static mut pyxel::Channel { unsafe { &mut *pyxel::channels()[i as usize] } }

// System
#[no_mangle] pub extern "C" fn pyxel_init(w: u32, h: u32, t: *const c_char, fps: u32, qk: u32, ds: u32, cs: u32, csec: u32) {
    let t = if t.is_null() { None } else { Some(unsafe { c_str(t) }) };
    pyxel::init(w, h, t, if fps==0{None}else{Some(fps)}, if qk==u32::MAX{None}else{Some(qk)}, if ds==0{None}else{Some(ds)}, if cs==0{None}else{Some(cs)}, if csec==0{None}else{Some(csec)}, None);
    unsafe { INIT = true; }
}
#[no_mangle] pub extern "C" fn pyxel_run(u: extern "C" fn(), d: extern "C" fn()) {
    struct C{u:extern "C" fn(),d:extern "C" fn()} impl pyxel::PyxelCallback for C { fn update(&mut self,_:&mut pyxel::Pyxel){(self.u)();} fn draw(&mut self,_:&mut pyxel::Pyxel){(self.d)();} }
    pyxel().run(C{u,d});
}
#[no_mangle] pub extern "C" fn pyxel_show() { pyxel().show_screen(); }
#[no_mangle] pub extern "C" fn pyxel_flip() { pyxel().flip_screen(); }
#[no_mangle] pub extern "C" fn pyxel_quit() { pyxel().quit(); }
// reset: not in pyxel-core public API
#[no_mangle] pub extern "C" fn pyxel_title(s: *const c_char) { pyxel().set_title(unsafe{c_str(s)}); }
#[no_mangle] pub extern "C" fn pyxel_fullscreen(f: bool) { pyxel().set_fullscreen(f); }
#[no_mangle] pub extern "C" fn pyxel_perf_monitor(f: bool) { pyxel().set_perf_monitor(f); }
#[no_mangle] pub extern "C" fn pyxel_integer_scale(f: bool) { pyxel().set_integer_scale(f); }
#[no_mangle] pub extern "C" fn pyxel_screen_mode(m: u32) { pyxel().set_screen_mode(m); }
#[no_mangle] pub extern "C" fn pyxel_reset_screencast() { pyxel().reset_screencast(); }

// Variables
#[no_mangle] pub extern "C" fn pyxel_width() -> u32 { if unsafe{!INIT}{0}else{*pyxel::width()} }
#[no_mangle] pub extern "C" fn pyxel_height() -> u32 { if unsafe{!INIT}{0}else{*pyxel::height()} }
#[no_mangle] pub extern "C" fn pyxel_frame_count() -> u32 { if unsafe{!INIT}{0}else{*pyxel::frame_count()} }
#[no_mangle] pub extern "C" fn pyxel_mouse_x() -> i32 { if unsafe{!INIT}{0}else{*pyxel::mouse_x()} }
#[no_mangle] pub extern "C" fn pyxel_mouse_y() -> i32 { if unsafe{!INIT}{0}else{*pyxel::mouse_y()} }

// Graphics state
#[no_mangle] pub extern "C" fn pyxel_clip(x:f32,y:f32,w:f32,h:f32) { pyxel().set_clip_rect(x,y,w,h); }
#[no_mangle] pub extern "C" fn pyxel_clip_reset() { pyxel().reset_clip_rect(); }
#[no_mangle] pub extern "C" fn pyxel_camera(x:f32,y:f32) { pyxel().set_draw_offset(x,y); }
#[no_mangle] pub extern "C" fn pyxel_camera_reset() { pyxel().reset_draw_offset(); }
#[no_mangle] pub extern "C" fn pyxel_pal(a:u8,b:u8) { pyxel().map_color(a,b); }
#[no_mangle] pub extern "C" fn pyxel_pal_reset() { pyxel().reset_color_map(); }
#[no_mangle] pub extern "C" fn pyxel_dither(a:f32) { pyxel().set_dithering(a); }

// Drawing
#[no_mangle] pub extern "C" fn pyxel_cls(c:u8) { pyxel().clear(c); }
#[no_mangle] pub extern "C" fn pyxel_pget(x:f32,y:f32) -> u8 { pyxel().get_pixel(x,y) }
#[no_mangle] pub extern "C" fn pyxel_pset(x:f32,y:f32,c:u8) { pyxel().set_pixel(x,y,c); }
#[no_mangle] pub extern "C" fn pyxel_line(x1:f32,y1:f32,x2:f32,y2:f32,c:u8) { pyxel().draw_line(x1,y1,x2,y2,c); }
#[no_mangle] pub extern "C" fn pyxel_rect(x:f32,y:f32,w:f32,h:f32,c:u8) { pyxel().draw_rect(x,y,w,h,c); }
#[no_mangle] pub extern "C" fn pyxel_rectb(x:f32,y:f32,w:f32,h:f32,c:u8) { pyxel().draw_rect_border(x,y,w,h,c); }
#[no_mangle] pub extern "C" fn pyxel_circ(x:f32,y:f32,r:f32,c:u8) { pyxel().draw_circle(x,y,r,c); }
#[no_mangle] pub extern "C" fn pyxel_circb(x:f32,y:f32,r:f32,c:u8) { pyxel().draw_circle_border(x,y,r,c); }
#[no_mangle] pub extern "C" fn pyxel_elli(x:f32,y:f32,w:f32,h:f32,c:u8) { pyxel().draw_ellipse(x,y,w,h,c); }
#[no_mangle] pub extern "C" fn pyxel_ellib(x:f32,y:f32,w:f32,h:f32,c:u8) { pyxel().draw_ellipse_border(x,y,w,h,c); }
#[no_mangle] pub extern "C" fn pyxel_tri(x1:f32,y1:f32,x2:f32,y2:f32,x3:f32,y3:f32,c:u8) { pyxel().draw_triangle(x1,y1,x2,y2,x3,y3,c); }
#[no_mangle] pub extern "C" fn pyxel_trib(x1:f32,y1:f32,x2:f32,y2:f32,x3:f32,y3:f32,c:u8) { pyxel().draw_triangle_border(x1,y1,x2,y2,x3,y3,c); }
#[no_mangle] pub extern "C" fn pyxel_fill(x:f32,y:f32,c:u8) { pyxel().flood_fill(x,y,c); }

// Blit & text
#[no_mangle] pub extern "C" fn pyxel_blt(x:f32,y:f32,i:u32,u:f32,v:f32,w:f32,h:f32,ck:i16,r:f32,s:f32) {
    pyxel().draw_image(x,y,i,u,v,w,h, if ck<0{None}else{Some(ck as u8)}, if r==0.0{None}else{Some(r)}, if s==0.0{None}else{Some(s)});
}
#[no_mangle] pub extern "C" fn pyxel_bltm(x:f32,y:f32,t:u32,u:f32,v:f32,w:f32,h:f32,ck:i16,r:f32,s:f32) {
    pyxel().draw_tilemap(x,y,t,u,v,w,h, if ck<0{None}else{Some(ck as u8)}, if r==0.0{None}else{Some(r)}, if s==0.0{None}else{Some(s)});
}
#[no_mangle] pub extern "C" fn pyxel_text(x:f32,y:f32,s:*const c_char,c:u8) { pyxel().draw_text(x,y,unsafe{c_str(s)},c,None); }

// Input
#[no_mangle] pub extern "C" fn pyxel_btn(k:u32) -> bool { pyxel().is_button_down(k) }
#[no_mangle] pub extern "C" fn pyxel_btnp(k:u32,h:u32,r:u32) -> bool { pyxel().is_button_pressed(k, if h==0{None}else{Some(h)}, if r==0{None}else{Some(r)}) }
#[no_mangle] pub extern "C" fn pyxel_btnr(k:u32) -> bool { pyxel().is_button_released(k) }
#[no_mangle] pub extern "C" fn pyxel_btnv(k:u32) -> i32 { pyxel().button_value(k) }
#[no_mangle] pub extern "C" fn pyxel_mouse(v:bool) { pyxel().set_mouse_visible(v); }
// warp_mouse: not in pyxel-core public API

// Audio
#[no_mangle] pub extern "C" fn pyxel_play(c:u32,s:u32,l:bool) { pyxel().play_sound(c,s,None,l,false); }
#[no_mangle] pub extern "C" fn pyxel_playm(m:u32,l:bool) { pyxel().play_music(m,None,l); }
#[no_mangle] pub extern "C" fn pyxel_stop(c:u32) { if c==u32::MAX{pyxel().stop_all_channels();}else{pyxel().stop_channel(c);} }

// Math
#[no_mangle] pub extern "C" fn pyxel_ceil(x:f32)->i32 { pyxel::Pyxel::ceil(x) }
#[no_mangle] pub extern "C" fn pyxel_floor(x:f32)->i32 { pyxel::Pyxel::floor(x) }
#[no_mangle] pub extern "C" fn pyxel_sqrt(x:f32)->f32 { pyxel::Pyxel::sqrt(x) }
#[no_mangle] pub extern "C" fn pyxel_sin(d:f32)->f32 { pyxel::Pyxel::sin(d) }
#[no_mangle] pub extern "C" fn pyxel_cos(d:f32)->f32 { pyxel::Pyxel::cos(d) }
#[no_mangle] pub extern "C" fn pyxel_rseed(s:u32) { pyxel::Pyxel::random_seed(s); }
#[no_mangle] pub extern "C" fn pyxel_rndi(a:i32,b:i32)->i32 { pyxel::Pyxel::random_int(a,b) }
#[no_mangle] pub extern "C" fn pyxel_rndf(a:f32,b:f32)->f32 { pyxel::Pyxel::random_float(a,b) }
#[no_mangle] pub extern "C" fn pyxel_nseed(s:u32) { pyxel::Pyxel::noise_seed(s); }

// Resource
#[no_mangle] pub extern "C" fn pyxel_load(f:*const c_char,ei:bool,et:bool,es:bool,em:bool) { let _=pyxel().load_resource(unsafe{c_str(f)},Some(ei),Some(et),Some(es),Some(em)); }

// Image
#[no_mangle] pub extern "C" fn pyxel_image_width(i:u32)->u32 { img(i).width() }
#[no_mangle] pub extern "C" fn pyxel_image_height(i:u32)->u32 { img(i).height() }
#[no_mangle] pub extern "C" fn pyxel_image_cls(i:u32,c:u8) { img(i).clear(c); }
#[no_mangle] pub extern "C" fn pyxel_image_pget(i:u32,x:f32,y:f32)->u8 { img(i).get_pixel(x,y) }
#[no_mangle] pub extern "C" fn pyxel_image_pset(i:u32,x:f32,y:f32,c:u8) { img(i).set_pixel(x,y,c); }
#[no_mangle] pub extern "C" fn pyxel_image_load(i:u32,x:i32,y:i32,f:*const c_char,ic:bool) { let _=img(i).load(x,y,unsafe{c_str(f)},Some(ic)); }
#[no_mangle] pub extern "C" fn pyxel_image_set(i:u32,x:i32,y:i32,d:*const *const c_char,n:u32) {
    if d.is_null(){return;} let mut v=Vec::new();
    for j in 0..n as usize { let p=unsafe{*d.add(j)}; if !p.is_null(){v.push(unsafe{CStr::from_ptr(p)}.to_str().unwrap_or("").to_string());} }
    let r:Vec<&str>=v.iter().map(|s|s.as_str()).collect(); img(i).set(x,y,&r);
}

// Sound
#[no_mangle] pub extern "C" fn pyxel_sound_speed(i:u32)->u32 { snd(i).speed as u32 }
#[no_mangle] pub extern "C" fn pyxel_sound_set_speed(i:u32,s:u32) { snd(i).speed=s as u16; }
#[no_mangle] pub extern "C" fn pyxel_sound_set_notes(i:u32,s:*const c_char) { let _=snd(i).set_notes(unsafe{c_str(s)}); }
#[no_mangle] pub extern "C" fn pyxel_sound_set_tones(i:u32,s:*const c_char) { let _=snd(i).set_tones(unsafe{c_str(s)}); }
#[no_mangle] pub extern "C" fn pyxel_sound_set_volumes(i:u32,s:*const c_char) { let _=snd(i).set_volumes(unsafe{c_str(s)}); }
#[no_mangle] pub extern "C" fn pyxel_sound_set_effects(i:u32,s:*const c_char) { let _=snd(i).set_effects(unsafe{c_str(s)}); }
#[no_mangle] pub extern "C" fn pyxel_sound_mml(i:u32,s:*const c_char) { let _=snd(i).set_mml(unsafe{c_str(s)}); }

// Tilemap
#[no_mangle] pub extern "C" fn pyxel_tilemap_width(i:u32)->u32 { tm(i).width() }
#[no_mangle] pub extern "C" fn pyxel_tilemap_height(i:u32)->u32 { tm(i).height() }
#[no_mangle] pub extern "C" fn pyxel_tilemap_imgsrc(i:u32)->u32 { match &tm(i).imgsrc{pyxel::ImageSource::Index(v)=>*v,_=>0} }
#[no_mangle] pub extern "C" fn pyxel_tilemap_set_imgsrc(i:u32,v:u32) { tm(i).imgsrc=pyxel::ImageSource::Index(v); }
#[no_mangle] pub extern "C" fn pyxel_tilemap_set(i:u32,x:i32,y:i32,d:*const *const c_char,n:u32) {
    if d.is_null(){return;} let mut v=Vec::new();
    for j in 0..n as usize { let p=unsafe{*d.add(j)}; if !p.is_null(){v.push(unsafe{CStr::from_ptr(p)}.to_str().unwrap_or("").to_string());} }
    let r:Vec<&str>=v.iter().map(|s|s.as_str()).collect(); tm(i).set(x,y,&r);
}

// Channel
#[no_mangle] pub extern "C" fn pyxel_channel_gain(i:u32)->f32 { ch(i).gain }
#[no_mangle] pub extern "C" fn pyxel_channel_set_gain(i:u32,g:f32) { ch(i).gain=g; }
#[no_mangle] pub extern "C" fn pyxel_channel_detune(i:u32)->f32 { ch(i).detune as f32 }
#[no_mangle] pub extern "C" fn pyxel_channel_set_detune(i:u32,d:f32) { ch(i).detune=d as i32; }

// Callback bridge
static mut UNAME:[u8;256]=[0;256]; static mut DNAME:[u8;256]=[0;256];
#[no_mangle] pub extern "C" fn pyxel_set_callback_names(u:*const c_char,d:*const c_char) { unsafe {
    let ub=CStr::from_ptr(u).to_bytes(); let db=CStr::from_ptr(d).to_bytes();
    let ul=ub.len().min(255); let dl=db.len().min(255);
    UNAME[..ul].copy_from_slice(&ub[..ul]); UNAME[ul]=0;
    DNAME[..dl].copy_from_slice(&db[..dl]); DNAME[dl]=0;
}}
#[no_mangle] pub extern "C" fn pyxel_get_update_name()->*const c_char { unsafe{UNAME.as_ptr() as *const c_char} }
#[no_mangle] pub extern "C" fn pyxel_get_draw_name()->*const c_char { unsafe{DNAME.as_ptr() as *const c_char} }

// Constants
type ICb=extern "C" fn(*const c_char,u32); type SCb=extern "C" fn(*const c_char,*const c_char);
#[no_mangle] pub extern "C" fn pyxel_foreach_int_constant(cb:ICb) { use pyxel::*;
    macro_rules! e { ($($n:ident),*) => { $(cb(concat!(stringify!($n),"\0").as_ptr() as *const c_char,$n as u32);)* }; }
    e!(NUM_COLORS,NUM_IMAGES,IMAGE_SIZE,NUM_TILEMAPS,TILEMAP_SIZE,TILE_SIZE);
    e!(COLOR_BLACK,COLOR_NAVY,COLOR_PURPLE,COLOR_GREEN,COLOR_BROWN,COLOR_DARK_BLUE,COLOR_LIGHT_BLUE,COLOR_WHITE,COLOR_RED,COLOR_ORANGE,COLOR_YELLOW,COLOR_LIME,COLOR_CYAN,COLOR_GRAY,COLOR_PINK,COLOR_PEACH);
    e!(FONT_WIDTH,FONT_HEIGHT,NUM_CHANNELS,NUM_TONES,NUM_SOUNDS,NUM_MUSICS);
    e!(TONE_TRIANGLE,TONE_SQUARE,TONE_PULSE,TONE_NOISE,EFFECT_NONE,EFFECT_SLIDE,EFFECT_VIBRATO,EFFECT_FADEOUT,EFFECT_HALF_FADEOUT,EFFECT_QUARTER_FADEOUT);
    e!(KEY_UNKNOWN,KEY_BACKSPACE,KEY_TAB,KEY_RETURN,KEY_ESCAPE,KEY_SPACE,KEY_EXCLAIM,KEY_QUOTEDBL,KEY_HASH,KEY_DOLLAR,KEY_PERCENT,KEY_AMPERSAND,KEY_QUOTE,KEY_LEFTPAREN,KEY_RIGHTPAREN,KEY_ASTERISK,KEY_PLUS,KEY_COMMA,KEY_MINUS,KEY_PERIOD,KEY_SLASH);
    e!(KEY_0,KEY_1,KEY_2,KEY_3,KEY_4,KEY_5,KEY_6,KEY_7,KEY_8,KEY_9);
    e!(KEY_COLON,KEY_SEMICOLON,KEY_LESS,KEY_EQUALS,KEY_GREATER,KEY_QUESTION,KEY_AT,KEY_LEFTBRACKET,KEY_BACKSLASH,KEY_RIGHTBRACKET,KEY_CARET,KEY_UNDERSCORE,KEY_BACKQUOTE);
    e!(KEY_A,KEY_B,KEY_C,KEY_D,KEY_E,KEY_F,KEY_G,KEY_H,KEY_I,KEY_J,KEY_K,KEY_L,KEY_M,KEY_N,KEY_O,KEY_P,KEY_Q,KEY_R,KEY_S,KEY_T,KEY_U,KEY_V,KEY_W,KEY_X,KEY_Y,KEY_Z,KEY_DELETE);
    e!(KEY_CAPSLOCK,KEY_F1,KEY_F2,KEY_F3,KEY_F4,KEY_F5,KEY_F6,KEY_F7,KEY_F8,KEY_F9,KEY_F10,KEY_F11,KEY_F12,KEY_PRINTSCREEN,KEY_SCROLLLOCK,KEY_PAUSE,KEY_INSERT,KEY_HOME,KEY_PAGEUP,KEY_END,KEY_PAGEDOWN,KEY_RIGHT,KEY_LEFT,KEY_DOWN,KEY_UP);
    e!(KEY_NUMLOCKCLEAR,KEY_KP_DIVIDE,KEY_KP_MULTIPLY,KEY_KP_MINUS,KEY_KP_PLUS,KEY_KP_ENTER,KEY_KP_1,KEY_KP_2,KEY_KP_3,KEY_KP_4,KEY_KP_5,KEY_KP_6,KEY_KP_7,KEY_KP_8,KEY_KP_9,KEY_KP_0,KEY_KP_PERIOD);
    e!(KEY_LCTRL,KEY_LSHIFT,KEY_LALT,KEY_LGUI,KEY_RCTRL,KEY_RSHIFT,KEY_RALT,KEY_RGUI,KEY_NONE,KEY_SHIFT,KEY_CTRL,KEY_ALT,KEY_GUI);
    e!(MOUSE_POS_X,MOUSE_POS_Y,MOUSE_WHEEL_X,MOUSE_WHEEL_Y,MOUSE_BUTTON_LEFT,MOUSE_BUTTON_MIDDLE,MOUSE_BUTTON_RIGHT,MOUSE_BUTTON_X1,MOUSE_BUTTON_X2);
    e!(GAMEPAD1_AXIS_LEFTX,GAMEPAD1_AXIS_LEFTY,GAMEPAD1_AXIS_RIGHTX,GAMEPAD1_AXIS_RIGHTY,GAMEPAD1_AXIS_TRIGGERLEFT,GAMEPAD1_AXIS_TRIGGERRIGHT,GAMEPAD1_BUTTON_A,GAMEPAD1_BUTTON_B,GAMEPAD1_BUTTON_X,GAMEPAD1_BUTTON_Y,GAMEPAD1_BUTTON_BACK,GAMEPAD1_BUTTON_GUIDE,GAMEPAD1_BUTTON_START,GAMEPAD1_BUTTON_LEFTSTICK,GAMEPAD1_BUTTON_RIGHTSTICK,GAMEPAD1_BUTTON_LEFTSHOULDER,GAMEPAD1_BUTTON_RIGHTSHOULDER,GAMEPAD1_BUTTON_DPAD_UP,GAMEPAD1_BUTTON_DPAD_DOWN,GAMEPAD1_BUTTON_DPAD_LEFT,GAMEPAD1_BUTTON_DPAD_RIGHT);
    e!(GAMEPAD2_AXIS_LEFTX,GAMEPAD2_AXIS_LEFTY,GAMEPAD2_AXIS_RIGHTX,GAMEPAD2_AXIS_RIGHTY,GAMEPAD2_AXIS_TRIGGERLEFT,GAMEPAD2_AXIS_TRIGGERRIGHT,GAMEPAD2_BUTTON_A,GAMEPAD2_BUTTON_B,GAMEPAD2_BUTTON_X,GAMEPAD2_BUTTON_Y,GAMEPAD2_BUTTON_BACK,GAMEPAD2_BUTTON_GUIDE,GAMEPAD2_BUTTON_START,GAMEPAD2_BUTTON_LEFTSTICK,GAMEPAD2_BUTTON_RIGHTSTICK,GAMEPAD2_BUTTON_LEFTSHOULDER,GAMEPAD2_BUTTON_RIGHTSHOULDER,GAMEPAD2_BUTTON_DPAD_UP,GAMEPAD2_BUTTON_DPAD_DOWN,GAMEPAD2_BUTTON_DPAD_LEFT,GAMEPAD2_BUTTON_DPAD_RIGHT);
}
#[no_mangle] pub extern "C" fn pyxel_foreach_str_constant(cb:SCb) {
    macro_rules! e { ($($n:ident),*) => { $({let v=std::ffi::CString::new(pyxel::$n).unwrap(); cb(concat!(stringify!($n),"\0").as_ptr() as *const c_char,v.as_ptr());})*}; }
    e!(VERSION,APP_FILE_EXTENSION,RESOURCE_FILE_EXTENSION,PALETTE_FILE_EXTENSION);
}

// Stubs for functions referenced by generated bridge but not in pyxel-core
#[no_mangle] pub extern "C" fn pyxel_reset() {}
#[no_mangle] pub extern "C" fn pyxel_warp_mouse(_x: f32, _y: f32) {}
#[no_mangle] pub extern "C" fn pyxel_atan2(y: f32, x: f32) -> f32 { pyxel::Pyxel::atan2(y, x) }
