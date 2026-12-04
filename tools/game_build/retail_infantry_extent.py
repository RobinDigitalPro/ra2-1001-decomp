"""Preserve the bootstrap LINK section extent when composing the full RA2 action array."""
import struct
from coffmatch import Obj


def native_infantry_extent(raw):
    """Edit a private LINK input copy. The compiled object stays complete for retail_data."""
    obj = Obj(raw)
    table_name = '?MasterDoControls@InfantryClass@@0QBUDoStruct@@B'
    table, = [s for s in obj.by_index.values() if s['name'] == table_name and s['section'] > 0]
    number = table['section']
    section = obj.sections[number - 1]
    first = table['value']
    native_end = first + 21 * 4
    retail_end = first + 38 * 4
    if section['name'] != '.rdata' or section['size'] != retail_end:
        raise ValueError('infantry action array must end the read-only contribution')
    if any(s['section'] == number and s['value'] > first for s in obj.by_index.values()):
        raise ValueError('unexpected label within the action array')
    if any(pos + 4 > first for pos, index, kind in section['relocs']):
        raise ValueError('unexpected relocation within the action array')
    section_symbol, = [i for i, s in obj.by_index.items()
                       if s['name'] == '.rdata' and s['section'] == number and s['storage'] == 3]
    symtab = struct.unpack_from('<I', raw, 8)[0]
    symbol_record = symtab + 18 * section_symbol
    if raw[symbol_record + 17] != 1 or struct.unpack_from('<I', raw, symbol_record + 18)[0] != retail_end:
        raise ValueError('unexpected COFF auxiliary section definition')
    section_header = 20 + struct.unpack_from('<H', raw, 16)[0] + 40 * (number - 1)
    struct.pack_into('<I', raw, section_header + 16, native_end)
    struct.pack_into('<I', raw, symbol_record + 18, native_end)
    return dict(symbol=table_name, native_size=native_end, compiled_size=retail_end)

