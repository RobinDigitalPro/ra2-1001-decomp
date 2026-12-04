"""Emit named VC6 complete-object locators, hierarchy records and virtual slots."""
import json
import struct

IMAGE_BASE = 0x400000


def words(*values):
    return struct.pack('<' + 'I' * len(values), *(v & 0xffffffff for v in values))


def apply(repo, emit):
    """Emit MSVC x86 ABI fields for the classes identified by the RTTI catalogue."""
    path = repo / 'metadata/link/retail_rtti.jsonl'
    with path.open(encoding='utf-8-sig') as stream:
        for line in stream:
            kind, rva, owner, args = json.loads(line)
            if not owner.startswith('.?A') or rva % 4:
                raise ValueError(f'Invalid class descriptor or alignment at {rva:#x}')
            category = 'rdata.rtti'
            if kind == 'virtual_slot':
                subobject_offset, index, function, target = args
                if index < 0 or subobject_offset < 0 or not function or not 0x1000 <= target < 0x385000:
                    raise ValueError(f'Invalid virtual function for {owner} at {rva:#x}')
                value = words(IMAGE_BASE + target)
                category = 'rdata.vtables'
            elif kind == 'locator_slot':
                subobject_offset, locator = args
                value = words(IMAGE_BASE + locator)
                category = 'rdata.vtables'
            elif kind == 'complete_object_locator':
                subobject_offset, type_descriptor, hierarchy = args
                value = words(0, subobject_offset, 0, IMAGE_BASE + type_descriptor, IMAGE_BASE + hierarchy)
            elif kind == 'class_hierarchy':
                attributes, base_count, base_array = args
                value = words(0, attributes, base_count, IMAGE_BASE + base_array)
            elif kind == 'base_array_slot':
                index, base_name, descriptor = args
                value = words(IMAGE_BASE + descriptor)
            elif kind == 'base_descriptor':
                type_descriptor, contained, mdisp, pdisp, vdisp, attributes = args
                value = words(IMAGE_BASE + type_descriptor, contained, mdisp, pdisp, vdisp, attributes)
            else:
                raise ValueError(f'Unknown RTTI record kind {kind!r}')
            emit(rva, value, category)
