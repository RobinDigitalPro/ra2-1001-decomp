# Additional private COMDAT keys

The pinned measurement contains 3,963 ignored-name game contributions. Three belong to the existing audchanl callback change. The remaining 3,960 occupy 257,024 bytes in 355 translation units. Their earliest retail RVA is `0x2ef0` for `?audioDestroyDevice@@YIXPAUAudioDevice@@@Z` in auddev.cpp. These sizes count contributions eligible for ordering. The net byte match requires a fresh build and comparison.

Run the inventory from the job workspace. Replace OUT with this directory.

```text
python -I -B OUT/scan_order.py clone/out/build/game output/result/step2_input.json OUT/private_keys.json --lib-dir vc6/VC98/LIB
```

Each manifest row joins one measured contribution to one retail claim by object, decorated name and RVA. Each matching prepared object contains exactly one candidate private definition with zero value, zero auxiliary records and storage class 3 at the start of its section. The definition immediately follows the .text section record and its single auxiliary record. Each section has characteristics 0x60501020 and its COFF byte length equals both the built and retail contribution sizes. All selected RVAs and object/section pairs are distinct. COMDAT selection is 1 for 3,959 entries and 2 for one entry. Of these 3,960 claims, imgcheck classifies 3,913 as exact and 47 in established equivalence categories.

Across 547 prepared objects, 133 names occur exactly once in the entire COFF symbol inventory, counting definitions and references. Three of those names also occur as byte strings in LIBCPMT.LIB, so the conservative direct cohort contains 130 functions across 30 translation units and 61,264 bytes. The field `direct` identifies this cohort. The compact direct lookup is in direct_keys_by_tu.json. The remaining 3,830 definitions use qualified eight-byte names. These are absent from all other inputs enumerated in the pinned link.rsp, including library archives, the resource, and the repack object. 

## Pre-link integration

Place private_order.py and private_keys.json next to finallink.py. Insert this after the existing folds and immediately before the loop which writes the prepared objects.

```python
from private_order import apply_order_keys
strict_keys = {}
if mode == 'strict':
    strict_keys = apply_order_keys(prepared, claims, read_symbols, HERE / 'private_keys.json')
```

In the strict-mode loop immediately preceding order-slot construction, set the order key with the following expression.

```python
r['link_symbol'] = strict_keys.get(r['index'], r['symbol'])
```

The existing audchanl callback transformation still applies to its three separate definitions. Each new direct promotion writes the storage-class byte. Each qualified promotion also replaces the COFF name field with `_K` and six uppercase hexadecimal RVA digits. The underlying symbol index, section contents, relocation records, COMDAT selection, alignment and associative children retain their original values. The existing strict writer strips the leading x86 underscore for the /ORDER file. Each plan claim keeps its original `symbol` and records its orderable `link_symbol`.

The helper rechecks object name, TU, claim identity, COFF key position, section flags, selection, length, and symbol collisions in the prepared objects of each invocation. Recompute the manifest for changed library inputs. Supply `direct_only=True` to test the smaller cohort. Both cohorts passed an in-memory replay on the pinned prepared inputs. No linker or executable was invoked during this investigation.

Verify the linked MAP using `(plan.claims[].link_symbol, object)` and the existing per-claim verifier against the accepted build. For qualified rows the current exediff_text.py uses the original claim name in its order-line / public-key statistics. Update those two reporting lookups to use the plan's link_symbol when inspecting a qualified run. Its contribution lookup and paired byte classification already resolve link_symbol.
