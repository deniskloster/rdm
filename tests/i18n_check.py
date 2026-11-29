#!/usr/bin/env python3
"""Checks the English translation of RDM.

Russian is the source language. Every Russian text of the interface must have
an English line in res/lang.en.tsv:
  * Caption, Hint and TextHint in the forms (src/*.dfm) and the fixed item
    lists that src/Lang.cpp translates;
  * every tr("...") literal in the code.
A Russian literal in the code must be wrapped in tr() (shown text) or cp()
(data that must not change with the language).
Both changelogs (res/changelog.en.md, res/changelog.ru.md) must list the same
versions.

Usage: python3 tests/i18n_check.py [--missing]
  --missing  print the missing texts as TSV lines (Russian<TAB>) to fill in.
Exit code 0 when everything is in place.
"""
import glob
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CYR = re.compile('[\u0400-\u04FF]')
# Same lists as kLists in src/Lang.cpp.
FIXED_LISTS = {('Form1', 'ComboBox5'), ('Form1', 'ComboBox22'),
               ('SettingsForm', 'DmarcPolicy'), ('Form10', 'Memo1'),
               ('Form6', 'CheckListBox1')}
PROPS = ('Caption', 'Hint', 'TextHint')


def source_encoding(path):
    return 'utf-8-sig' if path.endswith('Unit1.cpp') else 'cp1251'


def dfm_value(tokens):
    out = []
    for m in re.finditer(r"'((?:[^']|'')*)'|#(\d+)", tokens):
        out.append(m.group(1).replace("''", "'") if m.group(1) is not None else chr(int(m.group(2))))
    return ''.join(out)


def dfm_keys(path):
    """Russian texts of one form: (component path, text)."""
    lines = open(path, encoding='latin-1').read().split('\n')
    keys = []
    stack = []
    form = None
    i = 0
    while i < len(lines):
        st = lines[i].strip()
        m = re.match(r'(object|inherited|inline) (\w+): (\w+)', st)
        if m:
            stack.append(m.group(2))
            if form is None:
                form = m.group(2)
            i += 1
            continue
        if st == 'end':
            if stack:
                stack.pop()
            i += 1
            continue
        m = re.match(r'([\w.]+) =\s*(.*)$', st)
        if not m:
            i += 1
            continue
        prop, rest = m.group(1), m.group(2)
        if rest == '(':
            # string list: items until a line ending with ')'
            items, cur = [], ''
            i += 1
            while i < len(lines):
                ln = lines[i].strip()
                end = ln.endswith(')')
                body = ln[:-1].rstrip() if end else ln
                cont = body.endswith('+')
                if cont:
                    body = body[:-1].rstrip()
                cur += dfm_value(body)
                if not cont:
                    items.append(cur)
                    cur = ''
                i += 1
                if end:
                    break
            owner = stack[-1] if stack else ''
            if prop.endswith('.Strings') and (form, owner) in FIXED_LISTS:
                keys += [(f'{form}.{owner}.{prop}', t) for t in items if CYR.search(t)]
            continue
        value = rest
        while value.rstrip().endswith('+') or value == '':
            i += 1
            if i >= len(lines):
                break
            nxt = lines[i].strip()
            value = (value.rstrip()[:-1] if value.rstrip().endswith('+') else value) + nxt
        text = dfm_value(value)
        if prop in PROPS and CYR.search(text):
            keys.append((f'{form}.{stack[-1] if stack else ""}.{prop}', text))
        i += 1
    return keys


def c_unescape(s):
    return re.sub(r'\\(.)', lambda m: {'n': '\n', 't': '\t', 'r': '\r'}.get(m.group(1), m.group(1)), s)


def strip_comments(s):
    out, i, n = [], 0, len(s)
    while i < n:
        c = s[i]
        if c in '"\'':
            j = i + 1
            while j < n and s[j] != c:
                j += 2 if s[j] == '\\' else 1
            out.append(s[i:j + 1])
            i = j + 1
        elif s.startswith('//', i):
            j = s.find('\n', i)
            j = n if j < 0 else j
            out.append(' ' * (j - i))
            i = j
        elif s.startswith('/*', i):
            j = s.find('*/', i + 2)
            j = n if j < 0 else j + 2
            out.append(re.sub(r'[^\n]', ' ', s[i:j]))
            i = j
        else:
            out.append(c)
            i += 1
    return ''.join(out)


def code_literals():
    """(file, line, function or '', text) for every Russian literal in src/*.cpp."""
    res = []
    for path in sorted(glob.glob(os.path.join(ROOT, 'src', '*.cpp'))):
        text = strip_comments(open(path, encoding=source_encoding(path)).read())
        for m in re.finditer(r'"((?:[^"\\\n]|\\.)*)"', text):
            lit = m.group(1)
            if not CYR.search(lit):
                continue
            before = text[:m.start()].rstrip()
            fn = ''
            for name in ('tr', 'cp'):
                if re.search(r'\b' + name + r'\($', before):
                    fn = name
            line = text.count('\n', 0, m.start()) + 1
            res.append((os.path.relpath(path, ROOT), line, fn, c_unescape(lit)))
    return res


def tsv_unescape(s):
    return re.sub(r'\\([nt\\])', lambda m: {'n': '\n', 't': '\t', '\\': '\\'}[m.group(1)], s)


def tsv_escape(s):
    return s.replace('\\', '\\\\').replace('\n', '\\n').replace('\t', '\\t')


def load_tsv(path):
    table, problems = {}, []
    for no, line in enumerate(open(path, encoding='utf-8-sig').read().split('\n'), 1):
        line = line.rstrip('\r')
        if not line or line.startswith('#'):
            continue
        if '\t' not in line:
            problems.append(f'{path}:{no}: no TAB')
            continue
        ru, en = line.split('\t', 1)
        ru, en = tsv_unescape(ru), tsv_unescape(en)
        if ru in table:
            problems.append(f'{path}:{no}: duplicate {ru!r}')
        if not en.strip():
            problems.append(f'{path}:{no}: empty English for {ru!r}')
        elif CYR.search(en):
            problems.append(f'{path}:{no}: Cyrillic in English for {ru!r}')
        # a leading or trailing space joins the text to its neighbours
        lead, trail = ru[:1] == ' ', ru[-1:] == ' '
        if en and ((en[:1] == ' ') != lead or (en[-1:] == ' ') != trail):
            problems.append(f'{path}:{no}: spaces around the text differ for {ru!r}')
        table[ru] = en
    return table, problems


def changelog_versions(path):
    if not os.path.exists(path):
        return None
    return re.findall(r'^## +(\S+)', open(path, encoding='utf-8-sig').read(), re.M)


def main():
    table, problems = load_tsv(os.path.join(ROOT, 'res', 'lang.en.tsv'))
    needed = {}
    for path in sorted(glob.glob(os.path.join(ROOT, 'src', '*.dfm'))):
        for where, text in dfm_keys(path):
            needed.setdefault(text, f'{os.path.relpath(path, ROOT)} {where}')
    unwrapped = []
    for path, line, fn, text in code_literals():
        if fn == 'tr':
            needed.setdefault(text, f'{path}:{line}')
        elif fn == '':
            unwrapped.append(f'{path}:{line}: {text!r}')
    missing = [t for t in needed if t not in table]
    unused = [t for t in table if t not in needed]

    en = changelog_versions(os.path.join(ROOT, 'res', 'changelog.en.md'))
    ru = changelog_versions(os.path.join(ROOT, 'res', 'changelog.ru.md'))
    if en is None or ru is None:
        problems.append('res/changelog.en.md or res/changelog.ru.md is missing')
    elif en != ru:
        problems.append(f'changelog versions differ: en {en} / ru {ru}')

    if '--missing' in sys.argv:
        for t in missing:
            print(tsv_escape(t) + '\t')
        return 0
    for p in problems:
        print('problem:', p)
    for u in unwrapped:
        print('not wrapped in tr()/cp():', u)
    for t in missing:
        print('no English:', repr(t), '-', needed[t])
    print(f'texts: {len(needed)}, translated: {len(needed) - len(missing)}, '
          f'missing: {len(missing)}, unwrapped: {len(unwrapped)}, '
          f'unused lines: {len(unused)}, problems: {len(problems)}')
    return 1 if (missing or unwrapped or problems) else 0


if __name__ == '__main__':
    sys.exit(main())
