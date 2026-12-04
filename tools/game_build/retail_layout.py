"""Compose the 1.001 layout from a fresh ordered LINK image and generated contributions."""
import collections
import hashlib
import json
import struct
from pathlib import Path


def resize_sections(pe, facts):
    # Raw offsets are an invariant of this particular /ORDER image. Never truncate a section.
    if len(pe.secs) != len(facts['sections']):
        raise ValueError('unexpected section count in /ORDER image')
    for index, (old, target) in enumerate(zip(pe.secs, facts['sections'])):
        if [old[k] for k in ('name', 'raw', 'rsize')] != target[:3]:
            raise ValueError('unexpected raw section layout: ' + old['name'])
        struct.pack_into('<II', pe.d, pe.so + 40 * index + 8, target[4], target[3])
    align = pe.get('section_alignment')
    end = max(row[3] + row[4] for row in facts['sections'])
    size = ((end + align - 1) // align) * align
    pe.put('size_of_initialized_data', pe.get('size_of_initialized_data') + size - pe.get('size_of_image'))
    pe.put('size_of_image', size)
    pe.put('entry', facts['entry_rva'])
    for number, name in [(1, 'imports_rva'), (2, 'resources_rva')]:
        pe.set_dir(number, facts[name], pe.dir(number)[1])


def compare_categories(image, reference, metadata):
    """Measure file coverage and differences against the pinned, read-only reference."""
    if hashlib.sha256(reference).hexdigest() != metadata['sha256']:
        raise ValueError('category reference SHA-256 mismatch')
    if len(image) != len(reference):
        raise ValueError('retail layout and reference have different file sizes')
    labels = ['outside_previous_donor_ranges', *metadata['categories']]
    owners = bytearray(len(image))
    for index, (label, ranges) in enumerate(metadata['categories'].items(), 1):
        for offset, length in ranges:
            if length <= 0 or offset < 0 or offset + length > len(image) or any(owners[offset:offset+length]):
                raise ValueError('invalid category range: ' + label)
            owners[offset:offset+length] = bytes([index]) * length
    sizes = collections.Counter(owners)
    differences = collections.Counter(owners[pos] for pos, (own, ref) in enumerate(zip(image, reference))
                                      if own != ref)
    return {label: dict(compared=sizes[i], differing=differences[i]) for i, label in enumerate(labels)}


def fill(image, donor, metadata):
    """Replace only differing bytes in the authorised, digest-pinned ranges."""
    comparison = compare_categories(image, donor, metadata)
    counts = {label: row['differing'] for label, row in comparison.items()}
    if counts['outside_previous_donor_ranges']:
        raise ValueError('own build differs outside donor inventory')
    for ranges in metadata['categories'].values():
        for offset, length in ranges:
            for pos in range(offset, offset + length):
                if image[pos] != donor[pos]:
                    image[pos] = donor[pos]
    return counts


def compose(repo, lb, linked, options, tables, receipt, donor=None):
    import retail_pe
    import retail_code
    import retail_data
    # Reuse the caller's configured vendor modules and splitter.
    import sys
    build_game = sys.modules.get('build_game')
    if build_game is None:
        build_game = sys.modules['__main__']
    B = build_game.B
    meta = repo / 'metadata' / 'link'
    layout = json.loads((meta / 'retail_layout.json').read_text())
    vc6 = Path(receipt['config']['vc6'])
    receipt['linked_sha256'] = hashlib.sha256(linked).hexdigest()
    steps = receipt['link_steps'] = {}
    raw = B.PE(linked)
    pubs, _ = B.map_publics(lb / 'game.map')
    steps['stamp'] = B.apply_stamps(raw, pubs)
    if bytes(raw.d) != linked:
        raise ValueError('source stamp declarations differ')
    # Split the native LINK debug trailer before resizing the address space. The splitter
    # consumes three debug directories and emits one. Reinstall that record after B.
    if options.dbg_misc != 'omit':
        base, steps['dbg_misc'] = build_game.split_debug_image(linked, lb, tables['pe'], options.dbg_misc)
    else:
        base = raw
        steps['dbg_misc'] = dict(mode='omit')
    native = B.PE(base.d)
    resize_sections(base, layout)
    pe = B.PE(base.d)
    counts = collections.Counter()
    changed = collections.Counter()

    def write(offset, data, category):
        if offset is None or offset < 0 or offset + len(data) > len(pe.d):
            raise ValueError('contribution outside image: ' + category)
        changed[category] += sum(x != y for x, y in zip(pe.d[offset:offset+len(data)], data))
        counts[category] += len(data)
        pe.d[offset:offset+len(data)] = data

    def write_rva(rva, data, category):
        write(pe.off(rva), data, category)

    steps['rich'] = retail_pe.write_historical_producers(pe, write)
    text_section = next(s for s in pe.secs if s['name'] == '.text')
    code = retail_code.apply(repo, lb.parent, lb / 'game.exe', lb / 'game.map', vc6, write_rva, text_section)
    data = retail_data.apply(repo, lb.parent, native, pe.d, write, vc6)
    receipt['retail_layout'] = dict(code=code, data=data, header_layout=layout,
                                    written_bytes=dict(counts), changed_bytes=dict(changed))
    target, _ = B.retail_symbol_table()
    retail_pubs = {name: [rva] for name, rva in target.items()}
    placement = json.loads((repo / 'metadata' / 'level2_repack_patches.json').read_text())
    for row in placement['link_step_data']:
        retail_pubs[row['symbol']] = [int(row['va_in_game_exe'], 16) - pe.get('image_base')]
    for row in placement['entries']:
        if row.get('kind') == 'data':
            retail_pubs[row['symbol']] = [int(row['rva'], 16)]
    steps['repack'] = dict(mode=options.repack, entries=B.apply_repack(pe, retail_pubs, options.repack))
    if options.dbg_misc != 'omit':
        rva, size = native.dir(6)
        start = native.off(rva)
        pe.d[start:start+size] = native.d[start:start+size]
        for entry in native.debug_entries():
            off, n = entry['raw'], entry['size']
            pe.d[off:off+n] = native.d[off:off+n]
    stamp = options.timestamp
    ts = (int(tables['pe']['timedatestamp'], 16) if stamp == 'retail' else
          native.get('timedatestamp') if stamp == 'link' else int(stamp, 16))
    steps['timestamp'] = dict(linked=hex(native.get('timedatestamp')), final=hex(ts))
    pe.put('timedatestamp', ts)
    if options.dbg_misc != 'omit':
        directory = pe.off(pe.dir(6)[0])
        struct.pack_into('<I', pe.d, directory + 4, ts)
        # REBASE exposes only the first entry. The two inactive LINK records
        # describe historical external symbol streams and retain their timestamps.
        if steps['dbg_misc']['linked_debug_types'] != [4, 3, 2]:
            raise ValueError('unexpected pre-split debug directory order')
        stride = struct.calcsize('<IIHHIIII')
        for index in (1, 2):
            struct.pack_into('<I', pe.d, directory + stride * index + 4, ts)
        debug_sizes = layout['historical_symbol_stream_sizes']
        fpo, codeview = directory + stride, directory + 2 * stride
        struct.pack_into('<I', pe.d, fpo + 16, debug_sizes['fpo'])
        struct.pack_into('<I', pe.d, codeview + 16, debug_sizes['codeview'])
        fpo_file_offset, = struct.unpack_from('<I', pe.d, fpo + 24)
        struct.pack_into('<I', pe.d, codeview + 24, fpo_file_offset + debug_sizes['fpo'])
    if options.checksum == 'compute':
        pe.put('checksum', 0)
        pe.put('checksum', pe.checksum())
    elif options.checksum == 'zero':
        pe.put('checksum', 0)
    elif options.checksum == 'retail':
        pe.put('checksum', int(tables['pe']['checksum_retail'], 16))
    steps['checksum'] = dict(mode=options.checksum, value=hex(pe.get('checksum')))
    receipt['own_sha256'] = hashlib.sha256(pe.d).hexdigest()
    receipt['donor'] = dict(enabled=donor is not None, bytes=0, categories={})
    if donor is not None:
        categories = fill(pe.d, donor, json.loads((meta / 'retail_donor_ranges.json').read_text()))
        receipt['donor'].update(bytes=sum(categories.values()), categories=categories)
        print('Donor bytes by category:', json.dumps(categories, sort_keys=True), flush=True)
    return bytes(pe.d)
