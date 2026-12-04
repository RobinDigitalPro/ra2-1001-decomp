"""Retail PE metadata and LINK padding reconstructed from structured build evidence."""

import struct


# Ordered (product ID, tool build, count), as decoded from the historical Rich
# record. These describe the original build inputs. The native LINK census for
# the current sources is retained separately in the build receipt.
RETAIL_PRODUCERS = (
    (12, 7291, 18),
    (10, 8168, 190),
    (4, 8447, 15),
    (19, 9049, 6),
    (0, 0, 21),
    (19, 8022, 13),
    (19, 8034, 21),
    (1, 0, 335),
    (11, 8168, 516),
    (6, 1720, 1),
    (14, 7299, 48),
)

DANS = int.from_bytes(b'DanS', 'little')


def rotate_left(word, count):
    shift = count % 32
    return ((word << shift) | (word >> (32 - shift))) & 0xFFFFFFFF


def rich_key(stub, producers):
    # LINK ignores e_lfanew while summing the bytes of the actual DOS stub.
    acc = len(stub)
    for position, byte in enumerate(stub):
        if not 0x3c <= position < 0x40:
            acc += rotate_left(byte, position)
    for product, build, count in producers:
        acc += rotate_left((product << 16) | build, count)
    return acc & 0xFFFFFFFF


def read_producers(pe):
    trailer = pe.d.find(b'Rich', 0x40, pe.e - 4)
    if trailer < 0:
        raise ValueError('native LINK Rich trailer is absent')
    key, = struct.unpack_from('<I', pe.d, trailer + 4)
    marker = struct.pack('<IIII', DANS ^ key, key, key, key)
    start = pe.d.find(marker, 0x40, trailer)
    if start < 0 or (trailer - start - 16) % 8:
        raise ValueError('invalid native LINK Rich record layout')
    producers = []
    for identity, count in struct.iter_unpack('<II', pe.d[start + 16:trailer]):
        identity ^= key
        producers.append((identity >> 16, identity & 0xFFFF, count ^ key))
    if rich_key(pe.d[:start], producers) != key or any(pe.d[trailer + 8:pe.e]):
        raise ValueError('invalid native LINK Rich checksum or DOS stub padding')
    return start, trailer + 8, producers


def write_historical_producers(pe, write):
    start, _, native = read_producers(pe)
    key = rich_key(pe.d[:start], RETAIL_PRODUCERS)
    words = [DANS, 0, 0, 0]
    for product, build, count in RETAIL_PRODUCERS:
        words.extend(((product << 16) | build, count))
    encoded = b''.join(struct.pack('<I', word ^ key) for word in words)
    record = encoded + struct.pack('<4sI', b'Rich', key)
    if start + len(record) > pe.e:
        raise ValueError('historical Rich census exceeds available DOS header space')
    write(start, record.ljust(pe.e - start, b'\0'), 'headers.rich_producer_census')
    return dict(native_producers=native, historical_producers=RETAIL_PRODUCERS,
                checksum=hex(key), record_bytes=len(record))


def write_text_padding(extents, target, file_alignment, emit):
    """Emit the complement of complete source, library and import-thunk extents."""
    text_start = target['rva']
    text_end = text_start + target['vsize']
    cursor = text_start
    ordered = sorted(extents)
    if not ordered or ordered[0][0] != text_start or ordered[-1][1] != text_end:
        raise ValueError('code contributions do not span the retail .text VirtualSize')
    for start, end in ordered:
        if not cursor <= start < end <= text_end:
            raise ValueError(f'overlapping or invalid retail code extent at {start:#x}')
        if start > cursor:
            # All gaps end on a power-of-two boundary (up to 64-byte alignment).
            # A larger hole indicates missing coverage, not implicit padding.
            gap = start - cursor
            alignment = 1 << gap.bit_length()
            if alignment > 64 or start % alignment:
                raise ValueError(f'unexplained executable gap at {cursor:#x} before {start:#x}')
            emit(cursor, b'\xcc' * gap, 'text.contribution_alignment')
        cursor = end
    raw_size = target['rsize']
    if file_alignment <= 0 or raw_size != ((target['vsize'] + file_alignment - 1) // file_alignment) * file_alignment:
        raise ValueError('retail .text SizeOfRawData is not the file-aligned VirtualSize')
    if raw_size > target['vsize']:
        emit(text_end, bytes(raw_size - target['vsize']), 'text.file_alignment')


def compare_headers(image, reference):
    """Compare every field in the historical header inventory by its PE32 meaning."""
    def fields(pe):
        start, end, _ = read_producers(pe)
        result = {'Rich producer census': bytes(pe.d[start:end])}
        for name in ('timedatestamp', 'size_of_initialized_data', 'entry', 'size_of_image', 'checksum'):
            result[name] = struct.pack('<I', pe.get(name))
        for index, name in ((1, 'Import'), (2, 'Resource'), (6, 'Debug')):
            result[f'{name} directory RVA and size'] = struct.pack('<II', *pe.dir(index))
        for section in pe.secs:
            key = 'rva' if section['name'] == '.rsrc' else 'vsize'
            result[f'{section["name"]} {key}'] = struct.pack('<I', section[key])
        return result

    current, original = fields(image), fields(reference)
    result = {}
    for field, a in current.items():
        b = original[field]
        different = sum(x != y for x, y in zip(a, b)) + abs(len(a) - len(b))
        result[field] = dict(size=len(b), own_size=len(a), different=different)
    return result
