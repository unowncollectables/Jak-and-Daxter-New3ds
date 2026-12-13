"""Bind the existing stock joint publisher to the native warp-gate switch."""
from argparse import ArgumentParser
from pathlib import Path

EDITS=(
    ('#define JOINT_MAX 128u\nstatic uint32_t sample,kind[3],',
     '#define JOINT_MAX 128u\n#define JOINT_KIND_COUNT 4u\nstatic uint32_t sample,kind[JOINT_KIND_COUNT],'),
    ('    if(typ!=kind[0]&&typ!=kind[1]&&typ!=kind[2]){skip_joint(who,2,typ,kind[0]);return 0;}',
     '''    unsigned k=0;
    while(k<JOINT_KIND_COUNT&&(!kind[k]||kind[k]!=typ))++k;
    if(k==JOINT_KIND_COUNT){skip_joint(who,2,typ,kind[0]);return 0;}'''),
    ('    static unsigned noted[3];\n    const unsigned k=typ==kind[0]?0:typ==kind[1]?1:2;',
     '    static unsigned noted[JOINT_KIND_COUNT];'),
    ('    kind[0]=gk_type_offset("target");kind[1]=gk_type_offset("crate");kind[2]=gk_type_offset("crate-buzzer");',
     '''    kind[0]=gk_type_offset("target");kind[1]=gk_type_offset("crate");kind[2]=gk_type_offset("crate-buzzer");
    /* The switch's stock collision mesh follows joint four. Without a
       published world transform it cannot contribute to stock contact. */
    kind[3]=gk_type_offset("warp-gate-switch");'''),
    ('    for(unsigned i=0;i<3;++i){\n        if(!type(kind[i],88,meta))continue;',
     '    for(unsigned i=0;i<JOINT_KIND_COUNT;++i){\n        if(!type(kind[i],88,meta))continue;'),
)

def apply(path: Path) -> None:
    if path.is_symlink():
        raise ValueError("expected a disposable copied file")
    source=path.read_text()
    for before,after in EDITS:
        if source.count(before)!=1:
            raise ValueError(f"unexpected source layout: {before[:70]}")
        source=source.replace(before,after,1)
    path.write_text(source)

if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    p.add_argument("copied_cumulative_source",type=Path)
    apply(p.parse_args().copied_cumulative_source/"gk-native-world-joints.c")
