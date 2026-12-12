"""Write a copy of UMU-Proton-10.0-4's comdlg32.dll with the two R2027x file-dialog fixes; the source stays unchanged.

Binary equivalent of patches/wine/r2027x-comdlg32-filedialog.patch for this exact build (docs/R2027X.md):
1. IFileDialog::Show no longer captures the caller's activation context, so the events_* wrappers activate none. SOLIDWORKS'
   OnTypeChange handler throws a COleException ("Invalid parameter."), unwinding skips the wrapper's DeactivateActCtx, and
   the leaked frame later raises STATUS_SXS_EARLY_DEACTIVATION: File > Open then silently loads nothing.
2. IFileDialogCustomize::GetCheckButtonState sets *pbChecked = FALSE for an unknown control instead of leaving it unset.
"""
import argparse
import hashlib
from pathlib import Path

SOURCE_SHA256 = 'e44460cf0733e2f3c30cefac4c06307e4c263191b14621fec4a0c3691c403fec'  # UMU-Proton-10.0-4 x86_64-windows
PATCHED_SHA256 = 'ab9be62856e1961f0e10c17b1cbcda612cf92179299d80dcae4f57342df822f2'
IMAGE_BASE = 0x180000000  # .text file offset == RVA in this build
# (virtual address, original bytes, new bytes)
EDITS = (
    # create_dialog: call GetCurrentActCtx -> xor eax,eax; the existing failure branch stores INVALID_HANDLE_VALUE.
    (0x18001a778, 'ff154a650300', '31c00f1f4000'),
    # GetCheckButtonState: dead padding after ret becomes "and dword [rdi],0; jmp <return S_OK>" ...
    (0x18001b679, '0f1f8000000000', '832700ebee9090'),
    # ... and the four paths that returned without writing *pbChecked jump there first.
    (0x18001b64d, '741d', '742a'),
    (0x18001b6b2, '74b8', '74c5'),
    (0x18001b6de, '748c', '7499'),
    (0x18001b70d, 'e95affffff', 'e967ffffff'),
)


def patched_bytes(data):
    if hashlib.sha256(data).hexdigest() != SOURCE_SHA256:
        raise ValueError('Unsupported comdlg32.dll build; refusing to patch')
    out = bytearray(data)
    for address, old, new in EDITS:
        offset, old, new = address - IMAGE_BASE, bytes.fromhex(old), bytes.fromhex(new)
        if out[offset:offset + len(old)] != old:
            raise ValueError(f'Unexpected bytes at {address:#x}')
        out[offset:offset + len(new)] = new
    out = bytes(out)
    if hashlib.sha256(out).hexdigest() != PATCHED_SHA256:
        raise ValueError('Patched result does not match the verified build')
    return out


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('source', type=Path, help="UMU-Proton-10.0-4's files/lib/wine/x86_64-windows/comdlg32.dll")
    parser.add_argument('output', type=Path, help='new file to write; never overwritten')
    args = parser.parse_args()
    data = patched_bytes(args.source.read_bytes())
    with args.output.open('xb') as file:
        file.write(data)
    print(args.output)


if __name__ == '__main__':
    main()
