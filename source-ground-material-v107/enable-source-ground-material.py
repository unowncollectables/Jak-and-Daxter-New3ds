from pathlib import Path
import sys
p=Path(sys.argv[1])
s=p.read_text()
marker="static void source_preflight_boundary_install(void)\n{"
assert s.count(marker)==1 and "gk_install_standard_ground_material" not in s
s=s.replace(marker,"bool gk_install_standard_ground_material(void);\n"+marker+
            "\n    (void)gk_install_standard_ground_material();",1)
p.write_text(s)
