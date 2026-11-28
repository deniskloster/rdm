#!/usr/bin/env python3
"""Checks .eml files signed by dkim_selftest with dkimpy (pip install dkimpy).

    verify_dkim.py <dir>

For every <selector>_N.eml the public key is taken from <selector>.txt in the
same directory instead of DNS.
"""
import glob
import os
import sys

import dkim


def main(folder):
    failures = 0
    for path in sorted(glob.glob(os.path.join(folder, '*_*.eml'))):
        selector = os.path.basename(path).rsplit('_', 1)[0]
        with open(os.path.join(folder, selector + '.txt'), 'rb') as f:
            record = f.read()

        def dnsfunc(name, timeout=5, record=record, selector=selector):
            return record if name.startswith(selector.encode() + b'._domainkey.') else None

        with open(path, 'rb') as f:
            message = f.read()
        ok = dkim.verify(message, dnsfunc=dnsfunc)
        print('%-28s %s' % (os.path.basename(path), 'PASS' if ok else 'FAIL'))
        failures += 0 if ok else 1
    print('ALL PASS' if not failures else 'FAILED: %d' % failures)
    return 1 if failures else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1] if len(sys.argv) > 1 else '.'))
