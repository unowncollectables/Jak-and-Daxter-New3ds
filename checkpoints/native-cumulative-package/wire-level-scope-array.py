from pathlib import Path
import sys
p=Path(sys.argv[1]);s=p.read_text()
a='''.Lgk2441_537:
	ldr r12, =__gk_symoff__starvis_actors_star
	add r12, r12, r11
	ldr r3, [r10, r12]
'''
b='''.Lgk2441_537:
	mov r0, r8
	bl gk_source_actor_native_visibility_flag
	mov r3, r0
'''
assert s.count(a)==1
p.write_text(s.replace(a,b))
