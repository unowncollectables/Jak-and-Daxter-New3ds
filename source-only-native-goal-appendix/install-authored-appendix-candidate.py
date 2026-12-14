"""Stage original additive GOAL code over an isolated copy of cumulative source."""
from argparse import ArgumentParser
from pathlib import Path
import json
import shutil

def apply(source, layout, legal):
    proof=json.loads((layout/'layout-report.json').read_text())
    expected={'training-part','village-cam','warp-gate-switch','warpgate'}
    if not expected.issubset(proof['type_names']) or proof['entry']!='appendix::top-level':
        raise ValueError("the authored native gate types are not complete")
    main=source/'gklite.c'
    text=main.read_text()
    marker='\tsource_link_money_states();'
    if text.count(marker)!=1 or 'appendix::top-level' in text:
        raise ValueError("wrong cumulative top-level initialization")
    added='''    // Run the separately linked stock GOAL Training/Village definitions.
    // No actor forcing or area transition: the original stage/DGO still owns those.
    const uint32_t original_gate_forms = gk_func_value("appendix::top-level");
    if (original_gate_forms) {
        gk_call1((const void*)(gk_ee_base + original_gate_forms),
                 gk_ee_base, 0, GK_SYMTAB_OFF, 0);
        gk_logf("SOURCE original Training/Village gate definitions initialized");
    } else {
        gk_logf("SOURCE original Training/Village gate definitions absent");
    }
'''
    for k in ('gkslice.s','gkmanifest.h'):
        shutil.copyfile(layout/k,source/k)
    shutil.copyfile(legal,source/'goalc_gate_appendix.s')
    main.write_text(text.replace(marker,added+marker,1))

if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    p.add_argument('isolated_cumulative_source',type=Path)
    p.add_argument('merged_board_layout',type=Path)
    p.add_argument('legalized_appendix_assembly',type=Path)
    a=p.parse_args()
    apply(a.isolated_cumulative_source,a.merged_board_layout,a.legalized_appendix_assembly)
