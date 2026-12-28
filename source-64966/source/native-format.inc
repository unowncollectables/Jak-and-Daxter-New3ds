/* The kernel's `format`, all of it. Included by gklite.c.
 *
 * On the PS2 this is C code in the kernel, so it is not in the compiled game.
 * A directive is ~, then arguments split by commas (a number, 'c for a
 * character, `name` for a type, a leading + or -), then one letter:
 *   ~D ~X ~B  integer: width, pad character (default blank, 0, 0)
 *   ~F        float, 12 wide with 4 places; ~f ~R ~M: width, pad, places,
 *             as it is, in degrees and in meters; ~E: a time in seconds
 *   ~S ~A     object, ~A with quotes round a string: width, pad; a longer
 *             text is cut and ends in ~ ; ~P ~I: object of a named type
 *   ~G        raw characters, ~C one character, ~T tab, ~% newline, ~~ tilde
 *   ~H ~J ~K ~L ~N ~V ~W ~Y ~Z  the font's own codes (color, place, scale):
 *             copied as they stand, arguments included, for the text drawing
 * Numbers arrive as 32 bits here. ~P, ~I and ~A name an object that is no
 * string or symbol by its type and address, as the game's own default does;
 * types with a longer print of their own only appear in debug output.
 *
 * The buffer is not on the stack: a game thread has little of it, and format
 * is never called inside format. */
enum { FMT_OUT = 1024 };
struct fmt_arg { int n; char pad; };
struct fmt_out { char* s; unsigned n; };
static char fmt_text[FMT_OUT];

static void fmt_put(struct fmt_out* o, char c)
{
	if (o->n < FMT_OUT - 1u) o->s[o->n++] = c;
}
static void fmt_puts(struct fmt_out* o, const char* s, uint32_t max)
{
	for (uint32_t i = 0; i < max && s[i]; i++) fmt_put(o, s[i]);
}

/* digits, sign, then padding in front up to the width */
static void fmt_integer(struct fmt_out* o, uint32_t v, unsigned base, int width, char pad)
{
	const int32_t sv = (int32_t)v;
	const bool minus = base == 10 && sv < 0;
	char d[64];
	int n = 0;
	uint32_t u = minus ? 0u - v : v;
	do d[n++] = "0123456789abcdef"[u % base];
	while (u /= base);
	if (minus) d[n++] = '-';
	if (base != 10 && sv < 0 && width > 0 && width < n)
	{
		/* a negative number that is too wide loses its leading ones */
		const char one = base == 16 ? 'f' : '1';
		while (n > width && d[n - 1] == one) n--;
		d[n++] = '-';
	}
	for (int i = n; i < width; i++) fmt_put(o, pad);
	while (n) fmt_put(o, d[--n]);
}

/* the kernel cuts the digits off after the last place, it does not round */
static void fmt_float(struct fmt_out* o, float x, int width, char pad, int places)
{
	char d[64];
	int n = 0, m = 40; /* whole part grows down from here, places grow up */
	if (!isfinite(x))
	{
		fmt_puts(o, "NaN", 3);
		return;
	}
	float whole, part = modff(fabsf(x), &whole);
	n = m;
	do
	{
		const float next = floorf(whole / 10.f);
		const int digit = (int)(whole - next * 10.f);
		d[--n] = (char)('0' + (digit < 0 ? 0 : digit > 9 ? 9 : digit));
		whole = next;
	} while (whole > 0.f && n > 1);
	if (x < 0.f) d[--n] = '-';
	if (places > 16) places = 16;
	if (places > 0) d[m++] = '.';
	for (; places > 0; places--)
	{
		float digit;
		part = modff(part * 10.f, &digit);
		d[m++] = (char)('0' + (int)digit);
	}
	for (int i = m - n; i < width; i++) fmt_put(o, pad);
	while (n < m) fmt_put(o, d[n++]);
}

static const char* fmt_symbol(uint32_t v)
{
	if (v == GK_SYMTAB_OFF) return "#f";
	if (v == GK_SYMTAB_OFF + GK_SYM_SLOT) return "#t";
	if (!(v & (GK_SYM_SLOT - 1u)) && v >= GK_SYMTAB_OFF && v < GK_STATIC_OFF)
	{
		const uint32_t slot = (v - GK_SYMTAB_OFF) / GK_SYM_SLOT;
		if (slot >= GK_SYM_RESERVED && slot - GK_SYM_RESERVED < GK_SYM_COUNT) return gk_sym_names[slot - GK_SYM_RESERVED];
		const char* s = gk_sym_name_for_cell(v);
		if (s) return s;
#if !(defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE)
		/* a name the level files brought: what symbol->string gives */
		const uint32_t at = *(const uint32_t*)(gk_ee_base + v + GK_SYMSTR_DELTA);
		if (at >= GK_STATIC_OFF && at < GK_EE_SIZE - 256u) return (const char*)gk_ee_base + at + GK_STR_CHARS;
#endif
	}
#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
	return gk_symbol_string(v);
#else
	return NULL;
#endif
}

static void fmt_object(struct fmt_out* o, uint32_t v, bool quotes)
{
	const char* s = fmt_symbol(v);
	if (s)
	{
		fmt_puts(o, s, FMT_OUT);
		return;
	}
	if (v < GK_STATIC_OFF || v >= GK_EE_SIZE)
	{
		fmt_integer(o, v, 10, -1, ' ');
		return;
	}
	const uint32_t tag = (v & 3u) ? 0 : *(uint32_t*)(gk_ee_base + v - 4u);
	const char* type = tag >= GK_TYPE_OFF && tag < GK_TYPE_OFF + GK_TYPE_REGION && tag != gk_type_offset("string")
		? gk_type_name_any(tag) : NULL;
	if (type)
	{
		fmt_puts(o, "#<", 2);
		fmt_puts(o, type, 64);
		fmt_puts(o, " @ #x", 5);
		fmt_integer(o, v, 16, -1, '0');
		fmt_put(o, '>');
		return;
	}
	uint32_t len = 0;
	s = gk_str_data(v, &len);
	if (quotes) fmt_put(o, '"');
	fmt_puts(o, s, len);
	if (quotes) fmt_put(o, '"');
}

/* `len` characters of format string to o; returns their count */
static unsigned fmt_run(struct fmt_out* o, const char* fmt, uint32_t len, const uint32_t args[6])
{
	unsigned ai = 0;
	for (uint32_t i = 0; i < len && fmt[i]; i++)
	{
		if (fmt[i] != '~')
		{
			fmt_put(o, fmt[i]);
			continue;
		}
		const uint32_t start = i++;
		struct fmt_arg a[8];
		unsigned k = 0;
		for (unsigned j = 0; j < 8; j++) a[j] = (struct fmt_arg){ -1, 0 };
		for (; i < len; i++)
		{
			const char c = fmt[i];
			if (c == ',') k += k < 7;
			else if (c == '\'' && i + 1 < len) a[k].pad = fmt[++i];
			else if (c == '`')
				while (i + 1 < len && fmt[++i] != '`') {}
			else if (c >= '0' && c <= '9')
			{
				if (a[k].n < 0) a[k].n = 0;
				if (a[k].n < 1000) a[k].n = a[k].n * 10 + c - '0';
			}
			else if (!((c == '-' || c == '+') && a[k].n < 0)) break;
		}
		if (i >= len) break; /* ends inside a directive */
		const char spec = fmt[i], low = (char)(spec | 0x20);
		const int width = a[0].n;
		if (spec == '~' || spec == '%')
		{
			fmt_put(o, spec == '%' ? '\n' : '~');
			continue;
		}
		if (low == 't')
		{
			fmt_put(o, '\t');
			continue;
		}
		if (low >= 'h' && low <= 'z' && strchr("hjklnvwyz", low))
		{
			fmt_puts(o, fmt + start, i + 1 - start);
			continue;
		}
		if (!spec || !strchr("dxbfrmesapigc", low))
		{
			gk_logf("GK format unknown code '%c' in \"%.60s\"", spec, fmt);
			continue;
		}
		const uint32_t v = ai < 6 ? args[ai] : 0;
		ai++;
		const char pad = a[1].pad ? a[1].pad : low == 'x' || low == 'b' ? '0' : ' ';
		const int places = a[2].n < 0 ? 4 : a[2].n;
		float f;
		memcpy(&f, &v, 4);
		switch (low)
		{
		case 'd': fmt_integer(o, v, 10, width, pad); break;
		case 'x': fmt_integer(o, v, 16, width, pad); break;
		case 'b': fmt_integer(o, v, 2, width, pad); break;
		case 'f':
			if (spec == 'F') fmt_float(o, f, 12, ' ', 4);
			else fmt_float(o, f, width, pad, places);
			break;
		case 'r': fmt_float(o, f * 360.f / 65536.f, width, pad, places); break;
		case 'm': fmt_float(o, f / 4096.f, width, pad, places); break;
		case 'e': fmt_float(o, (float)(int32_t)v / 300.f, width, pad, places); break;
		case 'c':
			if (v & 0xffu) fmt_put(o, (char)v);
			break;
		case 'g':
			if (v >= GK_STATIC_OFF && v < GK_EE_SIZE) fmt_puts(o, (const char*)gk_ee_base + v, GK_EE_SIZE - v);
			break;
		default: /* s a p i */
		{
			const unsigned from = o->n;
			fmt_object(o, v, low == 'a');
			if (low == 'p' || low == 'i' || width < 0) break;
			const unsigned n = o->n - from, w = (unsigned)width;
			if (w < n)
			{
				if (w > 1) o->s[from + w - 1] = '~';
				o->n = from + w;
			}
			else if (w > n && from + w < FMT_OUT)
			{
				memmove(o->s + from + w - n, o->s + from, n);
				memset(o->s + from, pad, w - n);
				o->n = from + w;
			}
			break;
		}
		}
	}
	o->s[o->n] = 0;
	return o->n;
}
