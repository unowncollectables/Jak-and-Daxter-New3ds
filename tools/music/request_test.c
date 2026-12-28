/* The game's own requests for sound banks and music (check-requests.sh). The
 * levels, Jak and the clock are set up here; which bank or music is asked for,
 * and when, is the compiled game's update-sound-banks and
 * (method update setting-control), called once a frame as its display loop
 * does. RUN7=1 shows the fault run 7 found: no music at Sandover. */
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "3ds.h"
#include "gklite.h"
#include "gkmanifest.h"

#define W(a) (*(uint32_t*)(gk_ee_base + (a)))
#define F(a) (*(float*)(gk_ee_base + (a)))
#define NO GK_SYMTAB_OFF
#define YES (GK_SYMTAB_OFF + GK_SYM_SLOT)
#define JAK (0x2D10000u + 0x1004u)
enum { CURRENT = 12, DEFAULT = 428, MUSIC_VOLUME = 8, FLAVA = 76, MUSIC = 92 };

static char asked[400];
static int bad;
void gk_native_sfx_loader(const void* bytes, size_t len) { (void)bytes; (void)len; }
void gk_native_music_rpc(unsigned port, const void* bytes, size_t len)
{
	static const char* const what[] = { "bank", "music", "-bank" };
	const uint8_t* p = bytes;
	const unsigned cmd = p[2] | p[3] << 8;
	if (port != 1 || len != 80 || cmd > 2) return;
	const size_t n = strlen(asked);
	snprintf(asked + n, sizeof asked - n, "%s%s %.16s", n ? ", " : "", what[cmd], p + 16);
}
static void check(const char* when, const char* want)
{
	const int ok = !strcmp(asked, want);
	printf("%s %s: %s\n", ok ? "ok  " : "FAIL", when, asked[0] ? asked : "nothing");
	if (!ok) printf("     wanted: %s\n", want[0] ? want : "nothing");
	bad += !ok;
	asked[0] = 0;
}
static uint32_t sym(const char* s)
{
	const int i = gk_sym_index(s);
	if (i < 0) { printf("FAIL no symbol %s\n", s); exit(2); }
	return GK_SYMTAB_OFF + (GK_SYM_RESERVED + (uint32_t)i) * GK_SYM_SLOT;
}
static const char* where = "the start";
static uint32_t call(const char* fn, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f)
{
	const uint32_t args[8] = { a, b, c, d, e, f }, at = gk_func_value(fn);
	where = fn;
	if (!at) { printf("FAIL no function %s\n", fn); exit(2); }
	return gk_callv(gk_ee_base + at, gk_ee_base, NO, GK_SYMTAB_OFF, args);
}
static uint32_t set;
/* the levels in memory and shown; `here` is the one of Jak's continue point */
static void levels(const char* a, const char* b, const char* here)
{
	const char* const name[2] = { a, b };
	for (int i = 0; i < 2; i++)
	{
		const uint32_t l = gk_sym_value("*level*") + 0x60u + 0xa30u * (uint32_t)i;
		W(l) = name[i] ? sym(name[i]) : NO;
		W(l + 16) = sym(name[i] ? "active" : "inactive");
		W(l + 52) = name[i] ? call("lookup-level-info", W(l), 0, 0, 0, 0, 0) : NO;
	}
	/* the display loop sets this from the continue point's level */
	W(set + DEFAULT + MUSIC) = W(call("lookup-level-info", sym(here), 0, 0, 0, 0, 0) + 24);
}
static void volume(float v)
{
	uint32_t bits;
	memcpy(&bits, &v, 4);
	call("(method set-setting setting-control)", set, JAK, sym("music-volume"), sym("abs"), bits, 0);
}
static void volume_back(void) { call("(method remove-setting setting-control)", set, JAK, sym("music-volume"), 0, 0, 0); }
static void frames(int n)
{
	while (n--)
	{
		call("update-sound-banks", 0, 0, 0, 0, 0, 0);
		call("(method update setting-control)", set, 0, 0, 0, 0, 0);
	}
}
static void died(int s)
{
	printf("FAIL signal %d in %s\n", s, where);
	fflush(stdout);
	_exit(3);
}
static void start(void)
{
	gk_init();
	gk_run_top_level();
	set = gk_sym_value("*setting-control*");
	const float one = 1.f;
	uint32_t bits;
	memcpy(&bits, &one, 4);
	call("(method set-time-ratios display)", gk_sym_value("*display*"), bits, 0, 0, 0, 0); /* 60 frames a second */
	memset(gk_ee_base + JAK - 4, 0, 0x400);
	W(JAK - 4) = gk_type_offset("target");
	for (uint32_t i = 0; i < 4; i++) W(JAK + 92 + 4 * i) = NO; /* his settings: an empty list */
	asked[0] = 0;
}

int main(int argc, char** argv)
{
	signal(SIGSEGV, died);
	signal(SIGBUS, died);
	signal(SIGILL, died);
	signal(SIGALRM, died);
	alarm(40);
	setvbuf(stdout, 0, _IOLBF, 0);
	const int part = argc > 1 ? atoi(argv[1]) : 0;
	if (!part)
	{
		/* one game per case */
		for (char n = '1'; n <= '4'; n++)
		{
			char c[300];
			snprintf(c, sizeof c, "qemu-arm-static %s %c", argv[0], n);
			fflush(stdout);
			bad += system(c) != 0;
		}
		printf("sound requests: %s\n", bad ? "FAIL" : "PASS");
		return bad ? 1 : 0;
	}
	start();
	if (getenv("RUN7")) /* what a slice without gsound.gc's two lines did */
	{
		gk_set_sym_value("*sound-bank-1*", NO);
		gk_set_sym_value("*sound-bank-2*", NO);
	}
	volume(0.f);
	if (part == 1)
	{
		levels("title", 0, "title");
		F(set + CURRENT + MUSIC_VOLUME) = 0.f; /* START before the title has its volume */
		frames(30);
		check("title, still silent", "");
		levels("village1", 0, "village1");
		frames(30);
		check("a save at Sandover, while the level comes up", "-bank empty1, bank village1");
		volume_back();
		frames(120);
		check("a save at Sandover, in play", "music village1");
		levels("village1", "beach", "beach");
		frames(30);
		check("on to the Beach", "-bank empty2, bank beach, music beach");
	}
	if (part == 2)
	{
		levels("title", 0, "title");
		volume_back();
		frames(30);
		check("the title, once it has its volume", "music village1");
		levels("village1", 0, "village1");
		frames(30);
		check("from there a save at Sandover", "-bank empty1, bank village1");
	}
	if (part == 3)
	{
		F(set + CURRENT + MUSIC_VOLUME) = 0.f;
		levels("village1", "misty", "misty");
		frames(200);
		check("the opening, which mutes music", "-bank empty1, bank village1, -bank empty2, bank misty");
		levels("training", 0, "training");
		volume_back();
		frames(120);
		check("then Geyser Rock, which has the village's music", "-bank village1, bank training, music village1");
	}
	if (part == 4)
	{
		/* every level by itself: its bank, and its music where that changes */
		static const char* const all[][2] = { { "training", "village1" }, { "beach", "beach" }, { "jungle", "jungle" },
			{ "misty", "misty" }, { "firecanyon", "firecanyon" }, { "village2", "village2" }, { "sunken", "sunken" },
			{ "swamp", "swamp" }, { "rolling", "rolling" }, { "ogre", "ogre" }, { "village3", "village3" }, { "snow", "snow" },
			{ "maincave", "maincave" }, { "darkcave", 0 }, { "robocave", 0 }, { "lavatube", "lavatube" },
			{ "citadel", "citadel" }, { "finalboss", "finalboss" } };
		const char* before = "empty1";
		volume_back();
		for (unsigned i = 0; i < sizeof all / sizeof *all; i++)
		{
			char want[100];
			levels(all[i][0], 0, all[i][0]);
			frames(60);
			snprintf(want, sizeof want, "-bank %s, bank %s%s%s", before, all[i][0], all[i][1] ? ", music " : "",
			         all[i][1] ? all[i][1] : "");
			check(all[i][0], want);
			/* which part of the music plays: Lava Tube has a default one of its own */
			const unsigned flava = gk_ee_base[set + CURRENT + FLAVA], right = strcmp(all[i][0], "lavatube") ? 0 : 1;
			if (flava != right) { printf("FAIL %s in flava %u, not %u\n", all[i][0], flava, right); bad++; }
			before = all[i][0];
		}
	}
	return bad;
}
