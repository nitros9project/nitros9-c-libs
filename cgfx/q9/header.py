"""Select the implemented interface from the canonical CGFX header and C3 names."""
import json
from pathlib import Path
import re
import sys

root = Path(__file__).resolve().parents[1]
header = (root/'include/cgfx.h').read_text()
aliases = json.loads((root.parent/'c3/cgfx_names.json').read_text())
names = set()
for source in (root/'portable').glob('*.c'):
    text = source.read_text()
    names.update(re.findall(r'error_code _cgfx_(\w+)\(', text))
    names.update(re.findall(r'^(?:SIMPLE|SWITCH|PAIR|XY)\((\w+),', text, re.M))
names = {'_cgfx_'+s for s in names} | {'_cgfx_gs_scsz', 'Flush', 'cwrite', 'movemem'}
lines = ['/* Generated from cgfx/include/cgfx.h. */', '#ifndef Q9_CGFX_H',
         '#define Q9_CGFX_H', '#include <modes.h>']
for name in sorted(names):
    match = re.search(r'^(?:error_code|int|void) '+name+r'\(.*\);$', header, re.M)
    if not match:
        raise ValueError('Missing canonical prototype for '+name)
    lines.append(match[0])
lines += ['', '#ifndef CGFX_NO_ALIASES']
for name in sorted(names):
    if name.startswith('_cgfx_'):
        lines.append('#define '+aliases[name]+' '+name)
lines += ['#endif', '#endif', '']
Path(sys.argv[1]).write_text('\n'.join(lines))
