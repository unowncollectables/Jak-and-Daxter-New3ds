/* The game's own option menu, run under qemu-arm (check.sh): its lists, its
 * button handling and its settings are the compiled game code; the port's
 * files under test are gk-native-options.c, native-stock-common-text.inc and
 * the panel in native-source-journal.c, included here for its statics. */
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ucontext.h>
#include <unistd.h>
#include "native-source-journal.c"
#include "gkmanifest.h"
#include "gk-native-options.h"

#define W(a) (*(uint32_t*)(gk_ee_base + (a)))
#define F(a) (*(float*)(gk_ee_base + (a)))
#define NO GK_SYMTAB_OFF
#define YES (GK_SYMTAB_OFF + GK_SYM_SLOT)
#define ROOM 0x2D10000u /* the level data area */
enum { RIGHT = 1 << 5, DOWN = 1 << 6, LEFT = 1 << 7, CROSS = 1 << 14, SQUARE = 1 << 15 };

extern void (*gk_log_sink)(const char*);
static const char* where = "boot";
static char last_log[256];
static int bad;
static uint8_t bottom[320 * 240 * 3];
u8* gfxGetFramebuffer(gfxScreen_t s, gfx3dSide_t e, u16* w, u16* h)
{
	(void)s;
	(void)e;
	*w = 240;
	*h = 320;
	return bottom;
}

static void sink(const char* l)
{
	if (getenv("LOG")) fputs(l, stderr);
	if (strstr(l, "common text")) snprintf(last_log, sizeof last_log, "%s", l);
}
static void died(int s, siginfo_t* i, void* c)
{
	const ucontext_t* u = c;
	printf("FAIL signal %d in %s pc=%lx lr=%lx addr=%p\n", s, where, (unsigned long)u->uc_mcontext.arm_pc,
	       (unsigned long)u->uc_mcontext.arm_lr, i->si_addr);
	fflush(stdout);
	_exit(3);
}
static void check(int ok, const char* what, ...)
{
	va_list v;
	va_start(v, what);
	fputs(ok ? "ok   " : "FAIL ", stdout);
	vprintf(what, v);
	putchar('\n');
	va_end(v);
	bad += !ok;
}
static uint32_t call(const char* fn, uint32_t a, uint32_t b, uint32_t c)
{
	const uint32_t args[8] = { a, b, c }, at = gk_func_value(fn);
	where = fn;
	if (!at) { printf("FAIL no function %s\n", fn); exit(2); }
	return gk_callv(gk_ee_base + at, gk_ee_base, NO, GK_SYMTAB_OFF, args);
}

/* the kernel's format, as the game's text code calls it */
uint32_t bridge_format_real(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
static uint32_t string(uint32_t at, uint32_t room, const char* s)
{
	W(at - 4) = gk_type_offset("string");
	W(at) = room;
	memset(gk_ee_base + at + 4, 0, room);
	strcpy((char*)gk_ee_base + at + 4, s);
	return at;
}
static uint32_t bits(float f)
{
	uint32_t v;
	memcpy(&v, &f, 4);
	return v;
}
static void format1(const char* fmt, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, const char* want)
{
	const uint32_t out = string(ROOM + 0x6004u, 200, "");
	bridge_format_real(out, string(ROOM + 0x6104u, 100, fmt), a, b, c, d, e, 0);
	const char* got = (const char*)gk_ee_base + out + 4;
	check(!strcmp(got, want), "format \"%s\" gives \"%s\"", fmt, got);
}
static void format(void)
{
	const uint32_t yes = string(ROOM + 0x6204u, 16, "YES"), no = string(ROOM + 0x6304u, 16, "NO");
	/* the menu's own */
	format1("~2D%", 7, 0, 0, 0, 0, " 7%");
	format1("~2D%", 100, 0, 0, 0, 0, "100%");
	format1("~D/~D", 45, 2000, 0, 0, 0, "45/2000");
	format1("~30L~S~0L ~S", yes, no, 0, 0, 0, "~30LYES~0L NO");
	format1("~0L~S ~30L~S~1L", yes, no, 0, 0, 0, "~0LYES ~30LNO~1L");
	format1("~S: ~S", yes, no, 0, 0, 0, "YES: NO");
	format1("~X/~X/20~2X   ~2X:~2X", 0x12, 0x5, 0x26, 0x7, 0x59, "12/5/2026   07:59");
	/* a text of the disc's own, given as the format */
	format1("R~Y~-22H~-5V'~ZE ~D", 1, 0, 0, 0, 0, "R~Y~-22H~-5V'~ZE 1");
	/* the rest */
	format1("~8D|~8,'0D|~d", (uint32_t)-42, 42, (uint32_t)-7, 0, 0, "     -42|00000042|-7");
	format1("~4X|~b|~C", 0xffffff80u, 5, 'A', 0, 0, "-ff80|101|A");
	format1("~f ~F ~,,1f ~m ~6,,2r", bits(1.5f), bits(-2.25f), bits(9.99f), bits(6144.f), bits(16384.f),
	        "1.5000      -2.2500 9.9 1.5000  90.00");
	format1("~5S|~2S|~A|~S~%", yes, yes, no, sym("village1"), 0, "  YES|Y~|\"NO\"|village1\n");
	format1("~~~T~S ~A", NO, YES, 0, 0, 0, "~\t#f #t");
	const uint32_t out = string(ROOM + 0x6004u, 8, "tit");
	bridge_format_real(out, string(ROOM + 0x6104u, 100, ".DGO"), 0, 0, 0, 0, 0, 0);
	bridge_format_real(out, string(ROOM + 0x6104u, 100, "123"), 0, 0, 0, 0, 0, 0);
	check(!memcmp(gk_ee_base + out + 4, "tit.DGO1\0", 8), "format adds to a string, up to its room");
}

/* ------- the pieces of a running game that the menu looks at ------- */
static uint32_t menu, set;
static void stage(const char* level)
{
	const uint32_t target = ROOM + 0x1004u, lev = ROOM + 0x2004u;
	W(target - 4) = gk_type_offset("target");
	W(target + 472) = lev;
	W(lev - 4) = gk_type_offset("level");
	W(lev) = sym(level);
	W(lev + 16) = sym("active");
	W(lev + 52) = call("lookup-level-info", sym(level), 0, 0);
	gk_set_sym_value("*target*", target);
}
static void open_menu(void)
{
	const uint32_t link = ROOM + 0x4000u;
	menu = ROOM + 0x5004u;
	memset(gk_ee_base + menu - 4, 0, 0x1000);
	W(menu - 4) = gk_type_offset("progress");
	W(menu + 20) = link;
	W(menu + 36) = 1;
	W(link) = menu;
	W(menu + 144) = W(menu + 168) = NO;
	W(menu + 124) = W(menu + 128) = 0xffffffffu;
	W(menu + 72) = gk_sym_value("progress-normal"); /* can-go-back? asks */
	gk_set_sym_value("*progress-process*", link);
	gk_set_sym_value("*master-mode*", sym("progress"));
	call("init-game-options", menu, 0, 0);
}
/* ART.CGO's game-cnt, as the loader hands it over: a made-up one, with the
 * two totals the disc's file adds up to (2000 Orbs, 112 Scout Flies) */
static void counts(void)
{
	const uint32_t entry = ROOM + 0x9000u, at = entry + 64, heap = ROOM + 0x8f00u, room = ROOM + 0xa000u;
	static const char link[] = "\0\x80game-count-info\0\0\0\0";
	const uint32_t data = 8 + 16 * 8, len = 16 + data + 12 + sizeof link;
	W(entry) = len;
	strcpy((char*)gk_ee_base + entry + 4, "game-cnt");
	W(at) = 0xffffffffu;
	W(at + 4) = 12 + sizeof link;
	W(at + 8) = 4;
	W(at + 12) = data;
	W(at + 16) = 0xffffffffu; /* the type goes here */
	W(at + 20) = 16;
	for (int i = 0; i < 16; i++)
	{
		W(at + 24 + 8 * i) = 125;
		W(at + 28 + 8 * i) = 7;
	}
	const uint32_t l = at + 16 + data;
	W(l) = 0xffffffffu;
	W(l + 4) = 12 + sizeof link;
	W(l + 8) = 2;
	memcpy(gk_ee_base + l + 12, link, sizeof link);
	W(heap) = W(heap + 8) = room;
	W(heap + 4) = W(heap + 12) = room + 0x1000u;
	const uint32_t args[8] = { at, entry + 4, len, heap, 0 };
	where = "link-begin";
	gk_callv(gk_ee_base + gk_sym_value("link-begin"), gk_ee_base, NO, GK_SYMTAB_OFF, args);
	check(gk_sym_value("*game-counts*") == room + 4, "the totals file registers itself");
	stage("village1");
	open_menu();
	call("calculate-completion", menu, 0, 0);
	int orbs = 0, flies = 0;
	for (unsigned i = 0; i < 200; i++)
	{
		orbs += W(menu + 120 + 4 * i) == 2000;
		flies += W(menu + 120 + 4 * i) == 112;
	}
	check(orbs == 1 && flies == 1, "the menu's totals: 2000 Orbs, 112 Scout Flies");
}

static void enter(int screen) { call("(method enter! progress)", menu, (uint32_t)screen, 0); }
static uint32_t pad(void) { return W(gk_sym_value("*cpad-list*") + 4); }
static void press(uint32_t button)
{
	W(pad() + 40) = W(pad() + 56) = button; /* held, and newly so */
	call("(method respond-common progress)", menu, 0, 0);
	W(pad() + 40) = W(pad() + 56) = 0;
}

/* ------- what the bottom screen says ------- */
static struct np_view v;
static const struct np_view* panel(void)
{
	np_fill(&v, menu, W(menu + 124));
	if (getenv("DUMP"))
	{
		static int n;
		char f[256];
		snprintf(f, sizeof f, "%s/%02d-screen%u.ppm", getenv("DUMP"), n++, (unsigned)W(menu + 124));
		np_draw_owner(menu, true);
		FILE* o = fopen(f, "wb");
		if (!o) return &v;
		fprintf(o, "P6\n320 240\n255\n");
		for (int y = 0; y < 240; y++)
			for (int x = 0; x < 320; x++)
			{
				const uint8_t* p = bottom + x * 720 + 3 * (239 - y);
				const uint8_t rgb[3] = { p[2], p[1], p[0] };
				fwrite(rgb, 1, 3, o);
			}
		fclose(o);
	}
	return &v;
}
static int says(const char* heading, const char* rows)
{
	char s[512] = "";
	panel();
	for (int i = 0; i < v.rows; i++)
		snprintf(s + strlen(s), sizeof s - strlen(s), "%s%s%s%s%s", i ? ", " : "", i == v.on ? "*" : "", v.row[i].label,
		         v.row[i].detail[0] ? "=" : "", v.row[i].detail);
	const int ok = !strcmp(v.heading, heading) && !strcmp(s, rows);
	if (!ok) printf("     [%s] %s | %s\n", v.heading, s, v.legend);
	return ok;
}
/* a text file as the game holds one: { id, string }, in the order of the ids */
static void text(const char* const* t)
{
	const uint32_t at = ROOM + 0x8000u;
	uint32_t n = 0, s = at + 0x1000u;
	W(at - 4) = gk_type_offset("game-text-info");
	W(at + 4) = 0;
	for (; t[2 * n]; n++, s += 0x100)
	{
		W(at + 12 + 8 * n) = (uint32_t)strtoul(t[2 * n], 0, 16);
		W(at + 16 + 8 * n) = s;
		W(s - 4) = gk_type_offset("string");
		W(s) = 0x80; /* a string's length is the room it has */
		memset(gk_ee_base + s + 4, 0, 0x80);
		strcpy((char*)gk_ee_base + s + 4, t[2 * n + 1]);
	}
	W(at) = n;
	gk_set_sym_value("*common-text*", at);
}

static void lists(void)
{
	stage("village1");
	open_menu();
	gk_set_sym_value("*common-text*", NO);
	enter(3);
	check(says("Options", "*Game options, Graphics options, Sound options, Load game, Save game, Quit game, Back"),
	      "the main list, no text file");
	press(DOWN);
	press(DOWN);
	press(CROSS);
	check(W(menu + 132) == 6, "the third row opens the sound screen");
	enter(6);
	F(set + 428 + 4) = 75.f;
	F(set + 428 + 8) = 65.f;
	F(set + 428 + 12) = 100.f;
	check(says("Sound options", "*Effects volume=75%, Music volume=65%, Speech volume=100%, Back"), "the volumes the game holds");
	enter(4);
	check(says("Game options", "*Vibration=On, Play hints=On, Language=English, Back"), "the game screen");
	press(CROSS);
	check(W(menu + 144) != NO && !strcmp(panel()->legend, "D-pad Adjust   A Done   Y Undo"), "a chosen row can be changed");
	press(RIGHT);
	check(W(set + 428 + 40) == NO && !strcmp(panel()->row[0].detail, "Off"), "right turns vibration off");
	press(SQUARE);
	check(W(set + 428 + 40) == YES && !strcmp(panel()->row[0].detail, "On"), "Y puts it back");
	enter(5);
	check(says("Graphics options", "*Center screen=0, 0, Aspect ratio=4:3, Back"), "the graphics screen");
	enter(34);
	check(says("Return to title?", "Yes, *No"), "leaving the game starts on No");
	press(LEFT);
	check(says("Return to title?", "*Yes, No"), "left chooses Yes");
	for (int s = 7; s <= 33; s++)
	{
		if (s == 27 || s == 28) continue;
		W(menu + 124) = (uint32_t)s; /* set, not entered: no save starts from here */
		panel();
		check(v.heading[0] && v.legend[0] && (v.line[0][0] || (s >= 16 && s <= 18)) && (v.rows || (s >= 12 && s <= 15)),
		      "screen %d has its words and buttons: %s", s, v.heading);
	}
	W(menu + 124) = 27;
	W(menu + 140) = 0;
	check(says("Main menu", "*New game, Load game, Options, Back"), "the title's list");
	W(menu + 124) = 28;
	check(says("Options", "*Game options, Graphics options, Sound options, Back"), "the title's options");
}

static void words(void)
{
	static const char* const english[] = { "127", "GAME OPTIONS", "13e", "BACK", "14f", "EMPTY", "150", "OPTIONS",
		"220", "SANDOVER VILLAGE", "222", "FORBIDDEN JUNGLE", 0 };
	/* accents the way the disc's text has them: over the letter before or after */
	static const char* const accent[] = { "10e", "R~Y~-22H~-5V'~ZE~Y~-22H~-5V`~ZGLAGES", 0 };
	const uint32_t info = gk_sym_value("*game-info*");
	char b[40];
	text(english);
	W(menu + 156) = 1; /* the level the menu shows */
	enter(3);
	check(!strcmp(panel()->area, "Sandover Village"), "the level shown on the menu: '%s'", v.area);
	enter(0);
	F(info + 92) = 7;
	F(info + 16) = 45;
	F(info + 88) = 3;
	F(menu + 148) = 9.5f;
	check(says("Paused", "*Power Cells=7, Precursor Orbs=45, Scout Flies=3, Completed=9%"), "the counts");
	stage("jungle");
	check(np_level_info_name(W(W(W(gk_sym_value("*target*") + 472) + 52) + 12), b, sizeof b) && !strcmp(b, "Forbidden Jungle"),
	      "a level without a picture has its name: '%s'", b);
	text(accent);
	np_say(0x10e, b, sizeof b);
	check(!strcmp(b, "Reglages"), "accents and codes are left out: '%s'", b);
}

static void files(void)
{
	static const char* const names[] = { "13e", "BACK", "13f", "CONTINUE WITHOUT SAVING", "14c", "SAVE GAME", "14f", "EMPTY",
		"222", "FORBIDDEN JUNGLE", 0 };
	const uint32_t card = ROOM + 0x7000u, f = card + 28 + 68;
	text(names);
	enter(17);
	W(menu + 288) = card;
	memset(gk_ee_base + card, 0, 300);
	W(card) = W(card + 4) = W(card + 8) = W(card + 12) = 1;
	W(f) = 1;
	W(f + 4) = W(call("lookup-level-info", sym("jungle"), 0, 0) + 12);
	F(f + 20) = 12.6f;
	check(says("Save game", "*Empty, Forbidden Jungle=12%, Empty, Empty, Back"), "the files show where and how far");
}

static void language(void)
{
	stage("village1");
	open_menu();
	W(set + 12 + 24) = W(set + 428 + 24) = 0;
	enter(4);
	press(DOWN);
	press(DOWN);
	press(CROSS);
	press(RIGHT);
	check(W(set + 428 + 24) == 1, "right on Language picks French (%lu)", (unsigned long)W(set + 428 + 24));
	W(set + 12 + 24) = 1;  /* the settings' update at the end of the frame */
	W(menu + 200) = NO;    /* the name has slid into place */
	last_log[0] = 0;
	press(CROSS);
	check(strstr(last_log, "language=1") != 0, "leaving it asks for the French text file");
	W(set + 12 + 24) = W(set + 428 + 24) = 0;
}

static uint32_t handler(const char* state, unsigned at) { return W(gk_sym_value(state) + at); }
static void picture(void)
{
	float x, w;
	int sx, sy;
	const uint32_t cam = gk_sym_value("*math-camera*"), pc = gk_sym_value("*pc-settings*");
	const uint32_t ntsc = sym("ntsc"), narrow = sym("aspect4x3"), wide = sym("aspect16x9");
	check(handler("progress-normal", 20) == gk_func_value("anon-function-1202"), "the PC game's menu drawing is in place first");
	stage("village1");
	gk_native_options_frame();
	check(handler("progress-normal", 20) == gk_func_value("anon-function-592") &&
	      handler("progress-normal", 12) == gk_func_value("anon-function-594") &&
	      handler("progress-coming-in", 20) == gk_func_value("anon-function-592") &&
	      handler("progress-going-out", 20) == gk_func_value("anon-function-592") &&
	      handler("progress-going-out", 24) == gk_func_value("anon-function-93"), "the PS2 game's handlers draw the menu");
	W(set + 428 + 72) = narrow;
	call("(method update-from-os pc-settings)", pc, 0, 0);
	call("update-math-camera", cam, ntsc, narrow);
	const float across = F(cam + 12), high = F(cam + 16);
	gk_hud_window(&x, &w);
	check(x == 40.f && w == 320.f, "4:3: the HUD in the middle");
	open_menu();
	enter(5);
	press(DOWN);
	press(CROSS);
	press(RIGHT);
	press(CROSS);
	check(W(set + 428 + 72) == wide, "the menu sets 16:9");
	gk_native_options_frame();
	call("(method update-from-os pc-settings)", pc, 0, 0);
	call("update-math-camera", cam, ntsc, wide);
	gk_hud_window(&x, &w);
	printf("     camera slopes: 4:3 %g by %g, 16:9 %g by %g\n", (double)across, (double)high, (double)F(cam + 12),
	       (double)F(cam + 16));
	check(x == 0.f && w == 400.f, "16:9: the HUD across the screen");
	check(F(cam + 12) == across && F(cam + 16) < high * 0.76f && F(cam + 16) > high * 0.74f,
	      "16:9: the camera sees the PS2's widescreen height");
	W(set + 428 + 72) = narrow;
	stage("title");
	gk_native_options_frame();
	check(W(pc + 320) == NO && F(pc + 96) < 1.34f, "the title keeps its own way");
	W(set + 428 + 72) = wide;
	gk_native_options_frame();
	gk_hud_window(&x, &w);
	check(F(pc + 96) > 1.77f && w == 400.f, "and follows the choice");
	W(set + 428 + 72) = narrow;
	gk_native_options_frame();

	stage("village1");
	call("set-video-mode", ntsc, 0, 0);
	check((int)W(set + 428 + 36) == 8, "the picture's middle is line 8");
	W(set + 12 + 32) = 0;
	W(set + 12 + 36) = 8;
	gk_screen_shift(&sx, &sy);
	check(!sx && !sy, "centered: no move");
	open_menu();
	enter(5);
	press(CROSS);
	for (int i = 0; i < 32; i++)
	{
		W(pad() + 40) = i < 20 ? RIGHT : DOWN; /* held, not newly pressed */
		call("(method respond-common progress)", menu, 0, 0);
		W(set + 12 + 32) = W(set + 428 + 32);
		W(set + 12 + 36) = W(set + 428 + 36);
	}
	W(pad() + 40) = 0;
	gk_screen_shift(&sx, &sy);
	printf("     20 right and 12 down: %d, %d pixels; the panel says %s\n", sx, sy, panel()->row[0].detail);
	check(sx == 6 && sy == 6 && !strcmp(v.row[0].detail, "20, 12"), "holding the D-pad moves the picture");
	W(set + 428 + 32) = 0;
	W(set + 428 + 36) = 8;
}

static void date(void)
{
	const uint32_t t = ROOM + 0x3000u, args[8] = { t };
	const uint8_t* p = gk_ee_base + t;
	char want[32], got[32];
	const time_t now = time(0);
	const struct tm* n = localtime(&now);
	memset(gk_ee_base + t, 0xee, 8);
	gk_callv(gk_ee_base + gk_sym_value("scf-get-time"), gk_ee_base, NO, GK_SYMTAB_OFF, args);
	snprintf(want, sizeof want, "%d/%d/20%02d %02d", n->tm_mon + 1, n->tm_mday, n->tm_year % 100, n->tm_hour);
	snprintf(got, sizeof got, "%x/%x/20%02x %02x", p[6], p[5], p[7], p[3]); /* as the file screen prints it */
	check(!p[0] && !strcmp(want, got), "a save's date: %s", got);
}

int main(void)
{
	static char alt[65536];
	const stack_t st = { .ss_sp = alt, .ss_size = sizeof alt };
	struct sigaction a = { .sa_sigaction = died, .sa_flags = SA_SIGINFO | SA_ONSTACK };
	sigaltstack(&st, 0);
	sigaction(SIGSEGV, &a, 0);
	sigaction(SIGILL, &a, 0);
	sigaction(SIGBUS, &a, 0);
	sigaction(SIGALRM, &a, 0);
	alarm(20);
	setvbuf(stdout, 0, _IOLBF, 0);
	gk_log_sink = sink;
	gk_init();
	gk_run_top_level();
	set = gk_sym_value("*setting-control*");
	W(gk_sym_value("*game-info*")) = sym("play");
	gk_set_sym_value("*kernel-boot-message*", sym("play")); /* as main.c does */
	journal_art_ready = true;
	memset(gk_source_journal_art, 0x20, PAGE_BYTES);
	format();
	date();
	counts();
	picture();
	lists();
	words();
	files();
	language();
	printf("pause menu: %s\n", bad ? "FAIL" : "PASS");
	return bad ? 1 : 0;
}
