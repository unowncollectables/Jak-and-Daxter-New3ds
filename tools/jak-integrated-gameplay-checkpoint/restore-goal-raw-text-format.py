"""Support GOAL's bounded raw char-pointer format directive (~G)."""
import argparse
from pathlib import Path

def apply(source):
    begin=source.index('uint32_t bridge_format_real(')
    split=source.index("else if (spec == 'S' || spec == 's' || spec == 'A' || spec == 'a')",begin)
    indent='\t\t'
    addition="""else if (spec == 'G' || spec == 'g')
        {
            /* Retail save data supplies a pointer to raw C text, not a
             * tagged GOAL string. In particular this is how the native
             * continue-point name is restored from a checked card bank. */
            if (v >= GK_STATIC_OFF && v < GK_EE_SIZE)
            {
                const char* raw = (const char*)(gk_ee_base + v);
                const size_t remaining = GK_EE_SIZE - v;
                for (size_t k = 0; k < remaining && raw[k] && o < 248; ++k)
                    out[o++] = raw[k];
            }
            else
                out[o++] = '?';
        }
        """.replace('        ',indent).replace('    ','\t')
    return source[:split]+addition+source[split:]

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('input_c',type=Path)
    p.add_argument('output_c',type=Path)
    a=p.parse_args()
    out=apply(a.input_c.read_text())
    with a.output_c.open('x') as f:f.write(out)
