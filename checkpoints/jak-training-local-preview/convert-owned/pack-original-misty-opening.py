
"""Rebuild the original coarse Misty opening set from local source extraction.

Inputs are the owner-extracted Misty TFrag stream, its color roster, and the
matching local background GLB. No generated art is bundled with this recipe.
"""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack, unpack_from

from pack_village_sector import Background

EXPECTED = "1ad9a1915936be6e2ed218dc1d1eb0b22549741c658c79e4ba3837414960ee69"
# Art-direction crop: only these fragment IDs from the original room take
# part in the opening shot. The stream retains authored VU submission order.
CROP = {
    304, 305, 306, 307, 308, 311, 312, 313, 314, 315, 316, 317,
    318, 320, 321, 322, 323, 324, 325, 326, 327, 328, 329, 330,
    331, 332, 333, 334, 335, 336, 337, 338, 339, 340, 341, 342,
    343, 344, 345, 346, 347, 348, 349, 350, 351, 464, 473, 474,
    475, 476, 477, 478, 479, 480, 481, 482, 483, 484, 485, 486,
    487, 488, 489, 490, 491, 492, 493, 494, 495, 496, 497, 498,
    499, 500, 501, 502, 503, 504, 505, 506, 507, 508, 509, 510,
    511, 512, 513, 514, 515, 516, 517, 518, 519, 520, 521, 522,
    523, 524, 525, 526, 527, 528, 529, 530, 531, 532, 533, 534,
    535, 536, 537, 538, 539, 540, 541, 542, 543, 544, 545, 546,
    547, 548, 549, 550, 551, 552, 553, 554, 555, 556, 557, 558,
    559, 560, 561, 562, 563, 564, 565, 566, 567, 568, 569, 570,
    571, 572, 573, 574, 575, 576, 577, 578, 579, 580, 581, 582,
    583, 584, 585, 586, 587, 588, 589, 590, 591, 592, 593, 594,
    595, 596, 597, 598, 599, 600, 601, 602, 603, 604, 605, 606,
    607, 608, 609, 610, 611, 612, 613, 614, 615, 616, 617, 618,
    619, 620, 621, 622, 623, 624, 625, 626, 627, 628, 629, 630,
    631, 632, 633, 634, 635, 636, 637, 638, 639, 640, 641, 642,
    643, 644, 645, 646, 647, 648, 649, 650, 651, 652, 653, 654,
    655, 656, 657, 658, 659, 660, 661, 662, 663, 664, 665, 666,
    667, 668, 669, 670, 671, 672, 673, 674, 675, 676, 677, 678,
    679, 680, 681, 682, 683, 684, 685, 686, 687, 688, 689, 690,
    691, 692, 693, 694, 695, 696, 697, 698, 699, 700, 701, 702,
    703, 704, 705, 706, 707, 708, 709, 710, 711, 712, 713, 714,
    715, 716, 717, 718, 719, 720, 721, 723, 724, 725, 726, 727,
    730, 733, 734, 735, 1012, 1136, 1137, 1138, 1139, 1140, 1143, 1159,
    1251, 1252, 1253, 1254, 1255, 1258, 1259, 1262, 1263, 1265, 1270, 1271,
}
MATERIALS = {
    33816576: "mis-rockwall",
    33816586: "mis-ground",
    33816587: "mis-rockwall-trim",
    33816598: "mis-bone-generic",
    33816641: "mis-bone-horn",
    33816642: "mis-bone-teeth",
}


def original_colors(data):
    magic, version, nv, nd = unpack_from("<4s3I", data)
    if (magic, version) != (b"JTFR", 1) or len(data) < 16 + nv * 56:
        raise ValueError("Unrecognized TFrag color roster")
    colors = {}
    for pos in range(16, 16 + nv * 56, 56):
        ci, = unpack_from("<I", data, pos + 20)
        rgb = bytes(data[pos + 40:pos + 43])  # Source time-of-day palette 4.
        if ci in colors and colors[ci] != rgb:
            raise ValueError("Conflicting TFrag color entry")
        colors[ci] = rgb
    return colors


def rebuild(sequence, roster, glb):
    colors = original_colors(roster)
    loaded = Background(glb)
    textures_by_name = {}
    for num, im in enumerate(loaded.g["images"]):
        if im.get("name") in MATERIALS.values():
            textures_by_name.setdefault(im["name"], num)
    texture_ids = {combo: idx for idx, combo in enumerate(sorted(MATERIALS))}
    tex = [loaded.texture(textures_by_name[MATERIALS[k]], 1024) for k in texture_ids]
    nfrags, = unpack_from("<I", sequence)
    ptr = 4 + nfrags * 20
    nstrips, = unpack_from("<I", sequence, ptr)
    ptr += 4
    mat_indices = {}
    verts = []
    used = set()
    strips = 0
    for _ in range(nstrips):
        frag, material, clamp, n = unpack_from("<4I", sequence, ptr)
        ptr += 16
        if frag in CROP and n >= 3:
            strips += 1
            used.add(frag)
            start = len(verts)
            for j in range(n):
                x, y, z, u, v, ci = unpack_from("<5fI", sequence, ptr + 24*j)
                verts.append(pack("<8f", x/4096, y/4096, z/4096, u, v,
                                  *(c/255 for c in colors[ci])))
            group = mat_indices.setdefault((texture_ids[material], clamp), [])
            for j in range(n - 2):
                a = start + j
                parity = j % 2
                group.extend((a + parity, a + 1 - parity, a + 2))
        ptr += 24*n
    if ptr != len(sequence) or used != CROP or strips != 575:
        raise ValueError("Misty source or crop differs from the qualified input")
    ix = []
    draws = []
    for (material, clamp), group in mat_indices.items():
        draws.append(pack("<IIiI", len(ix), len(group), material, clamp))
        ix.extend(group)
    if (len(verts), len(ix), len(draws)) != (3020, 5610, 14):
        raise ValueError("Misty draw budget doesn't match the qualified asset")
    raw = (pack("<4sII", b"J3DL", 3, len(tex)) + b"".join(tex) +
           pack("<4I", 1, len(verts), len(ix), len(draws)) + b"".join(verts) +
           pack(f"<{len(ix)}H", *ix) + b"".join(draws))
    actual = sha256(raw).hexdigest()
    if actual != EXPECTED:
        raise ValueError(f"Misty bytes differ from the qualified asset: {actual}")
    return raw


if __name__ == "__main__":
    p = ArgumentParser(description=__doc__)
    for name in ("sequence", "roster", "background"):
        p.add_argument(name, type=Path)
    p.add_argument("--output", type=Path, help="Create a new output file; otherwise verify only.")
    a = p.parse_args()
    raw = rebuild(a.sequence.read_bytes(), a.roster.read_bytes(), a.background)
    if a.output:
        with a.output.open("xb") as out:
            out.write(raw)
    print(f"misty-opening.j3dl {len(raw)} bytes SHA-256 {EXPECTED}")
