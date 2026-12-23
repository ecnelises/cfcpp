"""Exhaust the eight virtual-edge choices for two stacked diamonds.

The oracle uses a path equivalence relation, never a target byte offset.
The subobject key restarts at each virtual edge. Non-virtual suffixes are
preserved, including the two non-virtual roots of a shared intermediate.
Construction order follows [class.base.init], subobject identity [class.mi].
"""
from argparse import ArgumentParser
from collections import Counter
import hashlib
import json
from pathlib import Path
from tempfile import TemporaryDirectory

from row_checks import freeze, run_batch

EDGES = {'A': (), 'B': 'A', 'C': 'A', 'M': 'BC', 'L': 'M', 'R': 'M', 'T': 'LR'}
ROUTES = ('TLMBA', 'TLMCA', 'TRMBA', 'TRMCA')
CHOICES = [(child, parent) for child, parents in EDGES.items() for parent in parents]


def layout(mask):
    virtual = {edge for i, edge in enumerate(CHOICES) if mask & (1 << i)}
    shared = []

    def traverse(child):
        for parent in EDGES[child]:
            traverse(parent)
            if (child, parent) in virtual and parent not in shared:
                shared.append(parent)

    def construct(child):
        for parent in EDGES[child]:
            if (child, parent) not in virtual:
                yield from construct(parent)
        yield child

    def identity(route):
        key = route[0]
        for child, parent in zip(route, route[1:]):
            key = parent if (child, parent) in virtual else key + parent
        return key

    traverse('T')
    order = ''.join(item for root in [*shared, 'T'] for item in construct(root))
    groups = list(map(identity, ROUTES))
    return virtual, order, [groups.index(g) for g in groups]


def pointer(name, route):
    result = '&' + name
    for parent in route[1:]:
        result = f'static_cast<{parent}*>({result})'
    return result


def example(mask):
    virtual, order, groups = layout(mask)
    lines = [f'namespace Case{mask} {{',
             'char trace[64]; int cursor = 0; bool recording = true;',
             'void note(char c) { if (recording) trace[cursor++] = c; }']
    for name, parents in EDGES.items():
        bases = ', '.join(('virtual ' if (name, p) in virtual else '') + p for p in parents)
        lines.append('struct ' + name + (' : ' + bases if bases else '') + ' {')
        lines.append(f"  {name}() {{ note('{name}'); }}")
        lines.append(f"  ~{name}() {{ note('{name.lower()}'); }}")
        # Non-uniform object sizes prevent a stale address adjustment from
        # being masked by a coincidental equality of subobject offsets.
        lines.append(f'  int padding[{1 + (ord(name) + mask) % 5}]{{}};')
        if name == 'A':
            lines += ['  int value = 0;', '  virtual int id() const { return -1; }']
        if name == 'T':
            lines += ['  int tag = 37;', '  int id() const override { return tag; }']
        lines.append('};')
    lines += ['bool test() {', '  {', '    T t;']
    for i, route in enumerate(ROUTES):
        lines.append(f'    A *p{i} = {pointer("t", route)};')
        lines.append(f'    if (p{i}->id() != 37) return false;')
        for j in range(i):
            op = '!=' if groups[i] == groups[j] else '=='
            lines.append(f'    if (p{i} {op} p{j}) return false;')
        lines.append(f'    p{i}->value = {i+1};')
    lines += ['    recording = false;', '    {', '      T copy = t;', '      copy.tag = 41;']
    for i, route in enumerate(ROUTES):
        last = max(j for j, group in enumerate(groups, 1) if group == groups[i])
        lines += [f'      A *q{i} = {pointer("copy", route)};',
                  f'      if (q{i} == p{i} || q{i}->id() != 41 || q{i}->value != {last}) return false;',
                  f'      if (p{i}->value != {last} || p{i}->id() != 37) return false;']
        for j in range(i):
            op = '!=' if groups[i] == groups[j] else '=='
            lines.append(f'      if (q{i} {op} q{j}) return false;')
    lines += ['    }', '    recording = true;', '  }',
              f'  const char expected[] = "{order + order.lower()[::-1]}";',
              '  if (cursor != int(sizeof(expected)) - 1) return false;',
              '  for (int i = 0; i < cursor; ++i) if (expected[i] != trace[i]) return false;',
              '  return true;', '}', '}']
    return '\n'.join(lines)


def program(masks):
    tests = [example(mask) for mask in masks]
    checks = [f'  if (!Case{mask}::test()) return {i};' for i, mask in enumerate(masks, 1)]
    return '\n'.join([*tests, 'int main() {', *checks, '  return 0;', '}', ''])


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument('--compiler', type=Path, default=Path('build/bin/cfcpp'))
    parser.add_argument('--native', action='store_true')
    parser.add_argument('--standard', choices=('20', '23', '26'), default='23')
    parser.add_argument('--timeout', type=int, default=180)
    parser.add_argument('--batch', type=int, default=8)
    parser.add_argument('--json', type=Path)
    args = parser.parse_args()
    if not 1 <= args.batch <= 64 or args.timeout < 1:
        parser.error('expected a batch of 1 to 64 cases and a positive timeout')
    digest = hashlib.sha256()
    stats = Counter()
    masks = range(1 << len(CHOICES))
    with TemporaryDirectory(prefix='cfcpp-diamond-') as directory:
        snapshot = freeze(args, Path(directory))
        path = Path(directory) / 'diamond.cpp'
        for start in range(0, len(masks), args.batch):
            rows = masks[start:start + args.batch]
            source = program(rows)
            digest.update(source.encode())
            run_batch(args, path, source, start, [f'mask={m:#04x}' for m in rows], stats)
    groups = Counter(len(set(layout(m)[2])) for m in masks)
    report = dict(format='cfcpp.virtual-bases/1', standard='c++' + args.standard,
                  graphs=len(masks), batch=args.batch, edge_order=CHOICES,
                  root_subobjects=dict(groups), checks=dict(stats),
                  source_sha256=digest.hexdigest(), snapshot_sha256=snapshot)
    print(json.dumps(report, sort_keys=True))
    if args.json:
        args.json.parent.mkdir(parents=True, exist_ok=True)
        args.json.write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')


if __name__ == '__main__':
    main()
