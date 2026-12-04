"""Place LINK alignment between consecutive named VC6 and audio COFF contributions."""

from coffmatch import Obj


# Every label below is at offset zero in an independently placed COFF section.
# Store section identities and layout RVAs. Derive sizes and alignment at build time.
FLOAT_INIT = ('libcmt:fpinit.obj', '__fltused', 0x416f30)
POWER = ('libcmt:pow.obj', '__half', 0x416f50)
EXCEPTION_TYPE = ('libcmt:rtti.obj', '??_R0?AVexception@@@8', 0x416f60)
LOCALE_CACHE = ('libcmt:setlocal.obj', '__clocalestr', 0x417340)
LOCALE_CATEGORIES = ('libcmt:setlocal.obj', '___lc_category', 0x417450)
CURRENT_TIME = ('libcmt:strftime.obj', '___lc_time_curr', 0x418690)
C_TIME = ('libcmt:strftime.obj', '___lc_time_c', 0x418698)
C_DECIMAL = ('libcmt:lconv.obj', '___lconv_static_decimal', 0x418748)
AUDIO_DEVICES = ('src/m85/src/auddev.cpp', '_audioDataStruct', 0x418de8)
AUDIO_BUCKETS = ('src/m85/src/audevent.cpp', '_eClassBucket', 0x418e98)


FLOOR = ('libcmt:floor.obj', '_newcw', 0x417260)
CRT_STARTUP = ('libcmt:wincrt0.obj', '__aexit_rtn', 0x417270)
LANGUAGES = ('libcmt:getqloc.obj', '___rg_language', 0x4181d0)
FLOAT_LAYOUT = ('libcmt:intrncvt.obj', '_DoubleFormat', 0x4183e0)
CONSOLE_KEYS = ('libcmt:getch.obj', '_EnhancedKeys', 0x418a98)
CONSOLE_HANDLES = ('libcmt:initcon.obj', '__coninpfh', 0x418de0)

# In archive extraction order these MASM members sit between the two nonempty
# data contributions. LINK honors the alignment on their zero-sized .data.
EMPTY_MEMBERS = {
    (FLOOR, CRT_STARTUP): ('libcmt:strnicmp.obj', 'libcmt:strcspn.obj'),
    (LANGUAGES, FLOAT_LAYOUT): ('libcmt:memset.obj', 'libcmt:ullrem.obj'),
    (CONSOLE_KEYS, CONSOLE_HANDLES): ('libcmt:strrev.obj',),
}
# Boundaries between complete CRT read-only COFF contributions. The right
# member supplies its input-section alignment and the left its complete size.
READONLY_PAIRS = [
    (('libcmt:rtti.obj', '??_C@_0CB@FCJM@Access?5violation?5?9?5no?5RTTI?5data?$CB@', 0x39c5d0),
     ('libcmt:rtti.obj', '$T17004', 0x39c5f8)),
    (('libcmt:rtti.obj', '??_C@_0CE@DOMJ@Attempted?5a?5typeid?5of?5NULL?5point@', 0x39c640),
     ('libcmt:rtti.obj', '$T17052', 0x39c668)),
    (('libcmt:output.obj', '___lookuptable', 0x39c6f4),
     ('libcmt:output.obj', '??_C@_1O@POHA@?$AA?$CI?$AAn?$AAu?$AAl?$AAl?$AA?$CJ?$AA?$AA@', 0x39c750)),
    (('libcmt:cvt.obj', '??_C@_05OFLO@e?$CL000?$AA@', 0x39c7a0),
     ('libcmt:common.obj', 'One', 0x39c7b0)),
    (('libcmt:w_str.obj', '??_C@_13A@?$AA?$AA?$AA?$AA@', 0x39c7f8),
     ('libcmt:a_map.obj', '$T17201', 0x39c800)),
    (('libcmt:getqloc.obj', '??_C@_03EKFG@ACP?$AA@', 0x39d258),
     ('libcmt:a_str.obj', '$T17182', 0x39d260)),
    (('libcmt:x10fout.obj', '??_C@_06LKFM@1?$CDSNAN?$AA@', 0x39d47c),
     ('libcmt:hooks.obj', '$T16755', 0x39d488)),
    (('libcmt:w_loc.obj', '$T17148', 0x39d4b8),
     ('libcmt:a_loc.obj', '$T17152', 0x39d4c8)),
    (('libcmt:rtti.obj', '__CT??_R0?AVexception@@@8??0exception@@QAE@ABV0@@Z12', 0x3b1b30),
     ('libcmt:rtti.obj', '__CT??_R0?AVbad_typeid@@@8??0bad_typeid@@QAE@ABV0@@Z12', 0x3b1b50)),
    (('libcmt:rtti.obj', '__CT??_R0?AVbad_typeid@@@8??0bad_typeid@@QAE@ABV0@@Z12', 0x3b1b50),
     ('libcmt:rtti.obj', '__CT??_R0?AV__non_rtti_object@@@8??0__non_rtti_object@@QAE@ABV0@@Z12', 0x3b1b70)),
    (('libcmt:rtti.obj', '__CT??_R0?AV__non_rtti_object@@@8??0__non_rtti_object@@QAE@ABV0@@Z12', 0x3b1b70),
     ('libcmt:rtti.obj', '__CTA3?AV__non_rtti_object@@', 0x3b1b90)),
    (('libcmt:rtti.obj', '__CTA2?AVbad_typeid@@', 0x3b1bb0),
     ('libcmt:rtti.obj', '__TI2?AVbad_typeid@@', 0x3b1bc0)),
    (('libcmt:rtti.obj', '__CT??_R0?AVbad_cast@@@8??0bad_cast@@QAE@ABV0@@Z12', 0x3b1bd0),
     ('libcmt:rtti.obj', '__CTA2?AVbad_cast@@', 0x3b1bf0)),
    (('libcmt:rtti.obj', '__CTA2?AVbad_cast@@', 0x3b1bf0),
     ('libcmt:rtti.obj', '__TI2?AVbad_cast@@', 0x3b1c00)),
    (('comsupp:comraise.obj', '__CT??_R0?AV_com_error@@@8??0_com_error@@QAE@ABV0@@Z16', 0x3b1c10),
     ('comsupp:comraise.obj', '__CTA1?AV_com_error@@', 0x3b1c30)),
]
ALIGNMENT_MEMBERS = sorted({m for names in EMPTY_MEMBERS.values() for m in names} |
                           {p for pair in READONLY_PAIRS for p, _, _ in pair})


def coff_alignment(section):
    code = section['chars'] >> 20 & 15
    if not 1 <= code <= 14:
        raise ValueError(f"missing COFF alignment for {section['name']}")
    return 1 << (code - 1)


def apply(paths, libraries, emit):
    pairs = [(FLOAT_INIT, POWER), (POWER, EXCEPTION_TYPE),
             (LOCALE_CACHE, LOCALE_CATEGORIES), (CURRENT_TIME, C_TIME),
             (C_TIME, C_DECIMAL), (AUDIO_DEVICES, AUDIO_BUCKETS), *EMPTY_MEMBERS, *READONLY_PAIRS]
    sections = {}
    for provider, name, _ in {item for pair in pairs for item in pair}:
        data = libraries[provider] if ':' in provider else paths[provider].read_bytes()
        obj = Obj(data)
        matches = [s for s in obj.by_index.values() if s['name'] == name and
                   s['section'] > 0 and s['value'] == 0 and s['storage'] in (2, 3)]
        if len(matches) != 1:
            raise ValueError(f'expected one COFF contribution starting with {provider} {name}')
        sections[provider, name] = obj.sections[matches[0]['section'] - 1]
    for left, right in pairs:
        end = left[2] + sections[left[:2]]['size']
        alignment = coff_alignment(sections[right[:2]])
        for member in EMPTY_MEMBERS.get((left, right), ()):
            data_sections = [s for s in Obj(libraries[member]).sections if s['name'] == '.data']
            if len(data_sections) != 1 or data_sections[0]['size'] != 0:
                raise ValueError(f'expected an empty .data contribution from {member}')
            alignment = max(alignment, coff_alignment(data_sections[0]))
        if end > right[2] or (end + alignment - 1) & -alignment != right[2]:
            raise ValueError(f'COFF contributions no longer adjacent at {right[1]}')
        if end < right[2]:
            category = 'rdata.linker_padding' if (left, right) in READONLY_PAIRS else 'data.linker_padding'
            emit(end, bytes(right[2] - end), category)

