#!/usr/bin/env python3
"""Add a scene-separated native-loop timing window to the ordinary log."""
import argparse
from pathlib import Path

SIGNATURE = "static void gameLiveLoop(const void* kdisp, const void* ee, uint32_t symtab)\n{"

def replace_once(src, old, new):
    if src.count(old) != 1:
        raise ValueError("Absent or duplicated native-loop anchor: " + repr(old))
    return src.replace(old, new, 1)

def wire(src):
    start = src.index(SIGNATURE)
    end = src.index("\n}\n", start) + 2
    loop = src[start:end]
    loop = replace_once(loop, SIGNATURE, '#include "native-frame-window.h"\n' + SIGNATURE)
    loop = replace_once(loop, "\tuint32_t frames = 0;",
                        "\tuint32_t frames = 0;\n\tJakFrameWindow native_perf = {0};")
    loop = replace_once(loop, """        if(!source_render_opening_a((float)frames/60.0f)&&
           !source_render_opening_bc((float)frames/60.0f)&&!source_render_world((float)frames/60.0f))
        {""", """        const float native_time=(float)frames/60.0f;
        unsigned perf_path=0;
        if(source_render_opening_a(native_time))perf_path=1;
        else if(source_render_opening_bc(native_time))perf_path=2;
        else if(source_render_world(native_time))perf_path=3;
        else
        {""")
    loop = replace_once(loop, "\t\tframes++;", """        if(logFile){
            JakFrameStats window;
            const unsigned scene=perf_path
                ? (unsigned)source_world_id*4u+perf_path
                : (title_presented?4u:0u);
            if(jak_frame_sample(&native_perf,scene,svcGetSystemTick(),&window)){
                const double ms=1000.0/(double)JAK_PERF_HZ;
                snprintf(buf,sizeof buf,
                    "PERF native: path=%u stage=%d n=%u mean_ms=%.2f max_ms=%.2f gt50=%u gt100=%u\\n",
                    perf_path,perf_path?source_world_id:0,window.intervals,
                    (double)window.ticks*ms/window.intervals,(double)window.worst*ms,
                    window.above_50,window.above_100);
                logLine(buf); /* no added SD flush */
            }
        }
\t\tframes++;""")
    return src[:start]+loop+src[end:]

if __name__ == "__main__":
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("in_file",type=Path)
    p.add_argument("out_file",type=Path)
    a=p.parse_args()
    result=wire(a.in_file.read_text())
    with a.out_file.open("x", newline="\n") as f:
        f.write(result)
