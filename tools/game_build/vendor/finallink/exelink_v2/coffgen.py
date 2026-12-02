# Adapted from gibbo101/ra2-decomp tools/exelink/coffgen.py, commit 308c005.
# MIT License, Copyright (c) 2026 ra2-decomp contributors.
import struct

I386 = 0x14C
SCN_CNT_CODE = 0x00000020
SCN_LNK_COMDAT = 0x00001000
SCN_MEM_EXECUTE = 0x20000000
SCN_MEM_READ = 0x40000000
SCN_CNT_INITIALIZED_DATA = 0x00000040
SCN_MEM_WRITE = 0x80000000
SCN_LNK_NRELOC_OVFL = 0x01000000
REL_DIR32 = 6
REL_REL32 = 0x14
ALIGN = {1: 0x00100000, 2: 0x00200000, 4: 0x00300000, 8: 0x00400000, 16: 0x00500000}
CLASS_EXTERNAL = 2
CLASS_STATIC = 3
CLASS_WEAK_EXTERNAL = 105
WEAK_EXTERN_SEARCH_ALIAS = 3
DT_FUNCTION = 0x20
COMDAT_ANY = 2


class ObjectWriter:
    """Collects code COMDATs, COMMON data symbols and an optional anchor table,
    then writes one object."""

    def __init__(self):
        self.sections = []   # (name, characteristics, data, [external names], comdat)
        self.commons = []    # (name, size)
        self.anchor = []     # names the anchor table points at
        self.aliases = []    # (name, target) weak externals
        self.absolutes = []  # (name, va) absolute symbols (pinned retail addresses)

    def add_code_comdat(self, names, size, align=16, fill=0xCC, section=".text"):
        """One .text COMDAT of `size` fill bytes (`fill`: a byte value, or a bytes object of
        exactly `size` bytes for retail-content stubs); names[0] is the COMDAT key,
        the rest are extra external labels at offset 0 of the same section."""
        if not names or size <= 0:
            raise ValueError("a code stub needs at least one name and a positive size")
        flags = SCN_CNT_CODE | SCN_LNK_COMDAT | SCN_MEM_EXECUTE | SCN_MEM_READ | ALIGN[align]
        content = bytes(fill) if isinstance(fill, (bytes, bytearray)) else bytes([fill]) * size
        if len(content) != size:
            raise ValueError("code stub fill must be exactly `size` bytes")
        self.sections.append((section, flags, content, list(names), True))

    def add_common(self, name, size):
        self.commons.append((name, max(1, size)))

    def add_absolute(self, name, va):
        """An absolute external: references resolve to the fixed address `va`."""
        self.absolutes.append((name, va))

    def add_alias(self, name, target):
        """Weak external: `name` resolves to `target` (defined anywhere in the
        link) unless something else defines `name`."""
        self.aliases.append((name, target))

    def set_anchor(self, names):
        """A .data$zz table of DIR32 pointers to these names, so that /OPT:REF
        keeps every ordered function even when nothing else calls it."""
        self.anchor = list(names)

    def build(self):
        strtab = bytearray(b"\0\0\0\0")
        strings = {}

        def name_field(name):
            raw = name.encode("latin-1")
            if len(raw) <= 8:
                return raw.ljust(8, b"\0")
            if raw not in strings:
                strings[raw] = len(strtab)
                strtab.extend(raw + b"\0")
            return struct.pack("<II", 0, strings[raw])

        sections = list(self.sections)
        if self.anchor:
            sections.append((".data$zz", SCN_CNT_INITIALIZED_DATA | SCN_MEM_READ | SCN_MEM_WRITE | ALIGN[4],
                             bytes(4 * len(self.anchor)), [], False))
        nsec = len(sections)
        if nsec > 0x7FFF:
            raise ValueError("too many sections for one COFF object")
        symbols = bytearray()
        index = {}
        count = 0
        for i, (name, flags, data, externals, comdat) in enumerate(sections, 1):
            symbols += name_field(name) + struct.pack("<IhHBB", 0, i, 0, CLASS_STATIC, 1)
            symbols += struct.pack("<IHHIHB3x", len(data), len(self.anchor) if name == ".data$zz" else 0,
                                   0, 0, 0, COMDAT_ANY if comdat else 0)
            count += 2
            for ext in externals:
                index[ext] = count
                symbols += name_field(ext) + struct.pack("<IhHBB", 0, i, DT_FUNCTION, CLASS_EXTERNAL, 0)
                count += 1
        for name, size in self.commons:
            index[name] = count
            symbols += name_field(name) + struct.pack("<IhHBB", size, 0, 0, CLASS_EXTERNAL, 0)
            count += 1
        for name, va in self.absolutes:
            index[name] = count
            symbols += name_field(name) + struct.pack("<IhHBB", va, -1, 0, CLASS_EXTERNAL, 0)
            count += 1
        def undefined(name):
            nonlocal count, symbols
            if name not in index:   # defined elsewhere: an undefined external here
                index[name] = count
                symbols += name_field(name) + struct.pack("<IhHBB", 0, 0, DT_FUNCTION, CLASS_EXTERNAL, 0)
                count += 1
            return index[name]

        for name, target in self.aliases:
            tag = undefined(target)
            symbols += name_field(name) + struct.pack("<IhHBB", 0, 0, DT_FUNCTION, CLASS_WEAK_EXTERNAL, 1)
            symbols += struct.pack("<II10x", tag, WEAK_EXTERN_SEARCH_ALIAS)
            count += 2
        relocs = bytearray()
        for k, name in enumerate(self.anchor):
            relocs += struct.pack("<IIH", 4 * k, undefined(name), REL_DIR32)
        struct.pack_into("<I", strtab, 0, len(strtab))
        offset = 20 + 40 * nsec
        headers, body = bytearray(), bytearray()
        for name, flags, data, _, _ in sections:
            nrel = len(self.anchor) if name == ".data$zz" else 0
            if nrel > 0xFFFF:
                flags |= SCN_LNK_NRELOC_OVFL
            rel_ptr = offset + len(data) if nrel else 0
            headers += name.encode("latin-1").ljust(8, b"\0")
            headers += struct.pack("<IIIIIIHHI", 0, 0, len(data), offset if data else 0, rel_ptr, 0,
                                   min(nrel, 0xFFFF), 0, flags)
            body += data
            offset += len(data)
            if nrel:
                if nrel > 0xFFFF:   # first relocation carries the real count
                    body += struct.pack("<IIH", nrel + 1, 0, 0)
                    offset += 10
                body += relocs
                offset += len(relocs)
        out = bytearray(struct.pack("<HHIIIHH", I386, nsec, 0, offset, count, 0, 0))
        out += headers + body + symbols + strtab
        return bytes(out)


def read_symbols(data):
    """[(index, name, value, section, storage_class, naux)] of a COFF object."""
    nsec, symptr, nsyms = struct.unpack_from("<H", data, 2)[0], *struct.unpack_from("<II", data, 8)
    strtab = symptr + nsyms * 18
    out, i = [], 0
    while i < nsyms:
        off = symptr + 18 * i
        if data[off:off + 4] == b"\0\0\0\0":
            so = struct.unpack_from("<I", data, off + 4)[0]
            name = data[strtab + so:data.index(b"\0", strtab + so)].decode("latin-1")
        else:
            name = data[off:off + 8].rstrip(b"\0").decode("latin-1")
        value, section, _, scl, naux = struct.unpack_from("<IhHBB", data, off + 8)
        out.append((i, name, value, section, scl, naux))
        i += 1 + naux
    return out


