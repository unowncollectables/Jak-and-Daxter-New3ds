# Lets GCC keep the VU registers of the mid and near ocean programs in ARM
# registers, in build copies of OceanMid_PS2.cpp and OceanNear_PS2.cpp (the
# checkout itself is not changed, and no arithmetic is: the same operations
# in the same order).
#
# There every VU register is a member of the class, so each operation reads
# its four lanes from memory and writes them back. Each program that calls
# no other one gets local copies of the registers it uses, written back when
# it returns. Everything outside them, and programs that call others, passes
# through as it is.
#
#   awk -f local-vu.awk OceanMid_PS2.cpp > build/ocean/OceanMid_PS2.cpp
function flush_body(   i, line, code, name, decl, back, calls, n, used, order, t) {
  n = 0; calls = 0
  for (i = 1; i <= lines; i++) {
    code = body[i]; sub(/\/\/.*/, "", code)
    if (code ~ /run_[A-Za-z0-9_]+\(\)/) calls = 1
    t = code
    while (match(t, /vu\.(vf[0-9][0-9]|vi[0-9][0-9]|acc|Q|P|I)/)) {
      name = substr(t, RSTART + 3, RLENGTH - 3)
      t = substr(t, RSTART + RLENGTH)
      if (!(name in used)) { used[name] = 1; order[++n] = name }
    }
  }
  print head
  if (calls) { for (i = 1; i <= lines; i++) print body[i]; print "}"; return }
  back = ""
  for (i = 1; i <= n; i++) {
    name = order[i]
    print "  auto l_" name " = vu." name ";"
    if (name != "vf00" && name != "vi00") back = back " vu." name " = l_" name ";"
  }
  for (i = 1; i <= lines; i++) {
    line = body[i]
    gsub(/vu\.vf/, "l_vf", line); gsub(/vu\.vi/, "l_vi", line); gsub(/vu\.acc/, "l_acc", line)
    gsub(/vu\.Q/, "l_Q", line); gsub(/vu\.P/, "l_P", line); gsub(/vu\.I/, "l_I", line)
    sub(/^ *return;/, "  {" back " return; }", line)
    print line
  }
  print " " back
  print "}"
}
!inside && /^void Ocean(Mid|Near)::run_[A-Za-z0-9_]+\(\) \{$/ { inside = 1; head = $0; lines = 0; next }
inside && /^}$/ { flush_body(); inside = 0; next }
inside { body[++lines] = $0; next }
/^u32 clip\(/ { print "static inline __attribute__((always_inline)) " $0; next }
{ print }
