"""make_deb.py APP VERSION OUT : packs the .app into a .deb Cydia/dpkg can install on iOS 6 (no dpkg-deb needed)."""
import gzip, io, os, sys, tarfile
app, ver, out = sys.argv[1:]
MTIME = 1798542000
def tar(items):
    b = io.BytesIO()
    with tarfile.open(fileobj=b, mode='w', format=tarfile.GNU_FORMAT) as t:
        for name, data, mode in items:
            i = tarfile.TarInfo(name); i.mode, i.mtime, i.uname, i.gname = mode, MTIME, 'root', 'wheel'
            if data is None: i.type = tarfile.DIRTYPE; t.addfile(i)
            else: i.size = len(data); t.addfile(i, io.BytesIO(data))
    return gzip.compress(b.getvalue(), mtime=0)
files, size = [('./', None, 0o755), ('./Applications/', None, 0o755)], 0
for d, ds, fs in os.walk(app):
    ds.sort(); r = './Applications/' + os.path.relpath(d, os.path.dirname(app)); files.append((r + '/', None, 0o755))
    for f in sorted(fs):
        p = os.path.join(d, f); b = open(p, 'rb').read(); size += len(b); files.append((r + '/' + f, b, 0o755 if os.access(p, os.X_OK) else 0o644))
control = f"""Package: io.github.ijuanlux.paloma
Name: Paloma
Version: {ver}
Architecture: iphoneos-arm
Section: Social
Depends: firmware (>= 6.0)
Installed-Size: {size // 1024}
Maintainer: ijuanlux <ijuanlux@users.noreply.github.com>
Homepage: https://github.com/ijuanlux/paloma-ios6
Description: Unofficial WhatsApp linked-device client for iPads on iOS 6.
 Not affiliated with or endorsed by WhatsApp or Meta.
"""
cache = b'#!/bin/sh\nsu mobile -c uicache || true\nexit 0\n'
ctl = tar([('./', None, 0o755), ('./control', control.encode(), 0o644), ('./postinst', cache, 0o755), ('./postrm', cache, 0o755)])
def ar(n, b): return f'{n:<16}{MTIME:<12}{0:<6}{0:<6}{"100644":<8}{len(b):<10}`\n'.encode() + b + (b'\n' if len(b) % 2 else b'')
open(os.path.join(out, f'paloma_{ver}_iphoneos-arm.deb'), 'wb').write(b'!<arch>\n' + ar('debian-binary', b'2.0\n') + ar('control.tar.gz', ctl) + ar('data.tar.gz', tar(files)))
