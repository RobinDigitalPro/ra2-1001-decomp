"""Resolve references from VC6 code into placed CRT and C++ data contributions.

Layout rows specify where each selected archive data section starts. COFF owns
the labels, their offsets and each relocation's addend. LINK owns COMMON symbol
allocation, whose relative positions are retained within four named groups.
"""
import json
import re
from pathlib import PureWindowsPath

from coffmatch import Obj
from retail_data import archive_objects


IMAGE_BASE = 0x400000
MAP_DATA = re.compile(r'^\s*\w{4}:\w{8}\s+(\S+)\s+([0-9a-fA-F]{8})\s+(\S+)\s*$')


def provider_name(owner):
    library, member = owner.split('/', 1)
    return (PureWindowsPath(library).stem + ':' + PureWindowsPath(member).name).lower()


class ArchiveBindings:
    def __init__(self, repo, vc6, link_map, existing):
        self.existing = existing
        self.local_sections = {}
        self.external = {}
        layout_path = repo / 'metadata/link/vc6_data_layout.json'
        layout = json.loads(layout_path.read_text(encoding='utf8'))
        if layout['schema'] != 'vc6_data_layout_v1':
            raise ValueError(f'Unsupported archive data layout: {layout_path}')

        providers = layout['providers']
        members = archive_objects(repo, vc6, providers)
        for provider, rows in providers.items():
            obj = Obj(members[provider])
            for row in rows:
                self.place_section(provider, obj, row)
        self.place_commons(layout['common_groups'], link_map)

    def place_section(self, provider, obj, row):
        number = row['section']
        section = obj.sections[number - 1]
        if section['name'] != row['name'] or section['size'] != row['size']:
            raise ValueError(f'Archive contribution changed: {provider} section {number}')
        symbols = {s['name']: s for s in obj.by_index.values()
                   if s['section'] == number and s['storage'] in (2, 3)}
        if not set(row['labels']) <= symbols.keys():
            raise ValueError(f'Archive labels changed: {provider} section {number}')
        address = IMAGE_BASE + int(row['rva'], 16)
        key = provider, number
        if key in self.local_sections:
            raise ValueError(f'Duplicate archive data contribution: {key}')
        self.local_sections[key] = address
        for name in row['publics']:
            if name in self.external or symbols[name]['storage'] != 2:
                raise ValueError(f'Invalid or duplicate archive data public: {name}')
            self.external[name] = address + symbols[name]['value']

    def place_commons(self, groups, link_map):
        native = {}
        for line in link_map.read_text(encoding='latin1').splitlines():
            match = MAP_DATA.match(line)
            if match and match[3].lower() == '<common>':
                name, value = match[1], int(match[2], 16)
                if name in native and native[name] != value:
                    raise ValueError(f'Ambiguous COMMON allocation: {name}')
                native[name] = value
        for group in groups:
            base = IMAGE_BASE + int(group['rva'], 16)
            first = native[group['first']]
            for name in group['members']:
                if name in self.external or native[name] < first:
                    raise ValueError(f'Invalid COMMON layout: {name}')
                self.external[name] = base + native[name] - first

    def lookup(self, owner, symbol, bases, names):
        target, evidence = self.existing.lookup(owner, symbol, bases, names)
        if target is not None:
            return target, evidence
        if symbol['section'] > 0:
            start = self.local_sections.get((provider_name(owner), symbol['section']))
            if start is not None:
                return start + symbol['value'], 'archive data section'
        if symbol['storage'] == 2:
            return self.external.get(symbol['name']), 'archive data public'
        return None, 'unresolved'
