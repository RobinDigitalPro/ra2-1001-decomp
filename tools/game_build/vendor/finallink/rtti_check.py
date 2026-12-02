"""rtti_check.py - RTTI ??_R3 (class hierarchy descriptor) attribute check of a linked image against GAME.EXE.

Agent tools2, 2026-12-01 (port3 proposal 5; end phase, AGENTS rule 22: RTTI descriptors are non-game data).

Why: the ??_R3 attribute bit 0x4 (and others) varies with the compile path / header text of the TU that emitted the kept copy
(port3 REMATCH_ADD), so a source fix is not possible.  The CHD is pick-any data; what the game executes is unchanged, but
dynamic_cast / typeid read these attributes, so the final image should carry retail's values.

Method (read-only):
  * retail: every Complete Object Locator in GAME.EXE (.rdata/.data dwords: signature 0, pTypeDescriptor -> a TypeDescriptor
    whose name starts with '.?A', pClassHierarchyDescriptor -> a CHD with signature 0 and a plausible base count) gives
    {type name: (CHD va, attributes, numBaseClasses, base type names)}.
  * image: every `??_R3...@@8` public of the link map; CHD -> base class array -> BCD[0] -> TypeDescriptor gives the type
    name; attributes, numBaseClasses and the base type names are read from the image.
  * rows: same / attr_differs (patchable: same base count and base names) / bases_differ (reported, never patched) /
    no_retail (the type has no retail CHD).
Patch (finallink.py link --r3fix): writes retail's attribute dword at each attr_differs CHD in the linked game.exe and records
every patch (va, old, new, type) in plan.json 'r3fix'.  Only the 4-byte attribute field of a ??_R3 is changed; never code.

Usage: python -I rtti_check.py <finallink build dir>     (needs game.exe + game.map; writes <build>/rtti_r3.json; never runs
       the image and never deletes it - imgcheck.py does that)
Test: python -I rtti_check.py --selftest <build dir>   (retail against itself: every retail CHD must read back as 'same').
"""
import collections, json, struct, sys
from pathlib import Path

sys.dont_write_bytecode = True
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import finallink as F   # noqa: E402


class PE:
    def __init__(self, data):
        self.data = data
        head, self.secs = F.pe_sections(data)
        self.base = head['base']

    def off(self, va, n=4):
        rva = va - self.base
        for s in self.secs:
            if s['rva'] <= rva < s['rva'] + s['rsize'] and rva + n <= s['rva'] + s['rsize']:
                return s['raw'] + rva - s['rva']
        return None

    def dword(self, va):
        o = self.off(va)
        return None if o is None else struct.unpack_from('<I', self.data, o)[0]

    def cstr(self, va, limit=512):
        o = self.off(va, 1)
        if o is None:
            return None
        e = self.data.find(b'\0', o, o + limit)
        return self.data[o:e].decode('latin1') if e >= 0 else None

    def td_name(self, td):
        n = self.cstr(td + 8) if td else None
        return n if n and n.startswith('.?A') else None

    def chd(self, va):
        """(attributes, numBaseClasses, [base type names]) of a CHD, or None."""
        if va is None or self.dword(va) != 0:
            return None
        attr, nb, bca = self.dword(va + 4), self.dword(va + 8), self.dword(va + 12)
        if attr is None or nb is None or not 0 < nb < 256 or bca is None:
            return None
        names = []
        for i in range(nb):
            bcd = self.dword(bca + 4 * i)
            names.append(self.td_name(self.dword(bcd)) if bcd else None)
        if not names or names[0] is None:
            return None
        return attr, nb, names


def retail_chds(pe):
    """{type name: dict(va, attributes, bases, names)} from the Complete Object Locators of one image."""
    out = {}
    for s in pe.secs:
        if s['name'] not in ('.rdata', '.data'):
            continue
        raw, size = s['raw'], s['rsize']
        for o in range(raw, raw + size - 20, 4):
            sig, offset, cdoff, td, chd = struct.unpack_from('<IIIII', pe.data, o)
            if sig or not td or not chd or offset > 0x10000:
                continue
            name = pe.td_name(td)
            if not name:
                continue
            got = pe.chd(chd)
            if not got or got[2][0] != name:
                continue
            out.setdefault(name, dict(va=chd, attributes=got[0], bases=got[1], names=got[2]))
    return out


def image_chds(pe, pubs):
    """[(symbol, va, type name, attributes, bases, names)] for the ??_R3 publics of a link map (map_publics)."""
    rows = []
    for sym, L in pubs.items():
        if not sym.startswith('??_R3'):
            continue
        for rva, prov, static in L:
            va = rva + F.BASE
            got = pe.chd(va)
            rows.append((sym, va, prov, got))
    return rows


def check(img_data, pubs, orig_data=None):
    orig = PE(orig_data or F.original())
    img = PE(img_data)
    ret = retail_chds(orig)
    rows, st = [], collections.Counter()
    for sym, va, prov, got in sorted(image_chds(img, pubs)):
        if not got:
            st['unreadable'] += 1
            rows.append(dict(symbol=sym, va=hex(va), provider=prov, status='unreadable'))
            continue
        attr, nb, names = got
        r = ret.get(names[0])
        row = dict(symbol=sym, type=names[0], va=hex(va), provider=prov, attributes=hex(attr), bases=nb)
        if not r:
            row['status'] = 'no_retail'
        else:
            row.update(retail_va=hex(r['va']), retail_attributes=hex(r['attributes']), retail_bases=r['bases'])
            if r['bases'] != nb or r['names'] != names:
                row['status'] = 'bases_differ'
                row['retail_names'], row['names'] = r['names'], names
            elif r['attributes'] != attr:
                row['status'] = 'attr_differs'
            else:
                row['status'] = 'same'
        st[row['status']] += 1
        rows.append(row)
    return dict(retail_chds=len(ret), image_chds=len(rows), status=dict(st), rows=rows)


def patch(build, res):
    """Write retail's attribute dword at every attr_differs CHD of <build>/game.exe; return the patch list."""
    path = Path(build) / 'game.exe'
    data = bytearray(path.read_bytes())
    pe = PE(bytes(data))
    done = []
    for r in res['rows']:
        if r['status'] != 'attr_differs':
            continue
        va = int(r['va'], 16) + 4
        o = pe.off(va)
        old = struct.unpack_from('<I', data, o)[0]
        new = int(r['retail_attributes'], 16)
        struct.pack_into('<I', data, o, new)
        done.append(dict(type=r['type'], symbol=r['symbol'], va=hex(va), old=hex(old), new=hex(new),
                         label='level-2 1.001 link step (tools2): RTTI ??_R3 attribute dword = retail (non-game data)'))
    path.write_bytes(bytes(data))
    return done


def main():
    if sys.argv[1] == '--selftest':
        orig = F.original()
        pe = PE(orig)
        ret = retail_chds(pe)
        bad = [n for n, r in ret.items() if pe.chd(r['va'])[0] != r['attributes']]
        print(json.dumps(dict(retail_chds=len(ret), readback_mismatch=len(bad),
                              attributes=dict(collections.Counter(hex(r['attributes']) for r in ret.values())))))
        return
    build = Path(sys.argv[1])
    pubs = F.map_publics(build / 'game.map')
    res = check((build / 'game.exe').read_bytes(), pubs)
    F.wj(build / 'rtti_r3.json', res)
    print(json.dumps(dict((k, v) for k, v in res.items() if k != 'rows')))


if __name__ == '__main__':
    main()
