"""UASM per-PROC section splitting for VC6 LINK.

The splitter is adapted from the supplied project level2_check.py. The final
pass gives each code contribution a VC6-orderable COMDAT. Upstream exelink
reference: gibbo101/ra2-decomp tools/exelink, commit 308c005 (MIT, derived
from r-melvin/gagarin). No upstream module is loaded.
"""
import hashlib
import struct

def _split_like_checker(data):
    """.asm TUs only: rewrite an assembler COFF object so that every PROC (function symbol) starts its own section,
    as CL /Gy does for C++, because match_function compares whole sections.  The code bytes are unchanged and
    relocations move with their PROC.  A relocation against the split code section's own section symbol is
    retargeted to the PROC that starts at its target, or else to a '$LA<n>' label (storage class 6) at the target
    inside the PROC that contains it (verified like a jump-table label only within the same PROC).  File-local
    (static) non-PROC labels in a split code section likewise become labels (storage class 6) of their PROC."""
    machine, nsec, ts, symptr, nsym, optsz, fchars = struct.unpack_from('<HHIIIHH', data, 0)
    strtab = data[symptr + 18 * nsym:]
    secs = []
    for i in range(nsec):
        o = 20 + optsz + 40 * i
        size, ptr, relptr, _, nrel, _, chars = struct.unpack_from('<IIIIHHI', data, o + 16)
        hdr = bytearray(data[o:o + 40])
        if hdr[0] == ord('/'):   # long name '/<offset>': UASM leaves stale bytes after the NUL; clear them
            hdr[0:8] = hdr[0:hdr.index(0, 0, 8) if 0 in hdr[0:8] else 8].ljust(8, b'\0')
        secs.append(dict(hdr=hdr, size=size, raw=bytearray(data[ptr:ptr + size]) if ptr else None,
                         rels=[list(struct.unpack_from('<IIH', data, relptr + 10 * k)) for k in range(nrel)], chars=chars))
    syms = []   # [record, [aux records], original index]
    i = 0
    while i < nsym:
        o = symptr + 18 * i
        syms.append([bytearray(data[o:o + 18]), [bytearray(data[o + 18 * (k + 1):o + 18 * (k + 2)]) for k in range(data[o + 17])], i])
        i += 1 + data[o + 17]

    def fields(rec):
        return struct.unpack_from('<IhHBB', rec, 8)   # value, section, type, storage class, aux count

    bounds = {}   # code section -> PROC start offsets
    for rec, aux, _ in syms:
        value, sec, typ, cls, _ = fields(rec)
        if sec > 0 and cls in (2, 3) and (typ >> 4) == 2 and secs[sec - 1]['chars'] & 0x20:
            bounds.setdefault(sec, {0}).add(value)
    newsecs, chunks = [], {}   # old section -> [(start, end, new section number)]
    for k, s in enumerate(secs, 1):
        if k not in bounds:
            newsecs.append(s); chunks[k] = [(0, s['size'], len(newsecs))]; continue
        b = sorted(bounds[k]) + [s['size']]
        chunks[k] = []
        for a, e in zip(b, b[1:]):
            if e > a:
                newsecs.append(dict(hdr=bytearray(s['hdr']), size=e - a, raw=bytearray(s['raw'][a:e]), chars=s['chars'],
                                    rels=[[r[0] - a, r[1], r[2]] for r in s['rels'] if a <= r[0] < e]))
                chunks[k].append((a, e, len(newsecs)))

    def locate(sec, value):
        for a, e, n in chunks[sec]:
            if a <= value < e:
                return n, value - a
        a, e, n = chunks[sec][-1]
        return n, value - a

    secsym = {}   # split old section -> original index of its section symbol
    for rec, aux, oi in syms:
        value, sec, typ, cls, _ = fields(rec)
        if sec > 0:
            if cls == 3 and value == 0 and not (typ >> 4) and sec in bounds and aux and sec not in secsym:
                secsym[sec] = oi; n = chunks[sec][0][2]
            else:
                n, value = locate(sec, value)
                if cls == 3 and not aux and (typ >> 4) != 2 and sec in bounds:
                    rec[16] = 6   # a file-local code label (e.g. a table after its PROC) becomes a label of its PROC
            struct.pack_into('<Ih', rec, 8, value, n)
    total = sum(1 + len(s[1]) for s in syms)
    extra = []
    for sec in bounds:
        for a, e, n in chunks[sec][1:]:
            rec = bytearray(next(s[0] for s in syms if s[2] == secsym[sec])) if sec in secsym else bytearray(b'.text\0\0\0' + bytes(10))
            struct.pack_into('<IhHBB', rec, 8, 0, n, 0, 3, 1)
            extra.append([rec, [bytearray(18)]])
    t = total + 2 * len(extra)
    funcs_at = {}
    for rec, aux, oi in syms:
        value, sec, typ, cls, _ = fields(rec)
        if sec > 0 and (typ >> 4) == 2 and value == 0:
            funcs_at.setdefault(sec, oi)
    labels = []
    for c in newsecs:
        for r in c['rels']:
            old = next((s for s, oi in secsym.items() if oi == r[1]), None)
            if old is None:
                continue
            if r[2] not in (0x06, 0x07, 0x14):
                raise ValueError(f'unsupported section-relative relocation type 0x{r[2]:x}')
            # In PE/COFF the addend names the target offset. LINK applies
            # the -4 PC bias separately for REL32. Keeping a -4 addend here
            # can select the wrong PROC when /ORDER moves adjacent functions.
            target = struct.unpack_from('<i', c['raw'], r[0])[0]
            if not 0 <= target <= secs[old - 1]['size']:
                raise ValueError(f'relocation target {target} outside section {old}')
            m, off = locate(old, target)
            if off == 0 and m in funcs_at:
                r[1] = funcs_at[m]
            else:
                lab = bytearray(18); lab[0:8] = ('$LA%x' % len(labels)).encode().ljust(8, b'\0')
                struct.pack_into('<IhHBB', lab, 8, off, m, 0, 6, 0)
                r[1] = t; t += 1; labels.append([lab, []])
            struct.pack_into('<i', c['raw'], r[0], 0)
    allsyms = [(s[0], s[1]) for s in syms] + [tuple(x) for x in extra] + [tuple(x) for x in labels]
    for rec, aux in allsyms:
        value, sec, typ, cls, na = fields(rec)
        if cls == 3 and value == 0 and aux and sec > 0 and not (typ >> 4):
            struct.pack_into('<IHH', aux[0], 0, newsecs[sec - 1]['size'], len(newsecs[sec - 1]['rels']), 0)
    head = bytearray(struct.pack('<HHIIIHH', machine, len(newsecs), ts, 0, 0, 0, fchars))
    pos = 20 + 40 * len(newsecs)
    body = bytearray()
    for c in newsecs:
        rawptr = pos + len(body) if c['raw'] is not None and c['size'] else 0
        if c['raw'] is not None:
            body += c['raw']
        relptr = pos + len(body) if c['rels'] else 0
        for r in c['rels']:
            body += struct.pack('<IIH', r[0], r[1], r[2])
        struct.pack_into('<IIIIHH', c['hdr'], 16, c['size'], rawptr, relptr, 0, len(c['rels']), 0)
        head += c['hdr']
    out = head + body
    symoff = len(out)
    for rec, aux in allsyms:
        out += rec + b''.join(aux)
    struct.pack_into('<II', out, 8, symoff, sum(1 + len(a) for _, a in allsyms))
    return bytes(out + strtab)

def split_asm_procs(data, tu=""):
    """Key every nonempty split code contribution; remap all COFF symbol indices."""
    data = _split_like_checker(data)
    result = bytearray(data)
    _, nsec, _, symptr, nsym, _, _ = struct.unpack_from("<HHIIIHH", data)
    strings = bytearray(data[symptr + 18 * nsym:])
    unit_key = hashlib.sha256(tu.encode() if tu else data).hexdigest()[:16]
    records = {}
    section_symbols = {}
    functions = {}
    i = 0
    while i < nsym:
        p = symptr + 18 * i
        value, sec, typ, storage, naux = struct.unpack_from("<IhHBB", data, p + 8)
        records[i] = bytearray(data[p:p + 18 * (1 + naux)])
        if sec > 0 and value == 0:
            if typ == 0 and storage == 3 and naux:
                section_symbols[sec] = i
            elif typ >> 4 == 2 and storage == 2:
                functions.setdefault(sec, i)
        i += 1 + naux

    ordered = []
    consumed = set()
    for sec in range(1, nsec + 1):
        p = 20 + 40 * (sec - 1)
        size = struct.unpack_from("<I", data, p + 16)[0]
        flags = struct.unpack_from("<I", data, p + 36)[0]
        if not size or not flags & 0x20:
            continue
        # UASM's alignment describes a complete segment, not each PROC.
        # The original segment's explicit padding stays in the split bytes;
        # the ordered gap contributions describe padding between segments.
        flags = (flags & ~0x00f00000) | 0x00100000
        struct.pack_into("<I", result, p + 36, flags | 0x1000)
        # MS LINK orders contributions belonging to its merged .text section.
        result[p:p + 8] = b".text\0\0\0"
        idx = section_symbols.get(sec)
        if idx is None:
            section = bytearray(36)
            struct.pack_into("<IhHBB", section, 8, 0, sec, 0, 3, 1)
            nrel = struct.unpack_from("<H", data, p + 32)[0]
            struct.pack_into("<IHH", section, 18, size, nrel, 0)
        else:
            section = records[idx]
            consumed.add(idx)
        section[:8] = result[p:p + 8]
        # NODUPLICATES. Ordinary PROC definitions retain their linkage.
        struct.pack_into("<IhB", section, 18 + 8, 0, 0, 1)
        ordered.append((idx, section))
        key = functions.get(sec)
        if key is not None:
            ordered.append((key, records[key]))
            consumed.add(key)
        else:
            # TU-local PROC or a prefix before the first PROC. Preserve its
            # local symbol and add a distinct external key for /ORDER.
            record = bytearray(18)
            name = f"_p9_asm_{unit_key}_{sec}".encode("ascii") + b"\0"
            struct.pack_into("<II", record, 0, 0, len(strings))
            strings.extend(name)
            struct.pack_into("<IhHBB", record, 8, 0, sec, 0x20, 2, 0)
            ordered.append((None, record))

    ordered.extend((idx, rec) for idx, rec in records.items() if idx not in consumed)
    remap = {}
    next_index = 0
    for idx, rec in ordered:
        if idx is not None:
            remap[idx] = next_index
        next_index += len(rec) // 18

    for sec in range(nsec):
        p = 20 + 40 * sec
        relptr = struct.unpack_from("<I", result, p + 24)[0]
        nrel = struct.unpack_from("<H", result, p + 32)[0]
        for k in range(nrel):
            ptr = relptr + 10 * k + 4
            old = struct.unpack_from("<I", result, ptr)[0]
            struct.pack_into("<I", result, ptr, remap[old])

    for _, rec in ordered:
        _, _, typ, storage, naux = struct.unpack_from("<IhHBB", rec, 8)
        fields = []
        if storage == 103:  # .file links to the next .file symbol
            fields.append(8)
        if naux and storage == 105:  # weak external's alternate symbol
            old = struct.unpack_from("<I", rec, 18)[0]
            struct.pack_into("<I", rec, 18, remap[old])
        elif naux and typ >> 4 == 2 and storage in (2, 3):
            fields.extend((18, 30))  # tag index and next function index
        elif naux and storage == 101:  # .bf / .ef record
            fields.append(30)
        for ptr in fields:
            old = struct.unpack_from("<I", rec, ptr)[0]
            if old:
                struct.pack_into("<I", rec, ptr, remap[old])
    struct.pack_into("<I", result, 12, next_index)
    struct.pack_into("<I", strings, 0, len(strings))
    return result[:symptr] + b"".join(rec for _, rec in ordered) + strings



