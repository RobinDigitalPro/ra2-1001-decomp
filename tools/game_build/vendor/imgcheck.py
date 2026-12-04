"""imgcheck.py <build dir of one finallink link> [--keep]: are the claims exact IN THE LINKED IMAGE? (agent link7, 2026-11-30)

For every claim of plan.json: take its bytes at its linked address in game.exe and compare them with GAME.EXE at the claimed RVA.
  * bytes outside relocation sites must be identical;
  * every relocation site (DIR32 / REL32) is decoded in both images: the linked target is mapped back to a retail address through
    the map publics (nearest public at or below the target + the offset into it; retail address of that public from the claims,
    level2_symbols, the library and import-thunk tables and the reserved gap stubs); it must equal the retail operand's target.
    A linked target that equals the retail target directly (absolute placeholders) also counts.
Statuses: exact | reloc_unmapped (bytes equal, a target without a known retail address) | reloc_mismatch | byte_mismatch | absent.
The image is deleted afterwards (never run, never kept) unless --keep.  Writes <build>/imgcheck.json.
Usage: python -I imgcheck.py D:/.../link7/build/res6

split1 (2026-12-01): equivalent_end_pointer (cmp r32, imm32 loop bounds) and imgcheck_split.json (every ambiguous edge).
tools2 (2026-12-01) additions (each also counted in relocations_by_evidence):
  * equivalent_end_pointer_same_object: a pairing conflict explained by end-pointer references in `mov r32, imm32` (B8+r),
    `lea` (8D) or `mov` load/store disp32 form (8B / 89 / 8A / 88 / C7 / C6 / A1 / A3, also with SIB), when the referenced symbol
    and every colliding linked object are provided by ONE object (the same module: no second copy exists; split1 SPLIT_TABLE
    END-manual rows).  At most one partner of the conflict may be a plain (non end-like) reference, as for the cmp rule.
  * extent check for retail-table references (split1 proposal 3): a reference S + off (off > 0) accepted through the retail
    table must stay inside S's linked extent: the nearest linked public at or below the target must be S itself, or map back
    to the same retail address (the next linked object is S's retail successor / a label inside S).  An exact end pointer
    (target = start of the next linked object, end-like opcode) is not a hit.  A hit makes the claim `reloc_extent`; every hit
    is listed in imgcheck.json 'extent_hits' with the opcode bytes and the linked object reached.
  * equivalent_owner_copy: the relocation targets a header constant (CELL_NONE, COORD_NONE, SIZE_CELL_DIAGONAL,
    BRIDGE_LEPTON_HEIGHT, ...) whose linked definition is the claim's OWN object (finallink --cellfix external owner,
    wolstart.cpp): the claim initialises its own module copy, as retail does; level2_symbols binds the name to another
    module's copy, so the retail-table comparison does not apply (link10 proposal 5: the 7 wolstart `_$E` rows).
  * labels: for every finallink --labels row (plan.json 'labels'), 'labels' in imgcheck.json proves label = base + offset in
    the image and lists each claim relocation that references the label with its linked and retail target.
reach1 (2026-12-01): library class (final3 proposal 3): every linked library / import-thunk public compared with GAME.EXE by
  symbol and content (placement free); see library_class() for the statuses; imgcheck.json gains library_status / library_bytes /
  library.  The claim comparison is unchanged.
tools3 (2026-12-01): names, not only addresses (reach1 finding: OwnerDraw::Edit_Text called _mbsnbcnt where retail calls
  __mbsnccnt; both had the same call shape and the level2_symbols autobind address).
  * library targets: a claim relocation whose linked target is LIBRARY code (map provider LIB:member, an import-library thunk or
    binkw32; .text only; IAT slots `__imp_` keep the import-name rule) verifies only through a level2_library / import-thunk row
    that NAMES one of the linked public's names (OLDNAMES aliases resolve to the linked default): row start + offset must be the
    retail target ('library row by name').  level2_symbols and pairing no longer verify it.  No row of that name ->
    status reloc_name_unverified ('library name without retail row'); a row elsewhere -> reloc_mismatch.
  * pairing: a 'consistent pairing' site whose retail target (start of the referenced object: target - offset into the linked
    public) carries names (claims, level2_symbols, library / thunk rows) must share one name with the linked public's names at
    its start (aliases at one address included).  A .text target with only other names -> reloc_name_mismatch, unless the
    linked body (its object bytes, relocation sites masked) equals GAME.EXE at the retail target: equivalent_folded_body (identical
    code under another name, e.g. template instances retail folded; listed in pairing_name_folded_body); a data target
    with only other names is listed in 'pairing_name_differs_data' (diagnostic, status unchanged).  Unnamed retail targets stay
    'consistent pairing (retail target unnamed)'.
  * import-thunk rows are read from level2_import_thunks.json 'functions' / 'symbols' (the old 'thunks' keys never matched).
  imgcheck.json gains name_check (counts) and pairing_name_differs_data.  New failing statuses: reloc_name_mismatch,
  reloc_name_unverified.
tools7 (2026-12-02): three classification rules, each proved from the bytes (img1 PROPOSALS 1-2, mp1 PROPOSALS 1, tools6 PROPOSALS 3).
  Decoding uses the portable capstone (W/tools/portable/capstone-5.0.6) over the RETAIL claim body (bytes outside relocation sites
  are identical in both images, so one decoding holds for both); without capstone the (a) rules are skipped (imgcheck.json
  'tools7'.capstone false).
  (a) equivalent_end_member: an extent hit (target S + addend beyond S's linked extent) whose addend is S's own COFF extent E (next
      symbol of S's section in its defining object, else the section size) plus an overshoot 0 <= ov < stride, with E % stride == 0:
        * bound: the site is the imm32 of `cmp R, imm32`; the first conditional jump within 4 instructions jumps BACKWARD into the
          claim, and inside that loop R changes only by ONE `add R, s` / `sub R, -s` / `lea R, [R + s]` / `inc R` (stride s > 0).
          A compared bound is never dereferenced: both images compare R with S + E + ov, relative to their own S.
        * address: the site is the imm32 of `mov R, imm32`; the next backward conditional jump after it closes a loop that walks R
          DOWN by one `sub R, s` / `add R, -s` / `lea R, [R - s]`, and every other use of R from the mov to that jump is a memory
          operand [R + d] (no index) with -s <= ov + d and ov + d + size <= 0: each access stays inside the element below R.
      The hit stays listed in extent_hits with its 'proof'; reloc_extent(_bound) remains for hits without a proof.
  (a) equivalent_negative_index (`a[i-1]`, i >= 1): a pairing conflict at a reference S + add that is SYMBOL-RELATIVE in both
      images: over every claim reference to the identity S (external name, or object + static name) the linked start (target -
      addend) and the retail start are each ONE address, and no other identity has that linked or retail start.  The edge is
      explained when add < 0 and its site is the disp32 of a memory operand with an index register ([idx*scale + S - k]), or when
      0 <= add < E(S) and a partner edge of the same conflict (same linked or same retail target) is such a proven negative-index
      edge (the colliding neighbour of an `S2 - k` reference).  Rows: imgcheck.json 'negative_index_proofs'.  The index lower
      bound itself (i >= k) is the source's guard: identical claim bytes run the same guard in both images.
  (b) _who_obj: a static that the map does not list (function-local statics such as wonline `_$E352`'s _sound_names) is provided
      by the claim's own object when that object defines it as a static; the same-module end-pointer rule can then apply (counted
      in imgcheck.json 'tools7': who_obj_fallback = distinct (object, static) pairs, who_obj_fallback_refs = reference
      evaluations).  Measured 2026-12-02: it moved exactly two rows (_$E352 and Place_Cliff) to the existing
      equivalent_end_pointer_same_object class; every other row kept its status.
  (c) a linked target whose several retail pair targets are all retail RVAs of ONE claimed name that the linked target carries (a
      claimed name with two retail RVAs, one linked body) pairs consistently ('consistent pairing (one claimed name, several retail
      RVAs)'), as the W27 rule already does for named references; the retail side must still be unique (pair_sources 1).
  Env LEVEL2_IMGCHECK_RULES=pre-tools7 switches all three off (the previous output, for comparisons).
"""
import bisect, collections, json, struct, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
L7 = HERE.parents[1]
sys.path.insert(0, str(L7 / 'tool')); sys.dont_write_bytecode = True
import finallink as F                                    # noqa: E402
sys.path.insert(0, r'D:\CodexTemp\RedAlert2Temp\analysis\level2')
from coffmatch import Obj                                # noqa: E402
import os                                                # noqa: E402

# ------------------------------------------------------------------------------------------------ tools7 helpers (pure functions)
T7_ON = os.environ.get('LEVEL2_IMGCHECK_RULES', '') != 'pre-tools7'
T7_CAPSTONE = r'D:\CodexTemp\RedAlert2Temp\tools\portable\capstone-5.0.6'
T7_ALIAS = {'al': 'eax', 'ah': 'eax', 'ax': 'eax', 'bl': 'ebx', 'bh': 'ebx', 'bx': 'ebx', 'cl': 'ecx', 'ch': 'ecx', 'cx': 'ecx',
            'dl': 'edx', 'dh': 'edx', 'dx': 'edx', 'si': 'esi', 'di': 'edi', 'bp': 'ebp', 'sp': 'esp'}


def t7_disassembler():
    """capstone Cs (x86-32, detail on), or None when the portable capstone cannot be imported."""
    try:
        if T7_CAPSTONE not in sys.path:
            sys.path.insert(0, T7_CAPSTONE)
        import capstone
        md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        md.detail = True
        return md
    except Exception:
        return None


def t7_reg(x, r):
    n = x.reg_name(r) if r else None
    return T7_ALIAS.get(n, n)


def t7_rw(x):
    """(registers read, registers written) of an instruction, sub-registers folded onto their 32-bit register."""
    r, w = x.regs_access()
    return {t7_reg(x, i) for i in r}, {t7_reg(x, i) for i in w}


def t7_site(insns, site_va):
    """(index, 'imm' | 'disp' | None) of the instruction whose imm32 / disp32 field starts at site_va; (None, None) when no decoded
    instruction contains it."""
    for i, x in enumerate(insns):
        if x.address <= site_va < x.address + x.size:
            o = site_va - x.address
            if x.imm_size == 4 and x.imm_offset == o:
                return i, 'imm'
            if x.disp_size == 4 and x.disp_offset == o:
                return i, 'disp'
            return i, None
    return None, None


def t7_is_jcc(x):
    return x.mnemonic.startswith('j') and x.mnemonic != 'jmp' and len(x.operands) == 1 and x.operands[0].type == 2


def t7_stride_update(x, R):
    """signed change of R by this instruction when it is add R, imm / sub R, imm / lea R, [R + d] / inc R / dec R, else None."""
    ops = x.operands
    if x.mnemonic in ('add', 'sub') and len(ops) == 2 and ops[0].type == 1 and t7_reg(x, ops[0].reg) == R and ops[1].type == 2:
        return ops[1].imm if x.mnemonic == 'add' else -ops[1].imm
    if x.mnemonic in ('inc', 'dec') and len(ops) == 1 and ops[0].type == 1 and t7_reg(x, ops[0].reg) == R:
        return 1 if x.mnemonic == 'inc' else -1
    if x.mnemonic == 'lea' and len(ops) == 2 and ops[0].type == 1 and t7_reg(x, ops[0].reg) == R and ops[1].type == 3 \
            and t7_reg(x, ops[1].mem.base) == R and not ops[1].mem.index:
        return ops[1].mem.disp
    return None


def t7_loop_updates(insns, lo, hi, R):
    """changes of R by the instructions insns[lo:hi]: list of signed steps, or None when R is written in another way."""
    steps = []
    for x in insns[lo:hi]:
        rd, wr = t7_rw(x)
        if R not in wr:
            continue
        s = t7_stride_update(x, R)
        if s is None:
            return None
        steps.append(s)
    return steps


def t7_bound_proof(insns, i):
    """rule (a), bound: insns[i] = cmp R, imm32.  dict(reg, stride, loop) or None (see the docstring)."""
    x = insns[i]
    if x.mnemonic != 'cmp' or len(x.operands) != 2 or x.operands[0].type != 1 or x.operands[1].type != 2:
        return None
    R = t7_reg(x, x.operands[0].reg)
    j = next((k for k in range(i + 1, min(i + 5, len(insns))) if t7_is_jcc(insns[k])), None)
    if j is None:
        return None
    tgt = insns[j].operands[0].imm
    if not insns[0].address <= tgt < x.address:
        return None                                   # not a backward loop jump inside the claim
    lo = next((k for k, y in enumerate(insns) if y.address == tgt), None)
    if lo is None:
        return None
    steps = t7_loop_updates(insns, lo, j + 1, R)
    if not steps or len(steps) != 1 or steps[0] <= 0:
        return None
    return dict(reg=R, stride=steps[0], loop=[hex(tgt), hex(insns[j].address)], jcc=insns[j].mnemonic)


def t7_address_proof(insns, i, overshoot):
    """rule (a), address: insns[i] = mov R, imm32 pointing overshoot bytes past S's extent.  dict or None (see the docstring)."""
    x = insns[i]
    if x.mnemonic != 'mov' or len(x.operands) != 2 or x.operands[0].type != 1 or x.operands[1].type != 2:
        return None
    R = t7_reg(x, x.operands[0].reg)
    j = next((k for k in range(i + 1, len(insns)) if t7_is_jcc(insns[k]) and x.address < insns[k].operands[0].imm <= insns[k].address), None)
    if j is None:
        return None
    steps = t7_loop_updates(insns, i + 1, j + 1, R)
    if not steps or len(steps) != 1 or steps[0] >= 0:
        return None
    s = -steps[0]
    uses = []
    for y in insns[i + 1:j + 1]:
        rd, wr = t7_rw(y)
        if R not in rd and R not in wr:
            continue
        if t7_stride_update(y, R) is not None:
            continue
        mem = [o for o in y.operands if o.type == 3]
        if R in wr or len(mem) != 1 or t7_reg(y, mem[0].mem.base) != R or mem[0].mem.index:
            return None                                   # R escapes or is used another way
        d, size = mem[0].mem.disp, mem[0].size
        if not (-s <= overshoot + d and overshoot + d + size <= 0):
            return None
        uses.append('%s %s' % (y.mnemonic, y.op_str))
    if not uses:
        return None
    return dict(reg=R, stride=s, loop=[hex(insns[j].operands[0].imm), hex(insns[j].address)], jcc=insns[j].mnemonic, uses=uses)


def t7_index_form(insns, site_va):
    """rule (a), negative index: (index register, scale) when site_va is the disp32 of a memory operand with an index register."""
    i, kind = t7_site(insns, site_va)
    if i is None or kind != 'disp':
        return None
    x = insns[i]
    mem = [o for o in x.operands if o.type == 3]
    if len(mem) != 1 or not mem[0].mem.index:
        return None
    return t7_reg(x, mem[0].mem.index), mem[0].mem.scale


def t7_coff_extent(ob, name):
    """COFF extent of a defined symbol in its object: next symbol (storage 2 / 3) of its section, else the section size; COMMON
    (section 0, value = size) gives its value.  None when the object does not define it."""
    s = next((x for x in ob.by_index.values() if x['name'] == name and x['section'] > 0 and x['storage'] in (2, 3)), None)
    if s is None:
        c = next((x for x in ob.by_index.values() if x['name'] == name and x['section'] == 0 and x['storage'] == 2 and x['value']), None)
        return c['value'] if c else None
    later = sorted(x['value'] for x in ob.by_index.values() if x['section'] == s['section'] and x['storage'] in (2, 3)
                   and x['value'] > s['value'])
    return (later[0] if later else ob.sections[s['section'] - 1]['size']) - s['value']


def t7_same_claim_name(ptargets, names_at, claim_rvas, po):
    """rule (c): a claimed name N among the linked target's names whose claimed retail RVAs hold every retail pair target (minus
    the offset po into the body): one claimed body that retail kept at several RVAs.  Returns N or None."""
    for n in sorted(names_at):
        rv = claim_rvas.get(n, ())
        if len(rv) > 1 and all((t - po) in rv for t in ptargets):
            return n
    return None


build = Path(sys.argv[1]); keep = '--keep' in sys.argv
plan = F.rj(build / 'plan.json')
img_path = build / 'game.exe'
img = img_path.read_bytes(); orig = F.original()
hi, si = F.pe_sections(img); ho, so = F.pe_sections(orig)
si_all = list(si)   # reach1: image sections (si is reused below)
so_all = list(so)   # tools3: GAME.EXE sections
def section_name_(rva):
    return next((s_['name'] for s_ in so_all if s_['rva'] <= rva < s_['rva'] + max(s_['vsize'], s_['rsize'])), None)
def reader(data, secs):
    def rd(rva, n):
        for s in secs:
            if s['rva'] <= rva < s['rva'] + max(s['vsize'], s['rsize']):
                o = rva - s['rva']
                if o + n <= s['rsize']: return data[s['raw'] + o:s['raw'] + o + n]
                if o >= s['rsize'] and o + n <= max(s['vsize'], s['rsize']): return b'\0' * n   # .bss part
                return None
        return None
    return rd
rd_img, rd_org = reader(img, si), reader(orig, so)
code_map = Path(sys.argv[sys.argv.index('--code-map') + 1]) if '--code-map' in sys.argv else build / 'game.map'
pubs = F.map_publics(code_map)
meta = F.META
retail = {}
for c in plan['claims']:
    retail.setdefault(c.get('link_symbol') or c['symbol'], int(c['rva'], 16)); retail.setdefault(c['symbol'], int(c['rva'], 16))
for n, e in F.rj(meta / 'level2_symbols.json').items():
    retail.setdefault(n, int(e['address'], 16) - F.BASE)
for f in F.rj(meta / 'level2_library.json')['functions']:
    for n in f.get('symbols', []): retail.setdefault(n, int(f['rva'], 16))
try:
    th = F.rj(meta / 'level2_import_thunks.json')
    for t in (th.get('functions') or th.get('thunks') if isinstance(th, dict) else th) or []:
        for n in ([t[k] for k in ('symbol', 'name', 'import') if isinstance(t, dict) and t.get(k)] + list(t.get('symbols', []))):
            if t.get('rva'): retail.setdefault(n, int(t['rva'], 16))
except Exception:
    th = {}
# tools3: names by retail address (claims, level2_symbols, library and thunk rows) and library / thunk rows by name
rnames = collections.defaultdict(set)
for c in plan['claims']:
    for n in (c.get('link_symbol'), c['symbol']):
        if n: rnames[int(c['rva'], 16)].add(n)
for n, e in F.rj(meta / 'level2_symbols.json').items():
    rnames[int(e['address'], 16) - F.BASE].add(n)
lib_rows_by_name = collections.defaultdict(set)
for f in F.rj(meta / 'level2_library.json')['functions']:
    for n in f.get('symbols', []):
        rnames[int(f['rva'], 16)].add(n); lib_rows_by_name[n].add(int(f['rva'], 16))
for t in ((th.get('functions') if isinstance(th, dict) else th) or []):
    for n in t.get('symbols', []):
        rnames[int(t['rva'], 16)].add(n); lib_rows_by_name[n].add(int(t['rva'], 16))
lin = []
for n, L in pubs.items():
    for rva, prov, st in L:
        r = retail.get(n)
        if r is None and n.startswith('_fl_gap_'): r = int(n[8:], 16)
        lin.append((rva, n, r))
lin.sort()
keys = [x[0] for x in lin]
def back(t):
    i = bisect.bisect_right(keys, t) - 1
    if i < 0: return None, None
    rva, n, r = lin[i]
    return (r + (t - rva) if r is not None else None), n
def cstring(rdf, rva):
    b = b''
    for n in (256, 64, 16, 4, 1):
        b = rdf(rva, n)
        if b: break
    b = b or b''
    e = b.find(b'\0')
    return b[:e] if e >= 0 else None
def iat_name(rdf, rva):
    v = rdf(rva, 4)
    if not v: return None
    hn = struct.unpack('<I', v)[0]
    if not hn or hn & 0x80000000: return None
    return cstring(rdf, hn + 2)
# pass 1: collect (linked public, offset) <-> retail target pairs over all claims (placement is free: what must hold is that every
# reference to one linked definition goes to one retail address and vice versa, and that known retail addresses agree)
pairs = collections.defaultdict(set); rpairs = collections.defaultdict(set)
work = []
opb = {}   # split1: 3 instruction bytes before each relocation site
addof = {}  # tools2: relocation addend into the referenced symbol
t7_ident, t7_claim = {}, {}   # tools7: identity of each relocation's symbol; (claim, retail rva, size) per site
secidx = {}
claim_rvas = collections.defaultdict(set)
for c in plan['claims']: claim_rvas[c.get('link_symbol') or c['symbol']].add(int(c['rva'], 16))
objs = {}
st = collections.Counter(); rows = []
for c in plan['claims']:
    key = c.get('link_symbol') or c['symbol']
    hit = F.lookup(pubs, key, c.get('object'))
    if hit is None or not c.get('object'):
        st['absent'] += 1; rows.append(dict(rva=c['rva'], symbol=c['symbol'], status='absent')); continue
    if c['object'] not in objs:
        objs[c['object']] = Obj((build / 'objects' / c['object']).read_bytes())
    ob = objs[c['object']]
    si = c.get('section')
    if si is None:   # link10: newer finallink plans carry no section index; take the claim symbol's own section in its object
        si = next((s['section'] for s in ob.by_index.values() if s['name'] == key and s['section'] > 0), None)
        if si is None:
            st['absent'] += 1; rows.append(dict(rva=c['rva'], symbol=c['symbol'], status='absent', why='symbol not in object')); continue
    sec = ob.sections[si - 1]
    size = sec['size']; la = hit[0]; ra = int(c['rva'], 16)
    a, b = rd_img(la, size), rd_org(ra, size)
    if a is None or b is None:
        st['absent'] += 1; rows.append(dict(rva=c['rva'], symbol=c['symbol'], status='absent', why='outside image')); continue
    mask = bytearray(size); rl = []
    raw = sec['raw']
    for off, idx, typ in sec['relocs']:
        if typ not in (6, 0x14) or off + 4 > size: continue
        mask[off:off + 4] = b'\1\1\1\1'
        vi, vo = struct.unpack_from('<I', a, off)[0], struct.unpack_from('<I', b, off)[0]
        if typ == 6:
            ti, to = vi - F.BASE, vo - F.BASE
        else:
            ti, to = (la + off + 4 + vi) & 0xffffffff, (ra + off + 4 + vo) & 0xffffffff
        # the relocation's own target (object symbol + addend); section symbols resolve to the named symbol at that offset
        t = ob.by_index[idx]; add = struct.unpack_from('<i', raw, off)[0]
        who = t['name']; exp = None
        if who.startswith('.') and t['section'] > 0:
            ck = (c['object'], t['section'])
            if ck not in secidx:
                secidx[ck] = sorted((s['value'], s['name']) for s in ob.by_index.values()
                                    if s['section'] == t['section'] and not s['name'].startswith(('.', '$')))
            cands = [x for x in secidx[ck] if x[0] <= t['value'] + add]
            if cands:
                who = c['object'] + ':' + cands[-1][1]; add = t['value'] + add - cands[-1][0]
                r0 = retail.get(cands[-1][1]) if ob.by_index[idx]['storage'] != 3 else None
        elif t['storage'] == 2:   # statics (module-local header constants, cellfix copies) are checked by pairing only
            r0 = retail.get(who)
            if r0 is not None: exp = (r0 + add) & 0xffffffff
            if to in claim_rvas.get(who, ()) and len(claim_rvas[who]) > 1: exp = to   # one of several retail copies of a claimed body (W27)
        k = ti   # pairing key: the definition the linker actually chose
        if ti != to:
            pairs[k].add(to); rpairs[to].add(k)
        rl.append((off, ti, to, exp, who, k))
        opb[(c['rva'], off)] = bytes(a[max(0, off - 3):off]).hex()
        addof[(c['rva'], off)] = add   # tools2: addend into the referenced symbol (extent check)
        # tools7: identity of the referenced symbol (external name; a static or section symbol belongs to the claim's object)
        t7_ident[(c['rva'], off)] = who if (':' in who or t['storage'] == 2) else c['object'].lower() + '|' + who
        t7_claim[(c['rva'], off)] = (c, ra, size)
    nb = [i for i in range(size) if not mask[i] and a[i] != b[i]]
    work.append((c, nb, rl))
how = collections.Counter()
# split1: one-past-the-end loop bounds. `cmp r32, imm32` (81 F8+r / 3D) against an array end: in retail the end of an array is the address
# of the next retail object, in the image that of the next linked object, so such an edge collides with the next object's own references.
# A pairing conflict is explained when at most one of its partners is reached by a non-cmp reference (end pointer coincidence).
def _is_cmp(o):
    return (len(o) >= 2 and o[-2] == 0x81 and o[-1] >= 0xF8) or (len(o) >= 1 and o[-1] == 0x3D)
edge_cmp = {}
for c, nb, rl in work:
    for off, ti, to, exp, who, k in rl:
        if ti == to: continue
        e = (k, to); v = _is_cmp(bytes.fromhex(opb.get((c['rva'], off), '')))
        edge_cmp[e] = edge_cmp.get(e, True) and v
def _explained(k, to):
    return (sum(1 for k2 in rpairs[to] if not edge_cmp.get((k2, to), False)) <= 1 and
            sum(1 for t2 in pairs[k] if not edge_cmp.get((k, t2), False)) <= 1)
# tools2: provider object of every linked address (nearest map public at or below; statics included)
plin = []
for n, L in pubs.items():
    for rva, prov, st_ in L: plin.append((rva, n, prov))
plin.sort(); pkeys = [x[0] for x in plin]
def prov_of(t):
    i = bisect.bisect_right(pkeys, t) - 1
    return (plin[i][1], plin[i][2], t - plin[i][0]) if i >= 0 else (None, None, None)
def _objname(prov):
    return (prov or '').lower().split(':')[-1]
def _is_movlea(o):
    """tools2: mov r32, imm32 (B8+r); lea (8D); mov load/store with a disp32 operand (8B 89 8A 88 C7 C6 with modrm, A1 A3 moffs),
    also in SIB form (opcode, modrm rm=100, sib)."""
    MODRM = (0x8D, 0x8B, 0x89, 0x8A, 0x88, 0xC7, 0xC6)
    if len(o) >= 1 and (0xB8 <= o[-1] <= 0xBF or o[-1] in (0xA1, 0xA3)): return True
    if len(o) >= 2 and o[-2] in MODRM and ((o[-1] & 0xC7) == 0x05 or (o[-1] & 0xC0) == 0x80): return True
    if len(o) >= 3 and o[-3] in MODRM and (o[-2] & 0x07) == 0x04 and (o[-2] & 0xC0) in (0x00, 0x80): return True
    return False
def _who_obj(c, who):
    """object that defines the referenced symbol: the claim's object for a section-relative static ('oNNNNN.obj:name'),
    else the map provider of the public."""
    if who and ':' in who: return who.split(':')[0].lower()
    hit = F.lookup(pubs, who, None) if who else None
    if hit: return _objname(hit[1])
    # tools7 (b, mp1 proposal 1): a static the map does not list is provided by the claim's own object when that object defines it
    if T7_ON and who and c.get('object') in objs:
        o_ = c['object']
        if o_ not in t7_statics:
            t7_statics[o_] = {s['name'] for s in objs[o_].by_index.values() if s['storage'] == 3 and s['section'] > 0}
        if who in t7_statics[o_]:
            t7_count['who_obj_fallback_refs'] += 1; t7_fallback.add((o_, who))
            return o_.lower()
    return None
t7_statics, t7_count = {}, collections.Counter()   # tools7: static names per claim object; rule counters
t7_fallback = set()                                 # tools7 (b): (claim object, static) pairs resolved by the fallback
edge_movlea, edge_same = {}, {}
for c, nb, rl in work:
    for off, ti, to, exp, who, k in rl:
        if ti == to: continue
        e = (k, to); o = bytes.fromhex(opb.get((c['rva'], off), ''))
        edge_movlea[e] = edge_movlea.get(e, True) and (_is_cmp(o) or _is_movlea(o))
        wo = _who_obj(c, who)
        edge_same[e] = edge_same.get(e, True) and wo is not None and _objname(prov_of(k)[1]) == wo
def _explained_same_object(k, to):
    """tools2: the cmp rule extended to mov / lea end pointers inside one module (see the module docstring)."""
    endlike = lambda e: edge_cmp.get(e, False) or (edge_movlea.get(e, False) and edge_same.get(e, False))
    if sum(1 for k2 in rpairs[to] if not endlike((k2, to))) > 1: return False
    if sum(1 for t2 in pairs[k] if not endlike((k, t2))) > 1: return False
    provs = {_objname(prov_of(x)[1]) for x in rpairs[to] | {k}}   # every colliding linked object in ONE module
    return len(provs) == 1
extent_hits = []
def _extent_hit(c, off, ti, to, who):
    """tools2 (split1 proposal 3): S + add accepted through the retail table must stay inside S's linked extent."""
    add = addof.get((c['rva'], off), 0)
    if not who or ':' in who or add <= 0: return None
    pn, pv, po = prov_of(ti)
    if pn is None or pn == who: return None
    r_back, n_back = back(ti)
    if r_back == to: return None                       # the next linked object is S's retail successor (or a label inside S)
    o = bytes.fromhex(opb.get((c['rva'], off), ''))
    if po == 0 and (_is_cmp(o) or (len(o) >= 1 and 0xB8 <= o[-1] <= 0xBF) or (len(o) >= 2 and o[-2] == 0x8D)):
        return None                                    # exact end pointer: loop bound / end address, not a field access
    return dict(claim=c['rva'], tu=c['tu'], symbol=c['symbol'], off=off, target=who, addend=hex(add), linked=hex(ti),
                retail=hex(to), reaches=pn, reaches_offset=po, reaches_provider=pv,
                reaches_retail=hex(r_back) if r_back is not None else None, op=opb.get((c['rva'], off)),
                kind='bound' if _is_cmp(o) else ('address' if (len(o) >= 1 and 0xB8 <= o[-1] <= 0xBF) or
                                                 (len(o) >= 2 and o[-2] == 0x8D) else 'access'))
# ------------------------------------------------------------------------------------------------ tools7 rules (a) (see docstring)
t7_md = t7_disassembler() if T7_ON else None
t7_insns = {}
def _t7_insns(c, ra, size):
    if c['rva'] not in t7_insns:
        code_ = rd_org(ra, size)
        t7_insns[c['rva']] = list(t7_md.disasm(code_, F.BASE + ra)) if (t7_md and code_) else []
    return t7_insns[c['rva']]
t7_defobj = {}
def _t7_extent(who, c):
    """COFF extent of the referenced symbol: its map provider's object (game objects only), else the claim's own object (statics)."""
    nm = who.split(':')[-1]
    o_ = c.get('object')
    if ':' in who:
        pv = who.split(':')[0]
    else:
        if o_ in objs and o_ not in t7_statics:
            t7_statics[o_] = {s['name'] for s in objs[o_].by_index.values() if s['storage'] == 3 and s['section'] > 0}
        hit = None if nm in t7_statics.get(o_, ()) else F.lookup(pubs, nm, None)
        pv = hit[1] if hit else o_
    if not pv or _is_lib_prov_(pv) or not (build / 'objects' / pv).is_file():
        return None, pv
    if pv not in t7_defobj:
        t7_defobj[pv] = objs.get(pv) or Obj((build / 'objects' / pv).read_bytes())
    return t7_coff_extent(t7_defobj[pv], nm), pv
def _is_lib_prov_(pv):
    p = (pv or '').lower()
    return ':' in p or p.startswith('binkw32')
end_member_rows = []
def _t7_end_member(c, off, ti, hit):
    """rule (a): proof dict for an extent hit, or None."""
    if not T7_ON or t7_md is None or hit['kind'] not in ('bound', 'address'):
        return None
    who = hit['target']; add = addof.get((c['rva'], off), 0)
    E, pv = _t7_extent(who, c)
    if not E:
        return None
    ov = add - E
    L = F.lookup(pubs, who, None)
    if ov < 0 or L is None or L[0] + add != ti:              # the linked reference must be S-relative too
        return None
    _, ra, size = t7_claim[(c['rva'], off)]
    ins = _t7_insns(c, ra, size)
    i, kind = t7_site(ins, F.BASE + ra + off)
    if i is None or kind != 'imm':
        return None
    pr = t7_bound_proof(ins, i) if hit['kind'] == 'bound' else t7_address_proof(ins, i, ov)
    if not pr or not (ov < pr['stride']) or E % pr['stride']:
        return None
    pr.update(extent=hex(E), addend=hex(add), overshoot=hex(ov), elements=E // pr['stride'], defined_in=pv,
              insn='%s %s' % (ins[i].mnemonic, ins[i].op_str))
    return pr
# rule (a), negative index: identity -> linked / retail start (target - addend) over every claim reference
t7_L, t7_R = collections.defaultdict(set), collections.defaultdict(set)
t7_idsL, t7_idsR = collections.defaultdict(set), collections.defaultdict(set)
t7_at_k, t7_at_to = collections.defaultdict(list), collections.defaultdict(list)
for c, nb, rl in work:
    for off, ti, to, exp, who, k in rl:
        idn = t7_ident.get((c['rva'], off)); add = addof.get((c['rva'], off), 0)
        t7_L[idn].add(ti - add); t7_R[idn].add(to - add)
        if ti != to:
            t7_at_k[k].append((c['rva'], off)); t7_at_to[to].append((c['rva'], off))
for idn in t7_L:
    for x in t7_L[idn]: t7_idsL[x].add(idn)
    for x in t7_R[idn]: t7_idsR[x].add(idn)
def _t7_consistent(idn):
    L, R = t7_L.get(idn, ()), t7_R.get(idn, ())
    return (len(L) == 1 and len(R) == 1 and t7_idsL[next(iter(L))] == {idn} and t7_idsR[next(iter(R))] == {idn})
t7_negcache = {}
def _t7_neg_edge(site):
    """(index reg, scale) when the edge at site (claim rva, off) is a symbol-relative S - k indexed reference, else None."""
    if site not in t7_negcache:
        r_ = None
        if T7_ON and t7_md is not None and addof.get(site, 0) < 0 and _t7_consistent(t7_ident.get(site)):
            c_, ra_, size_ = t7_claim[site]
            r_ = t7_index_form(_t7_insns(c_, ra_, size_), F.BASE + ra_ + site[1])
        t7_negcache[site] = r_
    return t7_negcache[site]
negative_index_rows = []
def _t7_negative_index(c, off, k, to, who):
    """rule (a), negative index: evidence dict or None."""
    site = (c['rva'], off)
    if not T7_ON or t7_md is None:
        return None
    idn = t7_ident.get(site); add = addof.get(site, 0)
    if not _t7_consistent(idn):
        return None
    f = _t7_neg_edge(site)
    base = dict(claim=c['rva'], tu=c['tu'], symbol=c['symbol'], off=off, target=who, identity=idn, addend=hex(add) if add >= 0 else '-' + hex(-add),
                linked_start=hex(next(iter(t7_L[idn])) + F.BASE), retail_start=hex(next(iter(t7_R[idn])) + F.BASE))
    if add < 0:
        return dict(base, kind='indexed S - k', index=f[0], scale=f[1], k_elements=(-add) / f[1]) if f else None
    E, pv = _t7_extent(who, c)
    if not (add < E if E else add == 0):
        return None
    partners = [s for s in t7_at_k[k] + t7_at_to[to] if s != site and _t7_neg_edge(s)]
    if not partners:
        return None
    p0 = partners[0]
    return dict(base, kind='in-object reference colliding with a proven S2 - k edge', extent=hex(E) if E else None,
                partner=dict(claim=p0[0], off=p0[1], target=t7_ident.get(p0), addend='-' + hex(-addof[p0])))
T7_EQUIV = ('exact', 'equivalent_header_constant', 'equivalent_end_pointer', 'equivalent_end_pointer_same_object',
            'equivalent_owner_copy', 'equivalent_folded_body', 'equivalent_end_member', 'equivalent_negative_index')
HEADER_CONSTS = {'RECT_NONE', 'CELL_NONE', 'COORD_NONE', 'GeoZero', 'ZeroRect', 'LEVEL_LEPTON_H', 'BRIDGE_LEPTON_HEIGHT', 'SIZE_CELL_DIAGONAL',
                 'ANGLE_90', 'RADIANS_60', 'Radians45', 'ONE_RAD', 'DEG_TO_RAD', 'FRAMES', 'CellSlopeAngle', 'CELL_DIAG_TILT', 'LeptonsPerPixels',
                 'gPixelsPerLepton', 'ISO_TILE_SIZE'}   # per-module copies of const header statics with identical values
# tools3: linked names per address, library providers, the name checks
lin_at = collections.defaultdict(set)
for rva_, n_, pv_ in plin: lin_at[rva_].add(n_)
text_end_ = next((s_['rva'] + s_['vsize'] for s_ in si_all if s_['name'] == '.text'), 1 << 32)
def _is_lib_prov(pv):
    p = (pv or '').lower()
    return ':' in p or p.startswith('binkw32')
name_check = collections.Counter(); name_rows = []; data_name_diff = []
def _base(who):
    return who.split(':')[-1] if who else ''
def _lib_target(ti, who):
    """(names of the linked library public that holds ti, offset into it) when ti is library CODE, else None."""
    if who and who.startswith('__imp_'): return None
    pn, pv, po = prov_of(ti)
    if pn is None or not _is_lib_prov(pv) or ti >= text_end_: return None
    return lin_at[ti - po] | ({_base(who)} if po == 0 and who else set()), po
_fold_objs = {}
folded_rows = []
def _folded_body(ti, to):
    """tools3: size of the linked GAME code body at ti when its object bytes (relocation sites masked) equal GAME.EXE at to; 0 when
    they differ; None when not decidable (library code, offset into a body, symbol not found)."""
    pn, pv, po = prov_of(ti)
    if pn is None or po or _is_lib_prov(pv) or not (build / 'objects' / (pv or '')).is_file(): return None
    if pv not in _fold_objs: _fold_objs[pv] = Obj((build / 'objects' / pv).read_bytes())
    ob = _fold_objs[pv]
    sy = next((x for x in ob.by_index.values() if x['name'] == pn and x['section'] > 0), None)
    if sy is None: return None
    sec = ob.sections[sy['section'] - 1]
    later = sorted(x['value'] for x in ob.by_index.values() if x['section'] == sy['section'] and x['value'] > sy['value'] and x['storage'] in (2, 3))
    n = (later[0] if later else len(sec['raw'])) - sy['value']
    body = sec['raw'][sy['value']:sy['value'] + n]; org_ = rd_org(to, n)
    if n <= 0 or org_ is None: return None
    mask = bytearray(n)
    for off_, idx_, typ_ in sec['relocs']:
        o_ = off_ - sy['value']
        if 0 <= o_ < n: mask[o_:o_ + 4] = b''
    return n if all(mask[i] or body[i] == org_[i] for i in range(n)) else 0
NAME_FAIL_OVER = ('exact', 'equivalent_header_constant', 'equivalent_end_pointer', 'equivalent_end_pointer_same_object',
                  'equivalent_owner_copy', 'reloc_extent_bound', 'reloc_unmapped', 'equivalent_folded_body',
                  'equivalent_end_member', 'equivalent_negative_index')   # tools7: the two new equivalent classes
for c, nb, rl in work:
    status = 'exact'; bad = []
    for off, ti, to, exp, who, k in rl:
        if ti == to: how['same address'] += 1; continue
        lt = _lib_target(ti, who)
        if lt is not None:
            # tools3: library code verifies by NAME: a level2_library / thunk row naming the linked public, at the retail target
            lnames, po = lt
            rows_ = sorted({r for n in lnames for r in lib_rows_by_name.get(n, ())})
            if any(r + po == to for r in rows_):
                how['library row by name'] += 1; name_check['library: same name'] += 1; continue
            here = sorted(rnames.get(to - po, ()))
            if rows_:
                status = 'reloc_mismatch'; name_check['library: row elsewhere'] += 1
                why = 'library function %s: retail row at %s, not %s (%s)' % (sorted(lnames)[0], ','.join(hex(r + F.BASE) for r in rows_), hex(to + F.BASE), ', '.join(here) or 'no row')
            else:
                if status in NAME_FAIL_OVER: status = 'reloc_name_unverified'
                name_check['library: name without retail row'] += 1
                why = 'library name without retail row: %s; retail %s is %s' % (', '.join(sorted(lnames)), hex(to + F.BASE), ', '.join(here) or 'unnamed')
            bad.append(dict(off=off, target=who, linked=hex(ti), retail=hex(to), why=why))
            name_rows.append(dict(claim=c['rva'], tu=c['tu'], symbol=c['symbol'], off=off, target=who, linked_names=sorted(lnames),
                                  retail=hex(to + F.BASE), retail_names=here, why=why))
            continue
        if who and '__real@' in who:
            n = 4 if '__real@4@' in who else 8
            if rd_img(ti, n) == rd_org(to, n): how['constant content'] += 1; continue
        if who and '??_C@' in who:
            s1, s2 = cstring(rd_img, ti), cstring(rd_org, to)
            if s1 is not None and s1 == s2: how['string content'] += 1; continue
        if exp is not None:
            if exp == to:
                hit = _extent_hit(c, off, ti, to, who)
                if hit:
                    extent_hits.append(hit)
                    pr = _t7_end_member(c, off, ti, hit)
                    if pr:
                        # tools7 (a): end pointer + member offset inside one element stride (loop bound / downward walk)
                        hit['proof'] = pr; end_member_rows.append(hit)
                        how['retail table, end pointer + member offset (stride proof)'] += 1; t7_count['end_member'] += 1
                        if status in T7_EQUIV: status = 'equivalent_end_member'
                        continue
                    how['retail table, outside the linked extent'] += 1
                    # 'bound' = cmp against S + off only (a loop limit, never dereferenced at that address): reloc_extent_bound;
                    # an address (mov imm / lea) or a memory access past S's linked extent: reloc_extent
                    if status != 'reloc_mismatch':
                        status = 'reloc_extent' if hit['kind'] != 'bound' or status == 'reloc_extent' else 'reloc_extent_bound'
                    bad.append(dict(off=off, target=who, linked=hex(ti), retail=hex(to), reaches=hit['reaches'])); continue
                how['retail table'] += 1; continue
            base_ = who.split(':')[-1] if who else ''
            if base_.lstrip('_?').split('@')[0] in HEADER_CONSTS and _objname(prov_of(ti)[1]) == c['object'].lower() \
                    and prov_of(ti)[0] == who and len(pairs[k]) == 1 and len(rpairs[to]) == 1:
                # tools2: the claim's own module copy (cellfix external owner) at a consistent pairing
                if status in ('exact', 'equivalent_header_constant', 'equivalent_end_pointer', 'equivalent_end_pointer_same_object'):
                    status = 'equivalent_owner_copy'
                how['owner copy (cellfix external owner, own module copy)'] += 1; continue
            status = 'reloc_mismatch'; bad.append(dict(off=off, target=who, expected=hex(exp), retail=hex(to))); continue
        if who and who.startswith('__imp_'):
            n1, n2 = iat_name(rd_img, ti), iat_name(rd_org, to)
            if n1 and n1 == n2: how['import name'] += 1; continue
        if T7_ON and len(pairs[k]) > 1 and len(rpairs[to]) == 1:
            # tools7 (c): every retail pair target is a retail RVA of one claimed name that the linked target carries
            pn_, pv_, po_ = prov_of(ti)
            po_ = po_ or 0
            nm_ = t7_same_claim_name(pairs[k], lin_at[ti - po_] | ({_base(who)} if po_ == 0 and who else set()), claim_rvas, po_)
            if nm_:
                how['consistent pairing (one claimed name, several retail RVAs)'] += 1; t7_count['same_claim_name'] += 1
                continue
        if len(pairs[k]) == 1 and len(rpairs[to]) == 1:
            # tools3: the retail target's names (if any) must include a name of the linked public at the same offset
            pn_, pv_, po_ = prov_of(ti)
            po_ = po_ or 0
            lnames = lin_at[ti - po_] | ({_base(who)} if po_ == 0 and who else set())
            rn = rnames.get(to - po_, set())
            if not rn:
                how['consistent pairing (retail target unnamed)'] += 1; name_check['pairing: retail target unnamed'] += 1; continue
            if lnames & rn:
                how['consistent pairing (same name)'] += 1; name_check['pairing: same name'] += 1; continue
            row_ = dict(claim=c['rva'], tu=c['tu'], symbol=c['symbol'], off=off, target=who, linked=hex(ti + F.BASE),
                        linked_names=sorted(lnames)[:6], retail=hex(to + F.BASE), retail_names=sorted(rn)[:6], offset=po_)
            if ti < text_end_ and section_name_(to) == '.text':
                fb = _folded_body(ti, to)
                if fb:
                    # the linked body (its own object's bytes, relocation sites masked) equals the retail body: identical code
                    # under another name (retail folded identical COMDATs / template instances); relocation targets of that
                    # body are not compared here
                    if status in ('exact', 'equivalent_header_constant', 'equivalent_end_pointer', 'equivalent_end_pointer_same_object',
                                  'equivalent_owner_copy'): status = 'equivalent_folded_body'
                    name_check['pairing: code, other retail name, identical masked body'] += 1
                    row_['why'] = 'identical masked body (%d bytes) under another retail name' % fb; folded_rows.append(row_)
                    how['consistent pairing (identical body, other retail name)'] += 1; continue
                if status in NAME_FAIL_OVER: status = 'reloc_name_mismatch'
                name_check['pairing: code, retail names differ'] += 1
                row_['why'] = 'retail target carries other names'; name_rows.append(row_)
                bad.append(dict(off=off, target=who, linked=hex(ti), retail=hex(to), why='pairing: retail names %s' % sorted(rn)[:3])); continue
            name_check['pairing: data, retail names differ (diagnostic)'] += 1; data_name_diff.append(row_)
            how['consistent pairing (data, retail names differ)'] += 1; continue
        base = who.split(':')[-1] if who else ''
        if base.lstrip('_?').split('@')[0] in HEADER_CONSTS:
            if status == 'exact': status = 'equivalent_header_constant'
            how['header constant copy (other module copy)'] += 1; continue
        if _explained(k, to):
            if status == 'exact': status = 'equivalent_end_pointer'
            how['end pointer coincidence'] += 1; continue
        if _explained_same_object(k, to):
            if status in ('exact', 'equivalent_end_pointer'): status = 'equivalent_end_pointer_same_object'
            how['end pointer coincidence, mov/lea inside one module'] += 1; continue
        ni = _t7_negative_index(c, off, k, to, who)
        if ni:
            # tools7 (a): `a[i-1]` - a symbol-relative S - k indexed reference (or its in-object collision partner)
            negative_index_rows.append(ni); t7_count['negative_index'] += 1
            how['symbol-relative pairing (indexed S - k, or its collision partner)'] += 1
            if status in T7_EQUIV: status = 'equivalent_negative_index'
            continue
        if status in ('exact', 'equivalent_header_constant', 'equivalent_end_pointer', 'equivalent_end_pointer_same_object',
                      'equivalent_owner_copy', 'reloc_extent_bound', 'equivalent_folded_body',
                      'equivalent_end_member', 'equivalent_negative_index'): status = 'reloc_unmapped'
        bad.append(dict(off=off, target=who, linked=hex(ti), retail=hex(to), pair_targets=len(pairs[k]), pair_sources=len(rpairs[to])))
    if nb: status = 'byte_mismatch'
    st[status] += 1
    if status != 'exact':
        rows.append(dict(rva=c['rva'], tu=c['tu'], symbol=c['symbol'], status=status, bytes_differing=len(nb), relocs=bad[:6]))
# split1: dump every relocation whose pairing is ambiguous (split statics), with the linked definition's provider object
# (plin / prov_of are built above, tools2)
split = []
for c, nb, rl in work:
    for off, ti, to, exp, who, k in rl:
        if ti == to: continue
        if len(pairs[k]) > 1 or len(rpairs[to]) > 1:
            pn, pv, po = prov_of(ti)
            split.append(dict(exp=None if exp is None else hex(exp), claim=c['rva'], tu=c['tu'], symbol=c['symbol'], who=who, linked=hex(ti), retail=hex(to), linked_public=pn,
                              provider=pv, pub_off=po, op=opb.get((c['rva'], off)), off=off, starts_here=[n for (r_, n, p_) in plin[bisect.bisect_left(pkeys, ti):bisect.bisect_right(pkeys, ti)]], pair_targets=sorted(hex(x) for x in pairs[k]), pair_sources=sorted(hex(x) for x in rpairs[to])))
F.wj(build / 'imgcheck_split.json', split)
# tools2: label proof (finallink --labels): label = base + offset in the image, and every claim reference to the label reaches it
labels = []
for lb in plan.get('labels') or []:
    L, B = F.lookup(pubs, lb['label'], None), F.lookup(pubs, lb['base'], None)
    off_ = int(lb['offset'], 16)
    refs = []
    for c, nb, rl in work:
        for off, ti, to, exp, who, k in rl:
            if who == lb['label']:
                add = addof.get((c['rva'], off), 0)
                refs.append(dict(claim=c['rva'], tu=c['tu'], symbol=c['symbol'], off=off, linked=hex(ti), retail=hex(to),
                                 at_label=bool(L) and ti == L[0] + add, retail_ok=exp == to))
    labels.append(dict(label=lb['label'], base=lb['base'], offset=lb['offset'], linked=hex(L[0]) if L else None,
                       base_linked=hex(B[0]) if B else None, label_is_base_plus_offset=bool(L and B and L[0] == B[0] + off_),
                       retail=hex(retail[lb['label']]) if lb['label'] in retail else None,
                       retail_is_base_plus_offset=retail.get(lb['label']) == (retail.get(lb['base'], -1) + off_),
                       references=len(refs), claims=len({r['claim'] for r in refs}),
                       all_at_label=all(r['at_label'] for r in refs), all_retail_ok=all(r['retail_ok'] for r in refs),
                       tus=dict(collections.Counter(r['tu'] for r in refs)), rows=refs))

# ------------------------------------------------------------------------------------------------ reach1 (2026-12-01): library class
# Library comparison (final3 proposal 3): every linked .text public whose map provider is a library member (LIBCMT / LIBCPMT /
# COMSUPP / OLDNAMES aliases) or an import library (thunks, binkw32) is compared with GAME.EXE BY SYMBOL (placement is free):
#   * COFF library members: the body (retail size from metadata/level2_library.json, else the COFF extent to the next symbol) is
#     compared byte for byte outside the member's relocation sites; every DIR32 / REL32 site is decoded in both images and must map
#     back to the same retail address (nearest linked public + offset -> its retail address, as for claims), or to the same import
#     name through the IAT, or pair consistently (one linked target <-> one retail target over all claims and library rows).
#   * import thunks: both must be `jmp dword ptr [IAT]` (FF 25) with the same imported name in the IAT slot.
# Statuses (counted in imgcheck.json 'library_status', rows in 'library'): lib_exact | lib_reloc_unmapped | lib_reloc_mismatch |
# lib_byte_mismatch | lib_size_differs | lib_no_retail_row (linked, but no level2_library / thunk row names it: no retail
# counterpart known) | thunk_exact | thunk_mismatch | thunk_no_retail_row; 'library_retail_not_linked' lists retail rows whose
# symbols are not linked.  The claim statuses above are unchanged.
def _ar_members(path):
    data = Path(path).read_bytes()
    if data[:8] != b'!<arch>\n':
        return []
    p_, longn, out = 8, b'', []
    while p_ + 60 <= len(data):
        h = data[p_:p_ + 60]
        name = h[:16].decode('latin1').rstrip()
        size = int(h[48:58].decode().strip())
        body = data[p_ + 60:p_ + 60 + size]
        if name == '//':
            longn = body
        elif name != '/':
            if name.startswith('/') and name[1:].isdigit():
                o = int(name[1:]); e = longn.find(b'\0', o)
                name = longn[o:e].decode('latin1')
            out.append((name.rstrip('/'), body))
        p_ += 60 + size + (size & 1)
    return out
def library_class():
    import re as _re
    libdir = F.VC6 / 'VC98' / 'LIB'
    libs = {}
    for l in plan.get('libs', []):
        q = Path(l) if Path(l).is_absolute() else (build / l if (build / l).is_file() else libdir / l)
        if q.suffix.lower() == '.lib' and q.is_file():
            libs[q.stem.lower()] = q
    org_text_rva, org_text = F.text_of(orig)
    lrows = F.rj(meta / 'level2_library.json')['functions']
    by_sym, by_msym, nsym = {}, {}, collections.Counter()
    # a row's FIRST symbol is its own name; later names can repeat another row's symbol (level2_library lists e.g. _toupper in
    # both the _toupper row and the __toupper_lk row), so primary names are indexed first and win
    for primary in (True, False):
        for f in lrows:
            mb = _re.split(r'[\\/]', f.get('member') or '')[-1].lower()
            syms_ = f.get('symbols', [])
            for n in (syms_[:1] if primary else syms_[1:]):
                by_sym.setdefault(n, f); by_msym.setdefault((n, mb), f); nsym[n] += 1
    def lib_row(names, prov):
        # member-exact (level2_library rows name their member); a row without a member is taken only for a unique name
        mb = prov.split(':', 1)[-1].lower()
        for n in names:
            if (n, mb) in by_msym: return by_msym[(n, mb)]
        return next((by_sym[n] for n in names if n in by_sym and nsym[n] == 1 and not by_sym[n].get('member')), None)
    def retail_of(name, prov):
        # member-aware retail address of a linked public (statics such as _write_char exist in several CRT members); a library
        # public without a member row has NO known retail address (None: the pairing check decides)
        if prov and ':' in prov:
            f = lib_row([name], prov)
            return int(f['rva'], 16) if f is not None else (retail.get(name) if name in th_by_sym else None)
        return retail.get(name)
    def ordinal_or_name(rdf, rva):
        v = rdf(rva, 4)
        if not v: return None
        hn = struct.unpack('<I', v)[0]
        if hn & 0x80000000: return '#%d' % (hn & 0xffff)
        c = cstring(rdf, hn + 2) if hn else None
        return c.decode('latin1') if c else None
    try:
        th = F.rj(meta / 'level2_import_thunks.json')
        trows = th.get('functions') if isinstance(th, dict) else th
    except Exception:
        trows = []
    th_by_sym = {}
    for t in trows or []:
        for n in t.get('symbols', []): th_by_sym.setdefault(n, t)
    # linked .text publics of library providers, grouped by address (aliases at one address = one body)
    text = []
    for n, L in pubs.items():
        for rva, prov, st_ in L:
            if prov and (':' in prov or prov.lower().startswith('binkw32')) and rva < si_text_end:
                text.append((rva, n, prov))
    text.sort()
    groups = collections.OrderedDict()
    for rva, n, prov in text:
        groups.setdefault(rva, []).append((n, prov))
    need = collections.defaultdict(set)
    for rva, g in groups.items():
        for n, prov in g:
            if ':' in prov:
                lib, mem = prov.split(':', 1); need[lib.lower()].add(mem.lower())
    members = collections.defaultdict(list)
    for lib, mems in need.items():
        if lib not in libs: continue
        for name, body in _ar_members(libs[lib]):
            base = _re.split(r'[\\/]', name)[-1].lower()
            if base in mems and len(body) > 4 and struct.unpack_from('<HH', body, 0) != (0, 0xffff):
                try: members['%s:%s' % (lib, base)].append(Obj(body))
                except ValueError: pass
    def find_def(prov, names):
        for ob in members.get(prov.lower(), []):
            for s in ob.by_index.values():
                if s['name'] in names and s['section'] > 0 and s['storage'] in (2, 3):
                    return ob, s
        return None, None
    def extent(ob, s):
        cuts = sorted({x['value'] for x in ob.by_index.values() if x['section'] == s['section'] and x['storage'] in (2, 3)
                       and x['value'] > s['value'] and not x['name'].startswith(('$L', '.'))})
        return (cuts[0] if cuts else ob.sections[s['section'] - 1]['size']) - s['value']
    out, stc, ev = [], collections.Counter(), collections.Counter()
    lib_work = []
    bodies = []
    for rva, g in groups.items():
        f = lib_row([n for n, _ in g], g[0][1])
        if f is not None and ':' in g[0][1]: bodies.append((rva, rva + int(f['size']), g[0][0], g[0][1]))
    seen_rows = set()
    for rva, g in groups.items():
        names = [n for n, _ in g]; prov = g[0][1]
        row = lib_row(names, prov)
        trow = next((th_by_sym[n] for n in names if n in th_by_sym), None)
        r = dict(symbol=names[0], aliases=names[1:], provider=prov, linked=hex(rva + F.BASE))
        ob, sym = find_def(prov, set(names)) if ':' in prov and trow is None and not prov.lower().endswith('.dll') else (None, None)
        if ob is None:                                    # import thunk (short or long import member, binkw32)
            a = rd_img(rva, 6)
            if trow is None:
                r['status'] = 'thunk_no_retail_row'
            else:
                seen_rows.add(id(trow))
                b = rd_org(int(trow['rva'], 16), 6)
                ok = bool(a and b and a[:2] == b'\xff\x25' == b[:2])
                n1 = ordinal_or_name(rd_img, struct.unpack_from('<I', a, 2)[0] - F.BASE) if ok else None
                n2 = ordinal_or_name(rd_org, struct.unpack_from('<I', b, 2)[0] - F.BASE) if ok else None
                r.update(retail=hex(int(trow['rva'], 16) + F.BASE), import_name=n1)
                r['status'] = 'thunk_exact' if ok and n1 and n1 == n2 else 'thunk_mismatch'
                if r['status'] == 'thunk_mismatch': r['why'] = dict(linked=n1, retail=n2)
            stc[r['status']] += 1; out.append(r); continue
        if row is None:
            inside = next(((s0, n0) for s0, e0, n0, p0 in bodies if s0 < rva < e0 and p0 == prov), None)
            if inside:   # an asm label inside a compared body of the same member (memcpy / memmove TrailUp*, ...)
                r.update(status='lib_internal_label', inside=inside[1], offset=rva - inside[0])
                stc[r['status']] += 1; out.append(r); continue
            ext0 = extent(ob, sym)
            r.update(status='lib_no_retail_row', coff_size=ext0, member=prov)
            # no level2_library row: search GAME.EXE .text for the relocation-masked body (as crt_calibrate does); one
            # occurrence = the same library body exists in retail without a metadata row (bytes only; targets not bound)
            body = rd_img(rva, ext0)
            if body and ext0 >= 8:
                msk = bytearray(ext0)
                for off_, idx, typ in ob.sections[sym['section'] - 1]['relocs']:
                    o = off_ - sym['value']
                    if typ in (6, 0x14) and 0 <= o and o + 4 <= ext0: msk[o:o + 4] = b'\1\1\1\1'
                pat = b''.join(b'.' if msk[i] else _re.escape(body[i:i + 1]) for i in range(ext0))
                hits = [m.start() for m in _re.finditer(pat, org_text, _re.S)][:3]
                r['retail_pattern_hits'] = [hex(org_text_rva + h + F.BASE) for h in hits]
                if len(hits) == 1: r['status'] = 'lib_body_found_unrowed'
            stc[r['status']] += 1; out.append(r); continue
        seen_rows.add(id(row))
        ra = int(row['rva'], 16); size = int(row['size']); ext = extent(ob, sym)
        r.update(retail=hex(ra + F.BASE), size=size, coff_size=ext)
        a, b = rd_img(rva, size), rd_org(ra, size)
        sec = ob.sections[sym['section'] - 1]
        mask = bytearray(size); rl = []
        for off_, idx, typ in sec['relocs']:
            o = off_ - sym['value']
            if typ not in (6, 0x14) or o < 0 or o + 4 > size: continue
            mask[o:o + 4] = b'\1\1\1\1'
            vi, vo = struct.unpack_from('<I', a, o)[0], struct.unpack_from('<I', b, o)[0]
            if typ == 6: ti, to = vi - F.BASE, vo - F.BASE
            else: ti, to = (rva + o + 4 + vi) & 0xffffffff, (ra + o + 4 + vo) & 0xffffffff
            t_ = ob.by_index[idx]; who = t_['name']
            add = struct.unpack_from('<i', sec['raw'], off_)[0] if typ == 6 else 0
            # the reference's own identity: external name, or member + static name / section + offset (addend-aware pairing key)
            if t_['section'] > 0 and t_['storage'] == 3 and who.startswith('.'):
                ident = (prov.lower(), who + '+%#x' % (t_['value'] + add)); who_ext = None
            elif t_['section'] > 0 and t_['storage'] == 3:
                ident = (prov.lower(), who, add); who_ext = None
            else:
                ident = (who, add); who_ext = who
            rl.append((o, ti, to, who, ident, who_ext, t_['storage'], add))
            if ti != to: lib_kp[ident].add(to); lib_krp[to].add(ident); lib_kti[ident].add(ti)
        nb = [i for i in range(size) if not mask[i] and a[i] != b[i]]
        lib_work.append((r, nb, rl, size, ext))
    for r, nb, rl, size, ext in lib_work:
        status, bad = 'lib_exact', []
        for o, ti, to, who, ident, who_ext, stg, add in rl:
            if ti == to: ev['same address'] += 1; continue
            if who.startswith('__imp_'):
                n1, n2 = iat_name(rd_img, ti), iat_name(rd_org, to)
                if n1 and n1 == n2: ev['import name'] += 1; continue
            # expected retail target from the reference's own symbol (external: its linked provider; static: this member)
            exp = None
            if who_ext:
                hit = F.lookup(pubs, who_ext, None)
                r0 = retail_of(who_ext, hit[1]) if hit else retail.get(who_ext)
                if r0 is not None: exp = (r0 + add) & 0xffffffff
            elif len(ident) == 3:
                f0 = lib_row([who], r['provider'])
                if f0 is not None: exp = (int(f0['rva'], 16) + add) & 0xffffffff
            if exp is not None:
                if exp == to: ev['retail table'] += 1; continue
                status = 'lib_reloc_mismatch'; bad.append(dict(off=o, target=who, linked=hex(ti), expected=hex(exp), retail=hex(to))); continue
            if len(lib_kp[ident]) == 1 and len(lib_krp[to]) == 1:
                ev['consistent pairing (symbol + addend)'] += 1; continue
            if len(lib_kp[ident]) == 1 and all(lib_kti[x] == {ti} for x in lib_krp[to]):
                # several references (e.g. ___pioinfo + 0x100 and __nhandle) name one retail address and one linked address
                ev['consistent pairing (several names, one address in both)'] += 1; continue
            # end pointers (table + sizeof, addend > 0) coincide in retail with the start of the next retail object: the start
            # reference pairs consistently once the end pointers are set aside; the end pointer itself is an equivalent end pointer
            endp = lambda x: isinstance(x[-1], int) and x[-1] > 0
            others = [x for x in lib_krp[to] if x != ident]
            if len(lib_kp[ident]) == 1 and not endp(ident) and all(endp(x) for x in others):
                ev['consistent pairing (retail end pointer of another table at the same address)'] += 1; continue
            if len(lib_kp[ident]) == 1 and endp(ident) and all(not endp(x) for x in others):
                ev['end pointer coincidence (table + size = next retail object)'] += 1
                if status == 'lib_exact': status = 'lib_equivalent_end_pointer'
                continue
            if status == 'lib_exact': status = 'lib_reloc_unmapped'
            bad.append(dict(off=o, target=who, ident=list(map(str, ident)), linked=hex(ti), retail=hex(to),
                            retail_targets=sorted(hex(x) for x in lib_kp[ident]), sources_of_retail=len(lib_krp[to])))
        if nb: status = 'lib_byte_mismatch'
        elif ext < size and status == 'lib_exact':
            # the COFF extent stops at the next symbol: fine when every public inside the retail size is a label of the same member
            lr = int(r['linked'], 16) - F.BASE
            foreign = [(n0, p0) for r0, n0, p0 in plin[bisect.bisect_right(pkeys, lr):bisect.bisect_left(pkeys, lr + size)]
                       if p0 != r['provider']]
            if foreign: status = 'lib_size_differs'; r['foreign'] = foreign[:4]
        r.update(status=status, bytes_differing=len(nb), relocs=len(rl))
        if bad: r['relocs_bad'] = bad[:6]
        stc[status] += 1; out.append(r)
    linked_names = set(pubs)
    not_linked = [dict(rva=f['rva'], size=f['size'], symbols=f['symbols'], library=f['library']) for f in lrows
                  if id(f) not in seen_rows and not any(n in linked_names for n in f.get('symbols', []))]
    th_not_linked = [dict(rva=t['rva'], symbols=t['symbols'], import_name=t.get('import_name')) for t in trows or []
                     if id(t) not in seen_rows and not any(n in linked_names for n in t.get('symbols', []))]
    nbytes = collections.Counter()
    for r in out: nbytes[r['status']] += r.get('size') or r.get('coff_size') or 6
    return dict(status=dict(stc), bytes=dict(nbytes), relocations_by_evidence=dict(ev), rows=out,
                retail_not_linked=not_linked, retail_thunks_not_linked=th_not_linked,
                retail_rows=len(lrows), retail_thunk_rows=len(trows or []))
lib_kp, lib_krp, lib_kti = collections.defaultdict(set), collections.defaultdict(set), collections.defaultdict(set)
si_text_end = next((s_['rva'] + s_['vsize'] for s_ in si_all if s_['name'] == '.text'), 1 << 32)
library = library_class()
res = dict(build=str(build), claims=len(plan['claims']), status=dict(st), relocations_by_evidence=dict(how), non_exact=rows,
           name_check=dict(name_check), name_check_rows=name_rows, pairing_name_folded_body=folded_rows, pairing_name_differs_data=data_name_diff,
           extent_hits=extent_hits, labels=labels, library_status=library['status'], library_bytes=library['bytes'],
           library=library)
t7_summary = None
if T7_ON:   # tools7: rule counters and evidence rows (absent with LEVEL2_IMGCHECK_RULES=pre-tools7)
    t7_summary = dict(capstone=t7_md is not None, who_obj_fallback=len(t7_fallback), **{k_: t7_count.get(k_, 0) for k_ in
                      ('end_member', 'negative_index', 'same_claim_name', 'who_obj_fallback_refs')})
    res.update(tools7=t7_summary, end_member_proofs=end_member_rows, negative_index_proofs=negative_index_rows)
F.wj(build / 'imgcheck.json', res)
if not keep:
    img_path.unlink()
print(json.dumps(dict(claims=len(plan["claims"]), status=dict(st), relocations=dict(how), extent_hits=len(extent_hits), name_check=dict(name_check),
                 labels=[dict((k, v) for k, v in l.items() if k != "rows") for l in labels],
                 library_status=library["status"], library_bytes=library["bytes"], library_relocations=library["relocations_by_evidence"],
                 **({'tools7': t7_summary} if T7_ON else {}))))
