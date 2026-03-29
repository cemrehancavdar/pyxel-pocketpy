# pyxel_shim.py — PocketPy compatibility layer for Pyxel
import pyxel

# === Kwargs wrappers ===
_init = pyxel.init


def _init_w(
    w,
    h,
    title=None,
    fps=0,
    quit_key=0xFFFFFFFF,
    display_scale=0,
    capture_scale=0,
    capture_sec=0,
):
    _init(w, h, title, fps, quit_key, display_scale, capture_scale, capture_sec)
    pyxel.width = w
    pyxel.height = h


pyxel.init = _init_w

_btnp = pyxel.btnp


def _btnp_w(key, hold=0, repeat=0):
    return _btnp(key, hold, repeat)


pyxel.btnp = _btnp_w

_play = pyxel.play


def _play_w(ch, snd, loop=False, resume=False):
    if type(snd) is list:
        for s in snd:
            _play(ch, s, loop)
    else:
        _play(ch, snd, loop)


pyxel.play = _play_w

_playm = pyxel.playm


def _playm_w(msc, loop=False):
    _playm(msc, loop)


pyxel.playm = _playm_w

_stop = pyxel.stop


def _stop_w(ch=None):
    if ch is None:
        _stop()
    else:
        _stop(ch)


pyxel.stop = _stop_w

# === Variable sync ===
pyxel._width = pyxel.width
pyxel._height = pyxel.height
pyxel._frame_count = pyxel.frame_count
pyxel._mouse_x = pyxel.mouse_x
pyxel._mouse_y = pyxel.mouse_y
pyxel.width = 0
pyxel.height = 0
pyxel.frame_count = 0
pyxel.mouse_x = 0
pyxel.mouse_y = 0


def _pyxel_sync_vars():
    pyxel.width = pyxel._width()
    pyxel.height = pyxel._height()
    pyxel.frame_count = pyxel._frame_count()
    pyxel.mouse_x = pyxel._mouse_x()
    pyxel.mouse_y = pyxel._mouse_y()


# === Run bridge ===
_pyxel_update_fn = None
_pyxel_draw_fn = None


def _pyxel_update_trampoline():
    _pyxel_sync_vars()
    if _pyxel_update_fn is not None:
        _pyxel_update_fn()


def _pyxel_draw_trampoline():
    if _pyxel_draw_fn is not None:
        _pyxel_draw_fn()


def _pyxel_run(update, draw):
    global _pyxel_update_fn, _pyxel_draw_fn
    _pyxel_update_fn = update
    _pyxel_draw_fn = draw
    pyxel._run_ready = True


pyxel.run = _pyxel_run


# === Math ===
def _sgn(x):
    if x > 0:
        return 1
    elif x < 0:
        return -1
    return 0


pyxel.sgn = _sgn


def _clamp(x, lo, hi):
    if x < lo:
        return lo
    if x > hi:
        return hi
    return x


pyxel.clamp = _clamp

# === Rename native class methods ===
pyxel._image_width = pyxel.image_width
pyxel._image_height = pyxel.image_height
pyxel._image_cls = pyxel.image_cls
pyxel._image_pget = pyxel.image_pget
pyxel._image_pset = pyxel.image_pset
pyxel._image_load = pyxel.image_load
pyxel._image_set = pyxel.image_set
pyxel._sound_set_notes = pyxel.sound_set_notes
pyxel._sound_set_tones = pyxel.sound_set_tones
pyxel._sound_set_volumes = pyxel.sound_set_volumes
pyxel._sound_set_effects = pyxel.sound_set_effects
pyxel._sound_set_speed = pyxel.sound_set_speed
pyxel._sound_speed = pyxel.sound_speed
pyxel._sound_mml = pyxel.sound_mml
pyxel._tilemap_width = pyxel.tilemap_width
pyxel._tilemap_height = pyxel.tilemap_height
pyxel._tilemap_imgsrc = pyxel.tilemap_imgsrc
pyxel._tilemap_set_imgsrc = pyxel.tilemap_set_imgsrc
pyxel._tilemap_set = pyxel.tilemap_set
pyxel._channel_gain = pyxel.channel_gain
pyxel._channel_set_gain = pyxel.channel_set_gain
pyxel._channel_detune = pyxel.channel_detune
pyxel._channel_set_detune = pyxel.channel_set_detune


# === Image ===
class _Image:
    def __init__(self, idx):
        self._idx = idx

    def cls(self, col):
        pyxel._image_cls(self._idx, col)

    def pget(self, x, y):
        return pyxel._image_pget(self._idx, x, y)

    def pset(self, x, y, col):
        pyxel._image_pset(self._idx, x, y, col)

    def set(self, x, y, data):
        pyxel._image_set(self._idx, x, y, data)

    def load(self, x, y, filename, incl_colors=False, include_colors=False):
        pyxel._image_load(self._idx, x, y, filename, incl_colors or include_colors)


_Image.width = property(lambda s: pyxel._image_width(s._idx))
_Image.height = property(lambda s: pyxel._image_height(s._idx))


class _Images:
    def __getitem__(self, i):
        return _Image(i)

    def __len__(self):
        return 16


pyxel.images = _Images()


# === Sound ===
class _Sound:
    def __init__(self, idx):
        self._idx = idx

    def set(self, notes="", tones="", volumes="", effects="", speed=7):
        pyxel._sound_set_notes(self._idx, str(notes))
        pyxel._sound_set_tones(self._idx, str(tones))
        pyxel._sound_set_volumes(self._idx, str(volumes))
        pyxel._sound_set_effects(self._idx, str(effects))
        pyxel._sound_set_speed(self._idx, speed)

    def set_notes(self, n):
        pyxel._sound_set_notes(self._idx, str(n))

    def set_tones(self, t):
        pyxel._sound_set_tones(self._idx, str(t))

    def set_volumes(self, v):
        pyxel._sound_set_volumes(self._idx, str(v))

    def set_effects(self, e):
        pyxel._sound_set_effects(self._idx, str(e))

    def mml(self, code):
        pyxel._sound_mml(self._idx, str(code))


_Sound.speed = property(
    lambda s: pyxel._sound_speed(s._idx), lambda s, v: pyxel._sound_set_speed(s._idx, v)
)


class _Sounds:
    def __getitem__(self, i):
        return _Sound(i)

    def __len__(self):
        return 64


pyxel.sounds = _Sounds()


# === Music ===
class _Music:
    def __init__(self, idx):
        self._idx = idx

    def set(self, *seqs):
        pass


class _Musics:
    def __getitem__(self, i):
        return _Music(i)

    def __len__(self):
        return 8


pyxel.musics = _Musics()


# === Tilemap ===
class _Tilemap:
    def __init__(self, idx):
        self._idx = idx

    def set(self, x, y, data):
        pyxel._tilemap_set(self._idx, x, y, data)

    def cls(self, tile):
        pass

    def pget(self, x, y):
        return (0, 0)

    def pset(self, x, y, tile):
        pass


_Tilemap.width = property(lambda s: pyxel._tilemap_width(s._idx))
_Tilemap.height = property(lambda s: pyxel._tilemap_height(s._idx))
_Tilemap.imgsrc = property(
    lambda s: pyxel._tilemap_imgsrc(s._idx),
    lambda s, v: pyxel._tilemap_set_imgsrc(s._idx, v),
)


class _Tilemaps:
    def __getitem__(self, i):
        return _Tilemap(i)

    def __len__(self):
        return 8


pyxel.tilemaps = _Tilemaps()


# === Channel ===
class _Channel:
    def __init__(self, idx):
        self._idx = idx


_Channel.gain = property(
    lambda s: pyxel._channel_gain(s._idx),
    lambda s, v: pyxel._channel_set_gain(s._idx, v),
)
_Channel.detune = property(
    lambda s: pyxel._channel_detune(s._idx),
    lambda s, v: pyxel._channel_set_detune(s._idx, v),
)


class _Channels:
    def __getitem__(self, i):
        return _Channel(i)

    def __len__(self):
        return 4


pyxel.channels = _Channels()


# === Stubs ===
def _play_pos(ch):
    return None


pyxel.play_pos = _play_pos
pyxel.colors = [
    0x000000,
    0x2B335F,
    0x7E2072,
    0x19959C,
    0x8B4852,
    0x395C98,
    0xA9C1FF,
    0xEEEEEE,
    0xD4186C,
    0xD38441,
    0xE9C35B,
    0x70C6A9,
    0x7696DE,
    0xA3A3A3,
    0xFF9798,
    0xEDC7B0,
]


# === Deque shim ===
class deque:
    def __init__(self, iterable=None):
        self._d = list(iterable) if iterable else []

    def append(self, x):
        self._d.append(x)

    def appendleft(self, x):
        self._d.insert(0, x)

    def pop(self):
        return self._d.pop()

    def popleft(self):
        return self._d.pop(0)

    def __len__(self):
        return len(self._d)

    def __getitem__(self, i):
        return self._d[i]

    def __setitem__(self, i, v):
        self._d[i] = v

    def __delitem__(self, i):
        del self._d[i]

    def __iter__(self):
        return iter(self._d)

    def __contains__(self, x):
        return x in self._d

    def __hash__(self):
        raise TypeError("unhashable")

    def __bool__(self):
        return len(self._d) > 0

    def __repr__(self):
        return "deque(" + repr(self._d) + ")"


import collections

collections.deque = deque
