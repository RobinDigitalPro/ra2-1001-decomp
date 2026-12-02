"""twinfold.py - link-step folding of twin bodies onto claimed bodies (agent tools6, 2026-12-02; AGENTS rule 22 link step).

A TWIN is a public code COMDAT of an unclaimed name (template instance under another parameter type, a free-function copy of a
member, a split-module copy) whose relocation-masked bytes AND relocation targets are identical to a CLAIMED body.  Retail has one
body there (VC6 LINK folded identical COMDATs); our link has both, so references to the twin name execute the twin copy.

Folding = (1) every linked definition of the twin name is retired (exelink v2 providers.rewrite: drop the COMDAT and forward the
public references, or localise it; references a localised copy kept in its own object are redirected to an undefined external of
the twin name; a localised copy referenced only by its associative children (.debug$F) is then dropped with them), and (2) a weak
external `twin -> claim` (search alias) in one generated object folds.obj makes every reference reach the claimed body.  No
section byte of any kept body changes; the claimed body is linked as compiled (game code unchanged, rule 22).

Identity (re-proved at EVERY link, from the objects actually linked):
  * bytes: the section bytes with every relocation site masked, equal length;
  * targets: per relocation (offset, type, addend, target).  An external target compares by its CANONICAL name: the name after
    the fold rows themselves (greatest fixpoint, as an ICF pass: a row survives only when every target pair is equal under the
    surviving rows) and the link_aliases table (referenced name -> defined name).  A target inside the body's own section compares
    by its section offset; any other local (static data, a string literal, another section of the object) never compares equal.
  * every definition of the twin name (pick-any copies in several objects) must be identical to the claim;
  * the twin must not be a claim name, a near-equal name, a link_aliases key or a --labels label, and the claim must be a public
    code COMDAT key in its claimed object.
  * retail guard (discovery): a twin whose level2_symbols address is a different function start than the claim's RVA is NOT a twin
    (retail has its own body there) and is refused.
  * one-body guard (discovery AND every link): the claim's name must hold ONE retail RVA.  A claimed name with several retail RVAs
    (identical bodies retail kept twice, one linked copy) is refused as a fold target: the twin is then the link's second copy of
    those retail bodies, and folding it would map two retail bodies onto one linked body (imgcheck pairing ambiguous: measured on
    2026-12-02, 6 claims went equivalent_folded_body -> reloc_unmapped).

Used by finallink.py (`link --fold TABLE`) and by level2_twinfold.py (discovery on a finished build).  Pure functions; no I/O.
"""
import collections
import hashlib
import struct

CODE, COMDAT, REMOVE = 0x20, 0x1000, 0x800
BASE = 0x400000


# ------------------------------------------------------------------------------------------------------------- COFF helpers
def read_symbols(data):
    """[(index, name, value, section, storage, naux)] (same rows as exelink_v2 coffgen.read_symbols)."""
    nsyms = struct.unpack_from('<I', data, 12)[0]
    symptr = struct.unpack_from('<I', data, 8)[0]
    strtab = symptr + nsyms * 18
    out, i = [], 0
    while i < nsyms:
        off = symptr + 18 * i
        if data[off:off + 4] == b'\0\0\0\0':
            so = struct.unpack_from('<I', data, off + 4)[0]
            name = data[strtab + so:data.index(b'\0', strtab + so)].decode('latin-1')
        else:
            name = data[off:off + 8].rstrip(b'\0').decode('latin-1')
        value, section, _, scl, naux = struct.unpack_from('<IhHBB', data, off + 8)
        out.append((i, name, value, section, scl, naux))
        i += 1 + naux
    return out


def section_headers(data):
    """{section number: (header offset, size, raw pointer, relocation pointer, relocation count, flags)}."""
    out = {}
    for s in range(1, struct.unpack_from('<H', data, 2)[0] + 1):
        at = 20 + 40 * (s - 1)
        size, raw, relptr = struct.unpack_from('<III', data, at + 16)
        nrel = struct.unpack_from('<H', data, at + 32)[0]
        out[s] = (at, size, raw, relptr, nrel, struct.unpack_from('<I', data, at + 36)[0])
    return out


def comdat_info(data, syms=None):
    """({section: selection}, {section: associative parent}) from the section-definition aux records."""
    syms = syms if syms is not None else read_symbols(data)
    symoff = struct.unpack_from('<I', data, 8)[0]
    sel, parent = {}, {}
    for idx, name, value, sec, storage, aux in syms:
        if storage == 3 and aux and not value and sec > 0:
            at = symoff + 18 * (idx + 1)
            sel[sec] = data[at + 14]
            if data[at + 14] == 5:
                parent[sec] = struct.unpack_from('<H', data, at + 12)[0]
    return sel, parent


def code_keys(data, syms=None):
    """{public name: (symbol index, section, size, selection)} of the code COMDAT keys (storage 2, value 0) of one object."""
    syms = syms if syms is not None else read_symbols(data)
    heads = section_headers(data)
    sel, _ = comdat_info(data, syms)
    out = {}
    for idx, name, value, sec, storage, aux in syms:
        if storage == 2 and sec > 0 and not value and heads[sec][5] & CODE and heads[sec][5] & COMDAT:
            out.setdefault(name, (idx, sec, heads[sec][1], sel.get(sec)))
    return out


def signature(data, sec, objkey='', syms=None):
    """(masked bytes, targets) of section `sec`.  targets: tuple of
         ('ext', offset, type, addend, name)      external (2) or weak external (105) target
         ('self', offset, type, addend, value)    a symbol (or the section symbol) of this same section
         ('local', offset, type, objkey, index)   any other static: never equal to another object's entry"""
    heads = section_headers(data)
    at, size, raw, relptr, nrel, flags = heads[sec]
    orig = data[raw:raw + size] if raw else bytes(size)
    body = bytearray(orig)
    by = {s[0]: s for s in (syms if syms is not None else read_symbols(data))}
    targets = []
    for i in range(nrel):
        off, idx, typ = struct.unpack_from('<IIH', data, relptr + 10 * i)
        add = struct.unpack_from('<i', orig, off)[0] if off + 4 <= len(orig) else 0
        body[off:off + 4] = b'\0\0\0\0'
        _, name, value, tsec, storage, aux = by[idx]
        if storage in (2, 105):
            targets.append(('ext', off, typ, add, name))
        elif tsec == sec:
            targets.append(('self', off, typ, add, value))
        else:
            targets.append(('local', off, typ, objkey, idx))
    return bytes(body), tuple(targets)


def body_key(body):
    return (len(body), hashlib.sha256(body).hexdigest())


# ------------------------------------------------------------------------------------------------------------- identity
def canon_factory(mapping):
    """canon(name): follow `mapping` (twin -> claim, alias -> target) to its end (cycle-safe)."""
    def canon(name):
        seen = set()
        while name in mapping and name not in seen:
            seen.add(name)
            name = mapping[name]
        return name
    return canon


def same_targets(t1, t2, canon):
    if len(t1) != len(t2):
        return False
    for a, b in zip(t1, t2):
        if a[0] != b[0] or a[0] == 'local':
            return False
        if a[1:4] != b[1:4]:
            return False
        if a[0] == 'ext' and canon(a[4]) != canon(b[4]):
            return False
        if a[0] == 'self' and a[4] != b[4]:
            return False
    return True


def first_target_difference(t1, t2, canon):
    if len(t1) != len(t2):
        return 'relocation count %d != %d' % (len(t1), len(t2))
    for a, b in zip(t1, t2):
        if a[0] == 'local' or b[0] == 'local':
            return 'local target at +0x%x (static of its own object)' % a[1]
        if a[0] != b[0] or a[1:4] != b[1:4]:
            return 'relocation at +0x%x differs in kind / type / addend' % a[1]
        if a[0] == 'ext' and canon(a[4]) != canon(b[4]):
            return 'target at +0x%x: %s vs %s' % (a[1], canon(a[4]), canon(b[4]))
        if a[0] == 'self' and a[4] != b[4]:
            return 'own-section target at +0x%x differs' % a[1]
    return None


class Linked:
    """The objects of one link: [(object name, tu, data)] in link order, with lazily computed keys / signatures."""

    def __init__(self, objects):
        self.objects = list(objects)
        self.data = {n: d for n, tu, d in self.objects}
        self.tu = {n: tu for n, tu, d in self.objects}
        self._syms, self._keys, self._sig = {}, {}, {}

    def syms(self, n):
        if n not in self._syms:
            self._syms[n] = read_symbols(self.data[n])
        return self._syms[n]

    def keys(self, n):
        if n not in self._keys:
            self._keys[n] = code_keys(self.data[n], self.syms(n))
        return self._keys[n]

    def sig(self, n, sec):
        if (n, sec) not in self._sig:
            self._sig[(n, sec)] = signature(self.data[n], sec, n, self.syms(n))
        return self._sig[(n, sec)]

    def definitions(self, name):
        """[(object, section)] of every public code COMDAT key `name`."""
        return [(n, self.keys(n)[name][1]) for n, tu, d in self.objects if name in self.keys(n)]

    def all_public_names(self, n):
        return {s[1] for s in self.syms(n) if s[4] == 2 and (s[3] > 0 or (s[3] == 0 and s[2]))}


def claim_bodies(linked, claims):
    """{claim symbol: (object, section)} for claims whose symbol is a public code COMDAT key in the claim's own object."""
    out = {}
    for c in claims:
        n = c.get('object')
        if not n or n not in linked.data:
            continue
        k = linked.keys(n).get(c['symbol'])
        if k:
            out.setdefault(c['symbol'], (n, k[1]))
    return out


def multi_rva_claims(claims):
    """{claim symbol: sorted retail RVAs} for the claimed names that hold more than one retail RVA."""
    r = collections.defaultdict(set)
    for c in claims:
        r[c['symbol']].add(int(c['rva'], 16))
    return {k: sorted(v) for k, v in r.items() if len(v) > 1}


def fixpoint(rows, linked, claims_body, base_map):
    """rows: {twin: claim symbol}.  Returns ({twin: claim} surviving, {twin: reason refused}).  Greatest fixpoint: assume all,
    remove a row whose bytes / targets differ under the surviving rows + base_map, repeat."""
    alive = dict(rows)
    refused = {}
    changed = True
    while changed:
        changed = False
        canon = canon_factory(dict(base_map, **alive))
        for t, c in sorted(alive.items()):
            why = pair_difference(t, c, linked, claims_body, canon)
            if why:
                refused[t] = why
                del alive[t]
                changed = True
                break        # recompute canon after each removal (removal can only remove more)
    return alive, refused


def pair_difference(twin, claim, linked, claims_body, canon):
    """None when every definition of `twin` equals the claimed body of `claim`, else the first reason."""
    if claim not in claims_body:
        return 'claim %s has no public code COMDAT key in its claimed object' % claim
    cn, cs = claims_body[claim]
    cb, ct = linked.sig(cn, cs)
    defs = linked.definitions(twin)
    if not defs:
        return 'twin has no public code COMDAT definition in the linked objects'
    for n, s in defs:
        b, t = linked.sig(n, s)
        if len(b) != len(cb):
            return 'size %d != claimed %d (%s)' % (len(b), len(cb), n)
        if b != cb:
            return '%d masked bytes differ (%s)' % (sum(1 for x, y in zip(b, cb) if x != y), n)
        d = first_target_difference(t, ct, canon)
        if d:
            return d + ' (%s)' % n
    return None


# ------------------------------------------------------------------------------------------------------------- discovery
def discover(linked, claims, symbols=None, aliases=None, excluded_names=(), evidence=None):
    """Candidate fold rows of one link.
    claims: plan.json claim rows (symbol, rva, tu, object); symbols: level2_symbols {name: {address, evidence}};
    aliases: link_aliases {name: target or {target}}; excluded_names: near-equal symbols, labels, ...;
    evidence: {twin name: {retail rva: source}} (imgcheck pairing_name_folded_body: a claim's call site; vtgap: a retail vtable slot);
    it chooses among several identical claimed bodies.  Each row records `chosen_by`.
    Returns dict(rows={twin: row}, refused=[...], statics=[...], counts)."""
    symbols = symbols or {}
    aliases = aliases or {}
    evidence = evidence or {}
    base_map = {k: (v['target'] if isinstance(v, dict) else v) for k, v in aliases.items()}
    cb = claim_bodies(linked, claims)
    claim_names = {c['symbol'] for c in claims} | {c.get('link_symbol') for c in claims if c.get('link_symbol')}
    claim_rva = collections.defaultdict(set)       # one claimed name can hold several retail RVAs (identical bodies, one link copy)
    for c in claims:
        claim_rva[c['symbol']].add(int(c['rva'], 16))
    by_body = collections.defaultdict(list)
    for sym, (n, s) in cb.items():
        by_body[body_key(linked.sig(n, s)[0])].append(sym)
    refused, statics = [], []
    cand = {}
    seen = set()
    for n, tu, d in linked.objects:
        for name, (idx, sec, size, sel) in linked.keys(n).items():
            if name in seen or name in claim_names:
                continue
            k = body_key(linked.sig(n, sec)[0])
            if k not in by_body:
                continue
            seen.add(name)
            if name in base_map or name in excluded_names:
                refused.append(dict(twin=name, reason='name is a link_aliases key, a near-equal symbol or a label', claims=by_body[k]))
                continue
            cand[name] = list(by_body[k])
        # statics with a claimed body's bytes: listed only (an alias cannot reach a static definition)
        heads = section_headers(d)
        for idx, name, value, sec, storage, aux in linked.syms(n):
            if storage == 3 and sec > 0 and not value and not aux and not name.startswith(('$', '.')) \
                    and heads[sec][5] & CODE and heads[sec][5] & COMDAT:
                k = body_key(linked.sig(n, sec)[0])
                if k in by_body:
                    statics.append(dict(name=name, object=n, tu=tu, size=heads[sec][1], claims=by_body[k][:4],
                                        note='static: references bind inside its object; not foldable by alias'))
    # choose one claim per twin: retail address guard, imgcheck evidence, then the target fixpoint
    choice, ambiguous, chosen_by = {}, {}, {}
    for t, cs in sorted(cand.items()):
        e = symbols.get(t)
        addr = (int(e['address'], 16) - BASE) if e and e.get('address') else None
        if addr is not None:
            hit = [c for c in cs if addr in claim_rva.get(c, ())]
            if hit:
                choice[t], chosen_by[t] = hit[0], 'level2_symbols address = claimed RVA'
                continue
            refused.append(dict(twin=t, reason='own retail address 0x%x (%s) is not the claimed body' % (addr + BASE, e.get('evidence')),
                                claims=cs))
            continue
        if t in evidence:
            hit = sorted({c for c in cs for r in evidence[t] if r in claim_rva.get(c, ())})
            if len(hit) == 1:
                choice[t] = hit[0]
                chosen_by[t] = ', '.join(sorted({evidence[t][r] for r in evidence[t] if r in claim_rva[hit[0]]}))
                continue
            if len(hit) > 1:
                refused.append(dict(twin=t, reason='evidence names %d different claimed bodies' % len(hit), claims=hit))
                continue
            refused.append(dict(twin=t, reason='evidence (%s) names retail %s, whose claimed body differs from this twin'
                                % (', '.join(sorted(set(evidence[t].values()))), ', '.join(hex(r + BASE) for r in sorted(evidence[t]))),
                                claims=cs))
            continue
        if len(cs) == 1:
            choice[t], chosen_by[t] = cs[0], 'the only claimed body with these bytes'
        else:
            ambiguous[t] = cs
    # several identical claims and no evidence: keep the ones whose targets match exactly one claim
    for t, cs in ambiguous.items():
        canon = canon_factory(dict(base_map, **choice))
        ok = [c for c in cs if not pair_difference(t, c, linked, cb, canon)]
        if len(ok) == 1:
            choice[t], chosen_by[t] = ok[0], 'the only identical claimed body with the same targets'
        else:
            refused.append(dict(twin=t, reason='%d identical claimed bodies match and nothing names one' % len(ok or cs), claims=ok or cs))
    multi = multi_rva_claims(claims)
    for t in sorted(choice):
        if choice[t] in multi:
            refused.append(dict(twin=t, reason='one-body guard: claim %s holds %d retail bodies (%s); this twin is the other linked copy'
                                % (choice[t], len(multi[choice[t]]), ', '.join(hex(x) for x in multi[choice[t]])), claims=[choice[t]]))
            del choice[t]
    alive, why = fixpoint(choice, linked, cb, base_map)
    for t, r in sorted(why.items()):
        refused.append(dict(twin=t, reason=r, claims=[choice[t]]))
    rows = {}
    for t, c in sorted(alive.items()):
        defs = linked.definitions(t)
        cn, cs_ = cb[c]
        rows[t] = dict(target=c, claim_rva=','.join(hex(x) for x in sorted(claim_rva[c])), claim_object=cn, claim_tu=linked.tu[cn],
                       size=len(linked.sig(cn, cs_)[0]), twin_objects=[n for n, s in defs],
                       twin_tus=sorted({linked.tu[n] for n, s in defs}),
                       retail=(symbols.get(t) or {}).get('address'),
                       evidence='masked bytes + canonical relocation targets identical (twinfold fixpoint)',
                       chosen_by=chosen_by.get(t), kind='twin_fold')
    return dict(rows=rows, refused=refused, statics=statics,
                counts=dict(candidates=len(cand), folded=len(rows), refused=len(refused), statics=len(statics),
                            bytes=sum(r['size'] * len(r['twin_objects']) for r in rows.values())))


# ------------------------------------------------------------------------------------------------------------- apply
def references_into(data, sec, syms=None):
    """[(source section, relocation index)] of relocations from a section that is not an associative child of `sec`, whose
    target symbol lies in `sec`."""
    syms = syms if syms is not None else read_symbols(data)
    by = {s[0]: s for s in syms}
    _, parent = comdat_info(data, syms)
    out = []
    for src, (at, size, raw, relptr, nrel, flags) in section_headers(data).items():
        if parent.get(src) == sec:
            continue
        for i in range(nrel):
            off, idx = struct.unpack_from('<II', data, relptr + 10 * i)
            if by[idx][3] == sec and src != sec:
                out.append((src, i))
    return out


def drop_dead_local(data, idx):
    """When symbol `idx` is a LOCALISED (storage 3) code COMDAT key whose section is referenced only from itself and its
    associative children: turn the section and the children into excluded `.p9drop` headers (as providers.rewrite does) and the
    symbol into an undefined external of its name (it then resolves to the public definition, which nothing here references).
    Returns (data, dropped section count) - (data, 0) when the copy is still referenced."""
    syms = read_symbols(data)
    by = {s[0]: s for s in syms}
    _, name, value, sec, storage, aux = by[idx]
    if storage != 3 or sec <= 0 or value:
        return data, 0
    heads = section_headers(data)
    if not heads[sec][5] & COMDAT:
        return data, 0
    if references_into(data, sec, syms):
        return data, 0
    _, parent = comdat_info(data, syms)
    drop = [sec] + [c for c, p in parent.items() if p == sec]
    section_sym = {}
    for i, nm, v, s, st, ax in syms:
        if s in drop and st == 3 and ax and not v:
            section_sym.setdefault(s, i)
        elif s in drop and st == 2 and i != idx:
            return data, 0          # another public lives in the section (or a child): keep it
    out = bytearray(data)
    symoff = struct.unpack_from('<I', data, 8)[0]
    for s in drop:
        at = heads[s][0]
        out[at:at + 8] = b'.p9drop\0'
        struct.pack_into('<IIIIHHI', out, at + 16, 0, 0, 0, 0, 0, 0, 0x40100840)
        if s in section_sym:      # as providers.rewrite: the section symbol takes the header's name, its aux record is cleared
            at2 = symoff + 18 * section_sym[s]
            out[at2:at2 + 8] = b'.p9drop\0'
            out[at2 + 18:at2 + 36] = bytes(18)
    for i, nm, v, s, st, ax in syms:
        if s not in drop or i == section_sym.get(s):
            continue
        at2 = symoff + 18 * i
        if i == idx:              # the localised key -> an undefined external of its name (resolves to the public copy)
            struct.pack_into('<Ih', out, at2 + 8, 0, 0)
            out[at2 + 16] = 2
        else:                     # a static label inside a dropped section (nothing references it): absolute 0
            struct.pack_into('<Ih', out, at2 + 8, 0, -1)
    return bytes(out), len(drop)


def captured_refs(data, indices):
    """{symbol index: [file offsets of the relocation symbol-index fields]} for relocations that use exactly that index from a
    section that is not an associative child of the symbol's own section (finallink.captured_refs without owner names)."""
    syms = read_symbols(data)
    by = {s[0]: s for s in syms}
    _, parent = comdat_info(data, syms)
    out = collections.defaultdict(list)
    for src, (at, size, raw, relptr, nrel, flags) in section_headers(data).items():
        for i in range(nrel):
            idx = struct.unpack_from('<I', data, relptr + 10 * i + 4)[0]
            if idx in indices and parent.get(src) != by[idx][3]:
                out[idx].append(relptr + 10 * i + 4)
    return out


def add_undefined(data, name):
    """Append one undefined external `name` (no aux) after the symbol table; returns (data, new index).  Refuses objects with
    section data or relocations after the symbol table."""
    nsec = struct.unpack_from('<H', data, 2)[0]
    symoff, count = struct.unpack_from('<II', data, 8)
    strings = symoff + 18 * count
    for i in range(nsec):
        at = 20 + 40 * i
        size, raw, relptr = struct.unpack_from('<III', data, at + 16)
        nrel = struct.unpack_from('<H', data, at + 32)[0]
        if (raw and raw + size > symoff) or (nrel and relptr + 10 * nrel > symoff):
            raise ValueError('object has data after the symbol table')
    strsize = struct.unpack_from('<I', data, strings)[0]
    table = bytearray(data[strings:strings + strsize])
    enc = name.encode('latin1')
    if len(enc) <= 8:
        field = enc.ljust(8, b'\0')
    else:
        field = struct.pack('<II', 0, len(table))
        table.extend(enc + b'\0')
        struct.pack_into('<I', table, 0, len(table))
    rec = field + struct.pack('<IhHBB', 0, 0, 0x20, 2, 0)
    out = bytearray(data[:strings]) + rec + table + data[strings + strsize:]
    struct.pack_into('<I', out, 12, count + 1)
    return bytes(out), count


def retire_names(data, names, rewrite):
    """Retire every public code COMDAT key in `names` from one object.  rewrite = exelink_v2 providers.rewrite.
    Returns (data, [row])."""
    keys = code_keys(data)
    edits = {}
    for nm in sorted(names):
        if nm in keys:
            edits[keys[nm][0]] = ('retire', dict(name=nm))
    if not edits:
        return data, []
    caps = captured_refs(data, set(edits))
    new = bytes(rewrite(data, edits))
    rows = []
    for i, (action, row) in sorted(edits.items()):
        r = dict(name=row['name'], action=row.get('action'), captured_refs=len(caps.get(i, [])), redirected=0, dropped_sections=0)
        if row.get('action') == 'localize definition in private object':
            if caps.get(i):
                new, nidx = add_undefined(new, row['name'])
                b = bytearray(new)
                for pos in caps[i]:
                    struct.pack_into('<I', b, pos, nidx)
                new = bytes(b)
                r['redirected'] = len(caps[i])
            new, nd = drop_dead_local(new, i)
            r['dropped_sections'] = nd
        rows.append(r)
    return new, rows
