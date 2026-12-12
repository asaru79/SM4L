"""Validate the one-byte change against the locally supplied, supported installer."""
import _paths
import sys
from pathlib import Path
import hashlib
from patch_offline_installer import builds, patched_bytes

if len(sys.argv) != 2:
    raise SystemExit('Usage: test_patch_offline_installer.py MEDIA_1_DIRECTORY')
checked = 0
for source in (Path(sys.argv[1]) / 'setup_noUAC.exe', Path(sys.argv[1]) / 'setup.exe'):
    data = source.read_bytes()
    build = builds().get(hashlib.sha256(data).hexdigest())
    if build is None or build[0] != source.name:
        continue  # e.g. R2027x setup_noUAC.exe: not a verified build
    _, offset, original = build
    out = patched_bytes(data)
    checked += 1
    assert len(out) == len(data)
    assert [i for i, (a, b) in enumerate(zip(data, out)) if a != b] == [offset]
    assert out[offset:offset + 2] == bytes([0xeb]) + original[1:]
    for bad in (b'', data[:-1], data[:100] + b'!' + data[101:]):
        try:
            patched_bytes(bad)
        except ValueError:
            pass
        else:
            raise AssertionError('Accepted an unsupported or altered installer')
assert checked, 'No supported installer build in this media directory'
print(f'{checked} installer patch(es): exact single-byte change and modified-input refusal passed')
