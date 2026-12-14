"""Keep original static and DGO symbol names from aliasing the same native cell."""
from argparse import ArgumentParser
from pathlib import Path

EDITS={
    "gklite.c":[
        ("static const char* gk_sym_name_for_cell(uint32_t cell)\n",
         """/* The DGO linker owns only the unoccupied tail after static fixups.
 * A quoted GOAL symbol already used by either source keeps one identity. */
uint32_t gk_first_dgo_symbol_slot(void)
{
    return GK_SYM_RESERVED + GK_SYM_COUNT + (uint32_t)gk_dyn_sym_count;
}

static const char* gk_sym_name_for_cell(uint32_t cell)
"""),
        ("\tstatics_build();\n\t/* Build 81:",
         "\tgk_dyn_sym_count = 0;\n\tgk_dgo_reset_symbol_interns();\n\tstatics_build();\n\t/* Build 81:"),
        ('\t\tfor (int i = 0; i < GK_SYM_COUNT; i++)\n\t\t\tgk_symstr_set(sym_cell_off(i), gk_sym_names[i]);',
         """        for (int i = 0; i < GK_SYM_COUNT; i++)
            gk_symstr_set(sym_cell_off(i), gk_sym_names[i]);
        for (int i = 0; i < gk_dyn_sym_count; ++i)
            gk_symstr_set(gk_dyn_syms[i].cell, gk_dyn_syms[i].name);"""),
    ],
    "gklite.h":[(
        'void gk_symstr_set(uint32_t cell_off, const char* name);',
        """uint32_t gk_find_static_data_symbol(const char* name);
uint32_t gk_first_dgo_symbol_slot(void);
void gk_symstr_set(uint32_t cell_off, const char* name);""")],
    "gklite_dgo.c":[(
        'static uint32_t sym_cell_intern(const char* name, int* created)\n',
        """void gk_dgo_reset_symbol_interns(void)
{
    intern_sym_count = 0;
    intern_sym_next_slot = 0;
}

static uint32_t sym_cell_intern(const char* name, int* created)
"""),(
        "\tfor (int i = 0; i < intern_sym_count; i++)\n",
        """    const uint32_t static_identity = gk_find_static_data_symbol(name);
    if (static_identity)
        return static_identity;
    for (int i = 0; i < intern_sym_count; i++)
"""),(
        '\t\tintern_sym_next_slot = GK_SYM_COUNT + GK_SYM_RESERVED;',
        '\t\tintern_sym_next_slot = gk_first_dgo_symbol_slot();')],
    "gklite_dgo.h":[(
        'void gk_dgo_register(void);',
        'void gk_dgo_register(void);\nvoid gk_dgo_reset_symbol_interns(void);')],
}

def job(root):
    planned={}
    for name,edits in EDITS.items():
        p=root/name
        if p.is_symlink():
            raise ValueError(f"refusing to patch symbolic source: {name}")
        s=p.read_text()
        for before,after in edits:
            if s.count(before)!=1:
                raise ValueError(f"unexpected native source shape: {name}: {before[:70]}")
            s=s.replace(before,after,1)
        planned[p]=s
    for p,s in planned.items():
        p.write_text(s)

if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    p.add_argument("disposable_cumulative_source",type=Path)
    job(p.parse_args().disposable_cumulative_source)
