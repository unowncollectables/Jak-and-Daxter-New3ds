/* Counts the instructions an ARM test program (arm-none-eabi, semihosting:
 * -specs=rdimon.specs) runs between its calls of roi_begin() and
 * roi_end(), by function. Built on the Unicorn emulator (pip package
 * "unicorn", which carries its headers and library); see check.sh.
 *
 *   armcount [-t top] prog.elf [args...]
 *
 * Two figures: instructions, and the same with the ARM11 MPCore's long
 * VFP operations weighted (single divide or square root 15 cycles, double
 * 29, double multiply 2, all others 1). Neither knows caches or stalls:
 * use them to compare two versions, not as a time. */
#include <elf.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <unicorn/unicorn.h>

#define MEM (96u << 20)
static uint8_t* mem;
static uint32_t* hits;  /* block entries by start address / 4, low 16 MiB of code */
static uint16_t* sizes;
#define CODE_WORDS (4u << 20)
static int roi, exit_code;
static uint32_t roi_b, roi_e;
static char cmdline[1024];
typedef struct { uint32_t a; const char* n; uint64_t insn, cost; } sym;
static sym* syms;
static size_t nsyms;
static int cmp_a(const void* x, const void* y) { const sym *a = x, *b = y; return a->a < b->a ? -1 : a->a > b->a; }
static int cmp_c(const void* x, const void* y) { const sym *a = x, *b = y; return a->cost > b->cost ? -1 : a->cost < b->cost; }
static uint32_t insn_cost(uint32_t w)
{
	if ((w & 0x0FB00E50u) == 0x0E800A00u) return w & 0x100u ? 29 : 15;                       /* vdiv */
	if ((w & 0x0FBF0ED0u) == 0x0EB10AC0u) return w & 0x100u ? 29 : 15;                       /* vsqrt */
	if ((w & 0x0F300F10u) == 0x0E200B00u || (w & 0x0FB00F10u) == 0x0E000B00u) return 2;      /* vmul/vmla.f64 */
	return 1;
}
static void on_block(uc_engine* uc, uint64_t a, uint32_t size, void* u)
{
	(void)uc; (void)u;
	const uint32_t p = (uint32_t)a;
	if (p == roi_b) roi = 1;
	else if (p == roi_e) roi = 0;
	if (roi && p / 4u < CODE_WORDS)
	{
		/* a block cut short by a page end or an exit shows its size again */
		if (sizes[p / 4u] != size)
		{
			if (sizes[p / 4u]) /* settle the old size's count, then change it */
				for (uint32_t k = 0, i, lo, hi; k < 1; k++)
				{
					(void)i; lo = 0; hi = (uint32_t)nsyms;
					while (hi - lo > 1) { const uint32_t m = (lo + hi) / 2; if (syms[m].a <= p) lo = m; else hi = m; }
					for (uint32_t o = 0; o < sizes[p / 4u]; o += 4u)
					{
						uint32_t w; memcpy(&w, mem + p + o, 4);
						syms[lo].insn += hits[p / 4u]; syms[lo].cost += (uint64_t)hits[p / 4u] * insn_cost(w);
					}
					hits[p / 4u] = 0;
				}
			sizes[p / 4u] = (uint16_t)size;
		}
		hits[p / 4u]++;
	}
}
static void on_intr(uc_engine* uc, uint32_t no, void* u)
{
	(void)no; (void)u;
	uint32_t r0, r1, a[4] = {0};
	uc_reg_read(uc, UC_ARM_REG_R0, &r0); uc_reg_read(uc, UC_ARM_REG_R1, &r1);
	if (r1 && r1 + 16u < MEM) memcpy(a, mem + r1, 16);
	uint32_t ret = 0;
	switch (r0)
	{
	case 1: /* open */
	{
		static const int fl[12] = {O_RDONLY, O_RDONLY, O_RDWR, O_RDWR, O_WRONLY | O_CREAT | O_TRUNC, O_WRONLY | O_CREAT | O_TRUNC,
		                           O_RDWR | O_CREAT | O_TRUNC, O_RDWR | O_CREAT | O_TRUNC, O_WRONLY | O_CREAT | O_APPEND,
		                           O_WRONLY | O_CREAT | O_APPEND, O_RDWR | O_CREAT | O_APPEND, O_RDWR | O_CREAT | O_APPEND};
		const char* n = (const char*)mem + a[0];
		ret = (uint32_t)(!strcmp(n, ":tt") ? (a[1] < 4 ? 0 : 1) : open(n, fl[a[1] % 12u], 0644));
		break;
	}
	case 2: ret = a[0] > 2 ? (uint32_t)close((int)a[0]) : 0; break;
	case 3: fputc(mem[r1], stdout); break;
	case 4: fputs((char*)mem + r1, stdout); break;
	case 5: { const ssize_t n = write((int)a[0], mem + a[1], a[2]); ret = a[2] - (uint32_t)(n < 0 ? 0 : n); break; }
	case 6: { const ssize_t n = read((int)a[0], mem + a[1], a[2]); ret = a[2] - (uint32_t)(n < 0 ? 0 : n); break; }
	case 9: ret = a[0] < 3; break;
	case 0xA: ret = (uint32_t)lseek((int)a[0], (off_t)a[1], SEEK_SET) == a[1] ? 0 : ~0u; break;
	case 0xC: { const off_t c = lseek((int)a[0], 0, SEEK_CUR); ret = (uint32_t)lseek((int)a[0], 0, SEEK_END); lseek((int)a[0], c, SEEK_SET); break; }
	case 0x15: /* command line */
		strcpy((char*)mem + a[0], cmdline); a[1] = (uint32_t)strlen(cmdline); memcpy(mem + r1, a, 8);
		break;
	case 0x16: { const uint32_t h[4] = {MEM - (48u << 20), MEM - (4u << 20), MEM - 64u, MEM - (4u << 20)}; memcpy(mem + a[0], h, 16); break; }
	case 0x18: case 0x20: exit_code = r1 == 0x20026u || (r0 == 0x20 && a[1] == 0) ? 0 : 1; uc_emu_stop(uc); break;
	default: break;
	}
	uc_reg_write(uc, UC_ARM_REG_R0, &ret);
}
int main(int argc, char** argv)
{
	int top = 25, i = 1;
	if (i + 1 < argc && !strcmp(argv[i], "-t")) { top = atoi(argv[i + 1]); i += 2; }
	if (i >= argc) return 2;
	FILE* f = fopen(argv[i], "rb");
	if (!f) return 2;
	fseek(f, 0, SEEK_END); const long n = ftell(f); rewind(f);
	uint8_t* e = malloc((size_t)n);
	if (fread(e, 1, (size_t)n, f) != (size_t)n) return 2;
	fclose(f);
	for (int k = i; k < argc; k++) { strcat(cmdline, argv[k]); if (k + 1 < argc) strcat(cmdline, " "); }
	mem = aligned_alloc(65536, MEM); memset(mem, 0, MEM);
	hits = calloc(CODE_WORDS, 4); sizes = calloc(CODE_WORDS, 2);
	const Elf32_Ehdr* h = (void*)e;
	const Elf32_Phdr* ph = (void*)(e + h->e_phoff);
	for (int k = 0; k < h->e_phnum; k++)
		if (ph[k].p_type == PT_LOAD) memcpy(mem + ph[k].p_vaddr, e + ph[k].p_offset, ph[k].p_filesz);
	const Elf32_Shdr* sh = (void*)(e + h->e_shoff);
	for (int k = 0; k < h->e_shnum; k++)
		if (sh[k].sh_type == SHT_SYMTAB)
		{
			const Elf32_Sym* s = (void*)(e + sh[k].sh_offset);
			const char* str = (char*)e + sh[sh[k].sh_link].sh_offset;
			const size_t c = sh[k].sh_size / sizeof *s;
			syms = calloc(c + 1, sizeof *syms);
			for (size_t j = 0; j < c; j++)
			{
				const char* nm = str + s[j].st_name;
				if (ELF32_ST_TYPE(s[j].st_info) != STT_FUNC || !s[j].st_shndx) continue;
				syms[nsyms].a = s[j].st_value & ~1u; syms[nsyms++].n = nm;
				if (!strcmp(nm, "roi_begin")) roi_b = s[j].st_value;
				if (!strcmp(nm, "roi_end")) roi_e = s[j].st_value;
			}
		}
	qsort(syms, nsyms, sizeof *syms, cmp_a);
	uc_engine* uc;
	if (uc_open(UC_ARCH_ARM, UC_MODE_ARM, &uc) || uc_ctl_set_cpu_model(uc, UC_CPU_ARM_1176)) return 2;
	uc_mem_map_ptr(uc, 0, MEM, UC_PROT_ALL, mem);
	uint32_t v;
	uc_arm_cp_reg cp = {.cp = 15, .is64 = 0, .sec = 0, .crn = 1, .crm = 0, .opc1 = 0, .opc2 = 2, .val = 0xF00000};
	uc_reg_write(uc, UC_ARM_REG_CP_REG, &cp);
	v = 0x40000000u; uc_reg_write(uc, UC_ARM_REG_FPEXC, &v);
	v = MEM - 64u; uc_reg_write(uc, UC_ARM_REG_SP, &v);
	uc_hook hb, hi;
	uc_hook_add(uc, &hb, UC_HOOK_BLOCK, (void*)on_block, NULL, 1, 0);
	uc_hook_add(uc, &hi, UC_HOOK_INTR, (void*)on_intr, NULL, 1, 0);
	const uc_err r = uc_emu_start(uc, h->e_entry, 0xFFFFFFFFu, 0, 0);
	fflush(stdout);
	if (r) { uint32_t pc; uc_reg_read(uc, UC_ARM_REG_PC, &pc); printf("stopped: %s at %08x\n", uc_strerror(r), pc); return 1; }
	for (uint32_t p = 0, s = 0; p < CODE_WORDS; p++)
	{
		while (s + 1 < nsyms && syms[s + 1].a <= p * 4u) s++;
		if (!hits[p]) continue;
		for (uint32_t o = 0; o < sizes[p]; o += 4u)
		{
			uint32_t w; memcpy(&w, mem + p * 4u + o, 4);
			syms[s].insn += hits[p]; syms[s].cost += (uint64_t)hits[p] * insn_cost(w);
		}
	}
	uint64_t ti = 0, tc = 0;
	for (size_t k = 0; k < nsyms; k++) { ti += syms[k].insn; tc += syms[k].cost; }
	printf("total: %llu instructions, %llu weighted\n", (unsigned long long)ti, (unsigned long long)tc);
	qsort(syms, nsyms, sizeof *syms, cmp_c);
	for (int k = 0; k < top && k < (int)nsyms && syms[k].insn; k++)
		printf("%11llu %11llu %5.1f%%  %s\n", (unsigned long long)syms[k].insn, (unsigned long long)syms[k].cost,
		       100.0 * (double)syms[k].cost / (double)tc, syms[k].n);
	return exit_code;
}
