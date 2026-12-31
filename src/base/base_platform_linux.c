#define BASE_PLATFORM_LINUX

#include "base/base_platform_gles3_common.c"

// TODO(felix): X11.
// TODO(felix): PipeWire for cameras that V4L2 can't share or read.

// https://xkbcommon.org/doc/current/keymap-text-format-v1-v2.html
enum {
    XKB_KEYMAP_MAX_GROUPS = 4,
    XKB_KEYMAP_MAX_KEYCODES = 768,
    XKB_KEYMAP_MAX_LEVELS = 8,
    XKB_KEYMAP_MAX_TYPES = 64,
    XKB_KEYMAP_MAX_TYPE_ENTRIES = 64,
    XKB_KEYMAP_NAME_CAPACITY = 64,
};

typedef u32 xkb_Modifiers;
enum {
    xkb_Modifier_SHIFT   = 1 << 0,
    xkb_Modifier_LOCK    = 1 << 1,
    xkb_Modifier_CONTROL = 1 << 2,
    xkb_Modifier_1       = 1 << 3,
    xkb_Modifier_2       = 1 << 4,
    xkb_Modifier_3       = 1 << 5,
    xkb_Modifier_4       = 1 << 6,
    xkb_Modifier_5       = 1 << 7,
};

typedef struct {
    char name[XKB_KEYMAP_NAME_CAPACITY];
    xkb_Modifiers modifiers;
    xkb_Modifiers entry_modifiers[XKB_KEYMAP_MAX_TYPE_ENTRIES];
    u8 entry_levels[XKB_KEYMAP_MAX_TYPE_ENTRIES];
    bool entry_preserves_lock[XKB_KEYMAP_MAX_TYPE_ENTRIES];
    u32 entry_count;
} xkb_Type;

typedef struct {
    u32 symbols[XKB_KEYMAP_MAX_KEYCODES][XKB_KEYMAP_MAX_GROUPS][XKB_KEYMAP_MAX_LEVELS];
    u8 type_indices[XKB_KEYMAP_MAX_KEYCODES][XKB_KEYMAP_MAX_GROUPS];
    u8 group_counts[XKB_KEYMAP_MAX_KEYCODES];
    bool never_repeats[XKB_KEYMAP_MAX_KEYCODES];
    xkb_Type types[XKB_KEYMAP_MAX_TYPES];
    u32 type_count;
    xkb_Modifiers alt_modifiers;
    xkb_Modifiers super_modifiers;
} xkb_Keymap;

typedef struct {
    char name[28];
    u32 symbol;
    u32 codepoint;
} xkb__Named_Symbol;

// Generated from keysymdef.h, https://gitlab.freedesktop.org/xorg/proto/xorgproto
// This notice applies only to the table xkb__named_symbols right below it, not to the rest of this file.
/*
Copyright 1987, 1994, 1998  The Open Group

Permission to use, copy, modify, distribute, and sell this software and its
documentation for any purpose is hereby granted without fee, provided that
the above copyright notice appear in all copies and that both that
copyright notice and this permission notice appear in supporting
documentation.

The above copyright notice and this permission notice shall be included
in all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
IN NO EVENT SHALL THE OPEN GROUP BE LIABLE FOR ANY CLAIM, DAMAGES OR
OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE,
ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR
OTHER DEALINGS IN THE SOFTWARE.

Except as contained in this notice, the name of The Open Group shall
not be used in advertising or otherwise to promote the sale, use or
other dealings in this Software without prior written authorization
from The Open Group.


Copyright 1987 by Digital Equipment Corporation, Maynard, Massachusetts

                        All Rights Reserved

Permission to use, copy, modify, and distribute this software and its
documentation for any purpose and without fee is hereby granted,
provided that the above copyright notice appear in all copies and that
both that copyright notice and this permission notice appear in
supporting documentation, and that the name of Digital not be
used in advertising or publicity pertaining to distribution of the
software without specific, written prior permission.

DIGITAL DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE, INCLUDING
ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS, IN NO EVENT SHALL
DIGITAL BE LIABLE FOR ANY SPECIAL, INDIRECT OR CONSEQUENTIAL DAMAGES OR
ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS,
WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION,
ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS
SOFTWARE.

*/
static const xkb__Named_Symbol xkb__named_symbols[] = {
    { "BackSpace", 0xff08, 0x0 }, { "Tab", 0xff09, 0x0 }, { "Return", 0xff0d, 0x0 }, { "Escape", 0xff1b, 0x0 }, { "Delete", 0xffff, 0x0 },
    { "Home", 0xff50, 0x0 }, { "Left", 0xff51, 0x0 }, { "Up", 0xff52, 0x0 }, { "Right", 0xff53, 0x0 }, { "Down", 0xff54, 0x0 },
    { "Prior", 0xff55, 0x0 }, { "Page_Up", 0xff55, 0x0 }, { "Next", 0xff56, 0x0 }, { "Page_Down", 0xff56, 0x0 }, { "End", 0xff57, 0x0 },
    { "Insert", 0xff63, 0x0 }, { "Mode_switch", 0xff7e, 0x0 }, { "Num_Lock", 0xff7f, 0x0 }, { "KP_Space", 0xff80, 0x20 }, { "KP_Enter", 0xff8d, 0x0 },
    { "KP_Home", 0xff95, 0x0 }, { "KP_Left", 0xff96, 0x0 }, { "KP_Up", 0xff97, 0x0 }, { "KP_Right", 0xff98, 0x0 }, { "KP_Down", 0xff99, 0x0 },
    { "KP_Prior", 0xff9a, 0x0 }, { "KP_Page_Up", 0xff9a, 0x0 }, { "KP_Next", 0xff9b, 0x0 }, { "KP_Page_Down", 0xff9b, 0x0 },
    { "KP_End", 0xff9c, 0x0 }, { "KP_Insert", 0xff9e, 0x0 }, { "KP_Delete", 0xff9f, 0x0 }, { "KP_Equal", 0xffbd, 0x3d },
    { "KP_Multiply", 0xffaa, 0x2a }, { "KP_Add", 0xffab, 0x2b }, { "KP_Separator", 0xffac, 0x2c }, { "KP_Subtract", 0xffad, 0x2d },
    { "KP_Decimal", 0xffae, 0x2e }, { "KP_Divide", 0xffaf, 0x2f }, { "KP_0", 0xffb0, 0x30 }, { "KP_1", 0xffb1, 0x31 }, { "KP_2", 0xffb2, 0x32 },
    { "KP_3", 0xffb3, 0x33 }, { "KP_4", 0xffb4, 0x34 }, { "KP_5", 0xffb5, 0x35 }, { "KP_6", 0xffb6, 0x36 }, { "KP_7", 0xffb7, 0x37 },
    { "KP_8", 0xffb8, 0x38 }, { "KP_9", 0xffb9, 0x39 }, { "F1", 0xffbe, 0x0 }, { "F2", 0xffbf, 0x0 }, { "F3", 0xffc0, 0x0 }, { "F4", 0xffc1, 0x0 },
    { "F5", 0xffc2, 0x0 }, { "F6", 0xffc3, 0x0 }, { "F7", 0xffc4, 0x0 }, { "F8", 0xffc5, 0x0 }, { "F9", 0xffc6, 0x0 }, { "F10", 0xffc7, 0x0 },
    { "F11", 0xffc8, 0x0 }, { "F12", 0xffc9, 0x0 }, { "F13", 0xffca, 0x0 }, { "F14", 0xffcb, 0x0 }, { "F15", 0xffcc, 0x0 }, { "F16", 0xffcd, 0x0 },
    { "F17", 0xffce, 0x0 }, { "F18", 0xffcf, 0x0 }, { "F19", 0xffd0, 0x0 }, { "F20", 0xffd1, 0x0 }, { "F21", 0xffd2, 0x0 }, { "F22", 0xffd3, 0x0 },
    { "F23", 0xffd4, 0x0 }, { "F24", 0xffd5, 0x0 }, { "Shift_L", 0xffe1, 0x0 }, { "Shift_R", 0xffe2, 0x0 }, { "Control_L", 0xffe3, 0x0 },
    { "Control_R", 0xffe4, 0x0 }, { "Caps_Lock", 0xffe5, 0x0 }, { "Meta_L", 0xffe7, 0x0 }, { "Meta_R", 0xffe8, 0x0 }, { "Alt_L", 0xffe9, 0x0 },
    { "Alt_R", 0xffea, 0x0 }, { "Super_L", 0xffeb, 0x0 }, { "Super_R", 0xffec, 0x0 }, { "ISO_Level3_Shift", 0xfe03, 0x0 },
    { "ISO_Level5_Shift", 0xfe11, 0x0 }, { "ISO_Left_Tab", 0xfe20, 0x0 }, { "space", 0x20, 0x20 }, { "exclam", 0x21, 0x21 },
    { "quotedbl", 0x22, 0x22 }, { "numbersign", 0x23, 0x23 }, { "dollar", 0x24, 0x24 }, { "percent", 0x25, 0x25 }, { "ampersand", 0x26, 0x26 },
    { "apostrophe", 0x27, 0x27 }, { "parenleft", 0x28, 0x28 }, { "parenright", 0x29, 0x29 }, { "asterisk", 0x2a, 0x2a }, { "plus", 0x2b, 0x2b },
    { "comma", 0x2c, 0x2c }, { "minus", 0x2d, 0x2d }, { "period", 0x2e, 0x2e }, { "slash", 0x2f, 0x2f }, { "0", 0x30, 0x30 }, { "1", 0x31, 0x31 },
    { "2", 0x32, 0x32 }, { "3", 0x33, 0x33 }, { "4", 0x34, 0x34 }, { "5", 0x35, 0x35 }, { "6", 0x36, 0x36 }, { "7", 0x37, 0x37 }, { "8", 0x38, 0x38 },
    { "9", 0x39, 0x39 }, { "colon", 0x3a, 0x3a }, { "semicolon", 0x3b, 0x3b }, { "less", 0x3c, 0x3c }, { "equal", 0x3d, 0x3d },
    { "greater", 0x3e, 0x3e }, { "question", 0x3f, 0x3f }, { "at", 0x40, 0x40 }, { "A", 0x41, 0x41 }, { "B", 0x42, 0x42 }, { "C", 0x43, 0x43 },
    { "D", 0x44, 0x44 }, { "E", 0x45, 0x45 }, { "F", 0x46, 0x46 }, { "G", 0x47, 0x47 }, { "H", 0x48, 0x48 }, { "I", 0x49, 0x49 }, { "J", 0x4a, 0x4a },
    { "K", 0x4b, 0x4b }, { "L", 0x4c, 0x4c }, { "M", 0x4d, 0x4d }, { "N", 0x4e, 0x4e }, { "O", 0x4f, 0x4f }, { "P", 0x50, 0x50 }, { "Q", 0x51, 0x51 },
    { "R", 0x52, 0x52 }, { "S", 0x53, 0x53 }, { "T", 0x54, 0x54 }, { "U", 0x55, 0x55 }, { "V", 0x56, 0x56 }, { "W", 0x57, 0x57 }, { "X", 0x58, 0x58 },
    { "Y", 0x59, 0x59 }, { "Z", 0x5a, 0x5a }, { "bracketleft", 0x5b, 0x5b }, { "backslash", 0x5c, 0x5c }, { "bracketright", 0x5d, 0x5d },
    { "asciicircum", 0x5e, 0x5e }, { "underscore", 0x5f, 0x5f }, { "grave", 0x60, 0x60 }, { "a", 0x61, 0x61 }, { "b", 0x62, 0x62 },
    { "c", 0x63, 0x63 }, { "d", 0x64, 0x64 }, { "e", 0x65, 0x65 }, { "f", 0x66, 0x66 }, { "g", 0x67, 0x67 }, { "h", 0x68, 0x68 }, { "i", 0x69, 0x69 },
    { "j", 0x6a, 0x6a }, { "k", 0x6b, 0x6b }, { "l", 0x6c, 0x6c }, { "m", 0x6d, 0x6d }, { "n", 0x6e, 0x6e }, { "o", 0x6f, 0x6f }, { "p", 0x70, 0x70 },
    { "q", 0x71, 0x71 }, { "r", 0x72, 0x72 }, { "s", 0x73, 0x73 }, { "t", 0x74, 0x74 }, { "u", 0x75, 0x75 }, { "v", 0x76, 0x76 }, { "w", 0x77, 0x77 },
    { "x", 0x78, 0x78 }, { "y", 0x79, 0x79 }, { "z", 0x7a, 0x7a }, { "braceleft", 0x7b, 0x7b }, { "bar", 0x7c, 0x7c }, { "braceright", 0x7d, 0x7d },
    { "asciitilde", 0x7e, 0x7e }, { "nobreakspace", 0xa0, 0xa0 }, { "exclamdown", 0xa1, 0xa1 }, { "cent", 0xa2, 0xa2 }, { "sterling", 0xa3, 0xa3 },
    { "currency", 0xa4, 0xa4 }, { "yen", 0xa5, 0xa5 }, { "brokenbar", 0xa6, 0xa6 }, { "section", 0xa7, 0xa7 }, { "diaeresis", 0xa8, 0xa8 },
    { "copyright", 0xa9, 0xa9 }, { "ordfeminine", 0xaa, 0xaa }, { "guillemetleft", 0xab, 0xab }, { "notsign", 0xac, 0xac }, { "hyphen", 0xad, 0xad },
    { "registered", 0xae, 0xae }, { "macron", 0xaf, 0xaf }, { "degree", 0xb0, 0xb0 }, { "plusminus", 0xb1, 0xb1 }, { "twosuperior", 0xb2, 0xb2 },
    { "threesuperior", 0xb3, 0xb3 }, { "acute", 0xb4, 0xb4 }, { "mu", 0xb5, 0xb5 }, { "paragraph", 0xb6, 0xb6 }, { "periodcentered", 0xb7, 0xb7 },
    { "cedilla", 0xb8, 0xb8 }, { "onesuperior", 0xb9, 0xb9 }, { "ordmasculine", 0xba, 0xba }, { "guillemetright", 0xbb, 0xbb },
    { "onequarter", 0xbc, 0xbc }, { "onehalf", 0xbd, 0xbd }, { "threequarters", 0xbe, 0xbe }, { "questiondown", 0xbf, 0xbf },
    { "Agrave", 0xc0, 0xc0 }, { "Aacute", 0xc1, 0xc1 }, { "Acircumflex", 0xc2, 0xc2 }, { "Atilde", 0xc3, 0xc3 }, { "Adiaeresis", 0xc4, 0xc4 },
    { "Aring", 0xc5, 0xc5 }, { "AE", 0xc6, 0xc6 }, { "Ccedilla", 0xc7, 0xc7 }, { "Egrave", 0xc8, 0xc8 }, { "Eacute", 0xc9, 0xc9 },
    { "Ecircumflex", 0xca, 0xca }, { "Ediaeresis", 0xcb, 0xcb }, { "Igrave", 0xcc, 0xcc }, { "Iacute", 0xcd, 0xcd }, { "Icircumflex", 0xce, 0xce },
    { "Idiaeresis", 0xcf, 0xcf }, { "ETH", 0xd0, 0xd0 }, { "Ntilde", 0xd1, 0xd1 }, { "Ograve", 0xd2, 0xd2 }, { "Oacute", 0xd3, 0xd3 },
    { "Ocircumflex", 0xd4, 0xd4 }, { "Otilde", 0xd5, 0xd5 }, { "Odiaeresis", 0xd6, 0xd6 }, { "multiply", 0xd7, 0xd7 }, { "Oslash", 0xd8, 0xd8 },
    { "Ugrave", 0xd9, 0xd9 }, { "Uacute", 0xda, 0xda }, { "Ucircumflex", 0xdb, 0xdb }, { "Udiaeresis", 0xdc, 0xdc }, { "Yacute", 0xdd, 0xdd },
    { "THORN", 0xde, 0xde }, { "ssharp", 0xdf, 0xdf }, { "agrave", 0xe0, 0xe0 }, { "aacute", 0xe1, 0xe1 }, { "acircumflex", 0xe2, 0xe2 },
    { "atilde", 0xe3, 0xe3 }, { "adiaeresis", 0xe4, 0xe4 }, { "aring", 0xe5, 0xe5 }, { "ae", 0xe6, 0xe6 }, { "ccedilla", 0xe7, 0xe7 },
    { "egrave", 0xe8, 0xe8 }, { "eacute", 0xe9, 0xe9 }, { "ecircumflex", 0xea, 0xea }, { "ediaeresis", 0xeb, 0xeb }, { "igrave", 0xec, 0xec },
    { "iacute", 0xed, 0xed }, { "icircumflex", 0xee, 0xee }, { "idiaeresis", 0xef, 0xef }, { "eth", 0xf0, 0xf0 }, { "ntilde", 0xf1, 0xf1 },
    { "ograve", 0xf2, 0xf2 }, { "oacute", 0xf3, 0xf3 }, { "ocircumflex", 0xf4, 0xf4 }, { "otilde", 0xf5, 0xf5 }, { "odiaeresis", 0xf6, 0xf6 },
    { "division", 0xf7, 0xf7 }, { "oslash", 0xf8, 0xf8 }, { "ugrave", 0xf9, 0xf9 }, { "uacute", 0xfa, 0xfa }, { "ucircumflex", 0xfb, 0xfb },
    { "udiaeresis", 0xfc, 0xfc }, { "yacute", 0xfd, 0xfd }, { "thorn", 0xfe, 0xfe }, { "ydiaeresis", 0xff, 0xff }, { "Aogonek", 0x1a1, 0x104 },
    { "breve", 0x1a2, 0x2d8 }, { "Lstroke", 0x1a3, 0x141 }, { "Lcaron", 0x1a5, 0x13d }, { "Sacute", 0x1a6, 0x15a }, { "Scaron", 0x1a9, 0x160 },
    { "Scedilla", 0x1aa, 0x15e }, { "Tcaron", 0x1ab, 0x164 }, { "Zacute", 0x1ac, 0x179 }, { "Zcaron", 0x1ae, 0x17d }, { "Zabovedot", 0x1af, 0x17b },
    { "aogonek", 0x1b1, 0x105 }, { "ogonek", 0x1b2, 0x2db }, { "lstroke", 0x1b3, 0x142 }, { "lcaron", 0x1b5, 0x13e }, { "sacute", 0x1b6, 0x15b },
    { "caron", 0x1b7, 0x2c7 }, { "scaron", 0x1b9, 0x161 }, { "scedilla", 0x1ba, 0x15f }, { "tcaron", 0x1bb, 0x165 }, { "zacute", 0x1bc, 0x17a },
    { "doubleacute", 0x1bd, 0x2dd }, { "zcaron", 0x1be, 0x17e }, { "zabovedot", 0x1bf, 0x17c }, { "Racute", 0x1c0, 0x154 },
    { "Abreve", 0x1c3, 0x102 }, { "Lacute", 0x1c5, 0x139 }, { "Cacute", 0x1c6, 0x106 }, { "Ccaron", 0x1c8, 0x10c }, { "Eogonek", 0x1ca, 0x118 },
    { "Ecaron", 0x1cc, 0x11a }, { "Dcaron", 0x1cf, 0x10e }, { "Dstroke", 0x1d0, 0x110 }, { "Nacute", 0x1d1, 0x143 }, { "Ncaron", 0x1d2, 0x147 },
    { "Odoubleacute", 0x1d5, 0x150 }, { "Rcaron", 0x1d8, 0x158 }, { "Uring", 0x1d9, 0x16e }, { "Udoubleacute", 0x1db, 0x170 },
    { "Tcedilla", 0x1de, 0x162 }, { "racute", 0x1e0, 0x155 }, { "abreve", 0x1e3, 0x103 }, { "lacute", 0x1e5, 0x13a }, { "cacute", 0x1e6, 0x107 },
    { "ccaron", 0x1e8, 0x10d }, { "eogonek", 0x1ea, 0x119 }, { "ecaron", 0x1ec, 0x11b }, { "dcaron", 0x1ef, 0x10f }, { "dstroke", 0x1f0, 0x111 },
    { "nacute", 0x1f1, 0x144 }, { "ncaron", 0x1f2, 0x148 }, { "odoubleacute", 0x1f5, 0x151 }, { "rcaron", 0x1f8, 0x159 }, { "uring", 0x1f9, 0x16f },
    { "udoubleacute", 0x1fb, 0x171 }, { "tcedilla", 0x1fe, 0x163 }, { "abovedot", 0x1ff, 0x2d9 }, { "Hstroke", 0x2a1, 0x126 },
    { "Hcircumflex", 0x2a6, 0x124 }, { "Iabovedot", 0x2a9, 0x130 }, { "Gbreve", 0x2ab, 0x11e }, { "Jcircumflex", 0x2ac, 0x134 },
    { "hstroke", 0x2b1, 0x127 }, { "hcircumflex", 0x2b6, 0x125 }, { "idotless", 0x2b9, 0x131 }, { "gbreve", 0x2bb, 0x11f },
    { "jcircumflex", 0x2bc, 0x135 }, { "Cabovedot", 0x2c5, 0x10a }, { "Ccircumflex", 0x2c6, 0x108 }, { "Gabovedot", 0x2d5, 0x120 },
    { "Gcircumflex", 0x2d8, 0x11c }, { "Ubreve", 0x2dd, 0x16c }, { "Scircumflex", 0x2de, 0x15c }, { "cabovedot", 0x2e5, 0x10b },
    { "ccircumflex", 0x2e6, 0x109 }, { "gabovedot", 0x2f5, 0x121 }, { "gcircumflex", 0x2f8, 0x11d }, { "ubreve", 0x2fd, 0x16d },
    { "scircumflex", 0x2fe, 0x15d }, { "kra", 0x3a2, 0x138 }, { "Rcedilla", 0x3a3, 0x156 }, { "Itilde", 0x3a5, 0x128 }, { "Lcedilla", 0x3a6, 0x13b },
    { "Emacron", 0x3aa, 0x112 }, { "Gcedilla", 0x3ab, 0x122 }, { "Tslash", 0x3ac, 0x166 }, { "rcedilla", 0x3b3, 0x157 }, { "itilde", 0x3b5, 0x129 },
    { "lcedilla", 0x3b6, 0x13c }, { "emacron", 0x3ba, 0x113 }, { "gcedilla", 0x3bb, 0x123 }, { "tslash", 0x3bc, 0x167 }, { "ENG", 0x3bd, 0x14a },
    { "eng", 0x3bf, 0x14b }, { "Amacron", 0x3c0, 0x100 }, { "Iogonek", 0x3c7, 0x12e }, { "Eabovedot", 0x3cc, 0x116 }, { "Imacron", 0x3cf, 0x12a },
    { "Ncedilla", 0x3d1, 0x145 }, { "Omacron", 0x3d2, 0x14c }, { "Kcedilla", 0x3d3, 0x136 }, { "Uogonek", 0x3d9, 0x172 }, { "Utilde", 0x3dd, 0x168 },
    { "Umacron", 0x3de, 0x16a }, { "amacron", 0x3e0, 0x101 }, { "iogonek", 0x3e7, 0x12f }, { "eabovedot", 0x3ec, 0x117 }, { "imacron", 0x3ef, 0x12b },
    { "ncedilla", 0x3f1, 0x146 }, { "omacron", 0x3f2, 0x14d }, { "kcedilla", 0x3f3, 0x137 }, { "uogonek", 0x3f9, 0x173 }, { "utilde", 0x3fd, 0x169 },
    { "umacron", 0x3fe, 0x16b }, { "Wcircumflex", 0x1000174, 0x174 }, { "wcircumflex", 0x1000175, 0x175 }, { "Ycircumflex", 0x1000176, 0x176 },
    { "ycircumflex", 0x1000177, 0x177 }, { "Babovedot", 0x1001e02, 0x1e02 }, { "babovedot", 0x1001e03, 0x1e03 }, { "Dabovedot", 0x1001e0a, 0x1e0a },
    { "dabovedot", 0x1001e0b, 0x1e0b }, { "Fabovedot", 0x1001e1e, 0x1e1e }, { "fabovedot", 0x1001e1f, 0x1e1f }, { "Mabovedot", 0x1001e40, 0x1e40 },
    { "mabovedot", 0x1001e41, 0x1e41 }, { "Pabovedot", 0x1001e56, 0x1e56 }, { "pabovedot", 0x1001e57, 0x1e57 }, { "Sabovedot", 0x1001e60, 0x1e60 },
    { "sabovedot", 0x1001e61, 0x1e61 }, { "Tabovedot", 0x1001e6a, 0x1e6a }, { "tabovedot", 0x1001e6b, 0x1e6b }, { "Wgrave", 0x1001e80, 0x1e80 },
    { "wgrave", 0x1001e81, 0x1e81 }, { "Wacute", 0x1001e82, 0x1e82 }, { "wacute", 0x1001e83, 0x1e83 }, { "Wdiaeresis", 0x1001e84, 0x1e84 },
    { "wdiaeresis", 0x1001e85, 0x1e85 }, { "Ygrave", 0x1001ef2, 0x1ef2 }, { "ygrave", 0x1001ef3, 0x1ef3 }, { "OE", 0x13bc, 0x152 },
    { "oe", 0x13bd, 0x153 }, { "Ydiaeresis", 0x13be, 0x178 }, { "overline", 0x47e, 0x203e }, { "kana_fullstop", 0x4a1, 0x3002 },
    { "kana_openingbracket", 0x4a2, 0x300c }, { "kana_closingbracket", 0x4a3, 0x300d }, { "kana_comma", 0x4a4, 0x3001 },
    { "kana_conjunctive", 0x4a5, 0x30fb }, { "kana_WO", 0x4a6, 0x30f2 }, { "kana_a", 0x4a7, 0x30a1 }, { "kana_i", 0x4a8, 0x30a3 },
    { "kana_u", 0x4a9, 0x30a5 }, { "kana_e", 0x4aa, 0x30a7 }, { "kana_o", 0x4ab, 0x30a9 }, { "kana_ya", 0x4ac, 0x30e3 }, { "kana_yu", 0x4ad, 0x30e5 },
    { "kana_yo", 0x4ae, 0x30e7 }, { "kana_tsu", 0x4af, 0x30c3 }, { "prolongedsound", 0x4b0, 0x30fc }, { "kana_A", 0x4b1, 0x30a2 },
    { "kana_I", 0x4b2, 0x30a4 }, { "kana_U", 0x4b3, 0x30a6 }, { "kana_E", 0x4b4, 0x30a8 }, { "kana_O", 0x4b5, 0x30aa }, { "kana_KA", 0x4b6, 0x30ab },
    { "kana_KI", 0x4b7, 0x30ad }, { "kana_KU", 0x4b8, 0x30af }, { "kana_KE", 0x4b9, 0x30b1 }, { "kana_KO", 0x4ba, 0x30b3 },
    { "kana_SA", 0x4bb, 0x30b5 }, { "kana_SHI", 0x4bc, 0x30b7 }, { "kana_SU", 0x4bd, 0x30b9 }, { "kana_SE", 0x4be, 0x30bb },
    { "kana_SO", 0x4bf, 0x30bd }, { "kana_TA", 0x4c0, 0x30bf }, { "kana_CHI", 0x4c1, 0x30c1 }, { "kana_TSU", 0x4c2, 0x30c4 },
    { "kana_TE", 0x4c3, 0x30c6 }, { "kana_TO", 0x4c4, 0x30c8 }, { "kana_NA", 0x4c5, 0x30ca }, { "kana_NI", 0x4c6, 0x30cb },
    { "kana_NU", 0x4c7, 0x30cc }, { "kana_NE", 0x4c8, 0x30cd }, { "kana_NO", 0x4c9, 0x30ce }, { "kana_HA", 0x4ca, 0x30cf },
    { "kana_HI", 0x4cb, 0x30d2 }, { "kana_FU", 0x4cc, 0x30d5 }, { "kana_HE", 0x4cd, 0x30d8 }, { "kana_HO", 0x4ce, 0x30db },
    { "kana_MA", 0x4cf, 0x30de }, { "kana_MI", 0x4d0, 0x30df }, { "kana_MU", 0x4d1, 0x30e0 }, { "kana_ME", 0x4d2, 0x30e1 },
    { "kana_MO", 0x4d3, 0x30e2 }, { "kana_YA", 0x4d4, 0x30e4 }, { "kana_YU", 0x4d5, 0x30e6 }, { "kana_YO", 0x4d6, 0x30e8 },
    { "kana_RA", 0x4d7, 0x30e9 }, { "kana_RI", 0x4d8, 0x30ea }, { "kana_RU", 0x4d9, 0x30eb }, { "kana_RE", 0x4da, 0x30ec },
    { "kana_RO", 0x4db, 0x30ed }, { "kana_WA", 0x4dc, 0x30ef }, { "kana_N", 0x4dd, 0x30f3 }, { "voicedsound", 0x4de, 0x309b },
    { "semivoicedsound", 0x4df, 0x309c }, { "Farsi_0", 0x10006f0, 0x6f0 }, { "Farsi_1", 0x10006f1, 0x6f1 }, { "Farsi_2", 0x10006f2, 0x6f2 },
    { "Farsi_3", 0x10006f3, 0x6f3 }, { "Farsi_4", 0x10006f4, 0x6f4 }, { "Farsi_5", 0x10006f5, 0x6f5 }, { "Farsi_6", 0x10006f6, 0x6f6 },
    { "Farsi_7", 0x10006f7, 0x6f7 }, { "Farsi_8", 0x10006f8, 0x6f8 }, { "Farsi_9", 0x10006f9, 0x6f9 }, { "Arabic_percent", 0x100066a, 0x66a },
    { "Arabic_superscript_alef", 0x1000670, 0x670 }, { "Arabic_tteh", 0x1000679, 0x679 }, { "Arabic_peh", 0x100067e, 0x67e },
    { "Arabic_tcheh", 0x1000686, 0x686 }, { "Arabic_ddal", 0x1000688, 0x688 }, { "Arabic_rreh", 0x1000691, 0x691 }, { "Arabic_comma", 0x5ac, 0x60c },
    { "Arabic_fullstop", 0x10006d4, 0x6d4 }, { "Arabic_0", 0x1000660, 0x660 }, { "Arabic_1", 0x1000661, 0x661 }, { "Arabic_2", 0x1000662, 0x662 },
    { "Arabic_3", 0x1000663, 0x663 }, { "Arabic_4", 0x1000664, 0x664 }, { "Arabic_5", 0x1000665, 0x665 }, { "Arabic_6", 0x1000666, 0x666 },
    { "Arabic_7", 0x1000667, 0x667 }, { "Arabic_8", 0x1000668, 0x668 }, { "Arabic_9", 0x1000669, 0x669 }, { "Arabic_semicolon", 0x5bb, 0x61b },
    { "Arabic_question_mark", 0x5bf, 0x61f }, { "Arabic_hamza", 0x5c1, 0x621 }, { "Arabic_maddaonalef", 0x5c2, 0x622 },
    { "Arabic_hamzaonalef", 0x5c3, 0x623 }, { "Arabic_hamzaonwaw", 0x5c4, 0x624 }, { "Arabic_hamzaunderalef", 0x5c5, 0x625 },
    { "Arabic_hamzaonyeh", 0x5c6, 0x626 }, { "Arabic_alef", 0x5c7, 0x627 }, { "Arabic_beh", 0x5c8, 0x628 }, { "Arabic_tehmarbuta", 0x5c9, 0x629 },
    { "Arabic_teh", 0x5ca, 0x62a }, { "Arabic_theh", 0x5cb, 0x62b }, { "Arabic_jeem", 0x5cc, 0x62c }, { "Arabic_hah", 0x5cd, 0x62d },
    { "Arabic_khah", 0x5ce, 0x62e }, { "Arabic_dal", 0x5cf, 0x62f }, { "Arabic_thal", 0x5d0, 0x630 }, { "Arabic_ra", 0x5d1, 0x631 },
    { "Arabic_zain", 0x5d2, 0x632 }, { "Arabic_seen", 0x5d3, 0x633 }, { "Arabic_sheen", 0x5d4, 0x634 }, { "Arabic_sad", 0x5d5, 0x635 },
    { "Arabic_dad", 0x5d6, 0x636 }, { "Arabic_tah", 0x5d7, 0x637 }, { "Arabic_zah", 0x5d8, 0x638 }, { "Arabic_ain", 0x5d9, 0x639 },
    { "Arabic_ghain", 0x5da, 0x63a }, { "Arabic_tatweel", 0x5e0, 0x640 }, { "Arabic_feh", 0x5e1, 0x641 }, { "Arabic_qaf", 0x5e2, 0x642 },
    { "Arabic_kaf", 0x5e3, 0x643 }, { "Arabic_lam", 0x5e4, 0x644 }, { "Arabic_meem", 0x5e5, 0x645 }, { "Arabic_noon", 0x5e6, 0x646 },
    { "Arabic_ha", 0x5e7, 0x647 }, { "Arabic_waw", 0x5e8, 0x648 }, { "Arabic_alefmaksura", 0x5e9, 0x649 }, { "Arabic_yeh", 0x5ea, 0x64a },
    { "Arabic_fathatan", 0x5eb, 0x64b }, { "Arabic_dammatan", 0x5ec, 0x64c }, { "Arabic_kasratan", 0x5ed, 0x64d }, { "Arabic_fatha", 0x5ee, 0x64e },
    { "Arabic_damma", 0x5ef, 0x64f }, { "Arabic_kasra", 0x5f0, 0x650 }, { "Arabic_shadda", 0x5f1, 0x651 }, { "Arabic_sukun", 0x5f2, 0x652 },
    { "Arabic_madda_above", 0x1000653, 0x653 }, { "Arabic_hamza_above", 0x1000654, 0x654 }, { "Arabic_hamza_below", 0x1000655, 0x655 },
    { "Arabic_jeh", 0x1000698, 0x698 }, { "Arabic_veh", 0x10006a4, 0x6a4 }, { "Arabic_keheh", 0x10006a9, 0x6a9 }, { "Arabic_gaf", 0x10006af, 0x6af },
    { "Arabic_noon_ghunna", 0x10006ba, 0x6ba }, { "Arabic_heh_doachashmee", 0x10006be, 0x6be }, { "Farsi_yeh", 0x10006cc, 0x6cc },
    { "Arabic_yeh_baree", 0x10006d2, 0x6d2 }, { "Arabic_heh_goal", 0x10006c1, 0x6c1 }, { "Cyrillic_GHE_bar", 0x1000492, 0x492 },
    { "Cyrillic_ghe_bar", 0x1000493, 0x493 }, { "Cyrillic_ZHE_descender", 0x1000496, 0x496 }, { "Cyrillic_zhe_descender", 0x1000497, 0x497 },
    { "Cyrillic_KA_descender", 0x100049a, 0x49a }, { "Cyrillic_ka_descender", 0x100049b, 0x49b }, { "Cyrillic_KA_vertstroke", 0x100049c, 0x49c },
    { "Cyrillic_ka_vertstroke", 0x100049d, 0x49d }, { "Cyrillic_EN_descender", 0x10004a2, 0x4a2 }, { "Cyrillic_en_descender", 0x10004a3, 0x4a3 },
    { "Cyrillic_U_straight", 0x10004ae, 0x4ae }, { "Cyrillic_u_straight", 0x10004af, 0x4af }, { "Cyrillic_U_straight_bar", 0x10004b0, 0x4b0 },
    { "Cyrillic_u_straight_bar", 0x10004b1, 0x4b1 }, { "Cyrillic_HA_descender", 0x10004b2, 0x4b2 }, { "Cyrillic_ha_descender", 0x10004b3, 0x4b3 },
    { "Cyrillic_CHE_descender", 0x10004b6, 0x4b6 }, { "Cyrillic_che_descender", 0x10004b7, 0x4b7 }, { "Cyrillic_CHE_vertstroke", 0x10004b8, 0x4b8 },
    { "Cyrillic_che_vertstroke", 0x10004b9, 0x4b9 }, { "Cyrillic_SHHA", 0x10004ba, 0x4ba }, { "Cyrillic_shha", 0x10004bb, 0x4bb },
    { "Cyrillic_SCHWA", 0x10004d8, 0x4d8 }, { "Cyrillic_schwa", 0x10004d9, 0x4d9 }, { "Cyrillic_I_macron", 0x10004e2, 0x4e2 },
    { "Cyrillic_i_macron", 0x10004e3, 0x4e3 }, { "Cyrillic_O_bar", 0x10004e8, 0x4e8 }, { "Cyrillic_o_bar", 0x10004e9, 0x4e9 },
    { "Cyrillic_U_macron", 0x10004ee, 0x4ee }, { "Cyrillic_u_macron", 0x10004ef, 0x4ef }, { "Serbian_dje", 0x6a1, 0x452 },
    { "Macedonia_gje", 0x6a2, 0x453 }, { "Cyrillic_io", 0x6a3, 0x451 }, { "Ukrainian_ie", 0x6a4, 0x454 }, { "Macedonia_dse", 0x6a5, 0x455 },
    { "Ukrainian_i", 0x6a6, 0x456 }, { "Ukrainian_yi", 0x6a7, 0x457 }, { "Cyrillic_je", 0x6a8, 0x458 }, { "Cyrillic_lje", 0x6a9, 0x459 },
    { "Cyrillic_nje", 0x6aa, 0x45a }, { "Serbian_tshe", 0x6ab, 0x45b }, { "Macedonia_kje", 0x6ac, 0x45c },
    { "Ukrainian_ghe_with_upturn", 0x6ad, 0x491 }, { "Byelorussian_shortu", 0x6ae, 0x45e }, { "Cyrillic_dzhe", 0x6af, 0x45f },
    { "numerosign", 0x6b0, 0x2116 }, { "Serbian_DJE", 0x6b1, 0x402 }, { "Macedonia_GJE", 0x6b2, 0x403 }, { "Cyrillic_IO", 0x6b3, 0x401 },
    { "Ukrainian_IE", 0x6b4, 0x404 }, { "Macedonia_DSE", 0x6b5, 0x405 }, { "Ukrainian_I", 0x6b6, 0x406 }, { "Ukrainian_YI", 0x6b7, 0x407 },
    { "Cyrillic_JE", 0x6b8, 0x408 }, { "Cyrillic_LJE", 0x6b9, 0x409 }, { "Cyrillic_NJE", 0x6ba, 0x40a }, { "Serbian_TSHE", 0x6bb, 0x40b },
    { "Macedonia_KJE", 0x6bc, 0x40c }, { "Ukrainian_GHE_WITH_UPTURN", 0x6bd, 0x490 }, { "Byelorussian_SHORTU", 0x6be, 0x40e },
    { "Cyrillic_DZHE", 0x6bf, 0x40f }, { "Cyrillic_yu", 0x6c0, 0x44e }, { "Cyrillic_a", 0x6c1, 0x430 }, { "Cyrillic_be", 0x6c2, 0x431 },
    { "Cyrillic_tse", 0x6c3, 0x446 }, { "Cyrillic_de", 0x6c4, 0x434 }, { "Cyrillic_ie", 0x6c5, 0x435 }, { "Cyrillic_ef", 0x6c6, 0x444 },
    { "Cyrillic_ghe", 0x6c7, 0x433 }, { "Cyrillic_ha", 0x6c8, 0x445 }, { "Cyrillic_i", 0x6c9, 0x438 }, { "Cyrillic_shorti", 0x6ca, 0x439 },
    { "Cyrillic_ka", 0x6cb, 0x43a }, { "Cyrillic_el", 0x6cc, 0x43b }, { "Cyrillic_em", 0x6cd, 0x43c }, { "Cyrillic_en", 0x6ce, 0x43d },
    { "Cyrillic_o", 0x6cf, 0x43e }, { "Cyrillic_pe", 0x6d0, 0x43f }, { "Cyrillic_ya", 0x6d1, 0x44f }, { "Cyrillic_er", 0x6d2, 0x440 },
    { "Cyrillic_es", 0x6d3, 0x441 }, { "Cyrillic_te", 0x6d4, 0x442 }, { "Cyrillic_u", 0x6d5, 0x443 }, { "Cyrillic_zhe", 0x6d6, 0x436 },
    { "Cyrillic_ve", 0x6d7, 0x432 }, { "Cyrillic_softsign", 0x6d8, 0x44c }, { "Cyrillic_yeru", 0x6d9, 0x44b }, { "Cyrillic_ze", 0x6da, 0x437 },
    { "Cyrillic_sha", 0x6db, 0x448 }, { "Cyrillic_e", 0x6dc, 0x44d }, { "Cyrillic_shcha", 0x6dd, 0x449 }, { "Cyrillic_che", 0x6de, 0x447 },
    { "Cyrillic_hardsign", 0x6df, 0x44a }, { "Cyrillic_YU", 0x6e0, 0x42e }, { "Cyrillic_A", 0x6e1, 0x410 }, { "Cyrillic_BE", 0x6e2, 0x411 },
    { "Cyrillic_TSE", 0x6e3, 0x426 }, { "Cyrillic_DE", 0x6e4, 0x414 }, { "Cyrillic_IE", 0x6e5, 0x415 }, { "Cyrillic_EF", 0x6e6, 0x424 },
    { "Cyrillic_GHE", 0x6e7, 0x413 }, { "Cyrillic_HA", 0x6e8, 0x425 }, { "Cyrillic_I", 0x6e9, 0x418 }, { "Cyrillic_SHORTI", 0x6ea, 0x419 },
    { "Cyrillic_KA", 0x6eb, 0x41a }, { "Cyrillic_EL", 0x6ec, 0x41b }, { "Cyrillic_EM", 0x6ed, 0x41c }, { "Cyrillic_EN", 0x6ee, 0x41d },
    { "Cyrillic_O", 0x6ef, 0x41e }, { "Cyrillic_PE", 0x6f0, 0x41f }, { "Cyrillic_YA", 0x6f1, 0x42f }, { "Cyrillic_ER", 0x6f2, 0x420 },
    { "Cyrillic_ES", 0x6f3, 0x421 }, { "Cyrillic_TE", 0x6f4, 0x422 }, { "Cyrillic_U", 0x6f5, 0x423 }, { "Cyrillic_ZHE", 0x6f6, 0x416 },
    { "Cyrillic_VE", 0x6f7, 0x412 }, { "Cyrillic_SOFTSIGN", 0x6f8, 0x42c }, { "Cyrillic_YERU", 0x6f9, 0x42b }, { "Cyrillic_ZE", 0x6fa, 0x417 },
    { "Cyrillic_SHA", 0x6fb, 0x428 }, { "Cyrillic_E", 0x6fc, 0x42d }, { "Cyrillic_SHCHA", 0x6fd, 0x429 }, { "Cyrillic_CHE", 0x6fe, 0x427 },
    { "Cyrillic_HARDSIGN", 0x6ff, 0x42a }, { "Greek_ALPHAaccent", 0x7a1, 0x386 }, { "Greek_EPSILONaccent", 0x7a2, 0x388 },
    { "Greek_ETAaccent", 0x7a3, 0x389 }, { "Greek_IOTAaccent", 0x7a4, 0x38a }, { "Greek_IOTAdieresis", 0x7a5, 0x3aa },
    { "Greek_OMICRONaccent", 0x7a7, 0x38c }, { "Greek_UPSILONaccent", 0x7a8, 0x38e }, { "Greek_UPSILONdieresis", 0x7a9, 0x3ab },
    { "Greek_OMEGAaccent", 0x7ab, 0x38f }, { "Greek_accentdieresis", 0x7ae, 0x385 }, { "Greek_horizbar", 0x7af, 0x2015 },
    { "Greek_alphaaccent", 0x7b1, 0x3ac }, { "Greek_epsilonaccent", 0x7b2, 0x3ad }, { "Greek_etaaccent", 0x7b3, 0x3ae },
    { "Greek_iotaaccent", 0x7b4, 0x3af }, { "Greek_iotadieresis", 0x7b5, 0x3ca }, { "Greek_iotaaccentdieresis", 0x7b6, 0x390 },
    { "Greek_omicronaccent", 0x7b7, 0x3cc }, { "Greek_upsilonaccent", 0x7b8, 0x3cd }, { "Greek_upsilondieresis", 0x7b9, 0x3cb },
    { "Greek_upsilonaccentdieresis", 0x7ba, 0x3b0 }, { "Greek_omegaaccent", 0x7bb, 0x3ce }, { "Greek_ALPHA", 0x7c1, 0x391 },
    { "Greek_BETA", 0x7c2, 0x392 }, { "Greek_GAMMA", 0x7c3, 0x393 }, { "Greek_DELTA", 0x7c4, 0x394 }, { "Greek_EPSILON", 0x7c5, 0x395 },
    { "Greek_ZETA", 0x7c6, 0x396 }, { "Greek_ETA", 0x7c7, 0x397 }, { "Greek_THETA", 0x7c8, 0x398 }, { "Greek_IOTA", 0x7c9, 0x399 },
    { "Greek_KAPPA", 0x7ca, 0x39a }, { "Greek_LAMDA", 0x7cb, 0x39b }, { "Greek_MU", 0x7cc, 0x39c }, { "Greek_NU", 0x7cd, 0x39d },
    { "Greek_XI", 0x7ce, 0x39e }, { "Greek_OMICRON", 0x7cf, 0x39f }, { "Greek_PI", 0x7d0, 0x3a0 }, { "Greek_RHO", 0x7d1, 0x3a1 },
    { "Greek_SIGMA", 0x7d2, 0x3a3 }, { "Greek_TAU", 0x7d4, 0x3a4 }, { "Greek_UPSILON", 0x7d5, 0x3a5 }, { "Greek_PHI", 0x7d6, 0x3a6 },
    { "Greek_CHI", 0x7d7, 0x3a7 }, { "Greek_PSI", 0x7d8, 0x3a8 }, { "Greek_OMEGA", 0x7d9, 0x3a9 }, { "Greek_alpha", 0x7e1, 0x3b1 },
    { "Greek_beta", 0x7e2, 0x3b2 }, { "Greek_gamma", 0x7e3, 0x3b3 }, { "Greek_delta", 0x7e4, 0x3b4 }, { "Greek_epsilon", 0x7e5, 0x3b5 },
    { "Greek_zeta", 0x7e6, 0x3b6 }, { "Greek_eta", 0x7e7, 0x3b7 }, { "Greek_theta", 0x7e8, 0x3b8 }, { "Greek_iota", 0x7e9, 0x3b9 },
    { "Greek_kappa", 0x7ea, 0x3ba }, { "Greek_lamda", 0x7eb, 0x3bb }, { "Greek_mu", 0x7ec, 0x3bc }, { "Greek_nu", 0x7ed, 0x3bd },
    { "Greek_xi", 0x7ee, 0x3be }, { "Greek_omicron", 0x7ef, 0x3bf }, { "Greek_pi", 0x7f0, 0x3c0 }, { "Greek_rho", 0x7f1, 0x3c1 },
    { "Greek_sigma", 0x7f2, 0x3c3 }, { "Greek_finalsmallsigma", 0x7f3, 0x3c2 }, { "Greek_tau", 0x7f4, 0x3c4 }, { "Greek_upsilon", 0x7f5, 0x3c5 },
    { "Greek_phi", 0x7f6, 0x3c6 }, { "Greek_chi", 0x7f7, 0x3c7 }, { "Greek_psi", 0x7f8, 0x3c8 }, { "Greek_omega", 0x7f9, 0x3c9 },
    { "leftradical", 0x8a1, 0x23b7 }, { "topleftradical", 0x8a2, 0x250c }, { "horizconnector", 0x8a3, 0x2500 }, { "topintegral", 0x8a4, 0x2320 },
    { "botintegral", 0x8a5, 0x2321 }, { "vertconnector", 0x8a6, 0x2502 }, { "topleftsqbracket", 0x8a7, 0x23a1 },
    { "botleftsqbracket", 0x8a8, 0x23a3 }, { "toprightsqbracket", 0x8a9, 0x23a4 }, { "botrightsqbracket", 0x8aa, 0x23a6 },
    { "topleftparens", 0x8ab, 0x239b }, { "botleftparens", 0x8ac, 0x239d }, { "toprightparens", 0x8ad, 0x239e }, { "botrightparens", 0x8ae, 0x23a0 },
    { "leftmiddlecurlybrace", 0x8af, 0x23a8 }, { "rightmiddlecurlybrace", 0x8b0, 0x23ac }, { "lessthanequal", 0x8bc, 0x2264 },
    { "notequal", 0x8bd, 0x2260 }, { "greaterthanequal", 0x8be, 0x2265 }, { "integral", 0x8bf, 0x222b }, { "therefore", 0x8c0, 0x2234 },
    { "variation", 0x8c1, 0x221d }, { "infinity", 0x8c2, 0x221e }, { "nabla", 0x8c5, 0x2207 }, { "approximate", 0x8c8, 0x223c },
    { "similarequal", 0x8c9, 0x2243 }, { "ifonlyif", 0x8cd, 0x21d4 }, { "implies", 0x8ce, 0x21d2 }, { "identical", 0x8cf, 0x2261 },
    { "radical", 0x8d6, 0x221a }, { "includedin", 0x8da, 0x2282 }, { "includes", 0x8db, 0x2283 }, { "intersection", 0x8dc, 0x2229 },
    { "union", 0x8dd, 0x222a }, { "logicaland", 0x8de, 0x2227 }, { "logicalor", 0x8df, 0x2228 }, { "partialderivative", 0x8ef, 0x2202 },
    { "function", 0x8f6, 0x192 }, { "leftarrow", 0x8fb, 0x2190 }, { "uparrow", 0x8fc, 0x2191 }, { "rightarrow", 0x8fd, 0x2192 },
    { "downarrow", 0x8fe, 0x2193 }, { "soliddiamond", 0x9e0, 0x25c6 }, { "checkerboard", 0x9e1, 0x2592 }, { "ht", 0x9e2, 0x2409 },
    { "ff", 0x9e3, 0x240c }, { "cr", 0x9e4, 0x240d }, { "lf", 0x9e5, 0x240a }, { "nl", 0x9e8, 0x2424 }, { "vt", 0x9e9, 0x240b },
    { "lowrightcorner", 0x9ea, 0x2518 }, { "uprightcorner", 0x9eb, 0x2510 }, { "upleftcorner", 0x9ec, 0x250c }, { "lowleftcorner", 0x9ed, 0x2514 },
    { "crossinglines", 0x9ee, 0x253c }, { "horizlinescan1", 0x9ef, 0x23ba }, { "horizlinescan3", 0x9f0, 0x23bb }, { "horizlinescan5", 0x9f1, 0x2500 },
    { "horizlinescan7", 0x9f2, 0x23bc }, { "horizlinescan9", 0x9f3, 0x23bd }, { "leftt", 0x9f4, 0x251c }, { "rightt", 0x9f5, 0x2524 },
    { "bott", 0x9f6, 0x2534 }, { "topt", 0x9f7, 0x252c }, { "vertbar", 0x9f8, 0x2502 }, { "emspace", 0xaa1, 0x2003 }, { "enspace", 0xaa2, 0x2002 },
    { "em3space", 0xaa3, 0x2004 }, { "em4space", 0xaa4, 0x2005 }, { "digitspace", 0xaa5, 0x2007 }, { "punctspace", 0xaa6, 0x2008 },
    { "thinspace", 0xaa7, 0x2009 }, { "hairspace", 0xaa8, 0x200a }, { "emdash", 0xaa9, 0x2014 }, { "endash", 0xaaa, 0x2013 },
    { "signifblank", 0xaac, 0x2423 }, { "ellipsis", 0xaae, 0x2026 }, { "doubbaselinedot", 0xaaf, 0x2025 }, { "onethird", 0xab0, 0x2153 },
    { "twothirds", 0xab1, 0x2154 }, { "onefifth", 0xab2, 0x2155 }, { "twofifths", 0xab3, 0x2156 }, { "threefifths", 0xab4, 0x2157 },
    { "fourfifths", 0xab5, 0x2158 }, { "onesixth", 0xab6, 0x2159 }, { "fivesixths", 0xab7, 0x215a }, { "careof", 0xab8, 0x2105 },
    { "figdash", 0xabb, 0x2012 }, { "leftanglebracket", 0xabc, 0x2329 }, { "decimalpoint", 0xabd, 0x2e }, { "rightanglebracket", 0xabe, 0x232a },
    { "oneeighth", 0xac3, 0x215b }, { "threeeighths", 0xac4, 0x215c }, { "fiveeighths", 0xac5, 0x215d }, { "seveneighths", 0xac6, 0x215e },
    { "trademark", 0xac9, 0x2122 }, { "signaturemark", 0xaca, 0x2613 }, { "leftopentriangle", 0xacc, 0x25c1 }, { "rightopentriangle", 0xacd, 0x25b7 },
    { "emopencircle", 0xace, 0x25cb }, { "emopenrectangle", 0xacf, 0x25af }, { "leftsinglequotemark", 0xad0, 0x2018 },
    { "rightsinglequotemark", 0xad1, 0x2019 }, { "leftdoublequotemark", 0xad2, 0x201c }, { "rightdoublequotemark", 0xad3, 0x201d },
    { "prescription", 0xad4, 0x211e }, { "permille", 0xad5, 0x2030 }, { "minutes", 0xad6, 0x2032 }, { "seconds", 0xad7, 0x2033 },
    { "latincross", 0xad9, 0x271d }, { "filledrectbullet", 0xadb, 0x25ac }, { "filledlefttribullet", 0xadc, 0x25c0 },
    { "filledrighttribullet", 0xadd, 0x25b6 }, { "emfilledcircle", 0xade, 0x25cf }, { "emfilledrect", 0xadf, 0x25ae },
    { "enopencircbullet", 0xae0, 0x25e6 }, { "enopensquarebullet", 0xae1, 0x25ab }, { "openrectbullet", 0xae2, 0x25ad },
    { "opentribulletup", 0xae3, 0x25b3 }, { "opentribulletdown", 0xae4, 0x25bd }, { "openstar", 0xae5, 0x2606 },
    { "enfilledcircbullet", 0xae6, 0x2022 }, { "enfilledsqbullet", 0xae7, 0x25aa }, { "filledtribulletup", 0xae8, 0x25b2 },
    { "filledtribulletdown", 0xae9, 0x25bc }, { "leftpointer", 0xaea, 0x261c }, { "rightpointer", 0xaeb, 0x261e }, { "club", 0xaec, 0x2663 },
    { "diamond", 0xaed, 0x2666 }, { "heart", 0xaee, 0x2665 }, { "maltesecross", 0xaf0, 0x2720 }, { "dagger", 0xaf1, 0x2020 },
    { "doubledagger", 0xaf2, 0x2021 }, { "checkmark", 0xaf3, 0x2713 }, { "ballotcross", 0xaf4, 0x2717 }, { "musicalsharp", 0xaf5, 0x266f },
    { "musicalflat", 0xaf6, 0x266d }, { "malesymbol", 0xaf7, 0x2642 }, { "femalesymbol", 0xaf8, 0x2640 }, { "telephone", 0xaf9, 0x260e },
    { "telephonerecorder", 0xafa, 0x2315 }, { "phonographcopyright", 0xafb, 0x2117 }, { "caret", 0xafc, 0x2038 },
    { "singlelowquotemark", 0xafd, 0x201a }, { "doublelowquotemark", 0xafe, 0x201e }, { "leftcaret", 0xba3, 0x3c }, { "rightcaret", 0xba6, 0x3e },
    { "downcaret", 0xba8, 0x2228 }, { "upcaret", 0xba9, 0x2227 }, { "overbar", 0xbc0, 0xaf }, { "downtack", 0xbc2, 0x22a4 },
    { "upshoe", 0xbc3, 0x2229 }, { "downstile", 0xbc4, 0x230a }, { "underbar", 0xbc6, 0x5f }, { "jot", 0xbca, 0x2218 }, { "quad", 0xbcc, 0x2395 },
    { "uptack", 0xbce, 0x22a5 }, { "circle", 0xbcf, 0x25cb }, { "upstile", 0xbd3, 0x2308 }, { "downshoe", 0xbd6, 0x222a },
    { "rightshoe", 0xbd8, 0x2283 }, { "leftshoe", 0xbda, 0x2282 }, { "lefttack", 0xbdc, 0x22a3 }, { "righttack", 0xbfc, 0x22a2 },
    { "hebrew_doublelowline", 0xcdf, 0x2017 }, { "hebrew_aleph", 0xce0, 0x5d0 }, { "hebrew_bet", 0xce1, 0x5d1 }, { "hebrew_gimel", 0xce2, 0x5d2 },
    { "hebrew_dalet", 0xce3, 0x5d3 }, { "hebrew_he", 0xce4, 0x5d4 }, { "hebrew_waw", 0xce5, 0x5d5 }, { "hebrew_zain", 0xce6, 0x5d6 },
    { "hebrew_chet", 0xce7, 0x5d7 }, { "hebrew_tet", 0xce8, 0x5d8 }, { "hebrew_yod", 0xce9, 0x5d9 }, { "hebrew_finalkaph", 0xcea, 0x5da },
    { "hebrew_kaph", 0xceb, 0x5db }, { "hebrew_lamed", 0xcec, 0x5dc }, { "hebrew_finalmem", 0xced, 0x5dd }, { "hebrew_mem", 0xcee, 0x5de },
    { "hebrew_finalnun", 0xcef, 0x5df }, { "hebrew_nun", 0xcf0, 0x5e0 }, { "hebrew_samech", 0xcf1, 0x5e1 }, { "hebrew_ayin", 0xcf2, 0x5e2 },
    { "hebrew_finalpe", 0xcf3, 0x5e3 }, { "hebrew_pe", 0xcf4, 0x5e4 }, { "hebrew_finalzade", 0xcf5, 0x5e5 }, { "hebrew_zade", 0xcf6, 0x5e6 },
    { "hebrew_qoph", 0xcf7, 0x5e7 }, { "hebrew_resh", 0xcf8, 0x5e8 }, { "hebrew_shin", 0xcf9, 0x5e9 }, { "hebrew_taw", 0xcfa, 0x5ea },
    { "Thai_kokai", 0xda1, 0xe01 }, { "Thai_khokhai", 0xda2, 0xe02 }, { "Thai_khokhuat", 0xda3, 0xe03 }, { "Thai_khokhwai", 0xda4, 0xe04 },
    { "Thai_khokhon", 0xda5, 0xe05 }, { "Thai_khorakhang", 0xda6, 0xe06 }, { "Thai_ngongu", 0xda7, 0xe07 }, { "Thai_chochan", 0xda8, 0xe08 },
    { "Thai_choching", 0xda9, 0xe09 }, { "Thai_chochang", 0xdaa, 0xe0a }, { "Thai_soso", 0xdab, 0xe0b }, { "Thai_chochoe", 0xdac, 0xe0c },
    { "Thai_yoying", 0xdad, 0xe0d }, { "Thai_dochada", 0xdae, 0xe0e }, { "Thai_topatak", 0xdaf, 0xe0f }, { "Thai_thothan", 0xdb0, 0xe10 },
    { "Thai_thonangmontho", 0xdb1, 0xe11 }, { "Thai_thophuthao", 0xdb2, 0xe12 }, { "Thai_nonen", 0xdb3, 0xe13 }, { "Thai_dodek", 0xdb4, 0xe14 },
    { "Thai_totao", 0xdb5, 0xe15 }, { "Thai_thothung", 0xdb6, 0xe16 }, { "Thai_thothahan", 0xdb7, 0xe17 }, { "Thai_thothong", 0xdb8, 0xe18 },
    { "Thai_nonu", 0xdb9, 0xe19 }, { "Thai_bobaimai", 0xdba, 0xe1a }, { "Thai_popla", 0xdbb, 0xe1b }, { "Thai_phophung", 0xdbc, 0xe1c },
    { "Thai_fofa", 0xdbd, 0xe1d }, { "Thai_phophan", 0xdbe, 0xe1e }, { "Thai_fofan", 0xdbf, 0xe1f }, { "Thai_phosamphao", 0xdc0, 0xe20 },
    { "Thai_moma", 0xdc1, 0xe21 }, { "Thai_yoyak", 0xdc2, 0xe22 }, { "Thai_rorua", 0xdc3, 0xe23 }, { "Thai_ru", 0xdc4, 0xe24 },
    { "Thai_loling", 0xdc5, 0xe25 }, { "Thai_lu", 0xdc6, 0xe26 }, { "Thai_wowaen", 0xdc7, 0xe27 }, { "Thai_sosala", 0xdc8, 0xe28 },
    { "Thai_sorusi", 0xdc9, 0xe29 }, { "Thai_sosua", 0xdca, 0xe2a }, { "Thai_hohip", 0xdcb, 0xe2b }, { "Thai_lochula", 0xdcc, 0xe2c },
    { "Thai_oang", 0xdcd, 0xe2d }, { "Thai_honokhuk", 0xdce, 0xe2e }, { "Thai_paiyannoi", 0xdcf, 0xe2f }, { "Thai_saraa", 0xdd0, 0xe30 },
    { "Thai_maihanakat", 0xdd1, 0xe31 }, { "Thai_saraaa", 0xdd2, 0xe32 }, { "Thai_saraam", 0xdd3, 0xe33 }, { "Thai_sarai", 0xdd4, 0xe34 },
    { "Thai_saraii", 0xdd5, 0xe35 }, { "Thai_saraue", 0xdd6, 0xe36 }, { "Thai_sarauee", 0xdd7, 0xe37 }, { "Thai_sarau", 0xdd8, 0xe38 },
    { "Thai_sarauu", 0xdd9, 0xe39 }, { "Thai_phinthu", 0xdda, 0xe3a }, { "Thai_maihanakat_maitho", 0xdde, 0xe3e }, { "Thai_baht", 0xddf, 0xe3f },
    { "Thai_sarae", 0xde0, 0xe40 }, { "Thai_saraae", 0xde1, 0xe41 }, { "Thai_sarao", 0xde2, 0xe42 }, { "Thai_saraaimaimuan", 0xde3, 0xe43 },
    { "Thai_saraaimaimalai", 0xde4, 0xe44 }, { "Thai_lakkhangyao", 0xde5, 0xe45 }, { "Thai_maiyamok", 0xde6, 0xe46 },
    { "Thai_maitaikhu", 0xde7, 0xe47 }, { "Thai_maiek", 0xde8, 0xe48 }, { "Thai_maitho", 0xde9, 0xe49 }, { "Thai_maitri", 0xdea, 0xe4a },
    { "Thai_maichattawa", 0xdeb, 0xe4b }, { "Thai_thanthakhat", 0xdec, 0xe4c }, { "Thai_nikhahit", 0xded, 0xe4d }, { "Thai_leksun", 0xdf0, 0xe50 },
    { "Thai_leknung", 0xdf1, 0xe51 }, { "Thai_leksong", 0xdf2, 0xe52 }, { "Thai_leksam", 0xdf3, 0xe53 }, { "Thai_leksi", 0xdf4, 0xe54 },
    { "Thai_lekha", 0xdf5, 0xe55 }, { "Thai_lekhok", 0xdf6, 0xe56 }, { "Thai_lekchet", 0xdf7, 0xe57 }, { "Thai_lekpaet", 0xdf8, 0xe58 },
    { "Thai_lekkao", 0xdf9, 0xe59 }, { "Hangul_Kiyeog", 0xea1, 0x3131 }, { "Hangul_SsangKiyeog", 0xea2, 0x3132 },
    { "Hangul_KiyeogSios", 0xea3, 0x3133 }, { "Hangul_Nieun", 0xea4, 0x3134 }, { "Hangul_NieunJieuj", 0xea5, 0x3135 },
    { "Hangul_NieunHieuh", 0xea6, 0x3136 }, { "Hangul_Dikeud", 0xea7, 0x3137 }, { "Hangul_SsangDikeud", 0xea8, 0x3138 },
    { "Hangul_Rieul", 0xea9, 0x3139 }, { "Hangul_RieulKiyeog", 0xeaa, 0x313a }, { "Hangul_RieulMieum", 0xeab, 0x313b },
    { "Hangul_RieulPieub", 0xeac, 0x313c }, { "Hangul_RieulSios", 0xead, 0x313d }, { "Hangul_RieulTieut", 0xeae, 0x313e },
    { "Hangul_RieulPhieuf", 0xeaf, 0x313f }, { "Hangul_RieulHieuh", 0xeb0, 0x3140 }, { "Hangul_Mieum", 0xeb1, 0x3141 },
    { "Hangul_Pieub", 0xeb2, 0x3142 }, { "Hangul_SsangPieub", 0xeb3, 0x3143 }, { "Hangul_PieubSios", 0xeb4, 0x3144 },
    { "Hangul_Sios", 0xeb5, 0x3145 }, { "Hangul_SsangSios", 0xeb6, 0x3146 }, { "Hangul_Ieung", 0xeb7, 0x3147 }, { "Hangul_Jieuj", 0xeb8, 0x3148 },
    { "Hangul_SsangJieuj", 0xeb9, 0x3149 }, { "Hangul_Cieuc", 0xeba, 0x314a }, { "Hangul_Khieuq", 0xebb, 0x314b }, { "Hangul_Tieut", 0xebc, 0x314c },
    { "Hangul_Phieuf", 0xebd, 0x314d }, { "Hangul_Hieuh", 0xebe, 0x314e }, { "Hangul_A", 0xebf, 0x314f }, { "Hangul_AE", 0xec0, 0x3150 },
    { "Hangul_YA", 0xec1, 0x3151 }, { "Hangul_YAE", 0xec2, 0x3152 }, { "Hangul_EO", 0xec3, 0x3153 }, { "Hangul_E", 0xec4, 0x3154 },
    { "Hangul_YEO", 0xec5, 0x3155 }, { "Hangul_YE", 0xec6, 0x3156 }, { "Hangul_O", 0xec7, 0x3157 }, { "Hangul_WA", 0xec8, 0x3158 },
    { "Hangul_WAE", 0xec9, 0x3159 }, { "Hangul_OE", 0xeca, 0x315a }, { "Hangul_YO", 0xecb, 0x315b }, { "Hangul_U", 0xecc, 0x315c },
    { "Hangul_WEO", 0xecd, 0x315d }, { "Hangul_WE", 0xece, 0x315e }, { "Hangul_WI", 0xecf, 0x315f }, { "Hangul_YU", 0xed0, 0x3160 },
    { "Hangul_EU", 0xed1, 0x3161 }, { "Hangul_YI", 0xed2, 0x3162 }, { "Hangul_I", 0xed3, 0x3163 }, { "Hangul_J_Kiyeog", 0xed4, 0x11a8 },
    { "Hangul_J_SsangKiyeog", 0xed5, 0x11a9 }, { "Hangul_J_KiyeogSios", 0xed6, 0x11aa }, { "Hangul_J_Nieun", 0xed7, 0x11ab },
    { "Hangul_J_NieunJieuj", 0xed8, 0x11ac }, { "Hangul_J_NieunHieuh", 0xed9, 0x11ad }, { "Hangul_J_Dikeud", 0xeda, 0x11ae },
    { "Hangul_J_Rieul", 0xedb, 0x11af }, { "Hangul_J_RieulKiyeog", 0xedc, 0x11b0 }, { "Hangul_J_RieulMieum", 0xedd, 0x11b1 },
    { "Hangul_J_RieulPieub", 0xede, 0x11b2 }, { "Hangul_J_RieulSios", 0xedf, 0x11b3 }, { "Hangul_J_RieulTieut", 0xee0, 0x11b4 },
    { "Hangul_J_RieulPhieuf", 0xee1, 0x11b5 }, { "Hangul_J_RieulHieuh", 0xee2, 0x11b6 }, { "Hangul_J_Mieum", 0xee3, 0x11b7 },
    { "Hangul_J_Pieub", 0xee4, 0x11b8 }, { "Hangul_J_PieubSios", 0xee5, 0x11b9 }, { "Hangul_J_Sios", 0xee6, 0x11ba },
    { "Hangul_J_SsangSios", 0xee7, 0x11bb }, { "Hangul_J_Ieung", 0xee8, 0x11bc }, { "Hangul_J_Jieuj", 0xee9, 0x11bd },
    { "Hangul_J_Cieuc", 0xeea, 0x11be }, { "Hangul_J_Khieuq", 0xeeb, 0x11bf }, { "Hangul_J_Tieut", 0xeec, 0x11c0 },
    { "Hangul_J_Phieuf", 0xeed, 0x11c1 }, { "Hangul_J_Hieuh", 0xeee, 0x11c2 }, { "Hangul_RieulYeorinHieuh", 0xeef, 0x316d },
    { "Hangul_SunkyeongeumMieum", 0xef0, 0x3171 }, { "Hangul_SunkyeongeumPieub", 0xef1, 0x3178 }, { "Hangul_PanSios", 0xef2, 0x317f },
    { "Hangul_KkogjiDalrinIeung", 0xef3, 0x3181 }, { "Hangul_SunkyeongeumPhieuf", 0xef4, 0x3184 }, { "Hangul_YeorinHieuh", 0xef5, 0x3186 },
    { "Hangul_AraeA", 0xef6, 0x318d }, { "Hangul_AraeAE", 0xef7, 0x318e }, { "Hangul_J_PanSios", 0xef8, 0x11eb },
    { "Hangul_J_KkogjiDalrinIeung", 0xef9, 0x11f0 }, { "Hangul_J_YeorinHieuh", 0xefa, 0x11f9 }, { "Korean_Won", 0xeff, 0x20a9 },
    { "Armenian_ligature_ew", 0x1000587, 0x587 }, { "Armenian_full_stop", 0x1000589, 0x589 }, { "Armenian_separation_mark", 0x100055d, 0x55d },
    { "Armenian_hyphen", 0x100058a, 0x58a }, { "Armenian_exclam", 0x100055c, 0x55c }, { "Armenian_accent", 0x100055b, 0x55b },
    { "Armenian_question", 0x100055e, 0x55e }, { "Armenian_AYB", 0x1000531, 0x531 }, { "Armenian_ayb", 0x1000561, 0x561 },
    { "Armenian_BEN", 0x1000532, 0x532 }, { "Armenian_ben", 0x1000562, 0x562 }, { "Armenian_GIM", 0x1000533, 0x533 },
    { "Armenian_gim", 0x1000563, 0x563 }, { "Armenian_DA", 0x1000534, 0x534 }, { "Armenian_da", 0x1000564, 0x564 },
    { "Armenian_YECH", 0x1000535, 0x535 }, { "Armenian_yech", 0x1000565, 0x565 }, { "Armenian_ZA", 0x1000536, 0x536 },
    { "Armenian_za", 0x1000566, 0x566 }, { "Armenian_E", 0x1000537, 0x537 }, { "Armenian_e", 0x1000567, 0x567 }, { "Armenian_AT", 0x1000538, 0x538 },
    { "Armenian_at", 0x1000568, 0x568 }, { "Armenian_TO", 0x1000539, 0x539 }, { "Armenian_to", 0x1000569, 0x569 },
    { "Armenian_ZHE", 0x100053a, 0x53a }, { "Armenian_zhe", 0x100056a, 0x56a }, { "Armenian_INI", 0x100053b, 0x53b },
    { "Armenian_ini", 0x100056b, 0x56b }, { "Armenian_LYUN", 0x100053c, 0x53c }, { "Armenian_lyun", 0x100056c, 0x56c },
    { "Armenian_KHE", 0x100053d, 0x53d }, { "Armenian_khe", 0x100056d, 0x56d }, { "Armenian_TSA", 0x100053e, 0x53e },
    { "Armenian_tsa", 0x100056e, 0x56e }, { "Armenian_KEN", 0x100053f, 0x53f }, { "Armenian_ken", 0x100056f, 0x56f },
    { "Armenian_HO", 0x1000540, 0x540 }, { "Armenian_ho", 0x1000570, 0x570 }, { "Armenian_DZA", 0x1000541, 0x541 },
    { "Armenian_dza", 0x1000571, 0x571 }, { "Armenian_GHAT", 0x1000542, 0x542 }, { "Armenian_ghat", 0x1000572, 0x572 },
    { "Armenian_TCHE", 0x1000543, 0x543 }, { "Armenian_tche", 0x1000573, 0x573 }, { "Armenian_MEN", 0x1000544, 0x544 },
    { "Armenian_men", 0x1000574, 0x574 }, { "Armenian_HI", 0x1000545, 0x545 }, { "Armenian_hi", 0x1000575, 0x575 },
    { "Armenian_NU", 0x1000546, 0x546 }, { "Armenian_nu", 0x1000576, 0x576 }, { "Armenian_SHA", 0x1000547, 0x547 },
    { "Armenian_sha", 0x1000577, 0x577 }, { "Armenian_VO", 0x1000548, 0x548 }, { "Armenian_vo", 0x1000578, 0x578 },
    { "Armenian_CHA", 0x1000549, 0x549 }, { "Armenian_cha", 0x1000579, 0x579 }, { "Armenian_PE", 0x100054a, 0x54a },
    { "Armenian_pe", 0x100057a, 0x57a }, { "Armenian_JE", 0x100054b, 0x54b }, { "Armenian_je", 0x100057b, 0x57b },
    { "Armenian_RA", 0x100054c, 0x54c }, { "Armenian_ra", 0x100057c, 0x57c }, { "Armenian_SE", 0x100054d, 0x54d },
    { "Armenian_se", 0x100057d, 0x57d }, { "Armenian_VEV", 0x100054e, 0x54e }, { "Armenian_vev", 0x100057e, 0x57e },
    { "Armenian_TYUN", 0x100054f, 0x54f }, { "Armenian_tyun", 0x100057f, 0x57f }, { "Armenian_RE", 0x1000550, 0x550 },
    { "Armenian_re", 0x1000580, 0x580 }, { "Armenian_TSO", 0x1000551, 0x551 }, { "Armenian_tso", 0x1000581, 0x581 },
    { "Armenian_VYUN", 0x1000552, 0x552 }, { "Armenian_vyun", 0x1000582, 0x582 }, { "Armenian_PYUR", 0x1000553, 0x553 },
    { "Armenian_pyur", 0x1000583, 0x583 }, { "Armenian_KE", 0x1000554, 0x554 }, { "Armenian_ke", 0x1000584, 0x584 },
    { "Armenian_O", 0x1000555, 0x555 }, { "Armenian_o", 0x1000585, 0x585 }, { "Armenian_FE", 0x1000556, 0x556 }, { "Armenian_fe", 0x1000586, 0x586 },
    { "Armenian_apostrophe", 0x100055a, 0x55a }, { "Georgian_an", 0x10010d0, 0x10d0 }, { "Georgian_ban", 0x10010d1, 0x10d1 },
    { "Georgian_gan", 0x10010d2, 0x10d2 }, { "Georgian_don", 0x10010d3, 0x10d3 }, { "Georgian_en", 0x10010d4, 0x10d4 },
    { "Georgian_vin", 0x10010d5, 0x10d5 }, { "Georgian_zen", 0x10010d6, 0x10d6 }, { "Georgian_tan", 0x10010d7, 0x10d7 },
    { "Georgian_in", 0x10010d8, 0x10d8 }, { "Georgian_kan", 0x10010d9, 0x10d9 }, { "Georgian_las", 0x10010da, 0x10da },
    { "Georgian_man", 0x10010db, 0x10db }, { "Georgian_nar", 0x10010dc, 0x10dc }, { "Georgian_on", 0x10010dd, 0x10dd },
    { "Georgian_par", 0x10010de, 0x10de }, { "Georgian_zhar", 0x10010df, 0x10df }, { "Georgian_rae", 0x10010e0, 0x10e0 },
    { "Georgian_san", 0x10010e1, 0x10e1 }, { "Georgian_tar", 0x10010e2, 0x10e2 }, { "Georgian_un", 0x10010e3, 0x10e3 },
    { "Georgian_phar", 0x10010e4, 0x10e4 }, { "Georgian_khar", 0x10010e5, 0x10e5 }, { "Georgian_ghan", 0x10010e6, 0x10e6 },
    { "Georgian_qar", 0x10010e7, 0x10e7 }, { "Georgian_shin", 0x10010e8, 0x10e8 }, { "Georgian_chin", 0x10010e9, 0x10e9 },
    { "Georgian_can", 0x10010ea, 0x10ea }, { "Georgian_jil", 0x10010eb, 0x10eb }, { "Georgian_cil", 0x10010ec, 0x10ec },
    { "Georgian_char", 0x10010ed, 0x10ed }, { "Georgian_xan", 0x10010ee, 0x10ee }, { "Georgian_jhan", 0x10010ef, 0x10ef },
    { "Georgian_hae", 0x10010f0, 0x10f0 }, { "Georgian_he", 0x10010f1, 0x10f1 }, { "Georgian_hie", 0x10010f2, 0x10f2 },
    { "Georgian_we", 0x10010f3, 0x10f3 }, { "Georgian_har", 0x10010f4, 0x10f4 }, { "Georgian_hoe", 0x10010f5, 0x10f5 },
    { "Georgian_fi", 0x10010f6, 0x10f6 }, { "Xabovedot", 0x1001e8a, 0x1e8a }, { "Ibreve", 0x100012c, 0x12c }, { "Zstroke", 0x10001b5, 0x1b5 },
    { "Gcaron", 0x10001e6, 0x1e6 }, { "Ocaron", 0x10001d1, 0x1d1 }, { "Obarred", 0x100019f, 0x19f }, { "xabovedot", 0x1001e8b, 0x1e8b },
    { "ibreve", 0x100012d, 0x12d }, { "zstroke", 0x10001b6, 0x1b6 }, { "gcaron", 0x10001e7, 0x1e7 }, { "ocaron", 0x10001d2, 0x1d2 },
    { "obarred", 0x1000275, 0x275 }, { "SCHWA", 0x100018f, 0x18f }, { "schwa", 0x1000259, 0x259 }, { "EZH", 0x10001b7, 0x1b7 },
    { "ezh", 0x1000292, 0x292 }, { "Lbelowdot", 0x1001e36, 0x1e36 }, { "lbelowdot", 0x1001e37, 0x1e37 }, { "Abelowdot", 0x1001ea0, 0x1ea0 },
    { "abelowdot", 0x1001ea1, 0x1ea1 }, { "Ahook", 0x1001ea2, 0x1ea2 }, { "ahook", 0x1001ea3, 0x1ea3 }, { "Acircumflexacute", 0x1001ea4, 0x1ea4 },
    { "acircumflexacute", 0x1001ea5, 0x1ea5 }, { "Acircumflexgrave", 0x1001ea6, 0x1ea6 }, { "acircumflexgrave", 0x1001ea7, 0x1ea7 },
    { "Acircumflexhook", 0x1001ea8, 0x1ea8 }, { "acircumflexhook", 0x1001ea9, 0x1ea9 }, { "Acircumflextilde", 0x1001eaa, 0x1eaa },
    { "acircumflextilde", 0x1001eab, 0x1eab }, { "Acircumflexbelowdot", 0x1001eac, 0x1eac }, { "acircumflexbelowdot", 0x1001ead, 0x1ead },
    { "Abreveacute", 0x1001eae, 0x1eae }, { "abreveacute", 0x1001eaf, 0x1eaf }, { "Abrevegrave", 0x1001eb0, 0x1eb0 },
    { "abrevegrave", 0x1001eb1, 0x1eb1 }, { "Abrevehook", 0x1001eb2, 0x1eb2 }, { "abrevehook", 0x1001eb3, 0x1eb3 },
    { "Abrevetilde", 0x1001eb4, 0x1eb4 }, { "abrevetilde", 0x1001eb5, 0x1eb5 }, { "Abrevebelowdot", 0x1001eb6, 0x1eb6 },
    { "abrevebelowdot", 0x1001eb7, 0x1eb7 }, { "Ebelowdot", 0x1001eb8, 0x1eb8 }, { "ebelowdot", 0x1001eb9, 0x1eb9 }, { "Ehook", 0x1001eba, 0x1eba },
    { "ehook", 0x1001ebb, 0x1ebb }, { "Etilde", 0x1001ebc, 0x1ebc }, { "etilde", 0x1001ebd, 0x1ebd }, { "Ecircumflexacute", 0x1001ebe, 0x1ebe },
    { "ecircumflexacute", 0x1001ebf, 0x1ebf }, { "Ecircumflexgrave", 0x1001ec0, 0x1ec0 }, { "ecircumflexgrave", 0x1001ec1, 0x1ec1 },
    { "Ecircumflexhook", 0x1001ec2, 0x1ec2 }, { "ecircumflexhook", 0x1001ec3, 0x1ec3 }, { "Ecircumflextilde", 0x1001ec4, 0x1ec4 },
    { "ecircumflextilde", 0x1001ec5, 0x1ec5 }, { "Ecircumflexbelowdot", 0x1001ec6, 0x1ec6 }, { "ecircumflexbelowdot", 0x1001ec7, 0x1ec7 },
    { "Ihook", 0x1001ec8, 0x1ec8 }, { "ihook", 0x1001ec9, 0x1ec9 }, { "Ibelowdot", 0x1001eca, 0x1eca }, { "ibelowdot", 0x1001ecb, 0x1ecb },
    { "Obelowdot", 0x1001ecc, 0x1ecc }, { "obelowdot", 0x1001ecd, 0x1ecd }, { "Ohook", 0x1001ece, 0x1ece }, { "ohook", 0x1001ecf, 0x1ecf },
    { "Ocircumflexacute", 0x1001ed0, 0x1ed0 }, { "ocircumflexacute", 0x1001ed1, 0x1ed1 }, { "Ocircumflexgrave", 0x1001ed2, 0x1ed2 },
    { "ocircumflexgrave", 0x1001ed3, 0x1ed3 }, { "Ocircumflexhook", 0x1001ed4, 0x1ed4 }, { "ocircumflexhook", 0x1001ed5, 0x1ed5 },
    { "Ocircumflextilde", 0x1001ed6, 0x1ed6 }, { "ocircumflextilde", 0x1001ed7, 0x1ed7 }, { "Ocircumflexbelowdot", 0x1001ed8, 0x1ed8 },
    { "ocircumflexbelowdot", 0x1001ed9, 0x1ed9 }, { "Ohornacute", 0x1001eda, 0x1eda }, { "ohornacute", 0x1001edb, 0x1edb },
    { "Ohorngrave", 0x1001edc, 0x1edc }, { "ohorngrave", 0x1001edd, 0x1edd }, { "Ohornhook", 0x1001ede, 0x1ede }, { "ohornhook", 0x1001edf, 0x1edf },
    { "Ohorntilde", 0x1001ee0, 0x1ee0 }, { "ohorntilde", 0x1001ee1, 0x1ee1 }, { "Ohornbelowdot", 0x1001ee2, 0x1ee2 },
    { "ohornbelowdot", 0x1001ee3, 0x1ee3 }, { "Ubelowdot", 0x1001ee4, 0x1ee4 }, { "ubelowdot", 0x1001ee5, 0x1ee5 }, { "Uhook", 0x1001ee6, 0x1ee6 },
    { "uhook", 0x1001ee7, 0x1ee7 }, { "Uhornacute", 0x1001ee8, 0x1ee8 }, { "uhornacute", 0x1001ee9, 0x1ee9 }, { "Uhorngrave", 0x1001eea, 0x1eea },
    { "uhorngrave", 0x1001eeb, 0x1eeb }, { "Uhornhook", 0x1001eec, 0x1eec }, { "uhornhook", 0x1001eed, 0x1eed }, { "Uhorntilde", 0x1001eee, 0x1eee },
    { "uhorntilde", 0x1001eef, 0x1eef }, { "Uhornbelowdot", 0x1001ef0, 0x1ef0 }, { "uhornbelowdot", 0x1001ef1, 0x1ef1 },
    { "Ybelowdot", 0x1001ef4, 0x1ef4 }, { "ybelowdot", 0x1001ef5, 0x1ef5 }, { "Yhook", 0x1001ef6, 0x1ef6 }, { "yhook", 0x1001ef7, 0x1ef7 },
    { "Ytilde", 0x1001ef8, 0x1ef8 }, { "ytilde", 0x1001ef9, 0x1ef9 }, { "Ohorn", 0x10001a0, 0x1a0 }, { "ohorn", 0x10001a1, 0x1a1 },
    { "Uhorn", 0x10001af, 0x1af }, { "uhorn", 0x10001b0, 0x1b0 }, { "combining_tilde", 0x1000303, 0x303 }, { "combining_grave", 0x1000300, 0x300 },
    { "combining_acute", 0x1000301, 0x301 }, { "combining_hook", 0x1000309, 0x309 }, { "combining_belowdot", 0x1000323, 0x323 },
    { "EcuSign", 0x10020a0, 0x20a0 }, { "ColonSign", 0x10020a1, 0x20a1 }, { "CruzeiroSign", 0x10020a2, 0x20a2 }, { "FFrancSign", 0x10020a3, 0x20a3 },
    { "LiraSign", 0x10020a4, 0x20a4 }, { "MillSign", 0x10020a5, 0x20a5 }, { "NairaSign", 0x10020a6, 0x20a6 }, { "PesetaSign", 0x10020a7, 0x20a7 },
    { "RupeeSign", 0x10020a8, 0x20a8 }, { "WonSign", 0x10020a9, 0x20a9 }, { "NewSheqelSign", 0x10020aa, 0x20aa }, { "DongSign", 0x10020ab, 0x20ab },
    { "EuroSign", 0x20ac, 0x20ac }, { "zerosuperior", 0x1002070, 0x2070 }, { "foursuperior", 0x1002074, 0x2074 },
    { "fivesuperior", 0x1002075, 0x2075 }, { "sixsuperior", 0x1002076, 0x2076 }, { "sevensuperior", 0x1002077, 0x2077 },
    { "eightsuperior", 0x1002078, 0x2078 }, { "ninesuperior", 0x1002079, 0x2079 }, { "zerosubscript", 0x1002080, 0x2080 },
    { "onesubscript", 0x1002081, 0x2081 }, { "twosubscript", 0x1002082, 0x2082 }, { "threesubscript", 0x1002083, 0x2083 },
    { "foursubscript", 0x1002084, 0x2084 }, { "fivesubscript", 0x1002085, 0x2085 }, { "sixsubscript", 0x1002086, 0x2086 },
    { "sevensubscript", 0x1002087, 0x2087 }, { "eightsubscript", 0x1002088, 0x2088 }, { "ninesubscript", 0x1002089, 0x2089 },
    { "partdifferential", 0x1002202, 0x2202 }, { "emptyset", 0x1002205, 0x2205 }, { "elementof", 0x1002208, 0x2208 },
    { "notelementof", 0x1002209, 0x2209 }, { "containsas", 0x100220b, 0x220b }, { "squareroot", 0x100221a, 0x221a },
    { "cuberoot", 0x100221b, 0x221b }, { "fourthroot", 0x100221c, 0x221c }, { "dintegral", 0x100222c, 0x222c }, { "tintegral", 0x100222d, 0x222d },
    { "because", 0x1002235, 0x2235 }, { "approxeq", 0x1002248, 0x2248 }, { "notapproxeq", 0x1002247, 0x2247 }, { "notidentical", 0x1002262, 0x2262 },
    { "stricteq", 0x1002263, 0x2263 }, { "braille_blank", 0x1002800, 0x2800 }, { "braille_dots_1", 0x1002801, 0x2801 },
    { "braille_dots_2", 0x1002802, 0x2802 }, { "braille_dots_12", 0x1002803, 0x2803 }, { "braille_dots_3", 0x1002804, 0x2804 },
    { "braille_dots_13", 0x1002805, 0x2805 }, { "braille_dots_23", 0x1002806, 0x2806 }, { "braille_dots_123", 0x1002807, 0x2807 },
    { "braille_dots_4", 0x1002808, 0x2808 }, { "braille_dots_14", 0x1002809, 0x2809 }, { "braille_dots_24", 0x100280a, 0x280a },
    { "braille_dots_124", 0x100280b, 0x280b }, { "braille_dots_34", 0x100280c, 0x280c }, { "braille_dots_134", 0x100280d, 0x280d },
    { "braille_dots_234", 0x100280e, 0x280e }, { "braille_dots_1234", 0x100280f, 0x280f }, { "braille_dots_5", 0x1002810, 0x2810 },
    { "braille_dots_15", 0x1002811, 0x2811 }, { "braille_dots_25", 0x1002812, 0x2812 }, { "braille_dots_125", 0x1002813, 0x2813 },
    { "braille_dots_35", 0x1002814, 0x2814 }, { "braille_dots_135", 0x1002815, 0x2815 }, { "braille_dots_235", 0x1002816, 0x2816 },
    { "braille_dots_1235", 0x1002817, 0x2817 }, { "braille_dots_45", 0x1002818, 0x2818 }, { "braille_dots_145", 0x1002819, 0x2819 },
    { "braille_dots_245", 0x100281a, 0x281a }, { "braille_dots_1245", 0x100281b, 0x281b }, { "braille_dots_345", 0x100281c, 0x281c },
    { "braille_dots_1345", 0x100281d, 0x281d }, { "braille_dots_2345", 0x100281e, 0x281e }, { "braille_dots_12345", 0x100281f, 0x281f },
    { "braille_dots_6", 0x1002820, 0x2820 }, { "braille_dots_16", 0x1002821, 0x2821 }, { "braille_dots_26", 0x1002822, 0x2822 },
    { "braille_dots_126", 0x1002823, 0x2823 }, { "braille_dots_36", 0x1002824, 0x2824 }, { "braille_dots_136", 0x1002825, 0x2825 },
    { "braille_dots_236", 0x1002826, 0x2826 }, { "braille_dots_1236", 0x1002827, 0x2827 }, { "braille_dots_46", 0x1002828, 0x2828 },
    { "braille_dots_146", 0x1002829, 0x2829 }, { "braille_dots_246", 0x100282a, 0x282a }, { "braille_dots_1246", 0x100282b, 0x282b },
    { "braille_dots_346", 0x100282c, 0x282c }, { "braille_dots_1346", 0x100282d, 0x282d }, { "braille_dots_2346", 0x100282e, 0x282e },
    { "braille_dots_12346", 0x100282f, 0x282f }, { "braille_dots_56", 0x1002830, 0x2830 }, { "braille_dots_156", 0x1002831, 0x2831 },
    { "braille_dots_256", 0x1002832, 0x2832 }, { "braille_dots_1256", 0x1002833, 0x2833 }, { "braille_dots_356", 0x1002834, 0x2834 },
    { "braille_dots_1356", 0x1002835, 0x2835 }, { "braille_dots_2356", 0x1002836, 0x2836 }, { "braille_dots_12356", 0x1002837, 0x2837 },
    { "braille_dots_456", 0x1002838, 0x2838 }, { "braille_dots_1456", 0x1002839, 0x2839 }, { "braille_dots_2456", 0x100283a, 0x283a },
    { "braille_dots_12456", 0x100283b, 0x283b }, { "braille_dots_3456", 0x100283c, 0x283c }, { "braille_dots_13456", 0x100283d, 0x283d },
    { "braille_dots_23456", 0x100283e, 0x283e }, { "braille_dots_123456", 0x100283f, 0x283f }, { "braille_dots_7", 0x1002840, 0x2840 },
    { "braille_dots_17", 0x1002841, 0x2841 }, { "braille_dots_27", 0x1002842, 0x2842 }, { "braille_dots_127", 0x1002843, 0x2843 },
    { "braille_dots_37", 0x1002844, 0x2844 }, { "braille_dots_137", 0x1002845, 0x2845 }, { "braille_dots_237", 0x1002846, 0x2846 },
    { "braille_dots_1237", 0x1002847, 0x2847 }, { "braille_dots_47", 0x1002848, 0x2848 }, { "braille_dots_147", 0x1002849, 0x2849 },
    { "braille_dots_247", 0x100284a, 0x284a }, { "braille_dots_1247", 0x100284b, 0x284b }, { "braille_dots_347", 0x100284c, 0x284c },
    { "braille_dots_1347", 0x100284d, 0x284d }, { "braille_dots_2347", 0x100284e, 0x284e }, { "braille_dots_12347", 0x100284f, 0x284f },
    { "braille_dots_57", 0x1002850, 0x2850 }, { "braille_dots_157", 0x1002851, 0x2851 }, { "braille_dots_257", 0x1002852, 0x2852 },
    { "braille_dots_1257", 0x1002853, 0x2853 }, { "braille_dots_357", 0x1002854, 0x2854 }, { "braille_dots_1357", 0x1002855, 0x2855 },
    { "braille_dots_2357", 0x1002856, 0x2856 }, { "braille_dots_12357", 0x1002857, 0x2857 }, { "braille_dots_457", 0x1002858, 0x2858 },
    { "braille_dots_1457", 0x1002859, 0x2859 }, { "braille_dots_2457", 0x100285a, 0x285a }, { "braille_dots_12457", 0x100285b, 0x285b },
    { "braille_dots_3457", 0x100285c, 0x285c }, { "braille_dots_13457", 0x100285d, 0x285d }, { "braille_dots_23457", 0x100285e, 0x285e },
    { "braille_dots_123457", 0x100285f, 0x285f }, { "braille_dots_67", 0x1002860, 0x2860 }, { "braille_dots_167", 0x1002861, 0x2861 },
    { "braille_dots_267", 0x1002862, 0x2862 }, { "braille_dots_1267", 0x1002863, 0x2863 }, { "braille_dots_367", 0x1002864, 0x2864 },
    { "braille_dots_1367", 0x1002865, 0x2865 }, { "braille_dots_2367", 0x1002866, 0x2866 }, { "braille_dots_12367", 0x1002867, 0x2867 },
    { "braille_dots_467", 0x1002868, 0x2868 }, { "braille_dots_1467", 0x1002869, 0x2869 }, { "braille_dots_2467", 0x100286a, 0x286a },
    { "braille_dots_12467", 0x100286b, 0x286b }, { "braille_dots_3467", 0x100286c, 0x286c }, { "braille_dots_13467", 0x100286d, 0x286d },
    { "braille_dots_23467", 0x100286e, 0x286e }, { "braille_dots_123467", 0x100286f, 0x286f }, { "braille_dots_567", 0x1002870, 0x2870 },
    { "braille_dots_1567", 0x1002871, 0x2871 }, { "braille_dots_2567", 0x1002872, 0x2872 }, { "braille_dots_12567", 0x1002873, 0x2873 },
    { "braille_dots_3567", 0x1002874, 0x2874 }, { "braille_dots_13567", 0x1002875, 0x2875 }, { "braille_dots_23567", 0x1002876, 0x2876 },
    { "braille_dots_123567", 0x1002877, 0x2877 }, { "braille_dots_4567", 0x1002878, 0x2878 }, { "braille_dots_14567", 0x1002879, 0x2879 },
    { "braille_dots_24567", 0x100287a, 0x287a }, { "braille_dots_124567", 0x100287b, 0x287b }, { "braille_dots_34567", 0x100287c, 0x287c },
    { "braille_dots_134567", 0x100287d, 0x287d }, { "braille_dots_234567", 0x100287e, 0x287e }, { "braille_dots_1234567", 0x100287f, 0x287f },
    { "braille_dots_8", 0x1002880, 0x2880 }, { "braille_dots_18", 0x1002881, 0x2881 }, { "braille_dots_28", 0x1002882, 0x2882 },
    { "braille_dots_128", 0x1002883, 0x2883 }, { "braille_dots_38", 0x1002884, 0x2884 }, { "braille_dots_138", 0x1002885, 0x2885 },
    { "braille_dots_238", 0x1002886, 0x2886 }, { "braille_dots_1238", 0x1002887, 0x2887 }, { "braille_dots_48", 0x1002888, 0x2888 },
    { "braille_dots_148", 0x1002889, 0x2889 }, { "braille_dots_248", 0x100288a, 0x288a }, { "braille_dots_1248", 0x100288b, 0x288b },
    { "braille_dots_348", 0x100288c, 0x288c }, { "braille_dots_1348", 0x100288d, 0x288d }, { "braille_dots_2348", 0x100288e, 0x288e },
    { "braille_dots_12348", 0x100288f, 0x288f }, { "braille_dots_58", 0x1002890, 0x2890 }, { "braille_dots_158", 0x1002891, 0x2891 },
    { "braille_dots_258", 0x1002892, 0x2892 }, { "braille_dots_1258", 0x1002893, 0x2893 }, { "braille_dots_358", 0x1002894, 0x2894 },
    { "braille_dots_1358", 0x1002895, 0x2895 }, { "braille_dots_2358", 0x1002896, 0x2896 }, { "braille_dots_12358", 0x1002897, 0x2897 },
    { "braille_dots_458", 0x1002898, 0x2898 }, { "braille_dots_1458", 0x1002899, 0x2899 }, { "braille_dots_2458", 0x100289a, 0x289a },
    { "braille_dots_12458", 0x100289b, 0x289b }, { "braille_dots_3458", 0x100289c, 0x289c }, { "braille_dots_13458", 0x100289d, 0x289d },
    { "braille_dots_23458", 0x100289e, 0x289e }, { "braille_dots_123458", 0x100289f, 0x289f }, { "braille_dots_68", 0x10028a0, 0x28a0 },
    { "braille_dots_168", 0x10028a1, 0x28a1 }, { "braille_dots_268", 0x10028a2, 0x28a2 }, { "braille_dots_1268", 0x10028a3, 0x28a3 },
    { "braille_dots_368", 0x10028a4, 0x28a4 }, { "braille_dots_1368", 0x10028a5, 0x28a5 }, { "braille_dots_2368", 0x10028a6, 0x28a6 },
    { "braille_dots_12368", 0x10028a7, 0x28a7 }, { "braille_dots_468", 0x10028a8, 0x28a8 }, { "braille_dots_1468", 0x10028a9, 0x28a9 },
    { "braille_dots_2468", 0x10028aa, 0x28aa }, { "braille_dots_12468", 0x10028ab, 0x28ab }, { "braille_dots_3468", 0x10028ac, 0x28ac },
    { "braille_dots_13468", 0x10028ad, 0x28ad }, { "braille_dots_23468", 0x10028ae, 0x28ae }, { "braille_dots_123468", 0x10028af, 0x28af },
    { "braille_dots_568", 0x10028b0, 0x28b0 }, { "braille_dots_1568", 0x10028b1, 0x28b1 }, { "braille_dots_2568", 0x10028b2, 0x28b2 },
    { "braille_dots_12568", 0x10028b3, 0x28b3 }, { "braille_dots_3568", 0x10028b4, 0x28b4 }, { "braille_dots_13568", 0x10028b5, 0x28b5 },
    { "braille_dots_23568", 0x10028b6, 0x28b6 }, { "braille_dots_123568", 0x10028b7, 0x28b7 }, { "braille_dots_4568", 0x10028b8, 0x28b8 },
    { "braille_dots_14568", 0x10028b9, 0x28b9 }, { "braille_dots_24568", 0x10028ba, 0x28ba }, { "braille_dots_124568", 0x10028bb, 0x28bb },
    { "braille_dots_34568", 0x10028bc, 0x28bc }, { "braille_dots_134568", 0x10028bd, 0x28bd }, { "braille_dots_234568", 0x10028be, 0x28be },
    { "braille_dots_1234568", 0x10028bf, 0x28bf }, { "braille_dots_78", 0x10028c0, 0x28c0 }, { "braille_dots_178", 0x10028c1, 0x28c1 },
    { "braille_dots_278", 0x10028c2, 0x28c2 }, { "braille_dots_1278", 0x10028c3, 0x28c3 }, { "braille_dots_378", 0x10028c4, 0x28c4 },
    { "braille_dots_1378", 0x10028c5, 0x28c5 }, { "braille_dots_2378", 0x10028c6, 0x28c6 }, { "braille_dots_12378", 0x10028c7, 0x28c7 },
    { "braille_dots_478", 0x10028c8, 0x28c8 }, { "braille_dots_1478", 0x10028c9, 0x28c9 }, { "braille_dots_2478", 0x10028ca, 0x28ca },
    { "braille_dots_12478", 0x10028cb, 0x28cb }, { "braille_dots_3478", 0x10028cc, 0x28cc }, { "braille_dots_13478", 0x10028cd, 0x28cd },
    { "braille_dots_23478", 0x10028ce, 0x28ce }, { "braille_dots_123478", 0x10028cf, 0x28cf }, { "braille_dots_578", 0x10028d0, 0x28d0 },
    { "braille_dots_1578", 0x10028d1, 0x28d1 }, { "braille_dots_2578", 0x10028d2, 0x28d2 }, { "braille_dots_12578", 0x10028d3, 0x28d3 },
    { "braille_dots_3578", 0x10028d4, 0x28d4 }, { "braille_dots_13578", 0x10028d5, 0x28d5 }, { "braille_dots_23578", 0x10028d6, 0x28d6 },
    { "braille_dots_123578", 0x10028d7, 0x28d7 }, { "braille_dots_4578", 0x10028d8, 0x28d8 }, { "braille_dots_14578", 0x10028d9, 0x28d9 },
    { "braille_dots_24578", 0x10028da, 0x28da }, { "braille_dots_124578", 0x10028db, 0x28db }, { "braille_dots_34578", 0x10028dc, 0x28dc },
    { "braille_dots_134578", 0x10028dd, 0x28dd }, { "braille_dots_234578", 0x10028de, 0x28de }, { "braille_dots_1234578", 0x10028df, 0x28df },
    { "braille_dots_678", 0x10028e0, 0x28e0 }, { "braille_dots_1678", 0x10028e1, 0x28e1 }, { "braille_dots_2678", 0x10028e2, 0x28e2 },
    { "braille_dots_12678", 0x10028e3, 0x28e3 }, { "braille_dots_3678", 0x10028e4, 0x28e4 }, { "braille_dots_13678", 0x10028e5, 0x28e5 },
    { "braille_dots_23678", 0x10028e6, 0x28e6 }, { "braille_dots_123678", 0x10028e7, 0x28e7 }, { "braille_dots_4678", 0x10028e8, 0x28e8 },
    { "braille_dots_14678", 0x10028e9, 0x28e9 }, { "braille_dots_24678", 0x10028ea, 0x28ea }, { "braille_dots_124678", 0x10028eb, 0x28eb },
    { "braille_dots_34678", 0x10028ec, 0x28ec }, { "braille_dots_134678", 0x10028ed, 0x28ed }, { "braille_dots_234678", 0x10028ee, 0x28ee },
    { "braille_dots_1234678", 0x10028ef, 0x28ef }, { "braille_dots_5678", 0x10028f0, 0x28f0 }, { "braille_dots_15678", 0x10028f1, 0x28f1 },
    { "braille_dots_25678", 0x10028f2, 0x28f2 }, { "braille_dots_125678", 0x10028f3, 0x28f3 }, { "braille_dots_35678", 0x10028f4, 0x28f4 },
    { "braille_dots_135678", 0x10028f5, 0x28f5 }, { "braille_dots_235678", 0x10028f6, 0x28f6 }, { "braille_dots_1235678", 0x10028f7, 0x28f7 },
    { "braille_dots_45678", 0x10028f8, 0x28f8 }, { "braille_dots_145678", 0x10028f9, 0x28f9 }, { "braille_dots_245678", 0x10028fa, 0x28fa },
    { "braille_dots_1245678", 0x10028fb, 0x28fb }, { "braille_dots_345678", 0x10028fc, 0x28fc }, { "braille_dots_1345678", 0x10028fd, 0x28fd },
    { "braille_dots_2345678", 0x10028fe, 0x28fe }, { "braille_dots_12345678", 0x10028ff, 0x28ff }, { "Sinh_ng", 0x1000d82, 0xd82 },
    { "Sinh_h2", 0x1000d83, 0xd83 }, { "Sinh_a", 0x1000d85, 0xd85 }, { "Sinh_aa", 0x1000d86, 0xd86 }, { "Sinh_ae", 0x1000d87, 0xd87 },
    { "Sinh_aee", 0x1000d88, 0xd88 }, { "Sinh_i", 0x1000d89, 0xd89 }, { "Sinh_ii", 0x1000d8a, 0xd8a }, { "Sinh_u", 0x1000d8b, 0xd8b },
    { "Sinh_uu", 0x1000d8c, 0xd8c }, { "Sinh_ri", 0x1000d8d, 0xd8d }, { "Sinh_rii", 0x1000d8e, 0xd8e }, { "Sinh_lu", 0x1000d8f, 0xd8f },
    { "Sinh_luu", 0x1000d90, 0xd90 }, { "Sinh_e", 0x1000d91, 0xd91 }, { "Sinh_ee", 0x1000d92, 0xd92 }, { "Sinh_ai", 0x1000d93, 0xd93 },
    { "Sinh_o", 0x1000d94, 0xd94 }, { "Sinh_oo", 0x1000d95, 0xd95 }, { "Sinh_au", 0x1000d96, 0xd96 }, { "Sinh_ka", 0x1000d9a, 0xd9a },
    { "Sinh_kha", 0x1000d9b, 0xd9b }, { "Sinh_ga", 0x1000d9c, 0xd9c }, { "Sinh_gha", 0x1000d9d, 0xd9d }, { "Sinh_ng2", 0x1000d9e, 0xd9e },
    { "Sinh_nga", 0x1000d9f, 0xd9f }, { "Sinh_ca", 0x1000da0, 0xda0 }, { "Sinh_cha", 0x1000da1, 0xda1 }, { "Sinh_ja", 0x1000da2, 0xda2 },
    { "Sinh_jha", 0x1000da3, 0xda3 }, { "Sinh_nya", 0x1000da4, 0xda4 }, { "Sinh_jnya", 0x1000da5, 0xda5 }, { "Sinh_nja", 0x1000da6, 0xda6 },
    { "Sinh_tta", 0x1000da7, 0xda7 }, { "Sinh_ttha", 0x1000da8, 0xda8 }, { "Sinh_dda", 0x1000da9, 0xda9 }, { "Sinh_ddha", 0x1000daa, 0xdaa },
    { "Sinh_nna", 0x1000dab, 0xdab }, { "Sinh_ndda", 0x1000dac, 0xdac }, { "Sinh_tha", 0x1000dad, 0xdad }, { "Sinh_thha", 0x1000dae, 0xdae },
    { "Sinh_dha", 0x1000daf, 0xdaf }, { "Sinh_dhha", 0x1000db0, 0xdb0 }, { "Sinh_na", 0x1000db1, 0xdb1 }, { "Sinh_ndha", 0x1000db3, 0xdb3 },
    { "Sinh_pa", 0x1000db4, 0xdb4 }, { "Sinh_pha", 0x1000db5, 0xdb5 }, { "Sinh_ba", 0x1000db6, 0xdb6 }, { "Sinh_bha", 0x1000db7, 0xdb7 },
    { "Sinh_ma", 0x1000db8, 0xdb8 }, { "Sinh_mba", 0x1000db9, 0xdb9 }, { "Sinh_ya", 0x1000dba, 0xdba }, { "Sinh_ra", 0x1000dbb, 0xdbb },
    { "Sinh_la", 0x1000dbd, 0xdbd }, { "Sinh_va", 0x1000dc0, 0xdc0 }, { "Sinh_sha", 0x1000dc1, 0xdc1 }, { "Sinh_ssha", 0x1000dc2, 0xdc2 },
    { "Sinh_sa", 0x1000dc3, 0xdc3 }, { "Sinh_ha", 0x1000dc4, 0xdc4 }, { "Sinh_lla", 0x1000dc5, 0xdc5 }, { "Sinh_fa", 0x1000dc6, 0xdc6 },
    { "Sinh_al", 0x1000dca, 0xdca }, { "Sinh_aa2", 0x1000dcf, 0xdcf }, { "Sinh_ae2", 0x1000dd0, 0xdd0 }, { "Sinh_aee2", 0x1000dd1, 0xdd1 },
    { "Sinh_i2", 0x1000dd2, 0xdd2 }, { "Sinh_ii2", 0x1000dd3, 0xdd3 }, { "Sinh_u2", 0x1000dd4, 0xdd4 }, { "Sinh_uu2", 0x1000dd6, 0xdd6 },
    { "Sinh_ru2", 0x1000dd8, 0xdd8 }, { "Sinh_e2", 0x1000dd9, 0xdd9 }, { "Sinh_ee2", 0x1000dda, 0xdda }, { "Sinh_ai2", 0x1000ddb, 0xddb },
    { "Sinh_o2", 0x1000ddc, 0xddc }, { "Sinh_oo2", 0x1000ddd, 0xddd }, { "Sinh_au2", 0x1000dde, 0xdde }, { "Sinh_lu2", 0x1000ddf, 0xddf },
    { "Sinh_ruu2", 0x1000df2, 0xdf2 }, { "Sinh_luu2", 0x1000df3, 0xdf3 }, { "Sinh_kunddaliya", 0x1000df4, 0xdf4 },
};
enum { XKB__NAMED_SYMBOL_COUNT = sizeof xkb__named_symbols / sizeof *xkb__named_symbols };

typedef struct {
    u32 first;
    u32 last;
    u32 step;
    i32 distance;
} xkb__Upper_Range;

static const xkb__Upper_Range xkb__upper_ranges[] = {
    { 0xb5, 0xb5, 1, 743 }, { 0xdf, 0xdf, 1, 7615 }, { 0xe0, 0xf6, 1, -32 }, { 0xf8, 0xfe, 1, -32 }, { 0xff, 0xff, 1, 121 }, { 0x101, 0x12f, 2, -1 },
    { 0x131, 0x131, 1, -232 }, { 0x133, 0x137, 2, -1 }, { 0x13a, 0x148, 2, -1 }, { 0x14b, 0x177, 2, -1 }, { 0x17a, 0x17e, 2, -1 },
    { 0x17f, 0x17f, 1, -300 }, { 0x180, 0x180, 1, 195 }, { 0x183, 0x185, 2, -1 }, { 0x188, 0x188, 1, -1 }, { 0x18c, 0x18c, 1, -1 },
    { 0x192, 0x192, 1, -1 }, { 0x195, 0x195, 1, 97 }, { 0x199, 0x199, 1, -1 }, { 0x19a, 0x19a, 1, 163 }, { 0x19b, 0x19b, 1, 42561 },
    { 0x19e, 0x19e, 1, 130 }, { 0x1a1, 0x1a5, 2, -1 }, { 0x1a8, 0x1a8, 1, -1 }, { 0x1ad, 0x1ad, 1, -1 }, { 0x1b0, 0x1b0, 1, -1 },
    { 0x1b4, 0x1b6, 2, -1 }, { 0x1b9, 0x1b9, 1, -1 }, { 0x1bd, 0x1bd, 1, -1 }, { 0x1bf, 0x1bf, 1, 56 }, { 0x1c5, 0x1c5, 1, -1 },
    { 0x1c6, 0x1c6, 1, -2 }, { 0x1c8, 0x1c8, 1, -1 }, { 0x1c9, 0x1c9, 1, -2 }, { 0x1cb, 0x1cb, 1, -1 }, { 0x1cc, 0x1cc, 1, -2 },
    { 0x1ce, 0x1dc, 2, -1 }, { 0x1dd, 0x1dd, 1, -79 }, { 0x1df, 0x1ef, 2, -1 }, { 0x1f2, 0x1f2, 1, -1 }, { 0x1f3, 0x1f3, 1, -2 },
    { 0x1f5, 0x1f5, 1, -1 }, { 0x1f9, 0x21f, 2, -1 }, { 0x223, 0x233, 2, -1 }, { 0x23c, 0x23c, 1, -1 }, { 0x23f, 0x240, 1, 10815 },
    { 0x242, 0x242, 1, -1 }, { 0x247, 0x24f, 2, -1 }, { 0x250, 0x250, 1, 10783 }, { 0x251, 0x251, 1, 10780 }, { 0x252, 0x252, 1, 10782 },
    { 0x253, 0x253, 1, -210 }, { 0x254, 0x254, 1, -206 }, { 0x256, 0x257, 1, -205 }, { 0x259, 0x259, 1, -202 }, { 0x25b, 0x25b, 1, -203 },
    { 0x25c, 0x25c, 1, 42319 }, { 0x260, 0x260, 1, -205 }, { 0x261, 0x261, 1, 42315 }, { 0x263, 0x263, 1, -207 }, { 0x264, 0x264, 1, 42343 },
    { 0x265, 0x265, 1, 42280 }, { 0x266, 0x266, 1, 42308 }, { 0x268, 0x268, 1, -209 }, { 0x269, 0x269, 1, -211 }, { 0x26a, 0x26a, 1, 42308 },
    { 0x26b, 0x26b, 1, 10743 }, { 0x26c, 0x26c, 1, 42305 }, { 0x26f, 0x26f, 1, -211 }, { 0x271, 0x271, 1, 10749 }, { 0x272, 0x272, 1, -213 },
    { 0x275, 0x275, 1, -214 }, { 0x27d, 0x27d, 1, 10727 }, { 0x280, 0x280, 1, -218 }, { 0x282, 0x282, 1, 42307 }, { 0x283, 0x283, 1, -218 },
    { 0x287, 0x287, 1, 42282 }, { 0x288, 0x288, 1, -218 }, { 0x289, 0x289, 1, -69 }, { 0x28a, 0x28b, 1, -217 }, { 0x28c, 0x28c, 1, -71 },
    { 0x292, 0x292, 1, -219 }, { 0x29d, 0x29d, 1, 42261 }, { 0x29e, 0x29e, 1, 42258 }, { 0x345, 0x345, 1, 84 }, { 0x371, 0x373, 2, -1 },
    { 0x377, 0x377, 1, -1 }, { 0x37b, 0x37d, 1, 130 }, { 0x3ac, 0x3ac, 1, -38 }, { 0x3ad, 0x3af, 1, -37 }, { 0x3b1, 0x3c1, 1, -32 },
    { 0x3c2, 0x3c2, 1, -31 }, { 0x3c3, 0x3cb, 1, -32 }, { 0x3cc, 0x3cc, 1, -64 }, { 0x3cd, 0x3ce, 1, -63 }, { 0x3d0, 0x3d0, 1, -62 },
    { 0x3d1, 0x3d1, 1, -57 }, { 0x3d5, 0x3d5, 1, -47 }, { 0x3d6, 0x3d6, 1, -54 }, { 0x3d7, 0x3d7, 1, -8 }, { 0x3d9, 0x3ef, 2, -1 },
    { 0x3f0, 0x3f0, 1, -86 }, { 0x3f1, 0x3f1, 1, -80 }, { 0x3f2, 0x3f2, 1, 7 }, { 0x3f3, 0x3f3, 1, -116 }, { 0x3f5, 0x3f5, 1, -96 },
    { 0x3f8, 0x3f8, 1, -1 }, { 0x3fb, 0x3fb, 1, -1 }, { 0x430, 0x44f, 1, -32 }, { 0x450, 0x45f, 1, -80 }, { 0x461, 0x481, 2, -1 },
    { 0x48b, 0x4bf, 2, -1 }, { 0x4c2, 0x4ce, 2, -1 }, { 0x4cf, 0x4cf, 1, -15 }, { 0x4d1, 0x52f, 2, -1 }, { 0x561, 0x586, 1, -48 },
    { 0x10d0, 0x10fa, 1, 3008 }, { 0x10fd, 0x10ff, 1, 3008 }, { 0x13f8, 0x13fd, 1, -8 }, { 0x1c80, 0x1c80, 1, -6254 }, { 0x1c81, 0x1c81, 1, -6253 },
    { 0x1c82, 0x1c82, 1, -6244 }, { 0x1c83, 0x1c84, 1, -6242 }, { 0x1c85, 0x1c85, 1, -6243 }, { 0x1c86, 0x1c86, 1, -6236 },
    { 0x1c87, 0x1c87, 1, -6181 }, { 0x1c88, 0x1c88, 1, 35266 }, { 0x1c8a, 0x1c8a, 1, -1 }, { 0x1d79, 0x1d79, 1, 35332 }, { 0x1d7d, 0x1d7d, 1, 3814 },
    { 0x1d8e, 0x1d8e, 1, 35384 }, { 0x1e01, 0x1e95, 2, -1 }, { 0x1e9b, 0x1e9b, 1, -59 }, { 0x1ea1, 0x1eff, 2, -1 }, { 0x1f00, 0x1f07, 1, 8 },
    { 0x1f10, 0x1f15, 1, 8 }, { 0x1f20, 0x1f27, 1, 8 }, { 0x1f30, 0x1f37, 1, 8 }, { 0x1f40, 0x1f45, 1, 8 }, { 0x1f51, 0x1f57, 2, 8 },
    { 0x1f60, 0x1f67, 1, 8 }, { 0x1f70, 0x1f71, 1, 74 }, { 0x1f72, 0x1f75, 1, 86 }, { 0x1f76, 0x1f77, 1, 100 }, { 0x1f78, 0x1f79, 1, 128 },
    { 0x1f7a, 0x1f7b, 1, 112 }, { 0x1f7c, 0x1f7d, 1, 126 }, { 0x1fb0, 0x1fb1, 1, 8 }, { 0x1fbe, 0x1fbe, 1, -7205 }, { 0x1fd0, 0x1fd1, 1, 8 },
    { 0x1fe0, 0x1fe1, 1, 8 }, { 0x1fe5, 0x1fe5, 1, 7 }, { 0x214e, 0x214e, 1, -28 }, { 0x2170, 0x217f, 1, -16 }, { 0x2184, 0x2184, 1, -1 },
    { 0x24d0, 0x24e9, 1, -26 }, { 0x2c30, 0x2c5f, 1, -48 }, { 0x2c61, 0x2c61, 1, -1 }, { 0x2c65, 0x2c65, 1, -10795 }, { 0x2c66, 0x2c66, 1, -10792 },
    { 0x2c68, 0x2c6c, 2, -1 }, { 0x2c73, 0x2c73, 1, -1 }, { 0x2c76, 0x2c76, 1, -1 }, { 0x2c81, 0x2ce3, 2, -1 }, { 0x2cec, 0x2cee, 2, -1 },
    { 0x2cf3, 0x2cf3, 1, -1 }, { 0x2d00, 0x2d25, 1, -7264 }, { 0x2d27, 0x2d27, 1, -7264 }, { 0x2d2d, 0x2d2d, 1, -7264 }, { 0xa641, 0xa66d, 2, -1 },
    { 0xa681, 0xa69b, 2, -1 }, { 0xa723, 0xa72f, 2, -1 }, { 0xa733, 0xa76f, 2, -1 }, { 0xa77a, 0xa77c, 2, -1 }, { 0xa77f, 0xa787, 2, -1 },
    { 0xa78c, 0xa78c, 1, -1 }, { 0xa791, 0xa793, 2, -1 }, { 0xa794, 0xa794, 1, 48 }, { 0xa797, 0xa7a9, 2, -1 }, { 0xa7b5, 0xa7c3, 2, -1 },
    { 0xa7c8, 0xa7ca, 2, -1 }, { 0xa7cd, 0xa7cd, 1, -1 }, { 0xa7d1, 0xa7d1, 1, -1 }, { 0xa7d7, 0xa7db, 2, -1 }, { 0xa7f6, 0xa7f6, 1, -1 },
    { 0xab53, 0xab53, 1, -928 }, { 0xab70, 0xabbf, 1, -38864 }, { 0xff41, 0xff5a, 1, -32 }, { 0x10428, 0x1044f, 1, -40 },
    { 0x104d8, 0x104fb, 1, -40 }, { 0x10597, 0x105a1, 1, -39 }, { 0x105a3, 0x105b1, 1, -39 }, { 0x105b3, 0x105b9, 1, -39 },
    { 0x105bb, 0x105bc, 1, -39 }, { 0x10cc0, 0x10cf2, 1, -64 }, { 0x10d70, 0x10d85, 1, -32 }, { 0x118c0, 0x118df, 1, -32 },
    { 0x16e60, 0x16e7f, 1, -32 }, { 0x1e922, 0x1e943, 1, -34 },
};

typedef enum {
    xkb__Token_Kind_END,
    xkb__Token_Kind_KEY_NAME,
    xkb__Token_Kind_NUMBER,
    xkb__Token_Kind_PUNCTUATION,
    xkb__Token_Kind_TEXT,
    xkb__Token_Kind_WORD,
} xkb__Token_Kind;

typedef struct {
    xkb__Token_Kind kind;
    const char *start;
    u32 size;
    u32 number;
} xkb__Token;

typedef struct {
    const char *next;
    const char *end;
    u64 text_size;
    xkb__Token token;
} xkb__Parser;

enum { XKB__MAX_VIRTUAL_MODIFIERS = 24, XKB__REAL_MODIFIER_COUNT = 8 };
typedef struct {
    char names[XKB__MAX_VIRTUAL_MODIFIERS][XKB_KEYMAP_NAME_CAPACITY];
    xkb_Modifiers masks[XKB__MAX_VIRTUAL_MODIFIERS];
    u32 count;
} xkb__Virtual_Modifiers;

static bool xkb__is_word_character(char c) {
    bool is_lower = 'a' <= c && c <= 'z';
    bool is_upper = 'A' <= c && c <= 'Z';
    bool is_letter = is_lower || is_upper || c == '_';
    bool is_digit = '0' <= c && c <= '9';
    return is_letter || is_digit;
}

static void xkb__token_next(xkb__Parser *parser) {
    const char *at = parser->next;
    const char *end = parser->end;

    bool skips = 1;
    for (u64 skip_number = 0; skip_number < parser->text_size && skips && at < end; skip_number += 1) {
        bool is_space = *at == ' ' || *at == '\t' || *at == '\n' || *at == '\r';
        bool starts_with_slashes = *at == '/' && at + 1 < end && at[1] == '/';
        bool is_comment = *at == '#' || starts_with_slashes;
        if (is_space) at += 1;
        else if (is_comment) while (at < end && *at != '\n') at += 1;
        else skips = 0;
    }

    xkb__Token token = { .start = at };
    if (at < end) {
        char first = *at;
        bool is_quoted = first == '"' || first == '<';
        if (is_quoted) {
            at += 1;
            token.kind = first == '<' ? xkb__Token_Kind_KEY_NAME : xkb__Token_Kind_TEXT;
            token.start = at;
            char last = first == '<' ? '>' : '"';
            while (at < end && *at != last) at += 1;
            token.size = (u32)(at - token.start);
            if (at < end) at += 1;
        } else if ('0' <= first && first <= '9') {
            token.kind = xkb__Token_Kind_NUMBER;
            bool is_hexadecimal = first == '0' && at + 1 < end && at[1] == 'x';
            if (is_hexadecimal) at += 2;
            u32 base = is_hexadecimal ? 16 : 10;
            while (at < end && xkb__is_word_character(*at)) {
                u32 digit = '0' <= *at && *at <= '9' ? (u32)(*at - '0') : ((u32)*at | 0x20) - 'a' + 10;
                token.number = token.number * base + digit;
                at += 1;
            }
            token.size = (u32)(at - token.start);
        } else if (xkb__is_word_character(first)) {
            token.kind = xkb__Token_Kind_WORD;
            while (at < end && xkb__is_word_character(*at)) at += 1;
            token.size = (u32)(at - token.start);
        } else {
            token.kind = xkb__Token_Kind_PUNCTUATION;
            token.size = 1;
            at += 1;
        }
    }

    parser->token = token;
    parser->next = at;
}

static bool xkb__text_equals(const char *text, u32 size, const char *cstring) {
    u32 equal_count = 0;
    while (equal_count < size && cstring[equal_count] != 0 && text[equal_count] == cstring[equal_count]) equal_count += 1;
    return equal_count == size && cstring[equal_count] == 0;
}

static bool xkb__token_is(const xkb__Parser *parser, const char *cstring) {
    bool may_match = parser->token.kind == xkb__Token_Kind_WORD || parser->token.kind == xkb__Token_Kind_PUNCTUATION;
    return may_match && xkb__text_equals(parser->token.start, parser->token.size, cstring);
}

static void xkb__name_copy(char *name, xkb__Token token) {
    u32 size = token.size < XKB_KEYMAP_NAME_CAPACITY ? token.size : XKB_KEYMAP_NAME_CAPACITY - 1;
    for (u32 i = 0; i < size; i += 1) name[i] = token.start[i];
    name[size] = 0;
}

static void xkb__skip_to(xkb__Parser *parser, const char *cstring) {
    u64 token_count_max = parser->text_size;
    for (u64 token_number = 0; token_number < token_count_max && parser->token.kind != xkb__Token_Kind_END && !xkb__token_is(parser, cstring); token_number += 1) xkb__token_next(parser);
}

static xkb_Modifiers xkb__modifiers_parse(xkb__Parser *parser, const xkb__Virtual_Modifiers *virtual_modifiers) {
    xkb_Modifiers modifiers = 0;
    bool is_in_list = 1;
    u64 token_count_max = parser->text_size;
    for (u64 token_number = 0; token_number < token_count_max && is_in_list; token_number += 1) {
        for (u32 i = 0; i < XKB__REAL_MODIFIER_COUNT; i += 1) {
            static const char *const real_names[XKB__REAL_MODIFIER_COUNT] = { "Shift", "Lock", "Control", "Mod1", "Mod2", "Mod3", "Mod4", "Mod5" };
            if (xkb__token_is(parser, real_names[i])) modifiers |= (xkb_Modifiers)(1u << i);
        }
        for (u32 i = 0; i < virtual_modifiers->count; i += 1) if (xkb__token_is(parser, virtual_modifiers->names[i])) modifiers |= (xkb_Modifiers)(1u << (XKB__REAL_MODIFIER_COUNT + i));
        is_in_list = parser->token.kind == xkb__Token_Kind_WORD || xkb__token_is(parser, "+");
        if (is_in_list) xkb__token_next(parser);
    }
    return modifiers;
}

static u32 xkb__symbol_from_token(xkb__Token token) {
    u32 symbol = 0;
    if (token.kind == xkb__Token_Kind_NUMBER) {
        symbol = token.size == 1 ? '0' + token.number : token.number;
    } else if (token.kind == xkb__Token_Kind_WORD) {
        for (u32 i = 0; symbol == 0 && i < XKB__NAMED_SYMBOL_COUNT; i += 1) {
            if (xkb__text_equals(token.start, token.size, xkb__named_symbols[i].name)) symbol = xkb__named_symbols[i].symbol;
        }

        enum { UNICODE_DIGIT_COUNT_MIN = 4 };
        bool may_be_unicode = symbol == 0 && token.start[0] == 'U' && token.size > UNICODE_DIGIT_COUNT_MIN;
        u32 codepoint = 0;
        for (u32 i = 1; may_be_unicode && i < token.size; i += 1) {
            char c = token.start[i];
            bool is_digit = '0' <= c && c <= '9';
            bool is_letter = 'A' <= c && c <= 'F';
            may_be_unicode = is_digit || is_letter;
            codepoint = codepoint * 16 + (u32)(is_digit ? c - '0' : c - 'A' + 10);
        }
        if (may_be_unicode) symbol = 0x01000000 + codepoint;
    }
    return symbol;
}

static u32 xkb__type_index(const xkb_Keymap *keymap, const char *name, u32 name_size) {
    u32 found = 0;
    for (u32 i = 0; found == 0 && i < keymap->type_count; i += 1) if (xkb__text_equals(name, name_size, keymap->types[i].name)) found = i + 1;
    return found == 0 ? 0 : found - 1;
}

static u32 xkb_codepoint_from_symbol(u32 symbol) {
    u32 codepoint = 0;
    bool is_ascii = 0x20 <= symbol && symbol <= 0x7e;
    bool is_latin_1_upper_half = 0xa0 <= symbol && symbol <= 0xff;
    bool is_latin_1 = is_ascii || is_latin_1_upper_half;
    bool is_unicode = 0x01000000 <= symbol && symbol <= 0x0110ffff;
    if (is_latin_1) codepoint = symbol;
    else if (is_unicode) codepoint = symbol - 0x01000000;
    else if (symbol != 0) {
        for (u32 i = 0; codepoint == 0 && i < XKB__NAMED_SYMBOL_COUNT; i += 1) if (xkb__named_symbols[i].symbol == symbol) codepoint = xkb__named_symbols[i].codepoint;
    }
    return codepoint;
}

static u32 xkb__symbol_upper(u32 symbol) {
    u32 codepoint = xkb_codepoint_from_symbol(symbol);
    u32 upper = codepoint;
    if ('a' <= codepoint && codepoint <= 'z') upper = codepoint - 'a' + 'A';
    for (u32 i = 0; upper == codepoint && i < sizeof xkb__upper_ranges / sizeof *xkb__upper_ranges; i += 1) {
        const xkb__Upper_Range *range = &xkb__upper_ranges[i];
        bool is_in_range = range->first <= codepoint && codepoint <= range->last && (codepoint - range->first) % range->step == 0;
        if (is_in_range) upper = (u32)((i32)codepoint + range->distance);
    }

    u32 upper_symbol = symbol;
    if (upper != codepoint) {
        bool is_latin_1 = upper <= 0xff;
        upper_symbol = is_latin_1 ? upper : 0;
        for (u32 i = 0; upper_symbol == 0 && i < XKB__NAMED_SYMBOL_COUNT; i += 1) if (xkb__named_symbols[i].codepoint == upper) upper_symbol = xkb__named_symbols[i].symbol;
        if (upper_symbol == 0) upper_symbol = 0x01000000 + upper;
    }
    return upper_symbol;
}

static bool xkb__is_lower_and_upper(u32 lower, u32 upper) {
    enum { GREEK_CAPITAL_THETA_SYMBOL = 0x3f4 };
    u32 codepoint = xkb_codepoint_from_symbol(upper);
    bool is_ascii_upper = 'A' <= codepoint && codepoint <= 'Z';
    bool second_is_upper = is_ascii_upper || codepoint == GREEK_CAPITAL_THETA_SYMBOL;
    for (u32 i = 0; !second_is_upper && i < sizeof xkb__upper_ranges / sizeof *xkb__upper_ranges; i += 1) {
        const xkb__Upper_Range *range = &xkb__upper_ranges[i];
        u32 source = (u32)((i32)codepoint - range->distance);
        second_is_upper = range->first <= source && source <= range->last && (source - range->first) % range->step == 0;
    }
    bool first_is_lower = xkb__symbol_upper(lower) != lower;
    return first_is_lower && second_is_upper;
}

static u32 xkb_keymap_symbol(const xkb_Keymap *keymap, u32 keycode, xkb_Modifiers modifiers, u32 group) {
    u32 symbol = 0;
    u32 group_count = keycode < XKB_KEYMAP_MAX_KEYCODES ? keymap->group_counts[keycode] : 0;
    if (group_count > 0) {
        u32 group_used = group % group_count;
        const xkb_Type *type = &keymap->types[keymap->type_indices[keycode][group_used]];
        xkb_Modifiers type_modifiers = modifiers & type->modifiers;
        u32 level = 0;
        bool preserves_lock = !(type->modifiers & xkb_Modifier_LOCK);
        for (u32 i = 0; i < type->entry_count; i += 1) if (type->entry_modifiers[i] == type_modifiers) {
            level = type->entry_levels[i];
            preserves_lock = preserves_lock || type->entry_preserves_lock[i];
        }
        symbol = keymap->symbols[keycode][group_used][level];

        bool lock_is_unused = (modifiers & xkb_Modifier_LOCK) && preserves_lock;
        if (lock_is_unused) symbol = xkb__symbol_upper(symbol);
    }
    return symbol;
}

typedef struct { void *iov_base; size_t iov_len; } Linux_iovec;
typedef struct {
    void *msg_name;
    u32 msg_namelen;
    Linux_iovec *msg_iov;
    size_t msg_iovlen;
    void *msg_control;
    size_t msg_controllen;
    int msg_flags;
} Linux_msghdr;
_Static_assert(sizeof(Linux_msghdr) == 56, "must match libc");
typedef struct { size_t cmsg_len; int cmsg_level; int cmsg_type; } Linux_cmsghdr;
enum { LINUX_SOCKET_PATH_CAPACITY = 108 };
typedef struct { u16 sun_family; char sun_path[LINUX_SOCKET_PATH_CAPACITY]; } Linux_sockaddr_un;
typedef struct { int fd; short events; short revents; } Linux_pollfd;
enum { POLLIN = 0x001, POLLOUT = 0x004, POLLERR = 0x008, POLLHUP = 0x010 };
enum { O_RDWR = 02, O_NONBLOCK = 04000, O_CLOEXEC = 02000000 };
META(called_by_os)
typedef void (*Linux_Signal_Handler)(int signal_number);
typedef void (*Linux_Procedure)(void);

int     connect(int socket_file, const void *address, u32 address_size);
Linux_Procedure dlsym(void *library, const char *name);
void   *dlopen(const char *path, int flags);
int     eventfd(unsigned initial_value, int flags);
char   *getenv(const char *name);
int     ioctl(int file, unsigned long request, ...);
int     open(const char *path, int flags, ...);
int     pipe2(int files[2], int flags);
int     ppoll(Linux_pollfd *files, unsigned long file_count, const struct timespec *timeout, const void *signal_mask);
ssize_t recv(int socket_file, void *bytes, size_t byte_count, int flags);
ssize_t recvmsg(int socket_file, Linux_msghdr *message, int flags);
ssize_t send(int socket_file, const void *bytes, size_t byte_count, int flags);
ssize_t sendmsg(int socket_file, const Linux_msghdr *message, int flags);
Linux_Signal_Handler signal(int signal_number, Linux_Signal_Handler handler);
int     socket(int domain, int type, int protocol);

// https://registry.khronos.org/EGL/api/EGL/egl.h
// https://registry.khronos.org/EGL/api/EGL/eglext.h
#define EGL_NONE                         0x3038
#define EGL_EXTENSIONS                   0x3055
#define EGL_OPENGL_ES_API                0x30A0
#define EGL_CONTEXT_MAJOR_VERSION        0x3098
#define EGL_CONTEXT_MINOR_VERSION        0x30FB
#define EGL_CONTEXT_OPENGL_DEBUG         0x31B0
#define EGL_GL_TEXTURE_2D_KHR            0x30B1
#define EGL_PLATFORM_DEVICE_EXT          0x313F
#define EGL_SYNC_NATIVE_FENCE_ANDROID    0x3144
#define EGL_DRM_DEVICE_FILE_EXT          0x3233
#define EGL_DRM_RENDER_NODE_FILE_EXT     0x3377

// X(result, name, parameters)
#define LINUX_EGL_FUNCTIONS \
    X(unsigned, eglBindAPI, (unsigned api)) \
    X(void *, eglCreateContext, (void *display, void *config, void *share_context, const i32 *attributes)) \
    X(void *, eglCreateImageKHR, (void *display, void *context, unsigned target, void *buffer, const i32 *attributes)) \
    X(void *, eglCreateSyncKHR, (void *display, unsigned type, const i32 *attributes)) \
    X(unsigned, eglDestroyImageKHR, (void *display, void *image)) \
    X(unsigned, eglDestroySyncKHR, (void *display, void *sync)) \
    X(i32, eglDupNativeFenceFDANDROID, (void *display, void *sync)) \
    X(unsigned, eglExportDMABUFImageMESA, (void *display, void *image, int *files, i32 *strides, i32 *offsets)) \
    X(unsigned, eglExportDMABUFImageQueryMESA, (void *display, void *image, int *fourcc, int *plane_count, u64 *modifiers)) \
    X(void *, eglGetPlatformDisplayEXT, (unsigned platform, void *native_display, const i32 *attributes)) \
    X(unsigned, eglInitialize, (void *display, i32 *major, i32 *minor)) \
    X(unsigned, eglMakeCurrent, (void *display, void *draw_surface, void *read_surface, void *context)) \
    X(const char *, eglQueryDeviceStringEXT, (void *device, i32 name)) \
    X(unsigned, eglQueryDevicesEXT, (i32 device_capacity, void **devices, i32 *device_count)) \

// X(result, name, parameters)
#define LINUX_GL_FUNCTIONS \
    X(void, glFinish, (void)) \
    X(void, glFlush, (void)) \

#define X(result, name, parameters) typedef result (*Linux_##name) parameters; static Linux_##name name;
LINUX_EGL_FUNCTIONS
LINUX_GL_FUNCTIONS
#undef X

// https://gitlab.freedesktop.org/mesa/libdrm/-/blob/main/include/drm/drm.h
typedef struct { u32 handle; u32 flags; } drm_syncobj_create;
typedef struct { u32 handle; u32 flags; i32 fd; u32 pad; u64 point; } drm_syncobj_handle;
typedef struct { u64 handles; u64 points; i64 timeout_nsec; u32 count_handles; u32 flags; u32 first_signaled; u32 pad; u64 deadline_nsec; } drm_syncobj_timeline_wait;
typedef struct { u32 src_handle; u32 dst_handle; u64 src_point; u64 dst_point; u32 flags; u32 pad; } drm_syncobj_transfer;
#define LINUX__DRM_IOWR(number, T) (0xc0006400ul | (unsigned long)(number) | ((unsigned long)sizeof(T) << 16))
#define DRM_IOCTL_SYNCOBJ_CREATE        LINUX__DRM_IOWR(0xBF, drm_syncobj_create)
#define DRM_IOCTL_SYNCOBJ_HANDLE_TO_FD  LINUX__DRM_IOWR(0xC1, drm_syncobj_handle)
#define DRM_IOCTL_SYNCOBJ_FD_TO_HANDLE  LINUX__DRM_IOWR(0xC2, drm_syncobj_handle)
#define DRM_IOCTL_SYNCOBJ_TIMELINE_WAIT LINUX__DRM_IOWR(0xCA, drm_syncobj_timeline_wait)
#define DRM_IOCTL_SYNCOBJ_TRANSFER      LINUX__DRM_IOWR(0xCC, drm_syncobj_transfer)

// https://git.kernel.org/pub/scm/linux/kernel/git/torvalds/linux.git/tree/include/uapi/linux/videodev2.h
typedef struct { u8 driver[16]; u8 card[32]; u8 bus_info[32]; u32 version; u32 capabilities; u32 device_caps; u32 reserved[3]; } v4l2_capability;
typedef struct { u32 numerator; u32 denominator; } v4l2_fract;
typedef struct { u32 index; u32 type; u32 flags; u8 description[32]; u32 pixelformat; u32 mbus_code; u32 reserved[3]; } v4l2_fmtdesc;
typedef struct { u32 min_width; u32 max_width; u32 step_width; u32 min_height; u32 max_height; u32 step_height; } v4l2_frmsize_stepwise;
typedef struct { u32 index; u32 pixel_format; u32 type; union { struct { u32 width; u32 height; } discrete; v4l2_frmsize_stepwise stepwise; } size; u32 reserved[2]; } v4l2_frmsizeenum;
typedef struct { u32 index; u32 pixel_format; u32 width; u32 height; u32 type; union { v4l2_fract discrete; struct { v4l2_fract min; v4l2_fract max; v4l2_fract step; } stepwise; } interval; u32 reserved[2]; } v4l2_frmivalenum;
typedef struct { u32 width; u32 height; u32 pixelformat; u32 field; u32 bytesperline; u32 sizeimage; u32 colorspace; u32 priv; u32 flags; u32 ycbcr_enc; u32 quantization; u32 xfer_func; } v4l2_pix_format;
typedef struct { u32 type; union { v4l2_pix_format pix; u64 raw_data[25]; } fmt; } v4l2_format;
typedef struct { u32 count; u32 type; u32 memory; u32 capabilities; u32 flags; } v4l2_requestbuffers;
typedef struct { u32 index; u32 type; u32 bytesused; u32 flags; u32 field; i64 timestamp[2]; u32 timecode[4]; u32 sequence; u32 memory; union { u32 offset; u64 userptr; } m; u32 length; u32 reserved2; i32 request_fd; } v4l2_buffer;
typedef struct { u32 capability; u32 capturemode; v4l2_fract timeperframe; u32 extendedmode; u32 readbuffers; u32 reserved[4]; } v4l2_captureparm;
typedef struct { u32 type; union { v4l2_captureparm capture; u32 raw_data[50]; } parm; } v4l2_streamparm;
#define LINUX__V4L2_IOR(number, T)  (0x80005600ul | (unsigned long)(number) | ((unsigned long)sizeof(T) << 16))
#define LINUX__V4L2_IOW(number, T)  (0x40005600ul | (unsigned long)(number) | ((unsigned long)sizeof(T) << 16))
#define LINUX__V4L2_IOWR(number, T) (0xc0005600ul | (unsigned long)(number) | ((unsigned long)sizeof(T) << 16))
#define VIDIOC_QUERYCAP            LINUX__V4L2_IOR(0, v4l2_capability)
#define VIDIOC_ENUM_FMT            LINUX__V4L2_IOWR(2, v4l2_fmtdesc)
#define VIDIOC_S_FMT               LINUX__V4L2_IOWR(5, v4l2_format)
#define VIDIOC_REQBUFS             LINUX__V4L2_IOWR(8, v4l2_requestbuffers)
#define VIDIOC_QUERYBUF            LINUX__V4L2_IOWR(9, v4l2_buffer)
#define VIDIOC_QBUF                LINUX__V4L2_IOWR(15, v4l2_buffer)
#define VIDIOC_DQBUF               LINUX__V4L2_IOWR(17, v4l2_buffer)
#define VIDIOC_STREAMON            LINUX__V4L2_IOW(18, int)
#define VIDIOC_STREAMOFF           LINUX__V4L2_IOW(19, int)
#define VIDIOC_S_PARM              LINUX__V4L2_IOWR(22, v4l2_streamparm)
#define VIDIOC_ENUM_FRAMESIZES     LINUX__V4L2_IOWR(74, v4l2_frmsizeenum)
#define VIDIOC_ENUM_FRAMEINTERVALS LINUX__V4L2_IOWR(75, v4l2_frmivalenum)
_Static_assert(sizeof(v4l2_capability) == 104 && sizeof(v4l2_fmtdesc) == 64 && sizeof(v4l2_frmsizeenum) == 44 && sizeof(v4l2_frmivalenum) == 52, "must match the kernel");
_Static_assert(sizeof(v4l2_format) == 208 && sizeof(v4l2_requestbuffers) == 20 && sizeof(v4l2_buffer) == 88 && sizeof(v4l2_streamparm) == 204, "must match the kernel");

// https://gitlab.freedesktop.org/wayland/wayland/-/blob/main/protocol/wayland.xml
// https://gitlab.freedesktop.org/wayland/wayland-protocols
enum {
    WL_DISPLAY_SYNC = 0, WL_DISPLAY_GET_REGISTRY = 1,
    WL_DISPLAY_EVENT_ERROR = 0, WL_DISPLAY_EVENT_DELETE_ID = 1,
    WL_REGISTRY_BIND = 0,
    WL_REGISTRY_EVENT_GLOBAL = 0,
    WL_COMPOSITOR_CREATE_SURFACE = 0, WL_COMPOSITOR_CREATE_REGION = 1,
    WL_REGION_DESTROY = 0, WL_REGION_ADD = 1,
    WL_SUBCOMPOSITOR_GET_SUBSURFACE = 1,
    WL_SUBSURFACE_SET_POSITION = 1, WL_SUBSURFACE_PLACE_BELOW = 3,
    WL_SURFACE_ATTACH = 1, WL_SURFACE_FRAME = 3, WL_SURFACE_SET_OPAQUE_REGION = 4, WL_SURFACE_SET_INPUT_REGION = 5, WL_SURFACE_COMMIT = 6, WL_SURFACE_SET_BUFFER_TRANSFORM = 7, WL_SURFACE_SET_BUFFER_SCALE = 8, WL_SURFACE_DAMAGE_BUFFER = 9,
    WL_SURFACE_EVENT_PREFERRED_BUFFER_SCALE = 2,
    WL_OUTPUT_TRANSFORM_FLIPPED_180 = 6,
    WL_BUFFER_DESTROY = 0,
    WL_SEAT_GET_POINTER = 0, WL_SEAT_GET_KEYBOARD = 1,
    WL_SEAT_EVENT_CAPABILITIES = 0,
    WL_SEAT_CAPABILITY_POINTER = 1, WL_SEAT_CAPABILITY_KEYBOARD = 2,
    WL_POINTER_SET_CURSOR = 0,
    WL_POINTER_EVENT_ENTER = 0, WL_POINTER_EVENT_LEAVE = 1, WL_POINTER_EVENT_MOTION = 2, WL_POINTER_EVENT_BUTTON = 3, WL_POINTER_EVENT_AXIS = 4, WL_POINTER_EVENT_FRAME = 5, WL_POINTER_EVENT_AXIS_VALUE120 = 9,
    WL_KEYBOARD_EVENT_KEYMAP = 0, WL_KEYBOARD_EVENT_ENTER = 1, WL_KEYBOARD_EVENT_LEAVE = 2, WL_KEYBOARD_EVENT_KEY = 3, WL_KEYBOARD_EVENT_MODIFIERS = 4, WL_KEYBOARD_EVENT_REPEAT_INFO = 5,
    WL_DATA_DEVICE_MANAGER_CREATE_DATA_SOURCE = 0, WL_DATA_DEVICE_MANAGER_GET_DATA_DEVICE = 1,
    WL_DATA_DEVICE_SET_SELECTION = 1,
    WL_DATA_DEVICE_EVENT_DATA_OFFER = 0, WL_DATA_DEVICE_EVENT_SELECTION = 5,
    WL_DATA_SOURCE_OFFER = 0, WL_DATA_SOURCE_DESTROY = 1,
    WL_DATA_SOURCE_EVENT_SEND = 1, WL_DATA_SOURCE_EVENT_CANCELLED = 2,
    WL_DATA_OFFER_RECEIVE = 1, WL_DATA_OFFER_DESTROY = 2,
    WL_DATA_OFFER_EVENT_OFFER = 0,
    XDG_WM_BASE_GET_XDG_SURFACE = 2, XDG_WM_BASE_PONG = 3,
    XDG_WM_BASE_EVENT_PING = 0,
    XDG_SURFACE_GET_TOPLEVEL = 1, XDG_SURFACE_SET_WINDOW_GEOMETRY = 3, XDG_SURFACE_ACK_CONFIGURE = 4,
    XDG_SURFACE_EVENT_CONFIGURE = 0,
    XDG_TOPLEVEL_SET_TITLE = 2, XDG_TOPLEVEL_SET_APP_ID = 3, XDG_TOPLEVEL_SHOW_WINDOW_MENU = 4, XDG_TOPLEVEL_MOVE = 5, XDG_TOPLEVEL_RESIZE = 6, XDG_TOPLEVEL_SET_MIN_SIZE = 8, XDG_TOPLEVEL_SET_MAXIMIZED = 9, XDG_TOPLEVEL_UNSET_MAXIMIZED = 10, XDG_TOPLEVEL_SET_MINIMIZED = 13,
    XDG_TOPLEVEL_EVENT_CONFIGURE = 0, XDG_TOPLEVEL_EVENT_CLOSE = 1, XDG_TOPLEVEL_EVENT_CONFIGURE_BOUNDS = 2,
    XDG_TOPLEVEL_STATE_MAXIMIZED = 1, XDG_TOPLEVEL_STATE_FULLSCREEN = 2, XDG_TOPLEVEL_STATE_ACTIVATED = 4, XDG_TOPLEVEL_STATE_SUSPENDED = 9,
    XDG_TOPLEVEL_RESIZE_EDGE_TOP = 1, XDG_TOPLEVEL_RESIZE_EDGE_BOTTOM = 2, XDG_TOPLEVEL_RESIZE_EDGE_LEFT = 4, XDG_TOPLEVEL_RESIZE_EDGE_RIGHT = 8,
    ZWP_LINUX_DMABUF_V1_CREATE_PARAMS = 1, ZWP_LINUX_DMABUF_V1_GET_DEFAULT_FEEDBACK = 2,
    ZWP_LINUX_BUFFER_PARAMS_V1_DESTROY = 0, ZWP_LINUX_BUFFER_PARAMS_V1_ADD = 1, ZWP_LINUX_BUFFER_PARAMS_V1_CREATE_IMMED = 3,
    ZWP_LINUX_DMABUF_FEEDBACK_V1_EVENT_FORMAT_TABLE = 1, ZWP_LINUX_DMABUF_FEEDBACK_V1_EVENT_MAIN_DEVICE = 2,
    WP_LINUX_DRM_SYNCOBJ_MANAGER_V1_GET_SURFACE = 1, WP_LINUX_DRM_SYNCOBJ_MANAGER_V1_IMPORT_TIMELINE = 2,
    WP_LINUX_DRM_SYNCOBJ_SURFACE_V1_SET_ACQUIRE_POINT = 1, WP_LINUX_DRM_SYNCOBJ_SURFACE_V1_SET_RELEASE_POINT = 2,
    WP_VIEWPORTER_GET_VIEWPORT = 1, WP_VIEWPORT_SET_DESTINATION = 2,
    WP_FRACTIONAL_SCALE_MANAGER_V1_GET_FRACTIONAL_SCALE = 1,
    WP_FRACTIONAL_SCALE_V1_EVENT_PREFERRED_SCALE = 0,
    WP_SINGLE_PIXEL_BUFFER_MANAGER_V1_CREATE_U32_RGBA_BUFFER = 1,
    WP_CURSOR_SHAPE_MANAGER_V1_GET_POINTER = 1, WP_CURSOR_SHAPE_DEVICE_V1_SET_SHAPE = 1,
    WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_DEFAULT = 1, WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_TEXT = 9, WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_EW_RESIZE = 26, WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_NS_RESIZE = 27, WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_NESW_RESIZE = 28, WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_NWSE_RESIZE = 29,
    ZWP_TEXT_INPUT_MANAGER_V3_GET_TEXT_INPUT = 1,
    ZWP_TEXT_INPUT_V3_ENABLE = 1, ZWP_TEXT_INPUT_V3_DISABLE = 2, ZWP_TEXT_INPUT_V3_SET_CURSOR_RECTANGLE = 6, ZWP_TEXT_INPUT_V3_COMMIT = 7,
    ZWP_TEXT_INPUT_V3_EVENT_ENTER = 0, ZWP_TEXT_INPUT_V3_EVENT_LEAVE = 1, ZWP_TEXT_INPUT_V3_EVENT_PREEDIT_STRING = 2, ZWP_TEXT_INPUT_V3_EVENT_COMMIT_STRING = 3, ZWP_TEXT_INPUT_V3_EVENT_DONE = 5,
};

typedef enum {
    Wayland_Object_NONE,
    Wayland_Object_DISPLAY,
    Wayland_Object_REGISTRY,

    Wayland_Object_COMPOSITOR,
    Wayland_Object_CURSOR_SHAPE_MANAGER,
    Wayland_Object_DATA_DEVICE_MANAGER,
    Wayland_Object_DMABUF,
    Wayland_Object_FRACTIONAL_SCALE_MANAGER,
    Wayland_Object_SEAT,
    Wayland_Object_SINGLE_PIXEL_BUFFER_MANAGER,
    Wayland_Object_SUBCOMPOSITOR,
    Wayland_Object_SYNCOBJ_MANAGER,
    Wayland_Object_TEXT_INPUT_MANAGER,
    Wayland_Object_VIEWPORTER,
    Wayland_Object_XDG_WM_BASE,

    Wayland_Object_BUFFER,
    Wayland_Object_CURSOR_SHAPE_DEVICE,
    Wayland_Object_DATA_DEVICE,
    Wayland_Object_DATA_SOURCE,
    Wayland_Object_DMABUF_FEEDBACK,
    Wayland_Object_DMABUF_PARAMS,
    Wayland_Object_FRACTIONAL_SCALE,
    Wayland_Object_FRAME_CALLBACK,
    Wayland_Object_KEYBOARD,
    Wayland_Object_POINTER,
    Wayland_Object_REGION,
    Wayland_Object_RESIZE_BORDER_BUFFER,
    Wayland_Object_RESIZE_BORDER_SUBSURFACE,
    Wayland_Object_RESIZE_BORDER_SURFACE,
    Wayland_Object_RESIZE_BORDER_VIEWPORT,
    Wayland_Object_SURFACE,
    Wayland_Object_SYNC_CALLBACK,
    Wayland_Object_SYNCOBJ_SURFACE,
    Wayland_Object_SYNCOBJ_TIMELINE,
    Wayland_Object_TEXT_INPUT,
    Wayland_Object_VIEWPORT,
    Wayland_Object_XDG_SURFACE,
    Wayland_Object_XDG_TOPLEVEL,

    Wayland_Object_COUNT,
} Wayland_Object;

typedef struct { const char *interface; u32 version_max; bool is_required; } Wayland_Global;
static const Wayland_Global wayland_globals[Wayland_Object_COUNT] = META(partial) {
    [Wayland_Object_COMPOSITOR]                  = { "wl_compositor", 6, true },
    [Wayland_Object_CURSOR_SHAPE_MANAGER]        = { "wp_cursor_shape_manager_v1", 1, false },
    [Wayland_Object_DATA_DEVICE_MANAGER]         = { "wl_data_device_manager", 3, false },
    [Wayland_Object_DMABUF]                      = { "zwp_linux_dmabuf_v1", 4, true },
    [Wayland_Object_FRACTIONAL_SCALE_MANAGER]    = { "wp_fractional_scale_manager_v1", 1, false },
    [Wayland_Object_SEAT]                        = { "wl_seat", 8, false },
    [Wayland_Object_SINGLE_PIXEL_BUFFER_MANAGER] = { "wp_single_pixel_buffer_manager_v1", 1, false },
    [Wayland_Object_SUBCOMPOSITOR]               = { "wl_subcompositor", 1, false },
    [Wayland_Object_SYNCOBJ_MANAGER]             = { "wp_linux_drm_syncobj_manager_v1", 1, false },
    [Wayland_Object_TEXT_INPUT_MANAGER]          = { "zwp_text_input_manager_v3", 1, false },
    [Wayland_Object_VIEWPORTER]                  = { "wp_viewporter", 1, false },
    [Wayland_Object_XDG_WM_BASE]                 = { "xdg_wm_base", 6, true },
};

enum { WAYLAND_FILE_CAPACITY = 16, WAYLAND_ID_CAPACITY = 4096, WAYLAND_MESSAGE_SIZE_MAX = 1 << 16 };
static struct {
    int socket;
    u32 ids[Wayland_Object_COUNT];
    u8 object_from_id[WAYLAND_ID_CAPACITY];
    u32 id_count;
    u32 free_ids[WAYLAND_ID_CAPACITY];
    u32 free_id_count;

    u32 out[2 * WAYLAND_MESSAGE_SIZE_MAX / sizeof(u32)];
    u32 out_word_count;
    u32 out_message_start;
    int out_files[WAYLAND_FILE_CAPACITY];
    u32 out_file_count;

    u8 in[2 * WAYLAND_MESSAGE_SIZE_MAX];
    u32 in_size;
    int in_files[2 * WAYLAND_FILE_CAPACITY];
    u32 in_file_count;
    bool is_disconnected;
    bool sync_is_done;
} wayland;

typedef struct { u32 format; u32 padding; u64 modifier; } Linux_Dmabuf_Format;

typedef struct {
    u32 id;
    u32 width;
    u32 height;
    GLuint texture;
    GLuint framebuffer;
    u64 release_point;
    u32 presented_frame;
    bool is_held_by_compositor;
} Linux_Window_Buffer;

typedef struct {
    u32 id;
    bool has_text_utf8;
    bool has_text;
} Linux_Clipboard_Offer;

typedef struct {
    int file;
    u64 sent_size;
} Linux_Clipboard_Send;

enum { LINUX_WINDOW_BUFFER_CAPACITY = 8, LINUX_CLIPBOARD_OFFER_CAPACITY = 4, LINUX_CLIPBOARD_SEND_CAPACITY = 4, LINUX_KEY_CODE_CAPACITY = 768, LINUX_RESIZE_BORDER_SIZE_LOGICAL = 10 };
static struct {
    int wake_file;
    bool events_need_frame;
    bool had_mouse_moves;
    bool had_input_since_frame;

    f32 width_logical;
    f32 height_logical;
    f32 scale;
    i32 configured_width;
    i32 configured_height;
    bool configured_is_maximised;
    bool configured_is_hidden;
    bool is_configured;
    u32 configure_serial;
    bool configure_must_be_acknowledged;
    f32 applied_width_logical;
    f32 applied_height_logical;
    bool applied_is_maximised;
    V2 applied_min_size_logical;

    void *egl_display;
    void *egl_context;
    u64 main_device;
    const Linux_Dmabuf_Format *dmabuf_formats;
    u32 dmabuf_format_count;
    int drm_file;
    u32 timeline_handle;
    u32 fence_handle;
    u64 timeline_point;
    GLuint depth_buffer;
    u32 depth_buffer_width;
    u32 depth_buffer_height;
    Linux_Window_Buffer buffers[LINUX_WINDOW_BUFFER_CAPACITY];
    u32 buffer_index;

    bool pointer_is_in_window;
    bool pointer_is_in_resize_border;
    u32 pointer_enter_serial;
    V2 pointer_position_logical;
    f32 wheel_steps;
    f32 smooth_scroll_logical;
    bool has_wheel_steps;
    u32 cursor_shape_set;
    u32 last_input_serial;
    bool title_bar_is_pressed;
    V2 title_bar_press_position_logical;
    f64 title_bar_press_timestamp;

    xkb_Keymap keymap;
    bool has_keymap;
    xkb_Modifiers modifiers;
    u32 keyboard_group;
    App_Key app_key_from_code[LINUX_KEY_CODE_CAPACITY];
    u32 repeating_code;
    f64 repeat_timestamp;

    bool text_input_is_available;
    char pending_commit_text[APP_COMPOSITION_TEXT_CAPACITY];
    u32 pending_commit_text_count;
    char pending_composition_text[APP_COMPOSITION_TEXT_CAPACITY];
    u32 pending_composition_text_count;
    u32 pending_composition_caret;

    Arena clipboard_arena;
    String clipboard_content;
    bool clipboard_content_is_text;
    Linux_Clipboard_Offer clipboard_offers[LINUX_CLIPBOARD_OFFER_CAPACITY];
    u32 clipboard_offer_id;
    Linux_Clipboard_Send clipboard_sends[LINUX_CLIPBOARD_SEND_CAPACITY];
} linux_window;

// https://dbus.freedesktop.org/doc/dbus-specification.html
typedef struct { const char *destination; const char *path; const char *interface; const char *member; const char *signature; } Linux_Dbus_Method;
typedef struct {
    u8 type;
    u32 reply_serial;
    String member;
    const u8 *bytes;
    u32 size;
    u32 at;
} Linux_Dbus_Message;
typedef struct {
    int socket;
    bool is_authenticated;
    u32 in_count;
    u32 in_read_count;
    u32 out_count;
    u32 out_message_start;
    u32 out_body_start;
    bool out_is_too_large;
    u8 in[1 << 14];
    u8 out[1 << 13];
} Linux_Dbus;

// https://flatpak.github.io/xdg-desktop-portal/docs/doc-org.freedesktop.portal.Settings.html
typedef u8 Linux_Setting;
enum {
    Linux_Setting_COLOR_SCHEME,
    Linux_Setting_CONTRAST,
    Linux_Setting_REDUCED_MOTION,
    Linux_Setting_ENABLE_ANIMATIONS,

    Linux_Setting_COUNT,
};
enum { LINUX_DBUS_SERIAL_HELLO = 1, LINUX_DBUS_SERIAL_NOTIFY = 2, LINUX_DBUS_SERIAL_WATCH = 3, LINUX_DBUS_SERIAL_SETTING = 16 };

struct Platform_Implementation {
    Platform base;
    GLES3_GPU gles3;
};

static bool gles3__context_is_lost(void) {
    return false;
}

static GLES3_GPU *gles3__gpu_from_platform(Platform *platform) {
    return &((Platform_Implementation *)platform)->gles3;
}

static void base_platform__wake(Platform *platform) {
    (void)platform;
    if (linux_window.wake_file > 0) {
        u64 increment = 1;
        (void)write(linux_window.wake_file, &increment, sizeof increment);
    }
}

static int wayland_file_take(void) {
    int file = wayland.in_files[0];
    u32 count_left = wayland.in_file_count - 1;
    wayland.in_file_count = count_left;
    for (u32 i = 0; i < count_left; i += 1) wayland.in_files[i] = wayland.in_files[i + 1];
    return file;
}

static void wayland_flush(void) {
    enum { SEND_COUNT_MAX = 1 << 16, SOL_SOCKET = 1, SCM_RIGHTS = 1, MSG_NOSIGNAL = 0x4000 };
    u32 size = wayland.out_word_count * (u32)sizeof(u32);
    u32 sent_size = 0;
    for (u32 send_number = 0; send_number < SEND_COUNT_MAX && sent_size < size && !wayland.is_disconnected; send_number += 1) {
        struct { Linux_cmsghdr header; int files[WAYLAND_FILE_CAPACITY]; } control = {0};
        Linux_iovec bytes = { .iov_base = (u8 *)wayland.out + sent_size, .iov_len = size - sent_size };
        Linux_msghdr message = { .msg_iov = &bytes, .msg_iovlen = 1 };
        if (wayland.out_file_count > 0) {
            size_t files_size = wayland.out_file_count * sizeof *wayland.out_files;
            control.header = (Linux_cmsghdr){ .cmsg_len = sizeof control.header + files_size, .cmsg_level = SOL_SOCKET, .cmsg_type = SCM_RIGHTS };
            memcpy(control.files, wayland.out_files, files_size);
            message.msg_control = &control;
            message.msg_controllen = (control.header.cmsg_len + 7) & ~(size_t)7;
        }

        enum { EINTR = 4 };
        ssize_t sent = sendmsg(wayland.socket, &message, MSG_NOSIGNAL);
        bool must_retry = sent < 0 && errno == EINTR;
        if (sent > 0) {
            sent_size += (u32)sent;
            for (u32 i = 0; i < wayland.out_file_count; i += 1) (void)close(wayland.out_files[i]);
            wayland.out_file_count = 0;
        } else if (!must_retry) wayland.is_disconnected = true;
    }
    wayland.out_word_count = 0;
}

static void wayland_request_begin(u32 id, u32 opcode) {
    enum { MESSAGE_WORD_COUNT_MAX = WAYLAND_MESSAGE_SIZE_MAX / sizeof(u32) };
    bool is_nearly_full = wayland.out_word_count + MESSAGE_WORD_COUNT_MAX > COUNT_OF(wayland.out) || wayland.out_file_count == WAYLAND_FILE_CAPACITY;
    if (is_nearly_full) wayland_flush();
    wayland.out_message_start = wayland.out_word_count;
    wayland.out[wayland.out_word_count] = id;
    wayland.out[wayland.out_word_count + 1] = opcode;
    wayland.out_word_count += 2;
}

static void wayland_request_end(void) {
    u32 size = (wayland.out_word_count - wayland.out_message_start) * (u32)sizeof(u32);
    assert(size < WAYLAND_MESSAGE_SIZE_MAX);
    wayland.out[wayland.out_message_start + 1] |= size << 16;
}

static void wayland_request_text(const char *text) {
    u32 size = (u32)cstring_length(text) + 1;
    wayland.out[wayland.out_word_count] = size;
    u32 word_count = (size + 3) / 4;
    wayland.out[wayland.out_word_count + word_count] = 0;
    memcpy(&wayland.out[wayland.out_word_count + 1], text, size);
    wayland.out_word_count += 1 + word_count;
}

static void wayland_request_words(const u32 *words, u32 word_count) {
    for (u32 i = 0; i < word_count; i += 1) wayland.out[wayland.out_word_count + i] = words[i];
    wayland.out_word_count += word_count;
}

static void wayland_request(u32 id, u32 opcode, const u32 *words, u32 word_count) {
    wayland_request_begin(id, opcode);
    wayland_request_words(words, word_count);
    wayland_request_end();
}
#define WAYLAND_REQUEST(id, opcode, ...) wayland_request((id), (opcode), (u32[]){ __VA_ARGS__ }, sizeof((u32[]){ __VA_ARGS__ }) / sizeof(u32))

static u32 wayland_id_new(Wayland_Object object) {
    u32 id = 0;
    if (wayland.free_id_count > 0) {
        wayland.free_id_count -= 1;
        id = wayland.free_ids[wayland.free_id_count];
    } else {
        wayland.id_count += 1;
        id = wayland.id_count;
    }
    ensure(id < WAYLAND_ID_CAPACITY);
    wayland.object_from_id[id] = (u8)object;
    wayland.ids[object] = id;
    return id;
}

static u32 linux__resize_edges(void) {
    enum { CORNER_SIZE_LOGICAL = 12 };
    V2 position = linux_window.pointer_position_logical;
    u32 edges = 0;
    if (position.x < (f32)CORNER_SIZE_LOGICAL) edges |= XDG_TOPLEVEL_RESIZE_EDGE_LEFT;
    if (position.x >= linux_window.applied_width_logical - (f32)CORNER_SIZE_LOGICAL) edges |= XDG_TOPLEVEL_RESIZE_EDGE_RIGHT;
    if (position.y < (f32)CORNER_SIZE_LOGICAL) edges |= XDG_TOPLEVEL_RESIZE_EDGE_TOP;
    if (position.y >= linux_window.applied_height_logical - (f32)CORNER_SIZE_LOGICAL) edges |= XDG_TOPLEVEL_RESIZE_EDGE_BOTTOM;
    return edges;
}

static Thread_Result linux__camera_thread(void *thread) {
    enum {
        EACCES = 13,
        EAGAIN = 11,
        V4L2_BUF_FLAG_ERROR = 0x40,
        V4L2_BUF_TYPE_VIDEO_CAPTURE = 1,
        V4L2_CAP_STREAMING = 0x04000000,
        V4L2_CAP_VIDEO_CAPTURE = 0x00000001,
        V4L2_COLORSPACE_DCI_P3 = 12,
        V4L2_COLORSPACE_JPEG = 7,
        V4L2_COLORSPACE_REC709 = 3,
        V4L2_FIELD_NONE = 1,
        V4L2_FRMIVAL_TYPE_DISCRETE = 1,
        V4L2_FRMSIZE_TYPE_DISCRETE = 1,
        V4L2_MEMORY_MMAP = 1,
        V4L2_PIX_FMT_JPEG = 0x4745504a,
        V4L2_PIX_FMT_MJPEG = 0x47504a4d,
        V4L2_PIX_FMT_NV12 = 0x3231564e,
        V4L2_PIX_FMT_YUYV = 0x56595559,
        V4L2_QUANTIZATION_DEFAULT = 0,
        V4L2_QUANTIZATION_FULL_RANGE = 1,
        V4L2_YCBCR_ENC_601 = 1,
        V4L2_YCBCR_ENC_DEFAULT = 0,
    };
    enum { DEVICE_COUNT_MAX = 64, FORMAT_COUNT_MAX = 64, SIZE_COUNT_MAX = 256, INTERVAL_COUNT_MAX = 64, BUFFER_COUNT = 4 };

    Base_Camera *camera = thread_entry_start(thread);
    Camera_Status failure_status = Camera_Status_NOT_AVAILABLE;
    int file = -1;
    u64 chosen_score = 0;
    u32 pixel_format = 0;
    u32 width = 0;
    u32 height = 0;
    v4l2_fract seconds_per_image = {0};
    for (u32 device = 0; device < DEVICE_COUNT_MAX && chosen_score == 0; device += 1) {
        char path[32] = {0};
        (void)small_snprintf(path, sizeof path, "/dev/video%u", device);
        file = open(path, O_RDWR | O_NONBLOCK | O_CLOEXEC);
        if (file < 0 && errno == EACCES) failure_status = Camera_Status_PERMISSION_DENIED;

        v4l2_capability capability = {0};
        bool captures = file >= 0 && ioctl(file, VIDIOC_QUERYCAP, &capability) == 0;
        captures = captures && !!(capability.device_caps & V4L2_CAP_VIDEO_CAPTURE) && !!(capability.device_caps & V4L2_CAP_STREAMING);
        bool formats_ended = !captures;
        for (u32 format_index = 0; !formats_ended && format_index < FORMAT_COUNT_MAX; format_index += 1) {
            v4l2_fmtdesc format = { .index = format_index, .type = V4L2_BUF_TYPE_VIDEO_CAPTURE };
            formats_ended = ioctl(file, VIDIOC_ENUM_FMT, &format) != 0;
            u32 candidate = format.pixelformat;
            bool candidate_is_jpeg = candidate == V4L2_PIX_FMT_MJPEG || candidate == V4L2_PIX_FMT_JPEG;
            bool is_readable = candidate_is_jpeg || candidate == V4L2_PIX_FMT_YUYV || candidate == V4L2_PIX_FMT_NV12;
            bool sizes_ended = formats_ended || !is_readable;
            for (u32 size_index = 0; !sizes_ended && size_index < SIZE_COUNT_MAX; size_index += 1) {
                v4l2_frmsizeenum size = { .index = size_index, .pixel_format = candidate };
                sizes_ended = ioctl(file, VIDIOC_ENUM_FRAMESIZES, &size) != 0;
                bool size_is_discrete = size.type == V4L2_FRMSIZE_TYPE_DISCRETE;
                u32 candidate_width = size_is_discrete ? size.size.discrete.width : size.size.stepwise.max_width;
                u32 candidate_height = size_is_discrete ? size.size.discrete.height : size.size.stepwise.max_height;
                bool size_is_usable = !sizes_ended && candidate_width >= BASE_CAMERA_YUV_WIDTH_MIN && candidate_width % 2 == 0 && candidate_height > 0;
                if (!sizes_ended && !size_is_discrete) sizes_ended = true;

                v4l2_fract shortest = {0};
                u32 frames_per_second = 0;
                bool intervals_ended = !size_is_usable;
                for (u32 interval_index = 0; !intervals_ended && interval_index < INTERVAL_COUNT_MAX; interval_index += 1) {
                    v4l2_frmivalenum interval = { .index = interval_index, .pixel_format = candidate, .width = candidate_width, .height = candidate_height };
                    intervals_ended = ioctl(file, VIDIOC_ENUM_FRAMEINTERVALS, &interval) != 0;
                    bool interval_is_discrete = interval.type == V4L2_FRMIVAL_TYPE_DISCRETE;
                    v4l2_fract seconds = interval_is_discrete ? interval.interval.discrete : interval.interval.stepwise.min;
                    u32 rate = !intervals_ended && seconds.numerator != 0 ? seconds.denominator / seconds.numerator : 0;
                    if (rate > frames_per_second) {
                        frames_per_second = rate;
                        shortest = seconds;
                    }
                    if (!interval_is_discrete) intervals_ended = true;
                }

                u64 score = size_is_usable ? base_platform_camera_format_score(candidate_width, candidate_height, frames_per_second) : 0;
                bool saves_decoding = score == chosen_score && score != 0 && !candidate_is_jpeg;
                bool is_chosen = score > chosen_score || saves_decoding;
                if (is_chosen) {
                    chosen_score = score;
                    pixel_format = candidate;
                    width = candidate_width;
                    height = candidate_height;
                    seconds_per_image = shortest;
                }
            }
        }
        if (file >= 0 && chosen_score == 0) {
            (void)close(file);
            file = -1;
        }
    }

    v4l2_format format = { .type = V4L2_BUF_TYPE_VIDEO_CAPTURE, .fmt.pix = { .width = width, .height = height, .pixelformat = pixel_format, .field = V4L2_FIELD_NONE } };
    bool ok = chosen_score != 0 && ioctl(file, VIDIOC_S_FMT, &format) == 0;
    v4l2_pix_format picture = format.fmt.pix;
    ok = ok && picture.pixelformat == pixel_format && picture.width == width && picture.height == height;
    if (ok && seconds_per_image.numerator != 0) {
        v4l2_streamparm parameters = { .type = V4L2_BUF_TYPE_VIDEO_CAPTURE, .parm.capture.timeperframe = seconds_per_image };
        (void)ioctl(file, VIDIOC_S_PARM, &parameters);
    }

    v4l2_requestbuffers request = { .count = BUFFER_COUNT, .type = V4L2_BUF_TYPE_VIDEO_CAPTURE, .memory = V4L2_MEMORY_MMAP };
    ok = ok && ioctl(file, VIDIOC_REQBUFS, &request) == 0 && request.count > 0;
    u32 buffer_count = ok ? MIN(request.count, BUFFER_COUNT) : 0;
    struct { const u8 *bytes; u32 size; } buffers[BUFFER_COUNT] = {0};
    for (u32 i = 0; i < buffer_count; i += 1) {
        v4l2_buffer buffer = { .index = i, .type = V4L2_BUF_TYPE_VIDEO_CAPTURE, .memory = V4L2_MEMORY_MMAP };
        ok = ok && ioctl(file, VIDIOC_QUERYBUF, &buffer) == 0;
        if (ok) {
            enum { PROT_READ = 1, MAP_SHARED = 1 };
            void *bytes = mmap(0, buffer.length, PROT_READ, MAP_SHARED, file, (long)buffer.m.offset);
            ok = bytes != (void *)-1;
            if (ok) {
                buffers[i].bytes = bytes;
                buffers[i].size = buffer.length;
            }
        }
        ok = ok && ioctl(file, VIDIOC_QBUF, &buffer) == 0;
    }

    enum { DECODE_BYTES_PER_PIXEL = 16, DECODE_BYTES_BESIDES_PIXELS = 1 << 20 };
    Arena scratch_arena = {0};
    u64 pixel_count = (u64)width * height;
    u64 image_size = pixel_count * 4;
    if (ok) {
        arena_Need needs[] = {
            { &camera->slot_arena, BASE_CAMERA_SLOT_COUNT * (image_size + 16) },
            { &scratch_arena, pixel_count * DECODE_BYTES_PER_PIXEL + picture.sizeimage + DECODE_BYTES_BESIDES_PIXELS },
        };
        ok = arenas_grow(needs, COUNT_OF(needs));
    }
    if (ok) {
        for (u32 slot = 0; slot < BASE_CAMERA_SLOT_COUNT; slot += 1) camera->slot_pixels[slot] = arena_make(&camera->slot_arena, image_size, u8);
        camera->width = width;
        camera->height = height;
        camera->is_front_facing = true;
    }

    int stream_type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    ok = ok && ioctl(file, VIDIOC_STREAMON, &stream_type) == 0;
    if (!ok) {
        atomic_store_u32(&camera->status, (u32)failure_status);
        base_platform_request_frame(camera->platform);
    }

    u32 luma_stride = picture.bytesperline;
    u32 luma_stride_min = pixel_format == V4L2_PIX_FMT_YUYV ? width * 2 : width;
    luma_stride = MAX(luma_stride, luma_stride_min);
    bool is_bt601 = picture.ycbcr_enc == V4L2_YCBCR_ENC_601;
    if (picture.ycbcr_enc == V4L2_YCBCR_ENC_DEFAULT) is_bt601 = picture.colorspace != V4L2_COLORSPACE_REC709 && picture.colorspace != V4L2_COLORSPACE_DCI_P3;
    bool is_full_range = picture.quantization == V4L2_QUANTIZATION_FULL_RANGE;
    if (picture.quantization == V4L2_QUANTIZATION_DEFAULT) is_full_range = picture.colorspace == V4L2_COLORSPACE_JPEG;

    u64 row_count = height;
    if (pixel_format == V4L2_PIX_FMT_NV12) row_count += ((u64)height + 1) / 2;
    u64 raw_image_size = luma_stride * row_count;
    bool is_jpeg = pixel_format == V4L2_PIX_FMT_MJPEG || pixel_format == V4L2_PIX_FMT_JPEG;

    bool is_reading = ok;
    META(may_never_end)
    while (is_reading) {
        enum { WAIT_NANOSECONDS = 100000000 };
        struct timespec timeout = { .tv_nsec = WAIT_NANOSECONDS };
        Linux_pollfd poll_file = { .fd = file, .events = POLLIN };
        (void)ppoll(&poll_file, 1, &timeout, 0);
        is_reading = !atomic_load_u32(&camera->should_stop);

        v4l2_buffer newest = {0};
        bool has_buffer = false;
        bool queue_is_empty = !is_reading || poll_file.revents == 0;
        bool has_failed = false;
        for (u32 i = 0; i < BUFFER_COUNT && !queue_is_empty && !has_failed; i += 1) {
            v4l2_buffer buffer = { .type = V4L2_BUF_TYPE_VIDEO_CAPTURE, .memory = V4L2_MEMORY_MMAP };
            bool is_taken = ioctl(file, VIDIOC_DQBUF, &buffer) == 0;
            queue_is_empty = !is_taken && errno == EAGAIN;
            has_failed = !is_taken && !queue_is_empty;
            if (is_taken) {
                if (has_buffer) has_failed = ioctl(file, VIDIOC_QBUF, &newest) != 0;
                newest = buffer;
                has_buffer = true;
            }
        }

        bool has_image = has_buffer && !has_failed && newest.index < buffer_count && !(newest.flags & V4L2_BUF_FLAG_ERROR);
        if (has_image) {
            u8 *destination = camera->slot_pixels[camera->back_slot];
            arena_clear(&scratch_arena);
            const u8 *bytes = buffers[newest.index].bytes;
            u64 byte_count = MIN(newest.bytesused, buffers[newest.index].size);
            if (is_jpeg) {
                enum { MARKER = 0xff, START_OF_IMAGE = 0xd8, HUFFMAN_TABLE = 0xc4, START_OF_SCAN = 0xda, START_OF_IMAGE_SIZE = 2, SEGMENT_HEADER_SIZE = 4 };
                bool header_ended = byte_count < START_OF_IMAGE_SIZE || bytes[0] != MARKER || bytes[1] != START_OF_IMAGE;
                has_image = !header_ended;
                enum { SEGMENT_COUNT_MAX = 64 };
                bool has_huffman_table = false;
                u64 at = START_OF_IMAGE_SIZE;
                for (u32 segment = 0; segment < SEGMENT_COUNT_MAX && !header_ended && at + SEGMENT_HEADER_SIZE <= byte_count; segment += 1) {
                    u8 kind = bytes[at + 1];
                    has_huffman_table = has_huffman_table || kind == HUFFMAN_TABLE;
                    header_ended = bytes[at] != MARKER || kind == START_OF_SCAN || has_huffman_table;
                    at += 2 + ((u64)bytes[at + 2] << 8 | bytes[at + 3]);
                }
                if (has_image && !has_huffman_table) {
                    // https://www.w3.org/Graphics/JPEG/itu-t81.pdf Annex K.3
                    static const u8 standard_huffman_table[] = {
                        0xff, 0xc4, 0x01, 0xa2, 0x00, 0x00, 0x01, 0x05, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
                        0x09, 0x0a, 0x0b, 0x10, 0x00, 0x02, 0x01, 0x03, 0x03, 0x02, 0x04, 0x03, 0x05, 0x05, 0x04, 0x04, 0x00, 0x00, 0x01, 0x7d, 0x01, 0x02, 0x03, 0x00, 0x04, 0x11, 0x05, 0x12, 0x21, 0x31,
                        0x41, 0x06, 0x13, 0x51, 0x61, 0x07, 0x22, 0x71, 0x14, 0x32, 0x81, 0x91, 0xa1, 0x08, 0x23, 0x42, 0xb1, 0xc1, 0x15, 0x52, 0xd1, 0xf0, 0x24, 0x33, 0x62, 0x72, 0x82, 0x09, 0x0a, 0x16,
                        0x17, 0x18, 0x19, 0x1a, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a, 0x53, 0x54, 0x55, 0x56, 0x57,
                        0x58, 0x59, 0x5a, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7a, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8a, 0x92, 0x93, 0x94,
                        0x95, 0x96, 0x97, 0x98, 0x99, 0x9a, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7, 0xa8, 0xa9, 0xaa, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6, 0xb7, 0xb8, 0xb9, 0xba, 0xc2, 0xc3, 0xc4, 0xc5, 0xc6, 0xc7,
                        0xc8, 0xc9, 0xca, 0xd2, 0xd3, 0xd4, 0xd5, 0xd6, 0xd7, 0xd8, 0xd9, 0xda, 0xe1, 0xe2, 0xe3, 0xe4, 0xe5, 0xe6, 0xe7, 0xe8, 0xe9, 0xea, 0xf1, 0xf2, 0xf3, 0xf4, 0xf5, 0xf6, 0xf7, 0xf8,
                        0xf9, 0xfa, 0x01, 0x00, 0x03, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a,
                        0x0b, 0x11, 0x00, 0x02, 0x01, 0x02, 0x04, 0x04, 0x03, 0x04, 0x07, 0x05, 0x04, 0x04, 0x00, 0x01, 0x02, 0x77, 0x00, 0x01, 0x02, 0x03, 0x11, 0x04, 0x05, 0x21, 0x31, 0x06, 0x12, 0x41,
                        0x51, 0x07, 0x61, 0x71, 0x13, 0x22, 0x32, 0x81, 0x08, 0x14, 0x42, 0x91, 0xa1, 0xb1, 0xc1, 0x09, 0x23, 0x33, 0x52, 0xf0, 0x15, 0x62, 0x72, 0xd1, 0x0a, 0x16, 0x24, 0x34, 0xe1, 0x25,
                        0xf1, 0x17, 0x18, 0x19, 0x1a, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58,
                        0x59, 0x5a, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7a, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8a, 0x92, 0x93, 0x94,
                        0x95, 0x96, 0x97, 0x98, 0x99, 0x9a, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7, 0xa8, 0xa9, 0xaa, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6, 0xb7, 0xb8, 0xb9, 0xba, 0xc2, 0xc3, 0xc4, 0xc5, 0xc6, 0xc7,
                        0xc8, 0xc9, 0xca, 0xd2, 0xd3, 0xd4, 0xd5, 0xd6, 0xd7, 0xd8, 0xd9, 0xda, 0xe2, 0xe3, 0xe4, 0xe5, 0xe6, 0xe7, 0xe8, 0xe9, 0xea, 0xf2, 0xf3, 0xf4, 0xf5, 0xf6, 0xf7, 0xf8, 0xf9, 0xfa,
                    };
                    u8 *with_table = arena_make_(&scratch_arena, byte_count + sizeof standard_huffman_table, 1, false);
                    memcpy(with_table, bytes, START_OF_IMAGE_SIZE);
                    memcpy(with_table + START_OF_IMAGE_SIZE, standard_huffman_table, sizeof standard_huffman_table);
                    u64 rest_size = byte_count - START_OF_IMAGE_SIZE;
                    memcpy(with_table + START_OF_IMAGE_SIZE + sizeof standard_huffman_table, bytes + START_OF_IMAGE_SIZE, rest_size);
                    bytes = with_table;
                    byte_count += sizeof standard_huffman_table;
                }

                app_stbi_arena = &scratch_arena;
                int decoded_width = 0;
                int decoded_height = 0;
                int channel_count = 0;
                has_image = has_image && stbi_info_from_memory(bytes, (int)byte_count, &decoded_width, &decoded_height, &channel_count) != 0;
                has_image = has_image && (u32)decoded_width == width && (u32)decoded_height == height;
                const u8 *decoded = has_image ? stbi_load_from_memory(bytes, (int)byte_count, &decoded_width, &decoded_height, &channel_count, 4) : 0;
                has_image = decoded != 0;
                if (has_image) memcpy(destination, decoded, image_size);
            } else {
                has_image = byte_count >= raw_image_size;
                u8 *row = arena_make_(&scratch_arena, (size_t)width * 2, 1, false);
                for (u32 y = 0; has_image && y < height; y += 1) {
                    const u8 *luma = bytes + (u64)y * luma_stride;
                    const u8 *chroma = bytes + (height + (u64)(y / 2)) * luma_stride;
                    if (pixel_format == V4L2_PIX_FMT_YUYV) {
                        for (u32 x = 0; x < width; x += 1) {
                            row[x] = luma[2 * x];
                            row[width + x] = luma[2 * x + 1];
                        }
                        luma = row;
                        chroma = row + width;
                    }
                    base_platform_camera_rgba8_from_yuv_row(destination + (u64)y * width * 4, luma, chroma, width, is_bt601, is_full_range);
                }
            }
            if (has_image) base_platform_camera_image_publish(camera);
        }

        if (has_buffer && !has_failed) has_failed = ioctl(file, VIDIOC_QBUF, &newest) != 0;
        if (has_failed) {
            atomic_store_u32(&camera->status, (u32)Camera_Status_NOT_AVAILABLE);
            base_platform_request_frame(camera->platform);
            is_reading = false;
        }
    }

    if (ok) (void)ioctl(file, VIDIOC_STREAMOFF, &stream_type);
    for (u32 i = 0; i < buffer_count; i += 1) {
        if (buffers[i].bytes != 0) (void)munmap((void *)buffers[i].bytes, buffers[i].size);
    }
    if (file >= 0) (void)close(file);
    arena_free(&scratch_arena);
    atomic_store_u32(&camera->thread_has_ended, 1);
    base_platform_request_frame(camera->platform);
    return thread_entry_finish(thread);
}

static void linux__cursor_update(Platform *platform, bool always) {
    u32 shape = 0;
    if (linux_window.pointer_is_in_resize_border) {
        u32 edges = linux__resize_edges();
        shape = WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_NS_RESIZE;
        bool is_horizontal = edges == XDG_TOPLEVEL_RESIZE_EDGE_LEFT || edges == XDG_TOPLEVEL_RESIZE_EDGE_RIGHT;
        if (is_horizontal) shape = WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_EW_RESIZE;
        bool is_diagonal_down = edges == (XDG_TOPLEVEL_RESIZE_EDGE_TOP | XDG_TOPLEVEL_RESIZE_EDGE_LEFT) || edges == (XDG_TOPLEVEL_RESIZE_EDGE_BOTTOM | XDG_TOPLEVEL_RESIZE_EDGE_RIGHT);
        if (is_diagonal_down) shape = WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_NWSE_RESIZE;
        bool is_diagonal_up = edges == (XDG_TOPLEVEL_RESIZE_EDGE_TOP | XDG_TOPLEVEL_RESIZE_EDGE_RIGHT) || edges == (XDG_TOPLEVEL_RESIZE_EDGE_BOTTOM | XDG_TOPLEVEL_RESIZE_EDGE_LEFT);
        if (is_diagonal_up) shape = WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_NESW_RESIZE;
    } else {
        static const u8 shapes[Cursor_Shape_COUNT] = {
            [Cursor_Shape_HIDDEN] = 0,
            [Cursor_Shape_POINTER] = WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_DEFAULT,
            [Cursor_Shape_RESIZE_X] = WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_EW_RESIZE,
            [Cursor_Shape_RESIZE_Y] = WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_NS_RESIZE,
            [Cursor_Shape_RESIZE_DIAGONAL_DOWN] = WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_NWSE_RESIZE,
            [Cursor_Shape_RESIZE_DIAGONAL_UP] = WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_NESW_RESIZE,
            [Cursor_Shape_TEXT] = WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_TEXT,
        };
        shape = shapes[platform->cursor_shape];
    }

    bool pointer_is_over_us = linux_window.pointer_is_in_window || linux_window.pointer_is_in_resize_border;
    bool must_set = always || shape != linux_window.cursor_shape_set;
    if (pointer_is_over_us && must_set) {
        u32 device = wayland.ids[Wayland_Object_CURSOR_SHAPE_DEVICE];
        if (shape == 0) WAYLAND_REQUEST(wayland.ids[Wayland_Object_POINTER], WL_POINTER_SET_CURSOR, linux_window.pointer_enter_serial, 0, 0, 0);
        else if (device != 0) WAYLAND_REQUEST(device, WP_CURSOR_SHAPE_DEVICE_V1_SET_SHAPE, linux_window.pointer_enter_serial, shape);
        linux_window.cursor_shape_set = shape;
    }
}

static void linux__dbus_bytes(Linux_Dbus *bus, u32 alignment, const void *bytes, u32 byte_count) {
    u32 misalignment = (bus->out_count - bus->out_message_start) % alignment;
    u32 padding = misalignment != 0 ? alignment - misalignment : 0;
    bool fits = byte_count <= sizeof bus->out && bus->out_count + padding <= sizeof bus->out - byte_count;
    bus->out_is_too_large = bus->out_is_too_large || !fits;
    if (fits) {
        for (u32 i = 0; i < padding; i += 1) bus->out[bus->out_count + i] = 0;
        bus->out_count += padding;
        for (u32 i = 0; i < byte_count; i += 1) bus->out[bus->out_count + i] = ((const u8 *)bytes)[i];
        bus->out_count += byte_count;
    }
}

static void linux__dbus_signature(Linux_Dbus *bus, const char *signature) {
    u8 count = (u8)cstring_length(signature);
    linux__dbus_bytes(bus, 1, &count, 1);
    linux__dbus_bytes(bus, 1, signature, count + 1u);
}

static void linux__dbus_u32(Linux_Dbus *bus, u32 value) {
    u8 bytes[sizeof value] = { (u8)value, (u8)(value >> 8), (u8)(value >> 16), (u8)(value >> 24) };
    linux__dbus_bytes(bus, sizeof value, bytes, sizeof bytes);
}

static void linux__dbus_u32_replace(Linux_Dbus *bus, u32 at, u32 value) {
    for (u32 i = 0; i < sizeof value && at + i < sizeof bus->out; i += 1) bus->out[at + i] = (u8)(value >> (8 * i));
}

static void linux__dbus_text(Linux_Dbus *bus, const char *text) {
    u32 count = (u32)cstring_length(text);
    linux__dbus_u32(bus, count);
    linux__dbus_bytes(bus, 1, text, count + 1);
}

static void linux__dbus_call_begin(Linux_Dbus *bus, u32 serial, Linux_Dbus_Method method) {
    enum { LITTLE_ENDIAN = 'l', METHOD_CALL = 1, PROTOCOL_VERSION = 1, HEADER_ALIGNMENT = 8 };
    enum { FIELD_PATH = 1, FIELD_INTERFACE = 2, FIELD_MEMBER = 3, FIELD_DESTINATION = 6, FIELD_SIGNATURE = 8 };
    bus->out_message_start = bus->out_count;
    u8 start[] = { LITTLE_ENDIAN, METHOD_CALL, 0, PROTOCOL_VERSION };
    linux__dbus_bytes(bus, 1, start, sizeof start);
    linux__dbus_u32(bus, 0);
    linux__dbus_u32(bus, serial);
    u32 fields_size_at = bus->out_count;
    linux__dbus_u32(bus, 0);

    u32 fields_start = bus->out_count;
    struct { u8 code; const char *type; const char *value; } fields[] = {
        { FIELD_PATH, "o", method.path },
        { FIELD_INTERFACE, "s", method.interface },
        { FIELD_MEMBER, "s", method.member },
        { FIELD_DESTINATION, "s", method.destination },
        { FIELD_SIGNATURE, "g", method.signature },
    };
    for (u32 i = 0; i < COUNT_OF(fields); i += 1) {
        linux__dbus_bytes(bus, HEADER_ALIGNMENT, &fields[i].code, 1);
        linux__dbus_signature(bus, fields[i].type);
        if (fields[i].code == FIELD_SIGNATURE) linux__dbus_signature(bus, fields[i].value);
        else linux__dbus_text(bus, fields[i].value);
    }
    u32 fields_size = bus->out_count - fields_start;
    linux__dbus_u32_replace(bus, fields_size_at, fields_size);
    linux__dbus_bytes(bus, HEADER_ALIGNMENT, "", 0);
    bus->out_body_start = bus->out_count;
}

static void linux__dbus_call_end(Linux_Dbus *bus) {
    enum { BODY_SIZE_OFFSET = 4 };
    u32 body_size = bus->out_count - bus->out_body_start;
    linux__dbus_u32_replace(bus, bus->out_message_start + BODY_SIZE_OFFSET, body_size);
}

static void linux__dbus_close(Linux_Dbus *bus) {
    if (bus->socket >= 0) (void)close(bus->socket);
    bus->socket = -1;
}

static int linux__socket_connect(const char *path) {
    enum { AF_UNIX = 1, SOCK_STREAM = 1, SOCK_CLOEXEC = O_CLOEXEC };
    Linux_sockaddr_un address = { .sun_family = AF_UNIX };
    (void)small_snprintf(address.sun_path, sizeof address.sun_path, "%s", path);
    int file = socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0);
    bool ok = file >= 0 && connect(file, &address, sizeof address) == 0;
    if (!ok && file >= 0) (void)close(file);
    return ok ? file : -1;
}

static void linux__dbus_connect(Linux_Dbus *bus) {
    char path[LINUX_SOCKET_PATH_CAPACITY] = {0};
    const char *address_text = getenv("DBUS_SESSION_BUS_ADDRESS");
    String address = string_from_cstring(address_text != 0 ? address_text : "");
    String path_start = S("unix:path=");
    if (string_starts_with(address, path_start)) {
        u64 end = path_start.count;
        while (end < address.count && address.data[end] != ',' && address.data[end] != ';') end += 1;
        String socket_path = { .data = address.data + path_start.count, .count = end - path_start.count };
        (void)small_snprintf(path, sizeof path, "%S", socket_path);
    } else {
        const char *folder = getenv("XDG_RUNTIME_DIR");
        (void)small_snprintf(path, sizeof path, "%s/bus", folder != 0 ? folder : "");
    }
    bus->socket = linux__socket_connect(path);

    static const char authentication[] = "\0AUTH EXTERNAL\r\nDATA\r\nBEGIN\r\n";
    linux__dbus_bytes(bus, 1, authentication, sizeof authentication - 1);
    linux__dbus_call_begin(bus, LINUX_DBUS_SERIAL_HELLO, (Linux_Dbus_Method){ "org.freedesktop.DBus", "/org/freedesktop/DBus", "org.freedesktop.DBus", "Hello", "" });
    linux__dbus_call_end(bus);
}

static u32 linux__u32_from_bytes(const u8 *bytes) {
    return (u32)bytes[0] | (u32)bytes[1] << 8 | (u32)bytes[2] << 16 | (u32)bytes[3] << 24;
}

static u32 linux__dbus_read_u32(Linux_Dbus_Message *message) {
    u32 at = (message->at + 3) & ~3u;
    bool fits = at + sizeof(u32) <= message->size;
    u32 value = fits ? linux__u32_from_bytes(message->bytes + at) : 0;
    message->at = fits ? at + (u32)sizeof(u32) : message->size;
    return value;
}

static String linux__dbus_read_bytes(Linux_Dbus_Message *message, u32 count) {
    bool fits = count < message->size - message->at;
    String text = { .data = (const char *)message->bytes + message->at, .count = fits ? count : 0 };
    message->at = fits ? message->at + count + 1 : message->size;
    return text;
}

static String linux__dbus_read_signature(Linux_Dbus_Message *message) {
    bool has_count = message->at < message->size;
    u32 count = has_count ? message->bytes[message->at] : 0;
    if (has_count) message->at += 1;
    return linux__dbus_read_bytes(message, count);
}

static Linux_Dbus_Message linux__dbus_receive(Linux_Dbus *bus) {
    enum { EINTR = 4, EAGAIN = 11, MSG_DONTWAIT = 0x40 };
    u32 unread_count = bus->in_count - bus->in_read_count;
    for (u32 i = 0; i < unread_count; i += 1) bus->in[i] = bus->in[bus->in_read_count + i];
    bus->in_count = unread_count;
    bus->in_read_count = 0;

    bool ok = bus->socket >= 0;
    bool has_room = bus->in_count < sizeof bus->in;
    if (ok && has_room) {
        ssize_t received = recv(bus->socket, bus->in + bus->in_count, sizeof bus->in - bus->in_count, MSG_DONTWAIT);
        if (received > 0) bus->in_count += (u32)received;
        else {
            bool must_retry = errno == EAGAIN || errno == EINTR;
            ok = received < 0 && must_retry;
        }
    }

    u32 start = 0;
    u32 in_count = bus->in_count;
    for (u32 i = 1; ok && !bus->is_authenticated && i < in_count; i += 1) {
        bool line_ends = bus->in[i - 1] == '\r' && bus->in[i] == '\n';
        if (line_ends) {
            String line = { .data = (const char *)bus->in + start, .count = i - 1 - start };
            bus->is_authenticated = string_starts_with(line, S("OK"));
            ok = bus->is_authenticated || string_starts_with(line, S("DATA"));
            start = i + 1;
        }
    }
    bus->in_read_count = start;

    enum { HEADER_SIZE = 16, FIELDS_SIZE_OFFSET = 12, BODY_SIZE_OFFSET = 4 };
    Linux_Dbus_Message message = {0};
    bool has_header = ok && bus->is_authenticated && bus->in_count - start >= HEADER_SIZE;
    if (has_header) {
        const u8 *bytes = bus->in + start;
        u32 body_size = linux__u32_from_bytes(bytes + BODY_SIZE_OFFSET);
        u32 fields_size = linux__u32_from_bytes(bytes + FIELDS_SIZE_OFFSET);
        ok = bytes[0] == 'l' && body_size <= sizeof bus->in && fields_size <= sizeof bus->in;
        u32 body_start = (HEADER_SIZE + fields_size + 7) & ~7u;
        u32 size = body_start + body_size;
        ok = ok && size <= sizeof bus->in;
        bool is_complete = ok && size <= bus->in_count - start;
        if (is_complete) {
            enum { FIELD_MEMBER = 3, FIELD_REPLY_SERIAL = 5, FIELD_COUNT_MAX = 16 };
            message = (Linux_Dbus_Message){ .type = bytes[1], .bytes = bytes, .size = HEADER_SIZE + fields_size, .at = HEADER_SIZE };
            for (u32 field = 0; field < FIELD_COUNT_MAX && message.at < message.size; field += 1) {
                message.at = MIN((message.at + 7) & ~7u, message.size - 1);
                u8 code = bytes[message.at];
                message.at += 1;
                String type = linux__dbus_read_signature(&message);
                if (string_equals(type, S("u"))) {
                    u32 value = linux__dbus_read_u32(&message);
                    if (code == FIELD_REPLY_SERIAL) message.reply_serial = value;
                } else if (string_equals(type, S("g"))) (void)linux__dbus_read_signature(&message);
                else {
                    u32 count = linux__dbus_read_u32(&message);
                    String value = linux__dbus_read_bytes(&message, count);
                    if (code == FIELD_MEMBER) message.member = value;
                }
            }
            message.at = body_start;
            message.size = size;
            bus->in_read_count = start + size;
        }
    }
    if (!ok) linux__dbus_close(bus);
    return message;
}

static void linux__dbus_send(Linux_Dbus *bus) {
    enum { MSG_NOSIGNAL = 0x4000 };
    bool ok = bus->socket >= 0 && !bus->out_is_too_large && send(bus->socket, bus->out, bus->out_count, MSG_NOSIGNAL) == (ssize_t)bus->out_count;
    if (!ok) linux__dbus_close(bus);
    bus->out_count = 0;
}

static void linux__fatal_error_notify(const char *text) {
    static volatile u32 is_notifying;
    bool notifies = atomic_exchange_u32(&is_notifying, 1) == 0;
    if (notifies) {
        char body[2048] = {0};
        u32 body_count = 0;
        u32 text_count = (u32)cstring_length(text);
        for (u32 i = 0; i < text_count && body_count + 8 < sizeof body; i += 1) {
            char character[] = { text[i], 0 };
            bool is_ascii = (u8)text[i] < 0x80;
            const char *shown = is_ascii ? character : "?";
            if (text[i] == '&') shown = "&amp;";
            if (text[i] == '<') shown = "&lt;";
            if (text[i] == '>') shown = "&gt;";
            u32 count = (u32)cstring_length(shown);
            for (u32 k = 0; k < count; k += 1) body[body_count + k] = shown[k];
            body_count += count;
        }

        static Linux_Dbus bus;
        linux__dbus_connect(&bus);
        linux__dbus_call_begin(&bus, LINUX_DBUS_SERIAL_NOTIFY, (Linux_Dbus_Method){ "org.freedesktop.Notifications", "/org/freedesktop/Notifications", "org.freedesktop.Notifications", "Notify", "susssasa{sv}i" });
        linux__dbus_text(&bus, BASE_APP_NAME);
        linux__dbus_u32(&bus, 0);
        linux__dbus_text(&bus, "dialog-error");
        linux__dbus_text(&bus, BASE_APP_NAME " stopped because of an error");
        linux__dbus_text(&bus, body);
        linux__dbus_u32(&bus, 0);
        {
            enum { URGENCY_CRITICAL = 2, DICTIONARY_ALIGNMENT = 8 };
            linux__dbus_u32(&bus, 0);
            u32 hints_size_at = bus.out_count - (u32)sizeof(u32);
            linux__dbus_bytes(&bus, DICTIONARY_ALIGNMENT, "", 0);
            u32 hints_start = bus.out_count;
            linux__dbus_text(&bus, "urgency");
            linux__dbus_signature(&bus, "y");
            u8 urgency = URGENCY_CRITICAL;
            linux__dbus_bytes(&bus, 1, &urgency, sizeof urgency);
            u32 hints_size = bus.out_count - hints_start;
            linux__dbus_u32_replace(&bus, hints_size_at, hints_size);
        }
        u32 server_chooses_duration = (u32)-1;
        linux__dbus_u32(&bus, server_chooses_duration);
        linux__dbus_call_end(&bus);
        linux__dbus_send(&bus);

        f64 seconds_max = 1.0;
        f64 end_timestamp = time_relative_timestamp() + seconds_max;
        bool is_answered = false;
        META(may_never_end)
        while (!is_answered && bus.socket >= 0 && time_relative_timestamp() < end_timestamp) {
            Linux_Dbus_Message message = linux__dbus_receive(&bus);
            is_answered = message.reply_serial == LINUX_DBUS_SERIAL_NOTIFY;
            if (message.type == 0) {
                enum { WAIT_NANOSECONDS = 50000000 };
                struct timespec timeout = { .tv_nsec = WAIT_NANOSECONDS };
                Linux_pollfd file = { .fd = bus.socket, .events = POLLIN };
                (void)ppoll(&file, 1, &timeout, 0);
            }
        }
        linux__dbus_close(&bus);
    }
}

static void linux__key_press(App_Frame_Info *frame, u32 code) {
    enum { XKB_KEYCODE_OFFSET = 8 };
    App_Key key = code < LINUX_KEY_CODE_CAPACITY ? linux_window.app_key_from_code[code] : App_Key_NIL;
    if (key != App_Key_NIL) app_input_event_push(frame, key, 0, 0);

    xkb_Modifiers shortcut_modifiers = xkb_Modifier_CONTROL | linux_window.keymap.alt_modifiers | linux_window.keymap.super_modifiers;
    bool is_shortcut = !!(linux_window.modifiers & shortcut_modifiers);
    u32 keycode = code + XKB_KEYCODE_OFFSET;
    u32 symbol = xkb_keymap_symbol(&linux_window.keymap, keycode, linux_window.modifiers, linux_window.keyboard_group);
    u32 codepoint = xkb_codepoint_from_symbol(symbol);
    if (codepoint != 0 && !is_shortcut) {
        char utf8[4] = {0};
        u32 count = 0;
        if (codepoint < 0x80) {
            utf8[0] = (char)codepoint;
            count = 1;
        } else if (codepoint < 0x800) {
            utf8[0] = (char)(0xc0 | (codepoint >> 6));
            utf8[1] = (char)(0x80 | (codepoint & 0x3f));
            count = 2;
        } else if (codepoint < 0x10000) {
            utf8[0] = (char)(0xe0 | (codepoint >> 12));
            utf8[1] = (char)(0x80 | ((codepoint >> 6) & 0x3f));
            utf8[2] = (char)(0x80 | (codepoint & 0x3f));
            count = 3;
        } else {
            utf8[0] = (char)(0xf0 | (codepoint >> 18));
            utf8[1] = (char)(0x80 | ((codepoint >> 12) & 0x3f));
            utf8[2] = (char)(0x80 | ((codepoint >> 6) & 0x3f));
            utf8[3] = (char)(0x80 | (codepoint & 0x3f));
            count = 4;
        }
        app_input_event_push(frame, App_Key_NIL, utf8, count);
    }
}

static App_Key linux__app_key_from_code(u32 code) {
    enum { XKB_KEYCODE_OFFSET = 8 };
    u32 keycode = code + XKB_KEYCODE_OFFSET;
    xkb_Modifiers no_modifiers = 0;
    u32 symbol = xkb_keymap_symbol(&linux_window.keymap, keycode, no_modifiers, linux_window.keyboard_group);
    App_Key key = App_Key_NIL;
    switch (symbol) { // https://gitlab.freedesktop.org/xorg/proto/xorgproto/-/blob/master/include/X11/keysymdef.h
        case 0xff08: key = App_Key_BACKSPACE; break;
        case 0xff09: case 0xfe20: key = App_Key_TAB; break;
        case 0xff0d: case 0xff8d: key = App_Key_RETURN; break;
        case 0xff1b: key = App_Key_ESCAPE; break;
        case 0xff50: case 0xff95: key = App_Key_HOME; break;
        case 0xff51: case 0xff96: key = App_Key_LEFT; break;
        case 0xff52: case 0xff97: key = App_Key_UP; break;
        case 0xff53: case 0xff98: key = App_Key_RIGHT; break;
        case 0xff54: case 0xff99: key = App_Key_DOWN; break;
        case 0xff55: case 0xff9a: key = App_Key_PAGE_UP; break;
        case 0xff56: case 0xff9b: key = App_Key_PAGE_DOWN; break;
        case 0xff57: case 0xff9c: key = App_Key_END; break;
        case 0xff63: case 0xff9e: key = App_Key_INSERT; break;
        case 0xffff: case 0xff9f: key = App_Key_DELETE; break;
        case 0xffe1: case 0xffe2: key = App_Key_SHIFT; break;
        case 0xffe3: case 0xffe4: key = App_Key_CONTROL; break;
        case 0xffe7: case 0xffe8: case 0xffe9: case 0xffea: key = App_Key_ALT; break;
        case 0xffeb: case 0xffec: key = App_Key_SUPER; break;
        default: {
            bool is_function_key = 0xffbe <= symbol && symbol <= 0xffd5;
            bool is_letter = 'a' <= symbol && symbol <= 'z';
            bool is_digit = '0' <= symbol && symbol <= '9';
            bool is_same = is_digit || symbol == ' ' || symbol == '-' || symbol == '=';
            if (is_function_key) key = (App_Key)(symbol - 0xffbe + (u32)App_Key_F1);
            else if (is_letter) key = (App_Key)(symbol - 'a' + 'A');
            else if (is_same) key = (App_Key)symbol;
            else {
                static const char us_key_from_code[] = {
                    [2] = '1', [3] = '2', [4] = '3', [5] = '4', [6] = '5', [7] = '6', [8] = '7', [9] = '8', [10] = '9', [11] = '0',
                    [16] = 'Q', [17] = 'W', [18] = 'E', [19] = 'R', [20] = 'T', [21] = 'Y', [22] = 'U', [23] = 'I', [24] = 'O', [25] = 'P',
                    [30] = 'A', [31] = 'S', [32] = 'D', [33] = 'F', [34] = 'G', [35] = 'H', [36] = 'J', [37] = 'K', [38] = 'L',
                    [44] = 'Z', [45] = 'X', [46] = 'C', [47] = 'V', [48] = 'B', [49] = 'N', [50] = 'M',
                };
                if (code < COUNT_OF(us_key_from_code)) key = (App_Key)us_key_from_code[code];
            }
        } break;
    }
    return key;
}

static u32 linux__utf8_count_that_fits(const char *text, u32 text_count) {
    u32 kept_count = MIN(text_count, (u32)APP_COMPOSITION_TEXT_CAPACITY);
    if (kept_count < text_count) while (kept_count > 0 && ((u8)text[kept_count] & 0xc0) == 0x80) kept_count -= 1;
    return kept_count;
}

static void wayland_events_read(Platform *platform) {
    enum { SOL_SOCKET = 1, SCM_RIGHTS = 1, MSG_DONTWAIT = 0x40, MSG_CMSG_CLOEXEC = 0x40000000 };
    struct { Linux_cmsghdr header; int files[2 * WAYLAND_FILE_CAPACITY]; } control = {0};
    Linux_iovec bytes = { .iov_base = wayland.in + wayland.in_size, .iov_len = sizeof wayland.in - wayland.in_size };
    Linux_msghdr message = { .msg_iov = &bytes, .msg_iovlen = 1, .msg_control = &control, .msg_controllen = sizeof control };
    ssize_t read_size = recvmsg(wayland.socket, &message, MSG_DONTWAIT | MSG_CMSG_CLOEXEC);
    enum { EINTR = 4, EAGAIN = 11 };
    bool nothing_is_there = errno == EINTR || errno == EAGAIN;
    bool must_retry_later = read_size < 0 && nothing_is_there;
    if (read_size > 0) wayland.in_size += (u32)read_size;
    else if (!must_retry_later) wayland.is_disconnected = true;

    bool has_files = read_size > 0 && message.msg_controllen >= sizeof control.header && control.header.cmsg_level == SOL_SOCKET && control.header.cmsg_type == SCM_RIGHTS;
    u64 file_count = has_files ? (control.header.cmsg_len - sizeof control.header) / sizeof(int) : 0;
    for (u64 i = 0; i < file_count; i += 1) {
        ensure(wayland.in_file_count < COUNT_OF(wayland.in_files));
        wayland.in_files[wayland.in_file_count] = control.files[i];
        wayland.in_file_count += 1;
    }

    enum { HEADER_SIZE = 8 };
    u32 offset = 0;
    bool has_whole_event = true;
    for (u32 event_number = 0; event_number < sizeof wayland.in / HEADER_SIZE && has_whole_event; event_number += 1) {
        u32 size_left = wayland.in_size - offset;
        const u32 *event = (const u32 *)(const void *)(wayland.in + offset);
        u32 event_size = size_left >= HEADER_SIZE ? event[1] >> 16 : 0;
        has_whole_event = event_size >= HEADER_SIZE && event_size <= size_left;
        if (has_whole_event) {
            u32 opcode = event[1] & 0xffff;
            const u32 *words = &event[2];
            App_Frame_Info *frame = &platform->frame;
            u32 id = event[0];
            Wayland_Object object = id < WAYLAND_ID_CAPACITY ? (Wayland_Object)wayland.object_from_id[id] : Wayland_Object_NONE;
            switch (object) {
                case Wayland_Object_DISPLAY: {
                    if (opcode == WL_DISPLAY_EVENT_ERROR) {
                        u32 failed_object = words[0] < WAYLAND_ID_CAPACITY ? (u32)wayland.object_from_id[words[0]] : 0;
                        panic("Wayland error %u from object %u: %s", words[1], failed_object, (const char *)&words[3]);
                    }
                    if (opcode == WL_DISPLAY_EVENT_DELETE_ID && words[0] < WAYLAND_ID_CAPACITY) {
                        wayland.object_from_id[words[0]] = (u8)Wayland_Object_NONE;
                        wayland.free_ids[wayland.free_id_count] = words[0];
                        wayland.free_id_count += 1;
                    }
                } break;
                case Wayland_Object_REGISTRY: {
                    const char *interface = (const char *)&words[2];
                    u32 version = words[2 + (words[1] + 3) / 4];
                    for (Wayland_Object global = 0; opcode == WL_REGISTRY_EVENT_GLOBAL && global < Wayland_Object_COUNT; global += 1) {
                        const Wayland_Global *wanted = &wayland_globals[global];
                        bool is_wanted = wanted->interface != 0 && wayland.ids[global] == 0 && cstring_equals(wanted->interface, interface);
                        if (is_wanted) {
                            wayland_request_begin(wayland.ids[Wayland_Object_REGISTRY], WL_REGISTRY_BIND);
                            u32 name = words[0];
                            wayland_request_words(&name, 1);
                            wayland_request_text(interface);
                            u32 version_and_id[] = { MIN(version, wanted->version_max), wayland_id_new(global) };
                            wayland_request_words(version_and_id, COUNT_OF(version_and_id));
                            wayland_request_end();
                        }
                    }
                } break;
                case Wayland_Object_SYNC_CALLBACK: wayland.sync_is_done = true; break;
                case Wayland_Object_FRAME_CALLBACK: wayland.ids[Wayland_Object_FRAME_CALLBACK] = 0; break;
                case Wayland_Object_DMABUF_FEEDBACK: {
                    if (opcode == ZWP_LINUX_DMABUF_FEEDBACK_V1_EVENT_FORMAT_TABLE && wayland.in_file_count > 0) {
                        enum { PROT_READ = 0x1, MAP_PRIVATE = 0x02 };
                        int file = wayland_file_take();
                        void *memory = mmap(0, words[0], PROT_READ, MAP_PRIVATE, file, 0);
                        bool map_ok = memory != (void *)-1;
                        if (map_ok) {
                            linux_window.dmabuf_formats = memory;
                            linux_window.dmabuf_format_count = words[0] / sizeof(Linux_Dmabuf_Format);
                        }
                        (void)close(file);
                    }
                    if (opcode == ZWP_LINUX_DMABUF_FEEDBACK_V1_EVENT_MAIN_DEVICE) memcpy(&linux_window.main_device, &words[1], sizeof linux_window.main_device);
                } break;
                case Wayland_Object_XDG_WM_BASE: if (opcode == XDG_WM_BASE_EVENT_PING) WAYLAND_REQUEST(id, XDG_WM_BASE_PONG, words[0]); break;
                case Wayland_Object_XDG_TOPLEVEL: {
                    if (opcode == XDG_TOPLEVEL_EVENT_CLOSE) platform->should_quit = true;
                    if (opcode == XDG_TOPLEVEL_EVENT_CONFIGURE_BOUNDS && !linux_window.is_configured) {
                        f32 bound_width = (f32)words[0];
                        f32 bound_height = (f32)words[1];
                        if (bound_width > 0) linux_window.width_logical = MIN(linux_window.width_logical, bound_width);
                        if (bound_height > 0) linux_window.height_logical = MIN(linux_window.height_logical, bound_height);
                    }
                    if (opcode == XDG_TOPLEVEL_EVENT_CONFIGURE) {
                        linux_window.configured_width = (i32)words[0];
                        linux_window.configured_height = (i32)words[1];
                        linux_window.configured_is_maximised = false;
                        linux_window.configured_is_hidden = false;
                        u32 state_count = words[2] / (u32)sizeof(u32);
                        for (u32 i = 0; i < state_count; i += 1) {
                            u32 state = words[3 + i];
                            if (state == XDG_TOPLEVEL_STATE_MAXIMIZED || state == XDG_TOPLEVEL_STATE_FULLSCREEN) linux_window.configured_is_maximised = true;
                            if (state == XDG_TOPLEVEL_STATE_SUSPENDED) linux_window.configured_is_hidden = true;
                        }
                    }
                } break;
                case Wayland_Object_XDG_SURFACE: {
                    if (opcode == XDG_SURFACE_EVENT_CONFIGURE) {
                        static f32 restored_width;
                        static f32 restored_height;
                        bool was_maximised = frame->window_is_maximised;
                        bool becomes_maximised = linux_window.configured_is_maximised && !was_maximised;
                        if (becomes_maximised) {
                            restored_width = linux_window.width_logical;
                            restored_height = linux_window.height_logical;
                        }
                        bool size_is_given = linux_window.configured_width > 0 && linux_window.configured_height > 0;
                        bool is_restored_by_us = was_maximised && !linux_window.configured_is_maximised && !size_is_given;
                        if (size_is_given) {
                            linux_window.width_logical = (f32)linux_window.configured_width;
                            linux_window.height_logical = (f32)linux_window.configured_height;
                        }
                        if (is_restored_by_us) {
                            linux_window.width_logical = restored_width;
                            linux_window.height_logical = restored_height;
                        }
                        frame->window_is_maximised = linux_window.configured_is_maximised;
                        frame->window_is_hidden = linux_window.configured_is_hidden;
                        linux_window.is_configured = true;
                        linux_window.configure_serial = words[0];
                        linux_window.configure_must_be_acknowledged = true;
                        linux_window.events_need_frame = true;
                    }
                } break;
                case Wayland_Object_SURFACE: {
                    bool has_fractional_scale = wayland.ids[Wayland_Object_FRACTIONAL_SCALE] != 0;
                    if (opcode == WL_SURFACE_EVENT_PREFERRED_BUFFER_SCALE && !has_fractional_scale) {
                        linux_window.scale = (f32)MAX(words[0], 1);
                        linux_window.events_need_frame = true;
                    }
                } break;
                case Wayland_Object_FRACTIONAL_SCALE: {
                    if (opcode == WP_FRACTIONAL_SCALE_V1_EVENT_PREFERRED_SCALE) {
                        f32 parts_per_scale = 120.f;
                        linux_window.scale = (f32)words[0] / parts_per_scale;
                        linux_window.events_need_frame = true;
                    }
                } break;
                case Wayland_Object_BUFFER: {
                    for (u32 i = 0; i < LINUX_WINDOW_BUFFER_CAPACITY; i += 1) if (linux_window.buffers[i].id == id) linux_window.buffers[i].is_held_by_compositor = false;
                } break;
                case Wayland_Object_SEAT: {
                    if (opcode == WL_SEAT_EVENT_CAPABILITIES) {
                        bool has_pointer = !!(words[0] & WL_SEAT_CAPABILITY_POINTER);
                        bool makes_pointer = has_pointer && wayland.ids[Wayland_Object_POINTER] == 0;
                        if (makes_pointer) {
                            WAYLAND_REQUEST(id, WL_SEAT_GET_POINTER, wayland_id_new(Wayland_Object_POINTER));
                            u32 manager = wayland.ids[Wayland_Object_CURSOR_SHAPE_MANAGER];
                            if (manager != 0) WAYLAND_REQUEST(manager, WP_CURSOR_SHAPE_MANAGER_V1_GET_POINTER, wayland_id_new(Wayland_Object_CURSOR_SHAPE_DEVICE), wayland.ids[Wayland_Object_POINTER]);
                        }
                        bool has_keyboard = !!(words[0] & WL_SEAT_CAPABILITY_KEYBOARD);
                        bool makes_keyboard = has_keyboard && wayland.ids[Wayland_Object_KEYBOARD] == 0;
                        if (makes_keyboard) WAYLAND_REQUEST(id, WL_SEAT_GET_KEYBOARD, wayland_id_new(Wayland_Object_KEYBOARD));
                    }
                } break;
                case Wayland_Object_POINTER: {
                    bool is_enter = opcode == WL_POINTER_EVENT_ENTER;
                    if (is_enter) {
                        linux_window.pointer_enter_serial = words[0];
                        linux_window.pointer_is_in_window = words[1] == wayland.ids[Wayland_Object_SURFACE];
                        linux_window.pointer_is_in_resize_border = words[1] == wayland.ids[Wayland_Object_RESIZE_BORDER_SURFACE];
                    }
                    f32 fixed_point_one = 256.f;
                    bool is_motion = opcode == WL_POINTER_EVENT_MOTION;
                    if (is_enter || is_motion) {
                        u32 first_word = is_enter ? 2 : 1;
                        linux_window.pointer_position_logical = (V2){ .x = (f32)(i32)words[first_word] / fixed_point_one, .y = (f32)(i32)words[first_word + 1] / fixed_point_one };
                        if (linux_window.pointer_is_in_resize_border) {
                            linux_window.pointer_position_logical.x -= (f32)LINUX_RESIZE_BORDER_SIZE_LOGICAL;
                            linux_window.pointer_position_logical.y -= (f32)LINUX_RESIZE_BORDER_SIZE_LOGICAL;
                        }
                        if (linux_window.pointer_is_in_window) {
                            V2 position = linux_window.pointer_position_logical;
                            frame->mouse_position_read_without_redraw_on_move = (V2){ .x = position.x * linux_window.scale, .y = position.y * linux_window.scale };
                            linux_window.had_mouse_moves = true;
                        }
                        linux__cursor_update(platform, is_enter);

                        V2 press = linux_window.title_bar_press_position_logical;
                        f32 drag_distance_logical = 4.f;
                        bool has_dragged = fabsf(linux_window.pointer_position_logical.x - press.x) + fabsf(linux_window.pointer_position_logical.y - press.y) > drag_distance_logical;
                        if (linux_window.title_bar_is_pressed && has_dragged) {
                            WAYLAND_REQUEST(wayland.ids[Wayland_Object_XDG_TOPLEVEL], XDG_TOPLEVEL_MOVE, wayland.ids[Wayland_Object_SEAT], linux_window.last_input_serial);
                            linux_window.title_bar_is_pressed = false;
                        }
                    }
                    if (opcode == WL_POINTER_EVENT_LEAVE) {
                        linux_window.pointer_is_in_window = false;
                        linux_window.pointer_is_in_resize_border = false;
                        linux_window.title_bar_is_pressed = false;
                        frame->mouse_position_read_without_redraw_on_move = (V2){ .x = -1.f, .y = -1.f };
                        memset(frame->mouse_down, 0, sizeof frame->mouse_down);
                        linux_window.events_need_frame = true;
                    }
                    if (opcode == WL_POINTER_EVENT_BUTTON) {
                        enum { BTN_LEFT = 0x110, BTN_RIGHT = 0x111, BTN_MIDDLE = 0x112 }; // linux/input-event-codes.h
                        u32 serial = words[0];
                        u32 code = words[2];
                        bool is_down = words[3] != 0;
                        linux_window.last_input_serial = serial;
                        linux_window.events_need_frame = true;

                        u32 seat = wayland.ids[Wayland_Object_SEAT];
                        u32 toplevel = wayland.ids[Wayland_Object_XDG_TOPLEVEL];
                        V2 position = linux_window.pointer_position_logical;
                        if (linux_window.pointer_is_in_resize_border && is_down && code == BTN_LEFT) {
                            WAYLAND_REQUEST(toplevel, XDG_TOPLEVEL_RESIZE, seat, serial, linux__resize_edges());
                        }

                        const Window_Title_Bar *title_bar = &platform->window_title_bar;
                        V2 point = frame->mouse_position_read_without_redraw_on_move;
                        bool is_on_title_bar = platform->window_title_bar_is_drawn_by_app && linux_window.pointer_is_in_window && calc_intersect_point_in_rectangle(point, title_bar->rectangle);
                        for (u8 i = 0; i < title_bar->client_rectangle_count; i += 1) is_on_title_bar = is_on_title_bar && !calc_intersect_point_in_rectangle(point, title_bar->client_rectangles[i]);
                        V4 title_bar_buttons[] = { title_bar->button_minimise, title_bar->button_maximise, title_bar->button_close };
                        for (u32 i = 0; i < COUNT_OF(title_bar_buttons); i += 1) is_on_title_bar = is_on_title_bar && !calc_intersect_point_in_rectangle(point, title_bar_buttons[i]);

                        App_Mouse_Button button = App_Mouse_Button_LEFT;
                        if (code == BTN_RIGHT) button = App_Mouse_Button_RIGHT;
                        if (code == BTN_MIDDLE) button = App_Mouse_Button_MIDDLE;
                        bool is_known_button = code == BTN_LEFT || code == BTN_RIGHT || code == BTN_MIDDLE;
                        bool reaches_app = linux_window.pointer_is_in_window && is_known_button;
                        if (reaches_app && is_down) frame->mouse_clicked[button] = !frame->mouse_down[button];
                        if (reaches_app && !is_on_title_bar) frame->mouse_down[button] = is_down;
                        if (!is_down && is_known_button) frame->mouse_down[button] = false;

                        if (!is_down) linux_window.title_bar_is_pressed = false;
                        if (is_on_title_bar && is_down && code == BTN_LEFT) {
                            f64 now = time_relative_timestamp();
                            bool is_double_click = now - linux_window.title_bar_press_timestamp <= (f64)frame->double_click_seconds;
                            if (is_double_click) wayland_request(toplevel, frame->window_is_maximised ? XDG_TOPLEVEL_UNSET_MAXIMIZED : XDG_TOPLEVEL_SET_MAXIMIZED, 0, 0);
                            linux_window.title_bar_is_pressed = !is_double_click;
                            linux_window.title_bar_press_position_logical = position;
                            linux_window.title_bar_press_timestamp = is_double_click ? 0 : now;
                        }
                        if (is_on_title_bar && is_down && code == BTN_RIGHT) WAYLAND_REQUEST(toplevel, XDG_TOPLEVEL_SHOW_WINDOW_MENU, seat, serial, (u32)(i32)position.x, (u32)(i32)position.y);
                    }
                    if (opcode == WL_POINTER_EVENT_AXIS) {
                        enum { WL_POINTER_AXIS_VERTICAL_SCROLL = 0 };
                        if (words[1] == WL_POINTER_AXIS_VERTICAL_SCROLL) linux_window.smooth_scroll_logical += (f32)(i32)words[2] / fixed_point_one;
                    }
                    if (opcode == WL_POINTER_EVENT_AXIS_VALUE120) {
                        enum { WL_POINTER_AXIS_VERTICAL_SCROLL = 0 };
                        if (words[0] == WL_POINTER_AXIS_VERTICAL_SCROLL) {
                            f32 value_per_step = 120.f;
                            linux_window.wheel_steps += (f32)(i32)words[1] / value_per_step;
                        }
                        linux_window.has_wheel_steps = true;
                    }
                    if (opcode == WL_POINTER_EVENT_FRAME) {
                        f32 logical_distance_per_step = 60.f;
                        f32 steps = linux_window.has_wheel_steps ? -linux_window.wheel_steps : -linux_window.smooth_scroll_logical / logical_distance_per_step;
                        if (frame->key_down[App_Key_CONTROL]) frame->zoom_doublings += steps * APP_ZOOM_DOUBLINGS_PER_WHEEL_STEP;
                        else frame->scroll += steps;
                        if (steps != 0.f) linux_window.events_need_frame = true;
                        linux_window.wheel_steps = 0;
                        linux_window.smooth_scroll_logical = 0;
                        linux_window.has_wheel_steps = false;
                    }
                } break;
                case Wayland_Object_KEYBOARD: {
                    if (opcode == WL_KEYBOARD_EVENT_KEYMAP && wayland.in_file_count > 0) {
                        enum { WL_KEYBOARD_KEYMAP_FORMAT_XKB_V1 = 1, PROT_READ = 0x1, MAP_PRIVATE = 0x02 };
                        int file = wayland_file_take();
                        void *memory = words[0] == WL_KEYBOARD_KEYMAP_FORMAT_XKB_V1 ? mmap(0, words[1], PROT_READ, MAP_PRIVATE, file, 0) : (void *)-1;
                        bool map_ok = memory != (void *)-1;
                        if (map_ok) {
                            static const xkb_Keymap keymap_empty;
                            linux_window.keymap = keymap_empty;

                            static struct { char name[XKB_KEYMAP_NAME_CAPACITY]; u32 keycode; } key_names[2 * XKB_KEYMAP_MAX_KEYCODES];
                            enum { KEY_NAME_CAPACITY = sizeof key_names / sizeof *key_names };
                            static xkb_Modifiers modifiers_from_keycode[XKB_KEYMAP_MAX_KEYCODES];
                            static u32 virtual_modifiers_from_keycode[XKB_KEYMAP_MAX_KEYCODES];
                            for (u32 i = 0; i < XKB_KEYMAP_MAX_KEYCODES; i += 1) {
                                modifiers_from_keycode[i] = 0;
                                virtual_modifiers_from_keycode[i] = 0;
                            }

                            typedef enum { Section_NONE, Section_KEYCODES, Section_TYPES, Section_COMPATIBILITY, Section_SYMBOLS } Section;
                            enum { SECTION_DEPTH = 2 };

                            const char *text = memory;
                            u64 text_size = words[1];
                            xkb__Parser parser = { .next = text, .end = text + text_size, .text_size = text_size };
                            xkb__token_next(&parser);
                            u32 key_name_count = 0;
                            xkb__Virtual_Modifiers virtual_modifiers = {0};
                            u32 key_count = 0;
                            Section section = Section_NONE;
                            u32 depth = 0;
                            xkb_Keymap *keymap = &linux_window.keymap;
                            for (u64 section_token_number = 0; section_token_number < text_size && parser.token.kind != xkb__Token_Kind_END; section_token_number += 1) {
                                bool is_in_section = depth == SECTION_DEPTH;
                                if (xkb__token_is(&parser, "{")) depth += 1;
                                if (xkb__token_is(&parser, "}") && depth > 0) depth -= 1;
                                if (xkb__token_is(&parser, "xkb_keycodes")) section = Section_KEYCODES;
                                if (xkb__token_is(&parser, "xkb_types")) section = Section_TYPES;
                                if (xkb__token_is(&parser, "xkb_compatibility") || xkb__token_is(&parser, "xkb_compat")) section = Section_COMPATIBILITY;
                                if (xkb__token_is(&parser, "xkb_symbols")) section = Section_SYMBOLS;

                                if (is_in_section && section == Section_KEYCODES) {
                                    bool is_key = parser.token.kind == xkb__Token_Kind_KEY_NAME;
                                    bool is_alias = xkb__token_is(&parser, "alias");
                                    if (is_alias) xkb__token_next(&parser);
                                    if (is_key || is_alias) {
                                        xkb__Token name = parser.token;
                                        xkb__skip_to(&parser, "=");
                                        xkb__token_next(&parser);
                                        u32 keycode = parser.token.number;
                                        for (u32 i = 0; is_alias && i < key_name_count; i += 1) if (xkb__text_equals(parser.token.start, parser.token.size, key_names[i].name)) keycode = key_names[i].keycode;
                                        if (keycode != 0 && keycode < XKB_KEYMAP_MAX_KEYCODES && key_name_count < KEY_NAME_CAPACITY) {
                                            xkb__name_copy(key_names[key_name_count].name, name);
                                            key_names[key_name_count].keycode = keycode;
                                            key_name_count += 1;
                                        }
                                    }
                                }

                                if (is_in_section && section == Section_TYPES && xkb__token_is(&parser, "virtual_modifiers")) {
                                    for (u64 token_number = 0; token_number < text_size && parser.token.kind != xkb__Token_Kind_END && !xkb__token_is(&parser, ";"); token_number += 1) {
                                        xkb__token_next(&parser);
                                        bool has_room = virtual_modifiers.count < XKB__MAX_VIRTUAL_MODIFIERS;
                                        if (parser.token.kind == xkb__Token_Kind_WORD && has_room) {
                                            xkb__name_copy(virtual_modifiers.names[virtual_modifiers.count], parser.token);
                                            virtual_modifiers.count += 1;
                                        }
                                        if (parser.token.kind == xkb__Token_Kind_NUMBER && virtual_modifiers.count > 0) virtual_modifiers.masks[virtual_modifiers.count - 1] = (xkb_Modifiers)parser.token.number;
                                    }
                                }

                                bool is_consumed = false;
                                if (is_in_section && section == Section_TYPES && xkb__token_is(&parser, "type") && keymap->type_count < XKB_KEYMAP_MAX_TYPES) {
                                    xkb_Type *type = &keymap->types[keymap->type_count];
                                    keymap->type_count += 1;
                                    xkb__token_next(&parser);
                                    xkb__name_copy(type->name, parser.token);
                                    for (u64 token_number = 0; token_number < text_size && parser.token.kind != xkb__Token_Kind_END && !xkb__token_is(&parser, "}"); token_number += 1) {
                                        bool is_modifiers = xkb__token_is(&parser, "modifiers");
                                        bool is_map = xkb__token_is(&parser, "map");
                                        bool is_preserve = xkb__token_is(&parser, "preserve");
                                        if (is_modifiers) {
                                            xkb__skip_to(&parser, "=");
                                            xkb__token_next(&parser);
                                            type->modifiers = xkb__modifiers_parse(&parser, &virtual_modifiers);
                                        }
                                        if (is_map) {
                                            xkb__skip_to(&parser, "[");
                                            xkb__token_next(&parser);
                                            xkb_Modifiers entry_modifiers = xkb__modifiers_parse(&parser, &virtual_modifiers);
                                            xkb__skip_to(&parser, "=");
                                            xkb__token_next(&parser);
                                            u32 level = parser.token.number;
                                            if (parser.token.kind == xkb__Token_Kind_WORD) level = (u32)(parser.token.start[parser.token.size - 1] - '0');
                                            bool level_fits = 0 < level && level <= XKB_KEYMAP_MAX_LEVELS;
                                            if (level_fits && type->entry_count < XKB_KEYMAP_MAX_TYPE_ENTRIES) {
                                                type->entry_modifiers[type->entry_count] = entry_modifiers;
                                                type->entry_levels[type->entry_count] = (u8)(level - 1);
                                                type->entry_count += 1;
                                            }
                                        }
                                        if (is_preserve) {
                                            xkb__skip_to(&parser, "[");
                                            xkb__token_next(&parser);
                                            xkb_Modifiers entry_modifiers = xkb__modifiers_parse(&parser, &virtual_modifiers);
                                            xkb__skip_to(&parser, "=");
                                            xkb__token_next(&parser);
                                            bool preserves_lock = !!(xkb__modifiers_parse(&parser, &virtual_modifiers) & xkb_Modifier_LOCK);
                                            u32 entry_count = type->entry_count;
                                            for (u32 i = 0; i < entry_count; i += 1) if (type->entry_modifiers[i] == entry_modifiers) type->entry_preserves_lock[i] = preserves_lock;
                                        }
                                        xkb__token_next(&parser);
                                    }
                                    is_consumed = true;
                                }

                                if (is_in_section && section == Section_SYMBOLS && xkb__token_is(&parser, "key")) {
                                    xkb__token_next(&parser);
                                    u32 keycode = 0;
                                    for (u32 i = 0; i < key_name_count; i += 1) if (xkb__text_equals(parser.token.start, parser.token.size, key_names[i].name)) keycode = key_names[i].keycode;

                                    typedef enum { Field_SYMBOLS, Field_TYPE, Field_REPEAT, Field_VIRTUAL_MODIFIERS, Field_OTHER } Field;
                                    xkb__skip_to(&parser, "{");
                                    xkb__token_next(&parser);
                                    bool ends = false;
                                    Field field = Field_SYMBOLS;
                                    bool field_has_group = false;
                                    u32 group = 0;
                                    u32 group_count = 0;
                                    u32 level_counts[XKB_KEYMAP_MAX_GROUPS] = {0};
                                    bool has_type[XKB_KEYMAP_MAX_GROUPS] = {0};
                                    bool is_after_equals = false;
                                    bool is_in_list = false;
                                    u32 symbols_in_level = 0;
                                    bool is_in_level_list = false;
                                    for (u64 token_number = 0; token_number < text_size && parser.token.kind != xkb__Token_Kind_END && !ends; token_number += 1) {
                                        xkb__Token token = parser.token;
                                        bool is_value = is_after_equals && !is_in_list;
                                        if (is_in_list) {
                                            bool is_symbol = token.kind == xkb__Token_Kind_WORD || token.kind == xkb__Token_Kind_NUMBER;
                                            bool fits = field == Field_SYMBOLS && group < XKB_KEYMAP_MAX_GROUPS && level_counts[group] < XKB_KEYMAP_MAX_LEVELS;
                                            if (is_symbol && fits && symbols_in_level == 0) keymap->symbols[keycode][group][level_counts[group]] = xkb__symbol_from_token(token);
                                            if (is_symbol) symbols_in_level += 1;
                                            if (xkb__token_is(&parser, "{")) is_in_level_list = true;
                                            if (xkb__token_is(&parser, "}")) is_in_level_list = false;
                                            bool is_level_comma = xkb__token_is(&parser, ",") && !is_in_level_list;
                                            bool ends_level = is_level_comma || xkb__token_is(&parser, "]");
                                            if (ends_level) {
                                                if (fits && symbols_in_level > 0) level_counts[group] += 1;
                                                symbols_in_level = 0;
                                            }
                                            if (xkb__token_is(&parser, "]")) {
                                                is_in_list = false;
                                                is_after_equals = false;
                                                if (field == Field_SYMBOLS) {
                                                    group += 1;
                                                    if (group > group_count) group_count = group;
                                                }
                                                field = Field_SYMBOLS;
                                                field_has_group = false;
                                            }
                                        } else if (xkb__token_is(&parser, "[")) {
                                            bool is_index = field_has_group && !is_after_equals;
                                            if (is_index) {
                                                xkb__token_next(&parser);
                                                u32 number = parser.token.number;
                                                if (parser.token.kind == xkb__Token_Kind_WORD) number = (u32)(parser.token.start[parser.token.size - 1] - '0');
                                                group = 0 < number && number <= XKB_KEYMAP_MAX_GROUPS ? number - 1 : 0;
                                                xkb__skip_to(&parser, "]");
                                            } else is_in_list = true;
                                        } else if (xkb__token_is(&parser, "=")) is_after_equals = true;
                                        else if (is_value && field == Field_TYPE) {
                                            keymap->type_indices[keycode][group] = (u8)xkb__type_index(keymap, token.start, token.size);
                                            has_type[group] = true;
                                            is_after_equals = false;
                                        } else if (is_value && field == Field_REPEAT) {
                                            keymap->never_repeats[keycode] = xkb__token_is(&parser, "No") || xkb__token_is(&parser, "no") || xkb__token_is(&parser, "False") || xkb__token_is(&parser, "false");
                                            is_after_equals = false;
                                        } else if (is_value && field == Field_VIRTUAL_MODIFIERS && token.kind == xkb__Token_Kind_WORD) {
                                            for (u32 i = 0; i < virtual_modifiers.count; i += 1) if (xkb__token_is(&parser, virtual_modifiers.names[i])) virtual_modifiers_from_keycode[keycode] |= 1u << i;
                                        } else if (xkb__token_is(&parser, ",")) {
                                            field = Field_SYMBOLS;
                                            field_has_group = false;
                                            is_after_equals = false;
                                        } else if (xkb__token_is(&parser, "}")) ends = true;
                                        else if (token.kind == xkb__Token_Kind_WORD && !is_after_equals) {
                                            field = Field_OTHER;
                                            if (xkb__token_is(&parser, "symbols")) field = Field_SYMBOLS;
                                            if (xkb__token_is(&parser, "type")) field = Field_TYPE;
                                            if (xkb__token_is(&parser, "repeat")) field = Field_REPEAT;
                                            if (xkb__token_is(&parser, "virtualMods") || xkb__token_is(&parser, "virtualmodifiers") || xkb__token_is(&parser, "vmods")) field = Field_VIRTUAL_MODIFIERS;
                                            field_has_group = true;
                                            if (field == Field_TYPE) group = 0;
                                        }
                                        if (!ends) xkb__token_next(&parser);
                                    }

                                    if (keycode != 0) {
                                        keymap->group_counts[keycode] = (u8)(group_count < XKB_KEYMAP_MAX_GROUPS ? group_count : XKB_KEYMAP_MAX_GROUPS);
                                        key_count += 1;
                                    }
                                    u32 used_group_count = keymap->group_counts[keycode];
                                    for (u32 group_index = 0; group_index < used_group_count; group_index += 1) if (!has_type[group_index]) {
                                        const u32 *symbols = keymap->symbols[keycode][group_index];
                                        u32 level_count = level_counts[group_index];
                                        bool is_keypad = false;
                                        for (u32 level = 0; level < level_count; level += 1) {
                                            bool is_keypad_symbol = 0xff80 <= symbols[level] && symbols[level] <= 0xffbd;
                                            is_keypad = is_keypad || is_keypad_symbol;
                                        }
                                        bool is_alphabetic = level_count >= 2 && xkb__is_lower_and_upper(symbols[0], symbols[1]);
                                        const char *name = "ONE_LEVEL";
                                        if (level_count == 2) name = is_alphabetic ? "ALPHABETIC" : is_keypad ? "KEYPAD" : "TWO_LEVEL";
                                        if (level_count > 2) {
                                            bool is_alphabetic_twice = is_alphabetic && level_count >= 4 && xkb__is_lower_and_upper(symbols[2], symbols[3]);
                                            name = is_alphabetic_twice ? "FOUR_LEVEL_ALPHABETIC" : is_alphabetic ? "FOUR_LEVEL_SEMIALPHABETIC" : is_keypad ? "FOUR_LEVEL_KEYPAD" : "FOUR_LEVEL";
                                        }
                                        u32 name_size = 0;
                                        while (name_size < XKB_KEYMAP_NAME_CAPACITY && name[name_size] != 0) name_size += 1;
                                        keymap->type_indices[keycode][group_index] = (u8)xkb__type_index(keymap, name, name_size);
                                    }
                                    is_consumed = true;
                                }

                                if (is_in_section && section == Section_SYMBOLS && xkb__token_is(&parser, "modifier_map")) {
                                    xkb__token_next(&parser);
                                    static const xkb__Virtual_Modifiers no_virtual_modifiers;
                                    xkb_Modifiers modifiers = xkb__modifiers_parse(&parser, &no_virtual_modifiers);
                                    for (u64 token_number = 0; token_number < text_size && parser.token.kind != xkb__Token_Kind_END && !xkb__token_is(&parser, "}"); token_number += 1) {
                                        u32 symbol = xkb__symbol_from_token(parser.token);
                                        if (parser.token.kind == xkb__Token_Kind_KEY_NAME) {
                                            for (u32 i = 0; i < key_name_count; i += 1) if (xkb__text_equals(parser.token.start, parser.token.size, key_names[i].name)) modifiers_from_keycode[key_names[i].keycode] |= modifiers;
                                        } else if (symbol != 0) {
                                            for (u32 keycode = 0; keycode < XKB_KEYMAP_MAX_KEYCODES; keycode += 1) if (keymap->symbols[keycode][0][0] == symbol) modifiers_from_keycode[keycode] |= modifiers;
                                        }
                                        xkb__token_next(&parser);
                                    }
                                    is_consumed = true;
                                }

                                if (!is_consumed || parser.token.kind != xkb__Token_Kind_END) xkb__token_next(&parser);
                            }

                            typedef struct { const char *name; u32 first_symbol; u32 last_symbol; } Virtual_Modifier_Symbols;
                            for (u32 keycode = 0; keycode < XKB_KEYMAP_MAX_KEYCODES; keycode += 1) if (modifiers_from_keycode[keycode] != 0) {
                                for (u32 i = 0; i < virtual_modifiers.count; i += 1) if (virtual_modifiers_from_keycode[keycode] & (1u << i)) virtual_modifiers.masks[i] |= modifiers_from_keycode[keycode];
                                for (u32 level = 0; level < XKB_KEYMAP_MAX_LEVELS; level += 1) {
                                    static const Virtual_Modifier_Symbols symbols_of_virtual_modifiers[] = {
                                        { "Alt",        0xffe9, 0xffea },
                                        { "AltGr",      0xff7e, 0xff7e },
                                        { "LevelFive",  0xfe11, 0xfe11 },
                                        { "LevelThree", 0xfe03, 0xfe03 },
                                        { "Meta",       0xffe7, 0xffe8 },
                                        { "NumLock",    0xff7f, 0xff7f },
                                        { "Super",      0xffeb, 0xffec },
                                    };
                                    u32 symbol = keymap->symbols[keycode][0][level];
                                    for (u32 i = 0; i < sizeof symbols_of_virtual_modifiers / sizeof *symbols_of_virtual_modifiers; i += 1) {
                                        Virtual_Modifier_Symbols entry = symbols_of_virtual_modifiers[i];
                                        u32 name_size = 0;
                                        while (name_size < XKB_KEYMAP_NAME_CAPACITY && entry.name[name_size] != 0) name_size += 1;
                                        bool has_modifier = entry.first_symbol <= symbol && symbol <= entry.last_symbol;
                                        for (u32 j = 0; has_modifier && j < virtual_modifiers.count; j += 1) if (xkb__text_equals(entry.name, name_size, virtual_modifiers.names[j])) virtual_modifiers.masks[j] |= modifiers_from_keycode[keycode];
                                    }
                                    if (0xffe9 <= symbol && symbol <= 0xffea) keymap->alt_modifiers |= modifiers_from_keycode[keycode];
                                    if (0xffeb <= symbol && symbol <= 0xffec) keymap->super_modifiers |= modifiers_from_keycode[keycode];
                                }
                            }

                            u32 type_count = keymap->type_count;
                            for (u32 type_index = 0; type_index < type_count; type_index += 1) {
                                u32 kept_entry_count = 0;
                                xkb_Type *type = &keymap->types[type_index];
                                u32 entry_count = type->entry_count;
                                for (u32 entry_index = 0; entry_index <= entry_count; entry_index += 1) {
                                    enum { REAL_MODIFIER_MASK = (1 << XKB__REAL_MODIFIER_COUNT) - 1 };
                                    bool is_type = entry_index == entry_count;
                                    xkb_Modifiers unresolved = is_type ? type->modifiers : type->entry_modifiers[entry_index];
                                    xkb_Modifiers resolved = (xkb_Modifiers)((u32)unresolved & REAL_MODIFIER_MASK);
                                    bool all_exist = true;
                                    for (u32 i = 0; i < virtual_modifiers.count; i += 1) if ((u32)unresolved & (1u << (XKB__REAL_MODIFIER_COUNT + i))) {
                                        resolved |= virtual_modifiers.masks[i];
                                        all_exist = all_exist && virtual_modifiers.masks[i] != 0;
                                    }
                                    if (is_type) type->modifiers = resolved;
                                    else if (all_exist) {
                                        type->entry_modifiers[kept_entry_count] = resolved;
                                        type->entry_levels[kept_entry_count] = type->entry_levels[entry_index];
                                        type->entry_preserves_lock[kept_entry_count] = type->entry_preserves_lock[entry_index];
                                        kept_entry_count += 1;
                                    }
                                }
                                type->entry_count = kept_entry_count;
                            }

                            linux_window.has_keymap = key_count > 0;
                            (void)munmap(memory, words[1]);
                        }
                        if (!linux_window.has_keymap) log_error("can't read the keyboard layout from the compositor");
                        (void)close(file);
                    }
                    if (opcode == WL_KEYBOARD_EVENT_ENTER) {
                        frame->window_is_focused = true;
                        linux_window.events_need_frame = true;
                        u32 key_count = words[2] / (u32)sizeof(u32);
                        for (u32 i = 0; i < key_count; i += 1) {
                            u32 code = words[3 + i];
                            App_Key key = linux__app_key_from_code(code);
                            bool is_modifier = key == App_Key_SHIFT || key == App_Key_CONTROL || key == App_Key_ALT || key == App_Key_SUPER;
                            if (is_modifier && code < LINUX_KEY_CODE_CAPACITY) {
                                linux_window.app_key_from_code[code] = key;
                                frame->key_down[key] = true;
                            }
                        }
                    }
                    if (opcode == WL_KEYBOARD_EVENT_LEAVE) {
                        frame->window_is_focused = false;
                        memset(frame->key_down, 0, sizeof frame->key_down);
                        linux_window.repeat_timestamp = 0;
                        linux_window.events_need_frame = true;
                    }
                    if (opcode == WL_KEYBOARD_EVENT_KEY) {
                        u32 code = words[2];
                        bool is_down = words[3] != 0;
                        linux_window.last_input_serial = words[0];
                        linux_window.events_need_frame = true;
                        bool code_fits = code < LINUX_KEY_CODE_CAPACITY;
                        if (is_down && code_fits) {
                            App_Key key = linux__app_key_from_code(code);
                            linux_window.app_key_from_code[code] = key;
                            frame->key_pressed[key] = !frame->key_down[key];
                            frame->key_down[key] = true;
                            linux__key_press(frame, code);

                            enum { XKB_KEYCODE_OFFSET = 8 };
                            bool is_modifier = key == App_Key_SHIFT || key == App_Key_CONTROL || key == App_Key_ALT || key == App_Key_SUPER;
                            bool repeats = frame->key_repeat_interval_seconds > 0 && !is_modifier && !linux_window.keymap.never_repeats[MIN(code + XKB_KEYCODE_OFFSET, XKB_KEYMAP_MAX_KEYCODES - 1)];
                            if (repeats) {
                                linux_window.repeating_code = code;
                                linux_window.repeat_timestamp = time_relative_timestamp() + (f64)frame->key_repeat_delay_seconds;
                            }
                        }
                        if (!is_down && code_fits) {
                            frame->key_down[linux_window.app_key_from_code[code]] = false;
                            if (code == linux_window.repeating_code) linux_window.repeat_timestamp = 0;
                        }
                    }
                    if (opcode == WL_KEYBOARD_EVENT_MODIFIERS) {
                        linux_window.modifiers = (xkb_Modifiers)(words[1] | words[2] | words[3]);
                        linux_window.keyboard_group = words[4];
                    }
                    if (opcode == WL_KEYBOARD_EVENT_REPEAT_INFO) {
                        f32 repeats_per_second = (f32)(i32)words[0];
                        frame->key_repeat_interval_seconds = repeats_per_second > 0 ? 1.f / repeats_per_second : 0;
                        f32 milliseconds_per_second = 1000.f;
                        frame->key_repeat_delay_seconds = (f32)(i32)words[1] / milliseconds_per_second;
                    }
                } break;
                case Wayland_Object_TEXT_INPUT: {
                    u32 text_count = words[0] > 0 ? words[0] - 1 : 0;
                    if (opcode == ZWP_TEXT_INPUT_V3_EVENT_ENTER) linux_window.text_input_is_available = true;
                    if (opcode == ZWP_TEXT_INPUT_V3_EVENT_LEAVE) linux_window.text_input_is_available = false;
                    const char *text = (const char *)&words[1];
                    if (opcode == ZWP_TEXT_INPUT_V3_EVENT_PREEDIT_STRING) {
                        u32 kept_count = linux__utf8_count_that_fits(text, text_count);
                        memcpy(linux_window.pending_composition_text, text, kept_count);
                        linux_window.pending_composition_text_count = kept_count;
                        i32 caret = (i32)words[1 + (words[0] + 3) / 4];
                        linux_window.pending_composition_caret = caret < 0 ? kept_count : MIN((u32)caret, kept_count);
                    }
                    if (opcode == ZWP_TEXT_INPUT_V3_EVENT_COMMIT_STRING) {
                        u32 kept_count = linux__utf8_count_that_fits(text, text_count);
                        memcpy(linux_window.pending_commit_text, text, kept_count);
                        linux_window.pending_commit_text_count = kept_count;
                    }
                    if (opcode == ZWP_TEXT_INPUT_V3_EVENT_DONE) {
                        app_input_event_push(frame, App_Key_NIL, linux_window.pending_commit_text, linux_window.pending_commit_text_count);
                        memcpy(frame->composition_text, linux_window.pending_composition_text, linux_window.pending_composition_text_count);
                        frame->composition_text_count = (u16)linux_window.pending_composition_text_count;
                        frame->composition_caret = (u16)linux_window.pending_composition_caret;
                        linux_window.pending_commit_text_count = 0;
                        linux_window.pending_composition_text_count = 0;
                        linux_window.pending_composition_caret = 0;
                        linux_window.events_need_frame = true;
                    }
                } break;
                case Wayland_Object_DATA_DEVICE: {
                    Linux_Clipboard_Offer *offers = linux_window.clipboard_offers;
                    if (opcode == WL_DATA_DEVICE_EVENT_DATA_OFFER) {
                        bool is_added = false;
                        for (u32 i = 0; !is_added && i < LINUX_CLIPBOARD_OFFER_CAPACITY; i += 1) if (offers[i].id == 0) {
                            offers[i] = (Linux_Clipboard_Offer){ .id = words[0] };
                            is_added = true;
                        }
                    }
                    if (opcode == WL_DATA_DEVICE_EVENT_SELECTION) {
                        linux_window.clipboard_offer_id = words[0];
                        for (u32 i = 0; i < LINUX_CLIPBOARD_OFFER_CAPACITY; i += 1) {
                            bool is_old = offers[i].id != 0 && offers[i].id != words[0];
                            if (is_old) {
                                wayland_request(offers[i].id, WL_DATA_OFFER_DESTROY, 0, 0);
                                offers[i] = (Linux_Clipboard_Offer){0};
                            }
                        }
                    }
                } break;
                case Wayland_Object_DATA_SOURCE: {
                    if (opcode == WL_DATA_SOURCE_EVENT_SEND && wayland.in_file_count > 0) {
                        int file = wayland_file_take();

                        enum { F_SETFL = 4 };
                        int fcntl(int file, int command, ...);
                        bool is_current = id == wayland.ids[Wayland_Object_DATA_SOURCE];
                        bool is_added = false;
                        for (u32 i = 0; is_current && !is_added && i < LINUX_CLIPBOARD_SEND_CAPACITY; i += 1) if (linux_window.clipboard_sends[i].file == 0) {
                            (void)fcntl(file, F_SETFL, O_NONBLOCK);
                            linux_window.clipboard_sends[i] = (Linux_Clipboard_Send){ .file = file };
                            is_added = true;
                        }
                        if (!is_added) (void)close(file);
                    }
                    if (opcode == WL_DATA_SOURCE_EVENT_CANCELLED) {
                        wayland_request(id, WL_DATA_SOURCE_DESTROY, 0, 0);
                        if (id == wayland.ids[Wayland_Object_DATA_SOURCE]) wayland.ids[Wayland_Object_DATA_SOURCE] = 0;
                    }
                } break;
                default: {
                    const char *mime_type = (const char *)&words[1];
                    for (u32 i = 0; i < LINUX_CLIPBOARD_OFFER_CAPACITY; i += 1) {
                        Linux_Clipboard_Offer *offer = &linux_window.clipboard_offers[i];
                        bool is_mime_type = offer->id != 0 && offer->id == id && opcode == WL_DATA_OFFER_EVENT_OFFER;
                        if (is_mime_type && cstring_equals(mime_type, "text/plain;charset=utf-8")) offer->has_text_utf8 = true;
                        if (is_mime_type && cstring_equals(mime_type, "text/plain")) offer->has_text = true;
                    }
                } break;
            }
            bool is_input = object == Wayland_Object_POINTER || object == Wayland_Object_KEYBOARD || object == Wayland_Object_TEXT_INPUT || object == Wayland_Object_DATA_DEVICE;
            linux_window.had_input_since_frame = linux_window.had_input_since_frame || is_input;
            offset += event_size;
        }
    }
    u32 size_left_over = wayland.in_size - offset;
    wayland.in_size = size_left_over;
    for (u32 i = 0; offset > 0 && i < size_left_over; i += 1) wayland.in[i] = wayland.in[offset + i];
}

static void wayland_wait_for_sync(Platform *platform) {
    wayland.sync_is_done = false;
    WAYLAND_REQUEST(wayland.ids[Wayland_Object_DISPLAY], WL_DISPLAY_SYNC, wayland_id_new(Wayland_Object_SYNC_CALLBACK));
    wayland_flush();
    META(may_never_end)
    while (!wayland.sync_is_done && !wayland.is_disconnected) {
        Linux_pollfd file = { .fd = wayland.socket, .events = POLLIN };
        (void)ppoll(&file, 1, 0, 0);
        wayland_events_read(platform);
    }
}

static bool linux__window_buffer_is_free(const Linux_Window_Buffer *buffer, i64 timeout_timestamp_nanoseconds) {
    bool is_free = !buffer->is_held_by_compositor;
    bool uses_timeline = linux_window.timeline_handle != 0;
    if (uses_timeline && !is_free) {
        enum { DRM_SYNCOBJ_WAIT_FLAGS_WAIT_FOR_SUBMIT = 1 << 1 };
        drm_syncobj_timeline_wait wait = {
            .handles = (u64)&linux_window.timeline_handle,
            .points = (u64)&buffer->release_point,
            .timeout_nsec = timeout_timestamp_nanoseconds,
            .count_handles = 1,
            .flags = DRM_SYNCOBJ_WAIT_FLAGS_WAIT_FOR_SUBMIT,
        };
        is_free = ioctl(linux_window.drm_file, DRM_IOCTL_SYNCOBJ_TIMELINE_WAIT, &wait) == 0;
    }
    return is_free;
}

static void program(void) {
    static Linux_Dbus bus;
    linux__dbus_connect(&bus);
    static const char *const watched_folders[] = { "org.freedesktop.appearance", "org.gnome.desktop.interface" };
    for (u32 i = 0; i < COUNT_OF(watched_folders); i += 1) {
        char rule[256] = {0};
        (void)small_snprintf(rule, sizeof rule, "type='signal',sender='org.freedesktop.portal.Desktop',interface='org.freedesktop.portal.Settings',member='SettingChanged',arg0='%s'", watched_folders[i]);
        linux__dbus_call_begin(&bus, LINUX_DBUS_SERIAL_WATCH + i, (Linux_Dbus_Method){ "org.freedesktop.DBus", "/org/freedesktop/DBus", "org.freedesktop.DBus", "AddMatch", "s" });
        linux__dbus_text(&bus, rule);
        linux__dbus_call_end(&bus);
    }
    static const struct { const char *folder; const char *key; } settings[Linux_Setting_COUNT] = {
        [Linux_Setting_COLOR_SCHEME]      = { "org.freedesktop.appearance", "color-scheme" },
        [Linux_Setting_CONTRAST]          = { "org.freedesktop.appearance", "contrast" },
        [Linux_Setting_REDUCED_MOTION]    = { "org.freedesktop.appearance", "reduced-motion" },
        [Linux_Setting_ENABLE_ANIMATIONS] = { "org.gnome.desktop.interface", "enable-animations" },
    };
    for (Linux_Setting setting = 0; setting < Linux_Setting_COUNT; setting += 1) {
        linux__dbus_call_begin(&bus, LINUX_DBUS_SERIAL_SETTING + (u32)setting, (Linux_Dbus_Method){ "org.freedesktop.portal.Desktop", "/org/freedesktop/portal/desktop", "org.freedesktop.portal.Settings", "Read", "ss" });
        linux__dbus_text(&bus, settings[setting].folder);
        linux__dbus_text(&bus, settings[setting].key);
        linux__dbus_call_end(&bus);
    }
    linux__dbus_send(&bus);

    static Arena persistent_arena;
    static Arena frame_arena;
    static Platform_Implementation implementation;
    Platform *platform = &implementation.base;
    bool memory_ok = base_platform_memory_get(platform, &persistent_arena, &frame_arena, 0);
    ensure(memory_ok);
    platform->persistent_arena = &persistent_arena;
    platform->frame_arena = &frame_arena;
    platform->window_name = BASE_APP_NAME;

    app_start(platform);
    base_platform_start_lanes(platform);

    enum { SIGPIPE = 13 };
    Linux_Signal_Handler SIG_IGN = (Linux_Signal_Handler)1;
    (void)signal(SIGPIPE, SIG_IGN);

    enum { EFD_CLOEXEC = O_CLOEXEC, EFD_NONBLOCK = O_NONBLOCK };
    linux_window.wake_file = eventfd(0, EFD_CLOEXEC | EFD_NONBLOCK);
    ensure(linux_window.wake_file > 0);

    {
        const char *name = getenv("WAYLAND_DISPLAY");
        if (name == 0) name = "wayland-0";
        char path[LINUX_SOCKET_PATH_CAPACITY] = {0};
        bool name_is_path = name[0] == '/';
        if (name_is_path) (void)small_snprintf(path, sizeof path, "%s", name);
        else {
            const char *folder = getenv("XDG_RUNTIME_DIR");
            (void)small_snprintf(path, sizeof path, "%s/%s", folder != 0 ? folder : "", name);
        }
        wayland.socket = linux__socket_connect(path);
        if (wayland.socket < 0) panic("can't connect to a Wayland compositor at '%s'", path);
    }

    u32 display = wayland_id_new(Wayland_Object_DISPLAY);
    WAYLAND_REQUEST(display, WL_DISPLAY_GET_REGISTRY, wayland_id_new(Wayland_Object_REGISTRY));
    wayland_wait_for_sync(platform);
    for (Wayland_Object global = 0; global < Wayland_Object_COUNT; global += 1) {
        bool is_missing = wayland_globals[global].is_required && wayland.ids[global] == 0;
        if (is_missing) panic("the Wayland compositor doesn't support '%s'", wayland_globals[global].interface);
    }

    linux_window.width_logical = 1024.f;
    linux_window.height_logical = 768.f;
    linux_window.scale = 1.f;
    App_Frame_Info *frame = &platform->frame;
    frame->mouse_position_read_without_redraw_on_move = (V2){ .x = -1.f, .y = -1.f };
    frame->hover_is_supported = true;
    frame->caret_blink_seconds = 0.53f;
    frame->double_click_seconds = 0.5f;
    frame->key_repeat_delay_seconds = 0.5f;
    frame->key_repeat_interval_seconds = 0.033f;

    u32 surface = wayland_id_new(Wayland_Object_SURFACE);
    u32 compositor = wayland.ids[Wayland_Object_COMPOSITOR];
    WAYLAND_REQUEST(compositor, WL_COMPOSITOR_CREATE_SURFACE, surface);
    WAYLAND_REQUEST(surface, WL_SURFACE_SET_BUFFER_TRANSFORM, WL_OUTPUT_TRANSFORM_FLIPPED_180);
    WAYLAND_REQUEST(wayland.ids[Wayland_Object_DMABUF], ZWP_LINUX_DMABUF_V1_GET_DEFAULT_FEEDBACK, wayland_id_new(Wayland_Object_DMABUF_FEEDBACK));
    u32 viewporter = wayland.ids[Wayland_Object_VIEWPORTER];
    if (viewporter != 0) WAYLAND_REQUEST(viewporter, WP_VIEWPORTER_GET_VIEWPORT, wayland_id_new(Wayland_Object_VIEWPORT), surface);
    u32 fractional_scale_manager = wayland.ids[Wayland_Object_FRACTIONAL_SCALE_MANAGER];
    if (viewporter != 0 && fractional_scale_manager != 0) WAYLAND_REQUEST(fractional_scale_manager, WP_FRACTIONAL_SCALE_MANAGER_V1_GET_FRACTIONAL_SCALE, wayland_id_new(Wayland_Object_FRACTIONAL_SCALE), surface);

    u32 subcompositor = wayland.ids[Wayland_Object_SUBCOMPOSITOR];
    u32 single_pixel_buffer_manager = wayland.ids[Wayland_Object_SINGLE_PIXEL_BUFFER_MANAGER];
    bool has_resize_border = viewporter != 0 && subcompositor != 0 && single_pixel_buffer_manager != 0;
    if (has_resize_border) {
        u32 border_surface = wayland_id_new(Wayland_Object_RESIZE_BORDER_SURFACE);
        WAYLAND_REQUEST(compositor, WL_COMPOSITOR_CREATE_SURFACE, border_surface);
        u32 border_subsurface = wayland_id_new(Wayland_Object_RESIZE_BORDER_SUBSURFACE);
        WAYLAND_REQUEST(subcompositor, WL_SUBCOMPOSITOR_GET_SUBSURFACE, border_subsurface, border_surface, surface);
        WAYLAND_REQUEST(border_subsurface, WL_SUBSURFACE_SET_POSITION, (u32)-LINUX_RESIZE_BORDER_SIZE_LOGICAL, (u32)-LINUX_RESIZE_BORDER_SIZE_LOGICAL);
        WAYLAND_REQUEST(border_subsurface, WL_SUBSURFACE_PLACE_BELOW, surface);
        WAYLAND_REQUEST(viewporter, WP_VIEWPORTER_GET_VIEWPORT, wayland_id_new(Wayland_Object_RESIZE_BORDER_VIEWPORT), border_surface);
        u32 border_buffer = wayland_id_new(Wayland_Object_RESIZE_BORDER_BUFFER);
        WAYLAND_REQUEST(single_pixel_buffer_manager, WP_SINGLE_PIXEL_BUFFER_MANAGER_V1_CREATE_U32_RGBA_BUFFER, border_buffer, 0, 0, 0, 0);
        WAYLAND_REQUEST(border_surface, WL_SURFACE_ATTACH, border_buffer, 0, 0);
    }

    u32 seat = wayland.ids[Wayland_Object_SEAT];
    u32 data_device_manager = wayland.ids[Wayland_Object_DATA_DEVICE_MANAGER];
    if (seat != 0 && data_device_manager != 0) WAYLAND_REQUEST(data_device_manager, WL_DATA_DEVICE_MANAGER_GET_DATA_DEVICE, wayland_id_new(Wayland_Object_DATA_DEVICE), seat);
    u32 text_input_manager = wayland.ids[Wayland_Object_TEXT_INPUT_MANAGER];
    if (seat != 0 && text_input_manager != 0) WAYLAND_REQUEST(text_input_manager, ZWP_TEXT_INPUT_MANAGER_V3_GET_TEXT_INPUT, wayland_id_new(Wayland_Object_TEXT_INPUT), seat);

    u32 xdg_surface = wayland_id_new(Wayland_Object_XDG_SURFACE);
    WAYLAND_REQUEST(wayland.ids[Wayland_Object_XDG_WM_BASE], XDG_WM_BASE_GET_XDG_SURFACE, xdg_surface, surface);
    u32 toplevel = wayland_id_new(Wayland_Object_XDG_TOPLEVEL);
    WAYLAND_REQUEST(xdg_surface, XDG_SURFACE_GET_TOPLEVEL, toplevel);
    wayland_request_begin(toplevel, XDG_TOPLEVEL_SET_TITLE);
    wayland_request_text(platform->window_name);
    wayland_request_end();
    wayland_request_begin(toplevel, XDG_TOPLEVEL_SET_APP_ID);
    wayland_request_text(platform->window_name);
    wayland_request_end();
    wayland_request(surface, WL_SURFACE_COMMIT, 0, 0);
    wayland_wait_for_sync(platform);

    {
        enum { RTLD_NOW = 2 };
        void *egl = dlopen("libEGL.so.1", RTLD_NOW);
        if (egl == 0) egl = dlopen("/run/opengl-driver/lib/libEGL.so.1", RTLD_NOW);
        if (egl == 0) panic("can't find libEGL.so.1, which comes with the graphics driver");

        typedef Linux_Procedure (*Linux_eglGetProcAddress)(const char *name);
        Linux_eglGetProcAddress eglGetProcAddress = (Linux_eglGetProcAddress)dlsym(egl, "eglGetProcAddress");
        ensure(eglGetProcAddress != 0);

        typedef struct {
            const char *name;
            Linux_Procedure *procedure;
        } Linux_Function;
        #define X(result, name, parameters) { #name, (Linux_Procedure *)&name },
        static const Linux_Function egl_functions[] = { LINUX_EGL_FUNCTIONS LINUX_GL_FUNCTIONS };
        #undef X
        for (u32 i = 0; i < COUNT_OF(egl_functions); i += 1) *egl_functions[i].procedure = eglGetProcAddress(egl_functions[i].name);
        ensure(eglQueryDevicesEXT != 0 && eglQueryDeviceStringEXT != 0 && eglGetPlatformDisplayEXT != 0);

        enum { DEVICE_CAPACITY = 16 };
        void *devices[DEVICE_CAPACITY] = {0};
        i32 device_count = 0;
        (void)eglQueryDevicesEXT(DEVICE_CAPACITY, devices, &device_count);
        void *egl_display = 0;
        for (i32 i = 0; egl_display == 0 && i < device_count; i += 1) {
            const char *extensions_text = eglQueryDeviceStringEXT(devices[i], EGL_EXTENSIONS);
            String extensions = string_from_cstring(extensions_text != 0 ? extensions_text : "");
            bool has_device_file = false;
            bool has_render_file = false;
            for (u64 start = 0; start < extensions.count;) {
                u64 end = start;
                while (end < extensions.count && extensions.data[end] != ' ') end += 1;
                String extension = string_range(extensions, start, end);
                has_device_file = has_device_file || string_equals(extension, S("EGL_EXT_device_drm"));
                has_render_file = has_render_file || string_equals(extension, S("EGL_EXT_device_drm_render_node"));
                start += extension.count;
                start += 1;
            }

            const char *render_path = has_render_file ? eglQueryDeviceStringEXT(devices[i], EGL_DRM_RENDER_NODE_FILE_EXT) : 0;
            const char *device_path = has_device_file ? eglQueryDeviceStringEXT(devices[i], EGL_DRM_DEVICE_FILE_EXT) : 0;
            const char *paths[] = { render_path, device_path };
            bool is_main_device = false;
            for (u32 path_index = 0; path_index < COUNT_OF(paths); path_index += 1) if (paths[path_index] != 0) {
                struct stat status = {0};
                bool stat_ok = stat(paths[path_index], &status) == 0;
                bool is_same_device = stat_ok && status.st_rdev == linux_window.main_device;
                is_main_device = is_main_device || is_same_device;
            }
            if (is_main_device) {
                void *candidate = eglGetPlatformDisplayEXT(EGL_PLATFORM_DEVICE_EXT, devices[i], 0);
                bool init_ok = candidate != 0 && eglInitialize(candidate, 0, 0) != 0;
                if (init_ok) {
                    egl_display = candidate;
                    linux_window.drm_file = open(render_path != 0 ? render_path : device_path, O_RDWR | O_CLOEXEC);
                }
            }
        }
        if (egl_display == 0) panic("the graphics driver can't draw on the GPU that the compositor uses");
        linux_window.egl_display = egl_display;

        bool bind_ok = eglBindAPI(EGL_OPENGL_ES_API) != 0;
        ensure(bind_ok);
        i32 attributes[] = {
            EGL_CONTEXT_MAJOR_VERSION, 3,
            EGL_CONTEXT_MINOR_VERSION, 0,
            EGL_CONTEXT_OPENGL_DEBUG,  BUILD_DEBUG ? 1 : 0,
            EGL_NONE,
        };
        void *context = eglCreateContext(egl_display, 0, 0, attributes);
        ensure(context != 0);
        linux_window.egl_context = context;
        bool current_ok = eglMakeCurrent(egl_display, 0, 0, context) != 0;
        ensure(current_ok);

        #define X(type, name) { #name, (Linux_Procedure *)&name },
        static const Linux_Function gles3_functions[] = { GLES3_FUNCTIONS };
        #undef X
        for (u32 i = 0; i < COUNT_OF(gles3_functions); i += 1) {
            Linux_Procedure procedure = eglGetProcAddress(gles3_functions[i].name);
            ensure(procedure != 0);
            *gles3_functions[i].procedure = procedure;
        }

        if (BUILD_DEBUG) {
            glDebugMessageCallbackKHR(&gles3_debug_message_callback, 0);
            glEnable(GL_DEBUG_OUTPUT_KHR);
            glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS_KHR);
        }

        u32 syncobj_manager = wayland.ids[Wayland_Object_SYNCOBJ_MANAGER];
        if (syncobj_manager != 0 && linux_window.drm_file >= 0) {
            drm_syncobj_create timeline = {0};
            drm_syncobj_create fence = {0};
            bool create_ok = ioctl(linux_window.drm_file, DRM_IOCTL_SYNCOBJ_CREATE, &timeline) == 0 && ioctl(linux_window.drm_file, DRM_IOCTL_SYNCOBJ_CREATE, &fence) == 0;
            ensure(create_ok);
            linux_window.timeline_handle = timeline.handle;
            linux_window.fence_handle = fence.handle;

            drm_syncobj_handle exported = { .handle = timeline.handle };
            bool export_ok = ioctl(linux_window.drm_file, DRM_IOCTL_SYNCOBJ_HANDLE_TO_FD, &exported) == 0;
            ensure(export_ok);
            WAYLAND_REQUEST(syncobj_manager, WP_LINUX_DRM_SYNCOBJ_MANAGER_V1_IMPORT_TIMELINE, wayland_id_new(Wayland_Object_SYNCOBJ_TIMELINE));
            wayland.out_files[wayland.out_file_count] = exported.fd;
            wayland.out_file_count += 1;
            WAYLAND_REQUEST(syncobj_manager, WP_LINUX_DRM_SYNCOBJ_MANAGER_V1_GET_SURFACE, wayland_id_new(Wayland_Object_SYNCOBJ_SURFACE), wayland.ids[Wayland_Object_SURFACE]);
        }

        gles3__init(platform);
    }
    atomic_store_u32(&platform->frame_is_requested, 1);

    bool verifies_next = false;
    META(may_never_end)
    while (!platform->should_quit && !wayland.is_disconnected) {
        wayland_flush();

        bool compositor_is_ready = frame->window_is_hidden || wayland.ids[Wayland_Object_FRAME_CALLBACK] == 0;
        bool frame_can_be_shown = linux_window.is_configured && compositor_is_ready;
        bool frame_is_wanted = linux_window.events_need_frame || atomic_load_u32(&platform->frame_is_requested) != 0;
        bool waits_for_timestamp = frame_can_be_shown && platform->frame_requested_timestamp != 0.0 && !frame->window_is_hidden;
        f64 wait_end = 0;
        if (waits_for_timestamp) wait_end = platform->frame_requested_timestamp;
        bool repeat_is_earlier = wait_end == 0.0 || linux_window.repeat_timestamp < wait_end;
        if (linux_window.repeat_timestamp != 0.0 && repeat_is_earlier) wait_end = linux_window.repeat_timestamp;
        bool frame_is_waiting = frame_can_be_shown && frame_is_wanted;
        bool must_not_wait = frame_is_waiting || verifies_next;
        f64 seconds_left = must_not_wait ? 0 : wait_end - time_relative_timestamp();
        seconds_left = MAX(seconds_left, 0);

        Linux_pollfd files[3 + LINUX_CLIPBOARD_SEND_CAPACITY] = {
            { .fd = wayland.socket, .events = POLLIN },
            { .fd = linux_window.wake_file, .events = POLLIN },
            { .fd = bus.socket, .events = POLLIN },
        };
        for (u32 i = 0; i < LINUX_CLIPBOARD_SEND_CAPACITY; i += 1) {
            int file = linux_window.clipboard_sends[i].file;
            files[3 + i] = (Linux_pollfd){ .fd = file > 0 ? file : -1, .events = POLLOUT };
        }
        f64 nanoseconds_per_second = 1000000000.0;
        struct timespec timeout = { .tv_sec = (time_t)seconds_left, .tv_nsec = (long)((seconds_left - (f64)(time_t)seconds_left) * nanoseconds_per_second) };
        bool has_timeout = must_not_wait || wait_end != 0.0;
        (void)ppoll(files, COUNT_OF(files), has_timeout ? &timeout : 0, 0);

        if (files[1].revents & POLLIN) {
            u64 wake_count = 0;
            (void)read(linux_window.wake_file, &wake_count, sizeof wake_count);
        }
        if (files[0].revents != 0) wayland_events_read(platform);

        if (files[2].revents != 0) {
            enum { MESSAGE_COUNT_MAX = 256, SIGNATURE_DEPTH_MAX = 4 };
            enum { METHOD_RETURN = 2, SIGNAL = 4 };
            enum { COLOR_SCHEME_DARK = 1, CONTRAST_HIGHER = 1, REDUCED_MOTION_REDUCED = 1 };
            static u32 values[Linux_Setting_COUNT];
            static bool is_known[Linux_Setting_COUNT];
            bool messages_ended = false;
            for (u32 message_number = 0; message_number < MESSAGE_COUNT_MAX && !messages_ended; message_number += 1) {
                Linux_Dbus_Message message = linux__dbus_receive(&bus);
                messages_ended = message.type == 0;
                Linux_Setting setting = Linux_Setting_COUNT;
                bool is_answer = message.type == METHOD_RETURN && message.reply_serial >= LINUX_DBUS_SERIAL_SETTING && message.reply_serial < LINUX_DBUS_SERIAL_SETTING + (u32)Linux_Setting_COUNT;
                if (is_answer) setting = (Linux_Setting)(message.reply_serial - LINUX_DBUS_SERIAL_SETTING);
                bool is_change = message.type == SIGNAL && string_equals(message.member, S("SettingChanged"));
                if (is_change) {
                    u32 folder_count = linux__dbus_read_u32(&message);
                    String folder = linux__dbus_read_bytes(&message, folder_count);
                    u32 key_count = linux__dbus_read_u32(&message);
                    String key = linux__dbus_read_bytes(&message, key_count);
                    for (Linux_Setting i = 0; i < Linux_Setting_COUNT; i += 1) {
                        bool matches = string_equals(folder, string_from_cstring(settings[i].folder)) && string_equals(key, string_from_cstring(settings[i].key));
                        if (matches) setting = i;
                    }
                }
                if (setting != Linux_Setting_COUNT) {
                    String type = S("v");
                    for (u32 depth = 0; depth < SIGNATURE_DEPTH_MAX && string_equals(type, S("v")); depth += 1) type = linux__dbus_read_signature(&message);
                    bool is_number = string_equals(type, S("u")) || string_equals(type, S("b"));
                    is_known[setting] = is_number;
                    values[setting] = is_number ? linux__dbus_read_u32(&message) : 0;
                }
            }

            bool motion_is_reduced = is_known[Linux_Setting_ENABLE_ANIMATIONS] && !values[Linux_Setting_ENABLE_ANIMATIONS];
            if (is_known[Linux_Setting_REDUCED_MOTION]) motion_is_reduced = values[Linux_Setting_REDUCED_MOTION] == REDUCED_MOTION_REDUCED;
            App_Preferences preferences = 0;
            if (values[Linux_Setting_COLOR_SCHEME] == COLOR_SCHEME_DARK) preferences |= App_Preference_DARK;
            if (values[Linux_Setting_CONTRAST] == CONTRAST_HIGHER) preferences |= App_Preference_HIGH_CONTRAST;
            if (motion_is_reduced) preferences |= App_Preference_REDUCED_MOTION;
            if (preferences != frame->preferences) linux_window.events_need_frame = true;
            frame->preferences = preferences;
        }

        for (u32 i = 0; i < LINUX_CLIPBOARD_SEND_CAPACITY; i += 1) {
            Linux_Clipboard_Send *send = &linux_window.clipboard_sends[i];
            bool is_ready = send->file > 0 && send->file == files[3 + i].fd && files[3 + i].revents != 0;
            if (is_ready) {
                String content = linux_window.clipboard_content;
                ssize_t sent_size = write(send->file, content.data + send->sent_size, content.count - send->sent_size);
                if (sent_size > 0) send->sent_size += (u64)sent_size;
                enum { EAGAIN = 11 };
                bool has_failed = sent_size < 0 && errno != EAGAIN;
                bool is_finished = has_failed || send->sent_size == content.count;
                if (is_finished) {
                    (void)close(send->file);
                    *send = (Linux_Clipboard_Send){0};
                }
            }
        }

        bool repeats_key = linux_window.repeat_timestamp != 0.0 && time_relative_timestamp() >= linux_window.repeat_timestamp;
        if (repeats_key) {
            linux__key_press(frame, linux_window.repeating_code);
            linux_window.repeat_timestamp += (f64)frame->key_repeat_interval_seconds;
            linux_window.events_need_frame = true;
        }

        if (linux_window.had_input_since_frame) verifies_next = false;
        linux_window.had_input_since_frame = false;
        bool mouse_moves_matter = linux_window.had_mouse_moves && !base_platform_mouse_is_resting(platform);
        linux_window.had_mouse_moves = false;
        linux_window.events_need_frame = linux_window.events_need_frame || mouse_moves_matter;

        compositor_is_ready = frame->window_is_hidden || wayland.ids[Wayland_Object_FRAME_CALLBACK] == 0;
        frame_can_be_shown = linux_window.is_configured && compositor_is_ready;
        f64 requested_timestamp = platform->frame_requested_timestamp;
        bool timed_frame_is_due = requested_timestamp != 0.0 && !frame->window_is_hidden && time_relative_timestamp() >= requested_timestamp;
        bool frame_is_requested = atomic_load_u32(&platform->frame_is_requested) != 0;
        bool frame_is_needed = linux_window.events_need_frame || frame_is_requested || timed_frame_is_due;
        bool renders = frame_can_be_shown && frame_is_needed && !platform->should_quit;
        bool verifies = verifies_next && !frame_is_needed;
        if (renders || verifies) {
            atomic_store_u32(&platform->frame_is_requested, 0);
            linux_window.events_need_frame = false;
            frame->dpi_scale = linux_window.scale;
            frame->window_size = (V2){ .x = roundf(linux_window.width_logical * linux_window.scale), .y = roundf(linux_window.height_logical * linux_window.scale) };
            bool frame_is_drawn = false;
            {
                enum { PNG_MEMORY_PER_PIXEL_BYTE = 8, PNG_MEMORY_BESIDES_PIXELS = 1 << 18 };
                u64 clipboard_byte_count = platform->clipboard_byte_count_max * PNG_MEMORY_PER_PIXEL_BYTE + PNG_MEMORY_BESIDES_PIXELS;
                u64 clipboard_byte_count_used = linux_window.clipboard_arena.offset;
                arena_Need clipboard_need = { &linux_window.clipboard_arena, clipboard_byte_count > clipboard_byte_count_used ? clipboard_byte_count - clipboard_byte_count_used : 0 };
                (void)arenas_grow(&clipboard_need, 1);
                static Base_Camera camera;
                Camera_Status camera_thread_status = (Camera_Status)atomic_load_u32(&camera.status);
                (void)base_platform_memory_get(platform, platform->persistent_arena, platform->frame_arena, base_platform_camera_image_byte_count(platform, &camera, camera_thread_status));

                {
                    GLES3_GPU *gles3 = gles3__gpu_from_platform(platform);

                    enum { NOT_FOUND = LINUX_WINDOW_BUFFER_CAPACITY, SAME_SIZE_COUNT_MAX = 4 };
                    u32 newest_free = NOT_FOUND;
                    u32 oldest_held = NOT_FOUND;
                    u32 empty = NOT_FOUND;
                    u32 same_size_count = 0;
                    u32 width = (u32)platform->frame.window_size.x;
                    u32 height = (u32)platform->frame.window_size.y;
                    for (u32 i = 0; i < LINUX_WINDOW_BUFFER_CAPACITY; i += 1) {
                        Linux_Window_Buffer *buffer = &linux_window.buffers[i];
                        bool has_size = buffer->id != 0 && buffer->width == width && buffer->height == height;
                        bool is_free = buffer->id != 0 && linux__window_buffer_is_free(buffer, 0);
                        if (is_free) buffer->is_held_by_compositor = false;
                        bool is_deleted = is_free && !has_size;
                        if (is_deleted) {
                            wayland_request(buffer->id, WL_BUFFER_DESTROY, 0, 0);
                            glDeleteFramebuffers(1, &buffer->framebuffer);
                            glDeleteTextures(1, &buffer->texture);
                            *buffer = (Linux_Window_Buffer){0};
                        }
                        if (buffer->id == 0) empty = i;
                        if (has_size) {
                            same_size_count += 1;
                            bool is_newest = newest_free == NOT_FOUND || buffer->presented_frame > linux_window.buffers[newest_free].presented_frame;
                            if (is_free && is_newest) newest_free = i;
                            bool is_oldest = oldest_held == NOT_FOUND || buffer->presented_frame < linux_window.buffers[oldest_held].presented_frame;
                            if (!is_free && is_oldest) oldest_held = i;
                        }
                    }

                    bool makes_buffer = newest_free == NOT_FOUND && empty != NOT_FOUND && same_size_count < SAME_SIZE_COUNT_MAX;
                    u32 buffer_index = makes_buffer ? empty : newest_free;
                    if (buffer_index == NOT_FOUND) {
                        buffer_index = oldest_held;
                        ensure(buffer_index != NOT_FOUND);
                        f64 seconds_to_wait = 1.0;
                        i64 timeout_timestamp = (i64)((time_relative_timestamp() + seconds_to_wait) * nanoseconds_per_second);
                        (void)linux__window_buffer_is_free(&linux_window.buffers[buffer_index], timeout_timestamp);
                    }
                    linux_window.buffer_index = buffer_index;
                    Linux_Window_Buffer *buffer = &linux_window.buffers[buffer_index];

                    if (makes_buffer) {
                        bool depth_buffer_fits = linux_window.depth_buffer_width == width && linux_window.depth_buffer_height == height;
                        if (!depth_buffer_fits) {
                            if (linux_window.depth_buffer != 0) glDeleteRenderbuffers(1, &linux_window.depth_buffer);
                            glGenRenderbuffers(1, &linux_window.depth_buffer);
                            glBindRenderbuffer(GL_RENDERBUFFER, linux_window.depth_buffer);
                            glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, (GLsizei)width, (GLsizei)height);
                            linux_window.depth_buffer_width = width;
                            linux_window.depth_buffer_height = height;
                        }

                        *buffer = (Linux_Window_Buffer){ .width = width, .height = height };
                        glGenTextures(1, &buffer->texture);
                        glBindTexture(GL_TEXTURE_2D, buffer->texture);
                        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, (GLsizei)width, (GLsizei)height, 0, GL_RGBA, GL_UNSIGNED_BYTE, 0);
                        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
                        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
                        glGenFramebuffers(1, &buffer->framebuffer);
                        glBindFramebuffer(GL_FRAMEBUFFER, buffer->framebuffer);
                        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, buffer->texture, 0);
                        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, linux_window.depth_buffer);
                        ensure(glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE);

                        void *image = eglCreateImageKHR(linux_window.egl_display, linux_window.egl_context, EGL_GL_TEXTURE_2D_KHR, (void *)(u64)buffer->texture, 0);
                        ensure(image != 0);
                        enum { PLANE_COUNT_MAX = 4 };
                        int plane_files[PLANE_COUNT_MAX] = { -1, -1, -1, -1 };
                        i32 strides[PLANE_COUNT_MAX] = {0};
                        i32 offsets[PLANE_COUNT_MAX] = {0};
                        int fourcc = 0;
                        int plane_count = 0;
                        u64 modifiers[PLANE_COUNT_MAX] = {0};
                        bool query_ok = eglExportDMABUFImageQueryMESA(linux_window.egl_display, image, &fourcc, &plane_count, modifiers) != 0 && plane_count <= PLANE_COUNT_MAX;
                        bool export_ok = query_ok && eglExportDMABUFImageMESA(linux_window.egl_display, image, plane_files, strides, offsets) != 0;
                        ensure(export_ok);
                        (void)eglDestroyImageKHR(linux_window.egl_display, image);

                        enum { DRM_FORMAT_ABGR8888 = 0x34324241, DRM_FORMAT_XBGR8888 = 0x34324258 };
                        bool format_is_supported = false;
                        bool opaque_format_is_supported = false;
                        for (u32 i = 0; i < linux_window.dmabuf_format_count; i += 1) if (linux_window.dmabuf_formats[i].modifier == modifiers[0]) {
                            u32 format = linux_window.dmabuf_formats[i].format;
                            format_is_supported = format_is_supported || format == (u32)fourcc;
                            opaque_format_is_supported = opaque_format_is_supported || format == DRM_FORMAT_XBGR8888;
                        }
                        bool becomes_opaque = fourcc == DRM_FORMAT_ABGR8888 && opaque_format_is_supported;
                        if (becomes_opaque) fourcc = DRM_FORMAT_XBGR8888;
                        else if (!format_is_supported) panic("the compositor can't show pictures in the GPU memory layout of this graphics driver");

                        u32 params = wayland_id_new(Wayland_Object_DMABUF_PARAMS);
                        WAYLAND_REQUEST(wayland.ids[Wayland_Object_DMABUF], ZWP_LINUX_DMABUF_V1_CREATE_PARAMS, params);
                        for (int plane = 0; plane < plane_count; plane += 1) {
                            WAYLAND_REQUEST(params, ZWP_LINUX_BUFFER_PARAMS_V1_ADD, (u32)plane, (u32)offsets[plane], (u32)strides[plane], (u32)(modifiers[0] >> 32), (u32)modifiers[0]);
                            int dup(int file);
                            bool shares_file = plane_files[plane] < 0;
                            wayland.out_files[wayland.out_file_count] = shares_file ? dup(plane_files[0]) : plane_files[plane];
                            wayland.out_file_count += 1;
                        }
                        buffer->id = wayland_id_new(Wayland_Object_BUFFER);
                        WAYLAND_REQUEST(params, ZWP_LINUX_BUFFER_PARAMS_V1_CREATE_IMMED, buffer->id, width, height, (u32)fourcc, 0);
                        wayland_request(params, ZWP_LINUX_BUFFER_PARAMS_V1_DESTROY, 0, 0);
                    }

                    GPU_State *gpu = &platform->gpu;
                    u32 frames_since_presented = gpu->presented_frame_count + 1 - buffer->presented_frame;
                    bool keeps_picture = buffer->presented_frame != 0 && frames_since_presented <= 2;
                    gpu->window_buffer_count = keeps_picture ? frames_since_presented : 0;
                    gles3->window_framebuffer = buffer->framebuffer;
                }
                Scratch frame_scratch = scratch_begin(platform->frame_arena);
                gpu__begin_frame(platform);
                base_platform_begin_frame(platform);

                base_platform_camera_update(platform, &camera, camera_thread_status, linux__camera_thread);

                platform->clipboard_byte_count_max = 0;
                app_update_and_render(platform);
                bool camera_needs_update = base_platform_camera_should_be_on(platform) != platform->camera_is_turned_on;
                if (camera_needs_update) base_platform_request_frame(platform);
                linux__cursor_update(platform, false);
                {
                    u32 text_input = wayland.ids[Wayland_Object_TEXT_INPUT];

                    static App_Text_Input applied;
                    App_Text_Input input = platform->text_input;
                    bool field_changed = input.field_id != applied.field_id;
                    if (field_changed) {
                        frame->composition_text_count = 0;
                        frame->composition_caret = 0;
                    }

                    bool is_enabled = text_input != 0 && linux_window.text_input_is_available && input.field_id != 0;
                    static bool applied_is_enabled;
                    bool state_changed = field_changed || is_enabled != applied_is_enabled;
                    bool must_disable = applied_is_enabled && linux_window.text_input_is_available && state_changed;
                    if (must_disable) {
                        wayland_request(text_input, ZWP_TEXT_INPUT_V3_DISABLE, 0, 0);
                        wayland_request(text_input, ZWP_TEXT_INPUT_V3_COMMIT, 0, 0);
                    }

                    V4 caret = input.caret_rectangle;
                    V4 applied_caret = applied.caret_rectangle;
                    bool caret_moved = memcmp(&caret, &applied_caret, sizeof caret) != 0;
                    bool restarts = is_enabled && state_changed;
                    bool rectangle_is_old = restarts || caret_moved;
                    bool must_update = is_enabled && rectangle_is_old;
                    if (must_update) {
                        if (restarts) wayland_request(text_input, ZWP_TEXT_INPUT_V3_ENABLE, 0, 0);
                        f32 scale = linux_window.scale;
                        i32 left = (i32)floorf(caret.x / scale);
                        i32 top = (i32)floorf(caret.y / scale);
                        i32 width = (i32)ceilf((caret.z - caret.x) / scale);
                        i32 height = (i32)ceilf((caret.w - caret.y) / scale);
                        WAYLAND_REQUEST(text_input, ZWP_TEXT_INPUT_V3_SET_CURSOR_RECTANGLE, (u32)left, (u32)top, (u32)MAX(width, 1), (u32)MAX(height, 1));
                        wayland_request(text_input, ZWP_TEXT_INPUT_V3_COMMIT, 0, 0);
                    }
                    applied = input;
                    applied_is_enabled = is_enabled;
                }

                frame_is_drawn = gpu__end_frame(platform);

                switch (platform->window_button_clicked) {
                    case Window_Button_CLOSE: platform->should_quit = true; break;
                    case Window_Button_MAXIMISE: wayland_request(toplevel, frame->window_is_maximised ? XDG_TOPLEVEL_UNSET_MAXIMIZED : XDG_TOPLEVEL_SET_MAXIMIZED, 0, 0); break;
                    case Window_Button_MINIMISE: wayland_request(toplevel, XDG_TOPLEVEL_SET_MINIMIZED, 0, 0); break;
                    default: break;
                }
                platform->window_button_clicked = Window_Button_NONE;

                app_frame_info_reset_end_of_frame(frame);
                scratch_end(frame_scratch);

                if (frame_is_drawn) {
                    Linux_Window_Buffer *buffer = &linux_window.buffers[linux_window.buffer_index];

                    bool uses_timeline = linux_window.timeline_handle != 0;
                    if (uses_timeline) {
                        void *sync = eglCreateSyncKHR(linux_window.egl_display, EGL_SYNC_NATIVE_FENCE_ANDROID, 0);
                        ensure(sync != 0);
                        glFlush();
                        int fence_file = eglDupNativeFenceFDANDROID(linux_window.egl_display, sync);
                        ensure(fence_file >= 0);
                        (void)eglDestroySyncKHR(linux_window.egl_display, sync);

                        u64 acquire_point = linux_window.timeline_point + 1;
                        u64 release_point = linux_window.timeline_point + 2;
                        linux_window.timeline_point = release_point;
                        buffer->release_point = release_point;

                        enum { DRM_SYNCOBJ_FD_TO_HANDLE_FLAGS_IMPORT_SYNC_FILE = 1 << 0 };
                        drm_syncobj_handle imported = { .handle = linux_window.fence_handle, .fd = fence_file, .flags = DRM_SYNCOBJ_FD_TO_HANDLE_FLAGS_IMPORT_SYNC_FILE };
                        drm_syncobj_transfer transfer = { .src_handle = linux_window.fence_handle, .dst_handle = linux_window.timeline_handle, .dst_point = acquire_point };
                        bool fence_ok = ioctl(linux_window.drm_file, DRM_IOCTL_SYNCOBJ_FD_TO_HANDLE, &imported) == 0 && ioctl(linux_window.drm_file, DRM_IOCTL_SYNCOBJ_TRANSFER, &transfer) == 0;
                        ensure(fence_ok);
                        (void)close(fence_file);

                        u32 timeline = wayland.ids[Wayland_Object_SYNCOBJ_TIMELINE];
                        u32 syncobj_surface = wayland.ids[Wayland_Object_SYNCOBJ_SURFACE];
                        WAYLAND_REQUEST(syncobj_surface, WP_LINUX_DRM_SYNCOBJ_SURFACE_V1_SET_ACQUIRE_POINT, timeline, (u32)(acquire_point >> 32), (u32)acquire_point);
                        WAYLAND_REQUEST(syncobj_surface, WP_LINUX_DRM_SYNCOBJ_SURFACE_V1_SET_RELEASE_POINT, timeline, (u32)(release_point >> 32), (u32)release_point);
                    } else glFinish();

                    GPU_State *gpu = &platform->gpu;
                    buffer->presented_frame = gpu->presented_frame_count;
                    buffer->is_held_by_compositor = true;

                    bool callback_is_pending = wayland.ids[Wayland_Object_FRAME_CALLBACK] != 0;
                    if (!callback_is_pending) WAYLAND_REQUEST(surface, WL_SURFACE_FRAME, wayland_id_new(Wayland_Object_FRAME_CALLBACK));
                    WAYLAND_REQUEST(surface, WL_SURFACE_ATTACH, buffer->id, 0, 0);
                    if (wayland.ids[Wayland_Object_VIEWPORT] == 0) WAYLAND_REQUEST(surface, WL_SURFACE_SET_BUFFER_SCALE, (u32)linux_window.scale);
                    for (u32 i = 0; i < gpu->changed_areas.count; i += 1) {
                        V4 area = gpu->changed_areas.areas[i];
                        i32 right = (i32)ceilf(area.z);
                        i32 left = MAX((i32)area.x, 0);
                        right = CLAMP(right, left, (i32)buffer->width);
                        i32 bottom = (i32)ceilf(area.w);
                        i32 top = MAX((i32)area.y, 0);
                        bottom = CLAMP(bottom, top, (i32)buffer->height);
                        WAYLAND_REQUEST(surface, WL_SURFACE_DAMAGE_BUFFER, (u32)left, (u32)((i32)buffer->height - bottom), (u32)(right - left), (u32)(bottom - top));
                    }
                }
                bool must_commit = frame_is_drawn || linux_window.configure_must_be_acknowledged;
                if (must_commit) {
                    if (linux_window.configure_must_be_acknowledged) WAYLAND_REQUEST(wayland.ids[Wayland_Object_XDG_SURFACE], XDG_SURFACE_ACK_CONFIGURE, linux_window.configure_serial);
                    linux_window.configure_must_be_acknowledged = false;

                    V2 min_size = platform->window_min_size_logical;
                    V2 applied_min_size = linux_window.applied_min_size_logical;
                    bool min_size_changes = memcmp(&min_size, &applied_min_size, sizeof min_size) != 0;
                    if (min_size_changes) WAYLAND_REQUEST(toplevel, XDG_TOPLEVEL_SET_MIN_SIZE, (u32)ceilf(min_size.x), (u32)ceilf(min_size.y));
                    linux_window.applied_min_size_logical = min_size;

                    bool is_maximised = platform->frame.window_is_maximised;
                    bool size_changes = memcmp(&linux_window.width_logical, &linux_window.applied_width_logical, sizeof linux_window.width_logical) != 0 || memcmp(&linux_window.height_logical, &linux_window.applied_height_logical, sizeof linux_window.height_logical) != 0;
                    bool border_changes = size_changes || is_maximised != linux_window.applied_is_maximised;
                    linux_window.applied_width_logical = linux_window.width_logical;
                    linux_window.applied_height_logical = linux_window.height_logical;
                    linux_window.applied_is_maximised = is_maximised;
                    u32 width = (u32)linux_window.width_logical;
                    u32 height = (u32)linux_window.height_logical;
                    if (size_changes) {
                        WAYLAND_REQUEST(wayland.ids[Wayland_Object_XDG_SURFACE], XDG_SURFACE_SET_WINDOW_GEOMETRY, 0, 0, width, height);
                        u32 viewport = wayland.ids[Wayland_Object_VIEWPORT];
                        if (viewport != 0) WAYLAND_REQUEST(viewport, WP_VIEWPORT_SET_DESTINATION, width, height);

                        u32 region = wayland_id_new(Wayland_Object_REGION);
                        WAYLAND_REQUEST(wayland.ids[Wayland_Object_COMPOSITOR], WL_COMPOSITOR_CREATE_REGION, region);
                        WAYLAND_REQUEST(region, WL_REGION_ADD, 0, 0, width, height);
                        WAYLAND_REQUEST(surface, WL_SURFACE_SET_OPAQUE_REGION, region);
                        wayland_request(region, WL_REGION_DESTROY, 0, 0);
                    }

                    u32 border_surface = wayland.ids[Wayland_Object_RESIZE_BORDER_SURFACE];
                    if (border_changes && border_surface != 0) {
                        u32 border = LINUX_RESIZE_BORDER_SIZE_LOGICAL;
                        WAYLAND_REQUEST(wayland.ids[Wayland_Object_RESIZE_BORDER_VIEWPORT], WP_VIEWPORT_SET_DESTINATION, width + 2 * border, height + 2 * border);
                        u32 region = wayland_id_new(Wayland_Object_REGION);
                        WAYLAND_REQUEST(wayland.ids[Wayland_Object_COMPOSITOR], WL_COMPOSITOR_CREATE_REGION, region);
                        if (!is_maximised) WAYLAND_REQUEST(region, WL_REGION_ADD, 0, 0, width + 2 * border, height + 2 * border);
                        WAYLAND_REQUEST(border_surface, WL_SURFACE_SET_INPUT_REGION, region);
                        wayland_request(region, WL_REGION_DESTROY, 0, 0);
                        wayland_request(border_surface, WL_SURFACE_COMMIT, 0, 0);
                    }

                    wayland_request(surface, WL_SURFACE_COMMIT, 0, 0);
                }
            }

            f64 now = time_relative_timestamp();
            bool earlier_request_is_due = requested_timestamp != 0.0 && now >= requested_timestamp;
            bool request_arrived = atomic_load_u32(&platform->frame_is_requested) != 0;
            bool picture_change_is_expected = !verifies || !frame_is_drawn || request_arrived || earlier_request_is_due;
            assert(picture_change_is_expected && "a frame changed the picture without requesting a follow-up frame");
            bool next_request_is_due = platform->frame_requested_timestamp != 0.0 && now >= platform->frame_requested_timestamp;
            bool follow_up_is_requested = request_arrived || next_request_is_due;
            verifies_next = BUILD_DEBUG && renders && !follow_up_is_requested;
        } else if (frame_is_needed) verifies_next = false;
    }
    if (wayland.is_disconnected) log_error("the Wayland compositor closed the connection");
}

static Platform_Result os_clipboard_set(OS_Clipboard_Content content) {
    u32 manager = wayland.ids[Wayland_Object_DATA_DEVICE_MANAGER];
    u32 device = wayland.ids[Wayland_Object_DATA_DEVICE];
    bool ok = manager != 0 && device != 0;

    if (ok) {
        for (u32 i = 0; i < LINUX_CLIPBOARD_SEND_CAPACITY; i += 1) {
            Linux_Clipboard_Send *send = &linux_window.clipboard_sends[i];
            if (send->file > 0) (void)close(send->file);
            *send = (Linux_Clipboard_Send){0};
        }
        Arena *arena = &linux_window.clipboard_arena;
        arena_clear(arena);
        linux_window.clipboard_content = (String){0};
        switch (content.type) {
            case OS_Clipboard_Content_Type_TEXT_UTF8: {
                ok = content.bytes.count <= arena_room(arena);
                if (ok) {
                    char *bytes = arena_make_(arena, content.bytes.count, 1, false);
                    memcpy(bytes, content.bytes.data, content.bytes.count);
                    linux_window.clipboard_content = (String){ .data = bytes, .count = content.bytes.count };
                }
            } break;
            case OS_Clipboard_Content_Type_IMAGE_RGBA8: {
                assert(content.bytes.count == (u64)content.image_width * content.image_height * 4);
                int width = (int)content.image_width;
                int height = (int)content.image_height;
                u64 memory_size = png_encode_memory_size(width, height);
                ok = memory_size + content.bytes.count + ARENA__ALIGNMENT <= arena_room(arena);
                if (ok) {
                    u64 pixel_count = content.bytes.count / 4;
                    u32 *pixels = arena_make_(arena, content.bytes.count, 1, false);
                    const u8 *bytes = (const u8 *)content.bytes.data;
                    for (u64 i = 0; i < pixel_count; i += 1) pixels[i] = (u32)bytes[4 * i] << 24 | (u32)bytes[4 * i + 1] << 16 | (u32)bytes[4 * i + 2] << 8 | (u32)bytes[4 * i + 3];
                    void *memory = arena_make_(arena, memory_size, 1, false);
                    png_File file = png_encode(pixels, width, height, memory);
                    linux_window.clipboard_content = (String){ .data = (const char *)file.bytes, .count = file.count };
                }
            } break;
            default: unreachable;
        }
    }

    if (ok) {
        bool is_text = content.type == OS_Clipboard_Content_Type_TEXT_UTF8;
        linux_window.clipboard_content_is_text = is_text;
        u32 source = wayland_id_new(Wayland_Object_DATA_SOURCE);
        WAYLAND_REQUEST(manager, WL_DATA_DEVICE_MANAGER_CREATE_DATA_SOURCE, source);
        static const char *const text_types[] = { "text/plain;charset=utf-8", "text/plain", "UTF8_STRING" };
        static const char *const image_types[] = { "image/png" };
        const char *const *types = is_text ? text_types : image_types;
        u32 type_count = is_text ? COUNT_OF(text_types) : COUNT_OF(image_types);
        for (u32 i = 0; i < type_count; i += 1) {
            wayland_request_begin(source, WL_DATA_SOURCE_OFFER);
            wayland_request_text(types[i]);
            wayland_request_end();
        }
        WAYLAND_REQUEST(device, WL_DATA_DEVICE_SET_SELECTION, source, linux_window.last_input_serial);
    }
    return ok ? Platform_Result_DONE : Platform_Result_FAILED;
}

static String os_clipboard_text(Arena *arena) {
    String text = {0};
    bool is_ours = wayland.ids[Wayland_Object_DATA_SOURCE] != 0;
    if (is_ours && linux_window.clipboard_content_is_text) {
        String content = linux_window.clipboard_content;
        bool fits = content.count <= arena_room(arena);
        if (fits) {
            char *bytes = arena_make_(arena, content.count, 1, false);
            memcpy(bytes, content.data, content.count);
            text = (String){ .data = bytes, .count = content.count };
        }
    }

    const Linux_Clipboard_Offer *offer = 0;
    for (u32 i = 0; !is_ours && i < LINUX_CLIPBOARD_OFFER_CAPACITY; i += 1) {
        const Linux_Clipboard_Offer *candidate = &linux_window.clipboard_offers[i];
        bool is_selection = candidate->id != 0 && candidate->id == linux_window.clipboard_offer_id;
        if (is_selection) offer = candidate;
    }
    bool offer_has_text = false;
    if (offer != 0) offer_has_text = offer->has_text_utf8 || offer->has_text;
    int pipe_files[2] = { -1, -1 };
    bool pipe_ok = offer_has_text && pipe2(pipe_files, O_CLOEXEC) == 0;
    if (pipe_ok) {
        wayland_request_begin(offer->id, WL_DATA_OFFER_RECEIVE);
        wayland_request_text(offer->has_text_utf8 ? "text/plain;charset=utf-8" : "text/plain");
        wayland_request_end();
        wayland.out_files[wayland.out_file_count] = pipe_files[1];
        wayland.out_file_count += 1;
        wayland_flush();

        char *start = arena_make_(arena, 0, 1, false);
        u64 count = 0;
        f64 seconds_max = 1.0;
        f64 end_timestamp = time_relative_timestamp() + seconds_max;
        bool is_finished = false;
        bool is_too_large = false;
        META(may_never_end)
        while (!is_finished && !is_too_large && time_relative_timestamp() < end_timestamp) {
            enum { CHUNK_SIZE = 1 << 16, WAIT_NANOSECONDS = 50000000 };
            struct timespec timeout = { .tv_nsec = WAIT_NANOSECONDS };
            Linux_pollfd file = { .fd = pipe_files[0], .events = POLLIN };
            bool is_ready = ppoll(&file, 1, &timeout, 0) > 0;
            is_too_large = arena_room(arena) < CHUNK_SIZE;
            if (is_ready && !is_too_large) {
                META(uninitialised) char chunk[CHUNK_SIZE];
                ssize_t read_size = read(pipe_files[0], chunk, sizeof chunk);
                is_finished = read_size <= 0;
                if (read_size > 0) {
                    char *bytes = arena_make_(arena, (size_t)read_size, 1, false);
                    memcpy(bytes, chunk, (size_t)read_size);
                    if (count == 0) start = bytes;
                    count += (u64)read_size;
                }
            }
        }
        (void)close(pipe_files[0]);
        if (is_finished) text = (String){ .data = start, .count = count };
        else if (is_too_large) log_error("the text on the clipboard is too large to paste");
        else log_error("the program that owns the clipboard doesn't answer");
    }
    return text;
}

static bool platform_app_icon_rgba8(u32 size, u32 *pixels) {
    (void)size;
    (void)pixels;
    return false;
}

static void platform_window_dark_set(Platform *platform, bool is_dark) {
    (void)platform;
    (void)is_dark;
}
