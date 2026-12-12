from copy import deepcopy
from test_typed_boundaries import SRC
from export_typed_level_boundaries import export, parse
from emit_native_load_boundaries import emit, flt

rows = export(SRC)
first, second = parse(emit(rows))
assert first[1] == "n3ds-boundary-bootstrap-00"
assert second[1] == "n3ds-install-native-load-boundaries"
s = emit(rows)
assert s.index("top-plane) 19.0") < s.index("top-plane) 64.0")
assert "(when (not *load-boundary-list*)" in s
assert "'load-boundary 3 #f #t" in s
assert "(load-boundary-cmd invalid)" in s
assert '(the-as basic "save;point)")' in s
assert "(the-as basic 'level-a)" in s
assert "(load-boundary-cmd display)" in s
assert flt(1e-6).startswith("0.00000")
assert flt(-0.)=="-0.0"
many = deepcopy(rows)
many["records"] *= 5
forms = parse(emit(many))
assert [f[1] for f in forms[:-1]] == ["n3ds-boundary-bootstrap-00", "n3ds-boundary-bootstrap-01"]
assert "(n3ds-boundary-bootstrap-01)" in emit(many)
for edit in (
    lambda j: j.update(record_order="reverse"),
    lambda j: j["records"][0]["forward"]["args"][0].update(symbol="foo) (evil"),
    lambda j: j["records"][0].update(points=[[0,0]]),
    lambda j: j["records"][0].update(flags=True),
    lambda j: j["records"][1]["backward"]["args"][0].update(string="nonascii é"),
    lambda j: j["records"][0]["forward"].update(cmd=True),
):
    bad = deepcopy(rows)
    edit(bad)
    try:
        emit(bad)
    except ValueError:
        pass
    else:
        raise AssertionError("Invalid export accepted")
print("Native typed emission: command types, reversed construction, chunking and six rejects pass.")
