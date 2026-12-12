"""Check the comdlg32 file-dialog patch against the locally installed UMU-Proton-10.0-4 build: exact edited bytes only, the
verified result hash, and refusal of any other input."""
import _paths
import sys
from pathlib import Path
from patch_comdlg32 import EDITS, IMAGE_BASE, patched_bytes

if len(sys.argv) != 2:
    raise SystemExit('Usage: test_patch_comdlg32.py PATH_TO_UMU-Proton-10.0-4/files/lib/wine/x86_64-windows/comdlg32.dll')
data = Path(sys.argv[1]).read_bytes()
out = patched_bytes(data)
assert len(out) == len(data)
allowed = {address - IMAGE_BASE + i for address, old, _ in EDITS for i in range(len(bytes.fromhex(old)))}
assert all(i in allowed for i, (a, b) in enumerate(zip(data, out)) if a != b)
for bad in (b'', data[:-1], out):
    try:
        patched_bytes(bad)
    except ValueError:
        pass
    else:
        raise AssertionError('Accepted an unsupported or already patched comdlg32.dll')
print('comdlg32 patch: only the pinned bytes change, verified result, other inputs refused')
