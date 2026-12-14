#!/usr/bin/env python3
"""Restore the original blue projectile state inheritance after GOAL top level."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path

PIN = "cdf0446204d9cf764f0ec39f32cae9b7c972c66a75a3a3c8b623a5d0abbfdea4"
ANCHOR = "void gk_run_top_level(void)\n{"
CALL = "\tsource_link_money_states();"
CODE = r'''
/* The cumulative AOT top level installs projectile-blue.impact and
 * .dissipate before projectile installs the matching virtual states.
 * Both original overrides specify only :code. Repeat inherit-state
 * after the parents exist, keeping the two original blue code callbacks.
 * This leaves live particles, shapes and door timing entirely stock. */
static int source_link_blue_projectile_states(void)
{
    const uint32_t blue = gk_type_offset("projectile-blue");
    const uint32_t projectile = gk_type_offset("projectile");
    const uint32_t state = gk_type_offset("state");
    const unsigned methods[] = {21, 22};
    const char *const names[] = {"projectile-dissipate", "projectile-impact"};
    uint32_t dst[2], hooks[2][6];
    if (!blue || !projectile || !state || !type_is_a(blue, projectile))
        return 0;
    for (unsigned i = 0; i < 2; ++i) {
        const unsigned method = methods[i];
        const uint32_t parent = type_obj(projectile)->methods[method];
        dst[i] = type_obj(blue)->methods[method];
        const int name_id = gk_sym_index(names[i]);
        const uint32_t name = name_id >= 0 ? sym_cell_off(name_id) :
            gk_find_static_data_symbol(names[i]);
        if (!name || parent == dst[i] ||
            !source_actor_span(parent - 4, 36) || !source_actor_span(dst[i] - 4, 36) ||
            source_actor_word(parent - 4) != state || source_actor_word(dst[i] - 4) != state ||
            source_actor_word(parent) != name || source_actor_word(dst[i]) != name)
            return 0;
        for (unsigned k = 0; k < 6; ++k) {
            /* GOAL state +12 = code; +24 is enter, which was unlinked. */
            const uint32_t from = k == 1 ? dst[i] : parent;
            const uint32_t fn = source_actor_word(from + 8 + 4*k);
            if (!source_linked_state_handler(fn) || (k == 1 && fn == GK_SYMTAB_OFF))
                return 0;
            hooks[i][k] = fn;
        }
    }
    /* Validate both states before changing either one. */
    for (unsigned i = 0; i < 2; ++i)
        memcpy(gk_ee_base + dst[i] + 8, hooks[i], sizeof hooks[i]);
    return 1;
}

'''
INSERT = '''    if (source_link_blue_projectile_states())
        gk_logf("SOURCE original Blue projectile states linked after projectile");
    else
        gk_logf("SOURCE Blue projectile state inheritance failed validation");
'''


def patch(source):
    if sha256(source).hexdigest() != PIN:
        raise ValueError("expected the exact original-iris candidate runtime source")
    text = source.decode("utf-8")
    if text.count(ANCHOR) != 1 or text.count(CALL) != 1 or "source_link_blue_projectile_states" in text:
        raise ValueError("top-level source layout is not the checked revision")
    return text.replace(ANCHOR, CODE+ANCHOR, 1).replace(CALL, INSERT+CALL, 1)


if __name__ == "__main__":
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    rendered = patch(args.source.read_bytes())
    with args.output.open("xb") as f:
        f.write(rendered.encode("utf-8"))
